/** @file
  QHYP port of core/systemdebug/sysdbg/hyp/src/hyp_dcc_virtualization.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static IxErrnoType
DCC_HYP_Parser (
  int  ll_start_addr
  );

//
// Data
//
static hyp_mutex_t  dcc_lock;
static int          dcc_ll_base;
static int          counter;
static uint32       DCC_HYP_VirtualizeWrite_dcc_list_ns_status[8];

/* 0x85771800 HYP_RW */
static hyp_mutex_t  dcc_lock;

/* 0x858becc0 HYP_ZI */
static int  dcc_ll_base;

/* 0x858becc4 HYP_ZI */
static int  counter;

/* 0x858beccc HYP_ZI */
static uint32  DCC_HYP_VirtualizeWrite_dcc_list_ns_status[8];

//
// Data without debug information (types and values recovered from the image)
//
/* 0x858becc8 */
char  enable_blacklist_check;

//
// Code
//

// Original: 0x857310b4
void
set_base_addr (
  int  ll_start_addr
  )
{
  dcc_ll_base = ll_start_addr;
  counter     = 0;
}

// Original: 0x857310c8
void
read_next_keyword (
  int  *keyword,
  int  *location
  )
{
  int  counter2;
  int  value;

  counter2  = counter;
  value     = counter + 1;
  *keyword  = *(_DWORD *)(dcc_ll_base + (int64)(4 * counter));
  *location = counter2;
  counter   = value;
}

// Original: 0x857310f4
int
check_bl (
  int  addr
  )
{
  VMMapStatus_t  pMapStatus;

  return enable_blacklist_check == 1 && VMIsMapped (AC_VM_HLOS, addr, 0x1000u, &pMapStatus) != E_SUCCESS;
}

// Original: 0x85731164
void
DCC_HYP_Parser_CheckAndEnable_BlackListing (
  void
  )
{
  bool  flag;

  if (hyp_secure_device_flag) {
    flag = hyp_debug_disble_fuse_flag == 0;
  } else {
    flag = 1;
  }

  if (!flag) {
    enable_blacklist_check = 1;
  }
}

// Original: 0x85731190
IxErrnoType
DCC_HYP_CheckForEnable (
  uint32  regAddr,
  uint32  bufSize,
  uint64  buf,
  int     *list,
  int     *configured
  )
{
  int          *ptr;
  int          value;
  IxErrnoType  ret;
  int64        value2;
  uint32       *dccLLCONFIGn;
  uint32       *dccLLLOCKn;
  uint64       value3;
  uint32       value4;
  bool         flag;
  int          value5;
  int64        value6;
  int          value7;
  int          value8;
  int          value9;
  uint32       value10;
  int64        value11;
  int          value12;
  int          value13;
  int          value14;
  int64        value15;
  int          value16;
  int64        value17;
  int64        value18;
  int          value19;
  uint32       value20;
  uint32       value21;
  int          value22;
  int          dummy_addr;
  int          value23;
  int          value24;
  int          value25;
  int          value26;
  int          ll_start_addr;
  int          value27;
  int          checkBl;
  int64        value28;
  _DWORD       *ptr2;
  int64        value29;
  _DWORD       *ptr3;
  int64        value30;
  int          value31;
  int          value32;
  int64        value33;
  int          value34;
  int          value35;
  int          *ptr4;
  int          value36;

  ptr   = configured;
  value = buf;
  ret   = E_FAILURE;
  if (!list || !configured) {
    return ret;
  }

  value2       = 0;
  dccLLCONFIGn = DCC_LL_CONFIGn;
  dccLLLOCKn   = DCC_LL_LOCKn;
  while (1) {
    value4 = *dccLLLOCKn++;
    value3 = value4;
    if (value4 == regAddr) {
      hyp_log (3u, "DCC_HYP_Parser Lock Write: lock:%x, trigger:%x\n", buf & 1, 0);
LABEL_9:
      value5 = 0;
      ret    = E_SUCCESS;
      goto LABEL_50;
    }

    if (*dccLLCONFIGn == regAddr) {
      break;
    }

    flag = value2 < 7;
    ++dccLLCONFIGn;
    ++value2;
    if (!flag) {
      value5           = 0;
      ret              = E_SUCCESS;
      LODWORD (value2) = -1;
      goto LABEL_50;
    }
  }

  value6             = regAddr;
  value7             = *(_DWORD *)value3 & 1;
  *(_DWORD *)regAddr = buf;
  hyp_log (3u, "DCC_HYP_Parser Config Write: lock:%x, trigger:%x\n", value7, buf);
  if (!value || !value7) {
    goto LABEL_9;
  }

  ptr4 = ptr;
  hyp_log (3u, "DCC_HYP_Parser Configured: lock:%x, trigger:%x\n", value7, value);
  value8  = *(_DWORD *)(value6 + 4);
  value9  = 4 * value8 + 17457151;
  value10 = 4 * value8 + 17432576;
  if (value10 >> 13 <= 0x852) {
    value11 = (uint32)(value9 + 1);
  } else {
    value11 = (uint32)value10;
  }

  hyp_log (3u, "DCC_HYP_Parser: Start");
  value12     = 0;
  value13     = 0;
  dcc_ll_base = value11;
  value14     = 0;
  counter     = 0;
  value15     = 1;
  value11     = (int)value11;
LABEL_16:
  value36 = value12;
  value16 = 0;
LABEL_17:
  value17 = (uint32)counter;
  while (1) {
    value18 = (value17 << 32) - 0x100000000LL;
    value19 = dcc_ll_base + 4 * value17;
    do {
      value17  = (uint32)(value17 + 1);
      value20  = *(_DWORD *)value19;
      value18 += 0x100000000LL;
      value19 += 4;
      counter  = value17;
    } while (value20 == 1073758208);

    if (value20 == -1073741824) {
      break;
    }

    value21 = value20 >> 30;
    value22 = 1 << (value20 >> 30);
    if ((value22 & (uint32)value15) == 0) {
      hyp_log (3u, "DCC_HYP_Parser: DCC parsing failed. Expected desc:%x Actual:%d\n", value15, value22);
      ret = E_NOT_ALLOWED;
      goto LABEL_48;
    }

    switch (value21) {
      case 3u:
        value35    = value13;
        dummy_addr = 4 * (uint8)value20 + value14;
        value23    = (value20 >> 8) & 0x7F;
        value24    = (value20 >> 23) & 0x7F;
        if (value23) {
          value33 = value11;
          value25 = 0;
          value31 = 4 * (uint8)value20 + value14;
          do {
            ++value25;
            value16    |= check_bl (dummy_addr);
            dummy_addr += 4;
          } while (value25 != value23);

          value24    = (value20 >> 23) & 0x7F;
          value11    = value33;
          value13    = value35;
          dummy_addr = value31 + 4 * value23;
        }

        value14 = dummy_addr - 4;
        if (value24) {
          value26       = 0;
          ll_start_addr = value14 + ((value20 >> 13) & 0x3FC);
          value32       = (value20 >> 13) & 0x3FC;
          value34       = value14;
          do {
            value27 = value24;
            checkBl = check_bl (ll_start_addr);
            value24 = value27;
            ++value26;
            value16       |= checkBl;
            ll_start_addr += 4;
          } while (value26 != value27);

          value13 = value35;
          value14 = value32 + 4 * value27 + value34 - 4;
        }

        value15 = 15;
        if (value13 == 1) {
          value15 = 15;
          ++counter;
        }

        goto LABEL_17;
      case 2u:
        value17 = (uint32)(value17 + 2);
        value15 = 7;
        counter = value17;
        break;
      case 1u:
        value15 = 1;
        break;
      default:
        value12 = value17 - 1;
        if (value16 && (value36 < value12)) {
          value28 = value36;
          ptr2    = (_DWORD *)(value11 + 4LL * value36);
          do {
            ++value28;
            *ptr2++ = 1073758208;
          } while (value28 != value18 >> 32);
        }

        value15 = 8;
        value14 = 16 * value20;
        value13 = (value20 >> 28) & 1;
        goto LABEL_16;
    }
  }

  hyp_log (3u, "DCC_HYP_Parser: Parsing completed\n", value15);
  ret = E_SUCCESS;
  if (!value16) {
LABEL_48:
    ptr = ptr4;
    goto LABEL_49;
  }

  value29 = value11;
  ptr     = ptr4;
  if (value36 < (int)value17 - 1) {
    ptr3    = (_DWORD *)(value29 + 4LL * value36);
    value30 = value36;
    do {
      ++value30;
      *ptr3++ = 1073758208;
    } while (value30 != value18 >> 32);

    ret = E_SUCCESS;
  }

LABEL_49:
  hyp_log (3u, "DCC_HYP_Parser: End");
  value5 = 1;
LABEL_50:
  *list = value2;
  *ptr  = value5;
  return ret;
}

// Original: 0x8573154c
IxErrnoType
DCC_HYP_VirtualizeWrite (
  uint32  regAddr,
  uint32  bufSize,
  uint64  buf
  )
{
  IxErrnoType  status;
  int          value;
  uint32       *ptr;
  int64        value2;
  int          smc;
  int          configured;
  int          list;

  configured = 0;
  list       = -1;
  status     = DCC_HYP_CheckForEnable (regAddr, bufSize, buf, &list, &configured);
  if ((list != -1) && hyp_secure_dcc_enabled) {
    value                                            = configured;
    ptr                                              = (uint32 *)DCC_LL_LOCKn[list];
    DCC_HYP_VirtualizeWrite_dcc_list_ns_status[list] = *ptr;
    if (value) {
      *ptr = 0;
    }

    do {
      hyp_mutex_lock ((uint32 *)&dcc_lock.lock);
      if (configured) {
        value2 = DCC_HYP_VirtualizeWrite_dcc_list_ns_status[list] | 8;
      } else {
        value2 = 8;
      }

      smc = hyp_make_smc (0x2000502u, 2u, 0x7FFFFFFFu, 1u, 1u, DCC_LL_LOCKn[list], value2);
      hyp_mutex_unlock ((uint32 *)&dcc_lock.lock);
    } while (smc == -12);

    if (smc) {
      hyp_log (4u, "Error returned when enabling secure dcc.");
    }

    if (!configured) {
      *(_DWORD *)DCC_LL_LOCKn[list] = DCC_HYP_VirtualizeWrite_dcc_list_ns_status[list];
    }
  }

  if (bufSize == 8) {
    *(_QWORD *)regAddr = buf;
  } else if (bufSize == 4) {
    *(_DWORD *)regAddr = buf;
  } else {
    return E_FAILURE;
  }

  return status;
}

// Original: 0x857316d4
boolean
DCC_HYP_ValidateAddress (
  uint32  ipa_addr
  )
{
  return HIWORD (ipa_addr) == 266;
}

// Original: 0x857316e4
IxErrnoType
DCC_HYP_ReadReg (
  uint32  regAddr,
  uint32  bufSize,
  uint64  *buf
  )
{
  IxErrnoType  result;
  uint64       uRegVal64;

  if (!buf) {
    return E_BAD_ADDRESS;
  }

  secure_memset (buf, 0, bufSize);
  if (bufSize == 8) {
    uRegVal64 = *(uint32 *)regAddr | ((uint64)*(uint32 *)(regAddr + 4LL) << 32);
  } else {
    result = E_SUCCESS;
    if (bufSize != 4) {
      return result;
    }

    uRegVal64 = *(uint32 *)regAddr;
  }

  *buf = uRegVal64;
  return E_SUCCESS;
}

// Original: 0x85731764
IxErrnoType
DCC_HYP_WriteReg (
  uint32  regAddr,
  uint32  bufSize,
  uint64  buf
  )
{
  DCC_HYP_VirtualizeWrite (regAddr, bufSize, buf);
  return E_SUCCESS;
}
