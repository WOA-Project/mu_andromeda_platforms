/** @file
  QHYP port of core/systemdebug/sysdbg/hyp/src/hyp_dcc_virtualization.c (SC8180X hyp.elf, TZ.XF.5.7).

  Virtualizes the DCC (Data Capture and Compare) linked-list registers for
  HLOS. When a list is configured and locked, the linked list in DCC SRAM is
  parsed and, on secure devices with debug disabled, every list containing a
  read of memory not mapped to HLOS is overwritten with NOP descriptors.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//

#if QHYP_SDM855
#define DCC_NUM_LISTS  6
#else
#define DCC_NUM_LISTS  8
#endif

/* Linked-list descriptor encoding (bits [31:30] give the type) */
#define DCC_DESC_TYPE_SHIFT  30
#define DCC_DESC_ADDRESS     0u
#define DCC_DESC_LOOP        1u
#define DCC_DESC_RMW         2u
#define DCC_DESC_READ        3u
#define DCC_DESC_NOP         0x40004000u
#define DCC_DESC_END         0xC0000000u

/* DCC SRAM: the list offset register counts words from the SRAM base */
#define DCC_SRAM_BASE      0x010A0000u
#define DCC_LL_SRAM_START  0x010A6000u
#define DCC_LL_SRAM_DELTA  (DCC_LL_SRAM_START - DCC_SRAM_BASE)

/* DCC register space is 0x010A0000 - 0x010AFFFF */
#define DCC_REG_SPACE_PAGE  0x10Au

#define TZ_DCC_SECURE_LIST_SMC_ID    0x02000502u
#define TZ_DCC_SECURE_LIST_PARAM_ID  2u
#define TZ_DCC_LIST_SECURE_BIT       8u
#define TZ_SMC_BUSY                  (-12)

//
// Data
//
#if QHYP_SDM855
//
// SDM855 keeps the DCC list registers here (SDM1000: dcc_lists_cfg.c of the
// target library).
//
/* 0x85772680 HYP_RW */
uint32  DCC_LL_CONFIGn[6] = { 0x10a2020, 0x10a20a0, 0x10a2120, 0x10a21a0, 0x10a2220, 0x10a22a0 };

/* 0x85772698 HYP_RW */
uint32  DCC_LL_LOCKn[6] = { 0x10a201c, 0x10a209c, 0x10a211c, 0x10a219c, 0x10a221c, 0x10a229c };

/* 0x85772700 HYP_RW */
static hyp_mutex_t  dcc_lock;

/* 0x858bb380 HYP_ZI */
static int  dcc_ll_base;

/* 0x858bb384 HYP_ZI */
static int  counter;

/* 0x858bb388 HYP_ZI (accessed as a byte in stock) */
static int  enable_blacklist_check;
#else
/* 0x85771800 HYP_RW */
static hyp_mutex_t  dcc_lock;

/* 0x858becc0 HYP_ZI */
static int  dcc_ll_base;

/* 0x858becc4 HYP_ZI */
static int  counter;

/* 0x858becc8 HYP_ZI (accessed as a byte in stock) */
static int  enable_blacklist_check;
#endif

//
// Code
//

/**
  Points the linked-list reader at the start of a list.

  Original: 0x857310b4. Also inlined into DCC_HYP_CheckForEnable in stock.
**/
__attribute__ ((always_inline))
void
set_base_addr (
  int  ll_start_addr
  )
{
  dcc_ll_base = ll_start_addr;
  counter     = 0;
}

/**
  Reads the next word of the linked list and returns its word index.

  Original: 0x857310c8. Also inlined into DCC_HYP_CheckForEnable in stock.
**/
__attribute__ ((always_inline))
void
read_next_keyword (
  int  *keyword,
  int  *location
  )
{
  *keyword  = *(uint32 *)(uintptr_t)(dcc_ll_base + 4 * counter);
  *location = counter;
  counter++;
}

/**
  Returns 1 when blacklisting is enabled and the page at addr is not mapped
  to HLOS.

  Original: 0x857310f4
**/
int
check_bl (
  int  addr
  )
{
  int            ret;
  VMMapStatus_t  mapStatus;

  if (enable_blacklist_check == 1) {
    ret = VMIsMapped (AC_VM_HLOS, addr, 0x1000, &mapStatus) != E_SUCCESS;
  } else {
    ret = 0;
  }

  return ret;
}

/**
  Enables blacklisting on secure devices with the debug-disable fuse blown.

  Original: 0x85731164
**/
void
DCC_HYP_Parser_CheckAndEnable_BlackListing (
  void
  )
{
  if (hyp_secure_device_flag && hyp_debug_disble_fuse_flag) {
    enable_blacklist_check = 1;
  }
}

/**
  Walks the linked list at ll_start_addr. Every list whose read descriptors
  touch a blacklisted address is overwritten with NOP descriptors.

  Inlined into DCC_HYP_CheckForEnable in stock (no symbol).
**/
static inline __attribute__ ((always_inline))
IxErrnoType
DCC_HYP_Parser (
  int  ll_start_addr
  )
{
  int     bl_flag         = 0;
  uint32  exp_next_desc   = 1u << DCC_DESC_ADDRESS;
  int     location_backup = 0;
  int     ahb_apb         = 0;
  int     addr            = 0;
  int     dummy_addr;
  int     location;
  int     keyword;
  int     i;
  int     j;
  uint32  desc_type;
  uint32  desc_type_mask;
  int     len1;
  int     len2;
  int     offset1;
  int     offset2;

  set_base_addr (ll_start_addr);

  while (1) {
    do {
      read_next_keyword (&keyword, &location);
    } while ((uint32)keyword == DCC_DESC_NOP);

    if ((uint32)keyword == DCC_DESC_END) {
      HYP_LOGN (HYP_LOG_ERROR, "DCC_HYP_Parser: Parsing completed\n");

      if (bl_flag) {
        for (i = location_backup; i < location; i++) {
          ((uint32 *)(uintptr_t)ll_start_addr)[i] = DCC_DESC_NOP;
        }
      }

      return E_SUCCESS;
    }

    desc_type      = (uint32)keyword >> DCC_DESC_TYPE_SHIFT;
    desc_type_mask = 1u << desc_type;
    if (!(desc_type_mask & exp_next_desc)) {
      HYP_LOGN (HYP_LOG_ERROR, "DCC_HYP_Parser: DCC parsing failed. Expected desc:%x Actual:%d\n", exp_next_desc, desc_type_mask);
      return E_NOT_ALLOWED;
    }

    switch (desc_type) {
      case DCC_DESC_ADDRESS:
        //
        // A new list starts: NOP out the previous one if it was blacklisted.
        //
        if (bl_flag) {
          for (i = location_backup; i < location; i++) {
            ((uint32 *)(uintptr_t)ll_start_addr)[i] = DCC_DESC_NOP;
          }
        }

        bl_flag         = 0;
        location_backup = location;
        exp_next_desc   = 1u << DCC_DESC_READ;
        addr            = keyword << 4;
        ahb_apb         = ((uint32)keyword >> 28) & 1;
        break;

      case DCC_DESC_LOOP:
        exp_next_desc = 1u << DCC_DESC_ADDRESS;
        break;

      case DCC_DESC_RMW:
        //
        // Skip the mask and value words.
        //
        counter      += 2;
        exp_next_desc = (1u << DCC_DESC_ADDRESS) | (1u << DCC_DESC_LOOP) | (1u << DCC_DESC_RMW);
        break;

      case DCC_DESC_READ:
        offset1 = ((uint32)keyword & 0xFF) * 4;
        len1    = ((uint32)keyword >> 8) & 0x7F;
        offset2 = ((uint32)keyword >> 13) & 0x3FC;
        len2    = ((uint32)keyword >> 23) & 0x7F;

        dummy_addr = addr + offset1;

        for (j = 0; j < len1; j++) {
          bl_flag    |= check_bl (dummy_addr);
          dummy_addr += 4;
        }

        addr = dummy_addr - 4;

        if (len2) {
          dummy_addr = addr + offset2;

          for (j = 0; j < len2; j++) {
            bl_flag    |= check_bl (dummy_addr);
            dummy_addr += 4;
          }

          addr = dummy_addr - 4;
        }

        exp_next_desc = (1u << DCC_DESC_ADDRESS) | (1u << DCC_DESC_LOOP) |
                        (1u << DCC_DESC_RMW) | (1u << DCC_DESC_READ);

        //
        // AHB/APB reads carry an extra word.
        //
        if (ahb_apb == 1) {
          counter++;
        }

        break;
    }
  }
}

/**
  Handles a write to a DCC list LOCK or CONFIG register. A CONFIG write that
  triggers a locked list parses that list.

  Original: 0x85731190
**/
IxErrnoType
DCC_HYP_CheckForEnable (
  uint32  regAddr,
  uint32  bufSize,
  uint64  buf,
  int     *list,
  int     *configured
  )
{
  int          trigger;
  int          locked;
  int          dcc_configured = 0;
  int          dcc_list_index;
  IxErrnoType  rc = E_FAILURE;
  int          ll_start_addr;
  int          i;

  if (!list || !configured) {
    return rc;
  }

  for (i = 0; i < DCC_NUM_LISTS; i++) {
    if (DCC_LL_LOCKn[i] == regAddr) {
      HYP_LOGN (HYP_LOG_ERROR, "DCC_HYP_Parser Lock Write: lock:%x, trigger:%x\n", (uint32)buf & 1, 0);
      dcc_configured = 0;
      rc             = E_SUCCESS;
      dcc_list_index = i;
      goto exit;
    }

    if (DCC_LL_CONFIGn[i] == regAddr) {
      break;
    }
  }

  if (i == DCC_NUM_LISTS) {
    dcc_list_index = -1;
    dcc_configured = 0;
    rc             = E_SUCCESS;
    goto exit;
  }

  dcc_list_index = i;

  locked                        = *(uint32 *)(uintptr_t)DCC_LL_LOCKn[i] & 1;
  trigger                       = (int)buf;
  *(uint32 *)(uintptr_t)regAddr = (uint32)buf;
  HYP_LOGN (HYP_LOG_ERROR, "DCC_HYP_Parser Config Write: lock:%x, trigger:%x\n", locked, trigger);

  if (!trigger || !locked) {
    dcc_configured = 0;
    rc             = E_SUCCESS;
    goto exit;
  }

  hyp_log (HYP_LOG_ERROR, "DCC_HYP_Parser Configured: lock:%x, trigger:%x\n", locked, trigger);

  {
    uint32  sram_offset = *(uint32 *)((uintptr_t)regAddr + 4);

    //
    // As in stock, an offset that lands below the linked-list area is
    // shifted up by 0x6000.
    //
    ll_start_addr = ((DCC_SRAM_BASE + sram_offset * 4) < DCC_LL_SRAM_START) ? (DCC_LL_SRAM_START + sram_offset * 4) : (DCC_SRAM_BASE + sram_offset * 4);
  }

  hyp_log (HYP_LOG_ERROR, "DCC_HYP_Parser: Start");
  rc = DCC_HYP_Parser (ll_start_addr);
  HYP_LOGN (HYP_LOG_ERROR, "DCC_HYP_Parser: End");
  dcc_configured = 1;

exit:
  *list       = dcc_list_index;
  *configured = dcc_configured;
  return rc;
}

/**
  Virtualized write to a DCC register. Writes to a LOCK or CONFIG register
  are forwarded to TZ so the list is secured while it runs.

  Original: 0x8573154c
**/
IxErrnoType
DCC_HYP_VirtualizeWrite (
  uint32  regAddr,
  uint32  bufSize,
  uint64  buf
  )
{
  static uint32  dcc_list_ns_status[DCC_NUM_LISTS];
  int            list             = -1;
  int            assign_to_secure = 0;
  int            smc_result;
  IxErrnoType    rc;

  rc = DCC_HYP_CheckForEnable (regAddr, bufSize, buf, &list, &assign_to_secure);

  if ((list != -1) && hyp_secure_dcc_enabled) {
    dcc_list_ns_status[list] = *(uint32 *)(uintptr_t)DCC_LL_LOCKn[list];

    if (assign_to_secure) {
      *(uint32 *)(uintptr_t)DCC_LL_LOCKn[list] = 0;
    }

    do {
      hyp_mutex_lock ((uint32 *)&dcc_lock.lock);
      {
        uint32  enable_val = assign_to_secure ? (dcc_list_ns_status[list] | TZ_DCC_LIST_SECURE_BIT) : TZ_DCC_LIST_SECURE_BIT;

        smc_result = hyp_make_smc (TZ_DCC_SECURE_LIST_SMC_ID, TZ_DCC_SECURE_LIST_PARAM_ID, 0x7FFFFFFF, 1, 1, DCC_LL_LOCKn[list], enable_val);
      }

      hyp_mutex_unlock ((uint32 *)&dcc_lock.lock);
    } while (smc_result == TZ_SMC_BUSY);

    if (smc_result) {
      HYP_LOGN (HYP_LOG_FATAL, "Error returned when enabling secure dcc.");
    }

    if (!assign_to_secure) {
      *(uint32 *)(uintptr_t)DCC_LL_LOCKn[list] = dcc_list_ns_status[list];
    }
  }

  if (bufSize == 4) {
    *(uint32 *)(uintptr_t)regAddr = (uint32)buf;
  } else if (bufSize == 8) {
    *(uint64 *)(uintptr_t)regAddr = buf;
  } else {
    rc = E_FAILURE;
  }

  return rc;
}

/**
  Virtualized read of a DCC register.

  Inlined into DCC_HYP_ReadReg in stock (no symbol).
**/
static inline __attribute__ ((always_inline))
IxErrnoType
DCC_HYP_VirtualizeRead (
  uint32  regAddr,
  uint32  bufSize,
  uint64  *buf
  )
{
  uint64  uRegVal64;
  uint32  buf32[2];

  if (bufSize == 4) {
    *buf = *(uint32 *)(uintptr_t)regAddr;
  } else if (bufSize == 8) {
    buf32[0]  = *(uint32 *)(uintptr_t)regAddr;
    buf32[1]  = *(uint32 *)((uintptr_t)regAddr + 4);
    uRegVal64 = ((uint64)buf32[1] << 32) | buf32[0];
    *buf      = uRegVal64;
  }

  //
  // As in stock, an unsupported size still returns success.
  //
  return E_SUCCESS;
}

/**
  Returns TRUE when the IPA lies in the DCC register space.

  Original: 0x857316d4
**/
boolean
DCC_HYP_ValidateAddress (
  uint32  ipa_addr
  )
{
  boolean  ret;

  ret = (ipa_addr >> 16) == DCC_REG_SPACE_PAGE;

  return ret;
}

/**
  Original: 0x857316e4
**/
IxErrnoType
DCC_HYP_ReadReg (
  uint32  regAddr,
  uint32  bufSize,
  uint64  *buf
  )
{
  if (!buf) {
    return E_BAD_ADDRESS;
  }

  secure_memset (buf, 0, bufSize);

  return DCC_HYP_VirtualizeRead (regAddr, bufSize, buf);
}

/**
  As in stock, the result of DCC_HYP_VirtualizeWrite is ignored.

  Original: 0x85731764
**/
IxErrnoType
DCC_HYP_WriteReg (
  uint32  regAddr,
  uint32  bufSize,
  uint64  buf
  )
{
  uint32  rc;

  rc = DCC_HYP_VirtualizeWrite (regAddr, bufSize, buf);
  (void)rc;

  return E_SUCCESS;
}
