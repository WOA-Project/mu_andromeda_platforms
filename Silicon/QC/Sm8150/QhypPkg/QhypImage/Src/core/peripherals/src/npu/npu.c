/** @file
  QHYP port of core/peripherals/src/npu/npu.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  NPU subsystem PIL callbacks: bring up, tear down and state change, the SID
  mapping table and the firmware memory assignment.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* Only part of the SDM855 build. */
#if QHYP_SDM855

//
// Local definitions
//

#define NPU_REG(Addr)  (*(volatile uint32 *)(uintptr_t)(Addr))

/* NPU core / bandwidth monitor */
#define NPU_CORE_CTRL           0x09900080u
#define NPU_CORE_STATUS         0x09900084u     /* bits [1:0] set when the core is up */
#define NPU_CORE_SCRATCH_0      0x09900100u     /* 0x09900100..0x09900110 */
#define NPU_CORE_SCRATCH_COUNT  5u
#define NPU_CORE_HALT_REQ       0x09905000u     /* bit 0 mirrors the request */

/* SID mapping table */
#define NPU_SID_TABLE_INDEX  0x09906000u
#define NPU_SID_TABLE_ENTRY  0x09906004u        /* two words per index */
#define NPU_SID_TABLE_CTRL   0x09906028u        /* bit 0: busy / commit */

/* Calibration engine / DMA */
#define NPU_CAL_CFG         0x09DB0000u
#define NPU_CAL_DMA_BASE    0x09D80010u
#define NPU_CAL_IRQ_CLEAR   0x09DA0008u
#define NPU_CAL_CMD         0x09DA0024u
#define NPU_CAL_DMA_STATUS  0x09DC002Cu         /* bit 12: DMA read 3 EOF */

/* Busy-wait budget, in 1 us steps */
#define NPU_PIL_TIMEOUT_US  9999

//
// Data
//
/* 0x85761dc8 HYP_RW */
static struct npu_sid_table_t  npuSIDTable = {
  .numEntries      = 4,
  .indexPreFwLoad  = 1,
  .indexPostFwLoad = 2,
  .table           = {
    { 0, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff },
    { 1, 0xffff, 0xffff, 0xffff, 0x1460, 0xffff },
    { 2, 0x1461, 0x1461, 0x1461, 0x1461, 0x1461 },
    { 3, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff },
  },
};

/* 0x858abb44 HYP_ZI */
static int  usTimeWaited;

//
// Code
//

/**
  Wait 1 us and count it against the busy-wait budget.

  @return 0, or 1 (logged) once the budget is spent.

  Original: 0x85721c44
**/
static int
npu_pil_timeout_wait (
  void
  )
{
  busywait (1);

  if (usTimeWaited++ >= NPU_PIL_TIMEOUT_US) {
    HYP_LOGN (HYP_LOG_ERROR, "NPU PIL-Loader -- Timeout");
    return 1;
  }

  return 0;
}

/**
  Select the SID mapping table index the NPU DMA uses.

  @return 0, or 1 on timeout.

  Original: 0x85721ca4
**/
static int
npu_sid_mapping_table_set_table_index (
  uint32  index
  )
{
  NPU_REG (NPU_SID_TABLE_CTRL) = 0;
  usTimeWaited = 0;

  while (NPU_REG (NPU_SID_TABLE_CTRL) & 1) {
    if (npu_pil_timeout_wait ()) {
      return 1;
    }
  }

  NPU_REG (NPU_SID_TABLE_INDEX) = index;
  NPU_REG (NPU_SID_TABLE_CTRL)  = 1;
  usTimeWaited                  = 0;

  while (!(NPU_REG (NPU_SID_TABLE_CTRL) & 1)) {
    if (npu_pil_timeout_wait ()) {
      return 1;
    }
  }

  return 0;
}

/**
  Bring the NPU out of reset: wait for the core, program the SID mapping
  table, have the calibration engine DMA the firmware (entry point and the
  64 KB after it) into its TCM, then release the halt request.

  @return 0, or non-zero on timeout.

  Original: 0x85721a08
**/
int
npu_bring_up (
  PILSubsys  *subsys
  )
{
  uint64                  entry;
  uint32                  fw_addr;
  uint32                  i;
  struct npu_sid_tuple_t  *t;
  int                     ret;

  entry   = PILSubsys_getELF (subsys)->entry;
  fw_addr = (uint32)(PILSubsys_getMemOffset (subsys) + entry);

  NPU_REG (NPU_CORE_CTRL) = 0;
  usTimeWaited = 0;

  while ((~NPU_REG (NPU_CORE_STATUS) & 3) != 0) {
    if ((ret = npu_pil_timeout_wait ()) != 0) {
      return ret;
    }
  }

  NPU_REG (NPU_CORE_HALT_REQ) = 1;
  usTimeWaited                = 0;

  while (!(NPU_REG (NPU_CORE_HALT_REQ) & 1)) {
    if ((ret = npu_pil_timeout_wait ()) != 0) {
      return ret;
    }
  }

  NPU_REG (NPU_CAL_CFG)              = 5;
  NPU_REG (NPU_CAL_DMA_BASE + 0x1f0) = 0x100;
  NPU_REG (NPU_CAL_CMD)              = 0x21;
  NPU_REG (NPU_SID_TABLE_CTRL) = 0;
  usTimeWaited = 0;

  while (NPU_REG (NPU_SID_TABLE_CTRL) & 1) {
    if ((ret = npu_pil_timeout_wait ()) != 0) {
      return ret;
    }
  }

  for (i = 0; i < npuSIDTable.numEntries; i++) {
    t                                                      = &npuSIDTable.table[i];
    NPU_REG ((uint32)(NPU_SID_TABLE_ENTRY + t->index * 8)) = (t->sidDma0 & 0x1f) |
                                                             ((t->sidDma1 & 0x1f) << 8) |
                                                             ((t->sidDma2 & 0x1f) << 16) |
                                                             ((t->sidDma3 & 0x1f) << 24);
    NPU_REG ((uint32)(NPU_SID_TABLE_ENTRY + t->index * 8 + 4)) = t->sidDma4 & 0x1f;
  }

  //
  // As in stock, the commit bit is written twice.
  //
  NPU_REG (NPU_SID_TABLE_CTRL) = 1;
  usTimeWaited                 = 0;
  NPU_REG (NPU_SID_TABLE_CTRL) = 1;

  ret = npu_sid_mapping_table_set_table_index (npuSIDTable.indexPreFwLoad);
  if (ret != 0) {
    return ret;
  }

  for (i = 0; i < NPU_CORE_SCRATCH_COUNT; i++) {
    NPU_REG (NPU_CORE_SCRATCH_0 + i * 4) = 0;
  }

  NPU_REG (NPU_CAL_DMA_BASE + 0xc30) = 0;
  NPU_REG (NPU_CAL_DMA_BASE + 0xc28) = 0x0fff0fff;
  NPU_REG (NPU_CAL_DMA_BASE + 0xbf4) = 0;
  NPU_REG (NPU_CAL_DMA_BASE + 0xbf0) = 0x8001;
  NPU_REG (NPU_CAL_DMA_BASE + 0xc54) = 0x40000000;
  NPU_REG (NPU_CAL_DMA_BASE + 0xc58) = 0;
  NPU_REG (NPU_CAL_DMA_BASE + 0xc0c) = 0x1000;
  NPU_REG (NPU_CAL_DMA_BASE + 0xbf8) = fw_addr;
  NPU_REG (NPU_CAL_DMA_BASE + 0xc04) = fw_addr + 0x10000;
  NPU_REG (NPU_CAL_CMD)              = 0x20;
  NPU_REG (NPU_CAL_DMA_BASE)         = 1;
  usTimeWaited                       = 0;

  while (!(NPU_REG (NPU_CAL_DMA_STATUS) & (1u << 12))) {
    if ((ret = npu_pil_timeout_wait ()) != 0) {
      return ret;
    }
  }

  NPU_REG (NPU_CAL_IRQ_CLEAR) = 0x1000;

  NPU_REG (NPU_CORE_HALT_REQ) = 0;
  usTimeWaited = 0;

  while (NPU_REG (NPU_CORE_HALT_REQ) & 1) {
    if ((ret = npu_pil_timeout_wait ()) != 0) {
      return ret;
    }
  }

  return npu_sid_mapping_table_set_table_index (npuSIDTable.indexPostFwLoad);
}

/**
  Put the NPU back under the halt request.

  @return 0, or 1 on timeout.

  Original: 0x85721d18
**/
int
npu_tear_down (
  PILSubsys  *subsys
  )
{
  uint32  i;

  for (i = 0; i < NPU_CORE_SCRATCH_COUNT; i++) {
    NPU_REG (NPU_CORE_SCRATCH_0 + i * 4) = 0;
  }

  NPU_REG (NPU_CORE_HALT_REQ) = 1;
  usTimeWaited                = 0;

  while (!(NPU_REG (NPU_CORE_HALT_REQ) & 1)) {
    if (npu_pil_timeout_wait ()) {
      return 1;
    }
  }

  return 0;
}

/**
  Original: 0x85721d7c
**/
int
npu_set_state (
  PILSubsys  *subsys,
  uint32_t   state
  )
{
  return 0;
}

/**
  Move the NPU firmware region: from the hypervisor to the NPU firmware VM
  when the subsystem takes it, from there to HLOS when HLOS gets it back.
  Any other move is refused.

  Original: 0x85721d84
**/
int
pil_npu_mem_assign (
  PILSubsys        *me,
  pil_mem_owner_t  to
  )
{
  pil_mem_owner_t     from;
  ACVirtualMachineId  src_vm;
  ACVirtualMachineId  dst_vm;
  uintptr_t           start;
  uintptr_t           end;

  from = PILSubsys_getMemOwner (me);

  if ((to == PIL_SUBSYS) && (from == PIL_IMAGE)) {
    src_vm = AC_VM_HYP;
    dst_vm = AC_VM_NPU_FW;
  } else if ((to == PIL_HLOS) && (from == PIL_SUBSYS)) {
    src_vm = AC_VM_NPU_FW;
    dst_vm = AC_VM_HLOS;
  } else {
    HYP_LOGN (HYP_LOG_ERROR, "NPU PIL-Loader [%s] unsupported mapping combination from %d to: %d\n", __func__, from, to);
    return 1;
  }

  start = PILSubsys_getMemStart (me);
  end   = PILSubsys_getMemEnd (me);
  if (pil_map_memory (&src_vm, 1, &dst_vm, 1, start, start, end - start, 7 /* RWX */)) {
    HYP_LOGN (HYP_LOG_ERROR, "%s Map subsys region failed", __func__);
    return 1;
  }

  return 0;
}

#endif
