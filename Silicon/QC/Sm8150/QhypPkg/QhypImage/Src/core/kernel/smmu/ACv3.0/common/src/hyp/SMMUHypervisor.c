/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/hyp/SMMUHypervisor.c (SC8180X hyp.elf, TZ.XF.5.7).

  Hypervisor glue for the SMMU driver: mutexes, clocks and config-table
  lookups.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#if QHYP_SDM855
#define SMMU_MAX_CTX_BANKS  80
#else
#define SMMU_MAX_CTX_BANKS  128
#endif
#define SMMU_MAX_VMIDS  AC_VM_LAST

#define SMMU_SID_TYPE_BYPASS  0xFFFFFFFFu

/* S2CR field values */
#define SMMU_S2CR_TYPE_TRANSLATION  0u
#define SMMU_S2CR_TYPE_BYPASS       1u
#define SMMU_S2CR_SHCFG_NSH         3u
#define SMMU_S2CR_TRANSIENTCFG_T    3u

//
// Data
//
/* 0x85759640 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_smmu_hyp_boost_tcu_and_close_s1_gate = { .smc_id = 0x2001502, .param_id = 1, .func = smmu_hyp_boost_tcu_and_close_s1_gate };

/* 0x858b1b80 HYP_ZI */
static hyp_mutex_t  smmu_hwio_mutex[2];

/* 0x858b1c80 HYP_ZI */
static hyp_mutex_t  smmu_vbuffer_mutex[2];

/* 0x858b1d80 HYP_ZI */
static hyp_mutex_t  smmu_ctxt_mutex[SMMU_MAX_VMIDS];

/* 0x858b3580 HYP_ZI */
static hyp_mutex_t  smmu_tlbipa_mutex[2][SMMU_MAX_CTX_BANKS];

/* 0x858bb580 HYP_ZI */
static hyp_mutex_t  smmu_tlbvmid_mutex[2][SMMU_MAX_VMIDS];

/* 0x858be580 HYP_ZI */
static hyp_mutex_t  smmu_virt_op_hist_buffer_mutex;

//
// Code
//

/**
  Not supported in this build.

  Original: 0x8572c5f4
**/
uint64
smmu_hyp_boost_tcu_and_close_s1_gate (
  const uint32  vmid
  )
{
  return E_NOT_SUPPORTED;
}

/**
  Original: 0x8572c5fc
**/
void
SMMU_mutex_init (
  void
  )
{
  uint32  j;
  uint32  i;

  for (i = 0; i < SMMU_MASTER_DEV_ID_COUNT; i++) {
    hyp_mutex_init (&smmu_hwio_mutex[i]);
    hyp_mutex_init (&smmu_vbuffer_mutex[i]);
  }

  for (i = 0; i < SMMU_MAX_VMIDS; i++) {
    hyp_mutex_init (&smmu_ctxt_mutex[i]);
  }

  for (i = 0; i < SMMU_MASTER_DEV_ID_COUNT; i++) {
    for (j = 0; j < SMMU_MAX_CTX_BANKS; j++) {
      hyp_mutex_init (&smmu_tlbipa_mutex[i][j]);
    }
  }

  for (i = 0; i < SMMU_MASTER_DEV_ID_COUNT; i++) {
    for (j = 0; j < SMMU_MAX_VMIDS; j++) {
      hyp_mutex_init (&smmu_tlbvmid_mutex[i][j]);
    }
  }

  hyp_mutex_init (&smmu_virt_op_hist_buffer_mutex);
}

/**
  Original: 0x8572c704
**/
void
SMMU_mutex_lock (
  SMMU_mutex_type  eType,
  SMMUDeviceId_t   eDev,
  uint32           cb,
  uint32           uVMID
  )
{
  switch (eType) {
    case SMMU_MUTEX_TYPE_HWIO:
      hyp_mutex_lock (&smmu_hwio_mutex[(uint32)eDev].lock);
      break;
    case SMMU_MUTEX_TYPE_CTXT:
      hyp_mutex_lock (&smmu_ctxt_mutex[uVMID].lock);
      break;
    case SMMU_MUTEX_TYPE_TLBIPA:
      hyp_mutex_lock (&smmu_tlbipa_mutex[(uint32)eDev][cb].lock);
      break;
    case SMMU_MUTEX_TYPE_TLBVMID:
      hyp_mutex_lock (&smmu_tlbvmid_mutex[(uint32)eDev][uVMID].lock);
      break;
    case SMMU_MUTEX_TYPE_VIRTUAL_BUFFERS:
      hyp_mutex_lock (&smmu_vbuffer_mutex[(uint32)eDev].lock);
      break;
    case SMMU_MUTEX_TYPE_VIRTUAL_HISTORY_BUFFERS:
      hyp_mutex_lock (&smmu_virt_op_hist_buffer_mutex.lock);
      break;
    default:
      break;
  }
}

/**
  Original: 0x8572c7a4
**/
void
SMMU_mutex_unlock (
  SMMU_mutex_type  eType,
  SMMUDeviceId_t   eDev,
  uint32           cb,
  uint32           uVMID
  )
{
  switch (eType) {
    case SMMU_MUTEX_TYPE_HWIO:
      hyp_mutex_unlock (&smmu_hwio_mutex[(uint32)eDev].lock);
      break;
    case SMMU_MUTEX_TYPE_CTXT:
      hyp_mutex_unlock (&smmu_ctxt_mutex[uVMID].lock);
      break;
    case SMMU_MUTEX_TYPE_TLBIPA:
      hyp_mutex_unlock (&smmu_tlbipa_mutex[(uint32)eDev][cb].lock);
      break;
    case SMMU_MUTEX_TYPE_TLBVMID:
      hyp_mutex_unlock (&smmu_tlbvmid_mutex[(uint32)eDev][uVMID].lock);
      break;
    case SMMU_MUTEX_TYPE_VIRTUAL_BUFFERS:
      hyp_mutex_unlock (&smmu_vbuffer_mutex[(uint32)eDev].lock);
      break;
    case SMMU_MUTEX_TYPE_VIRTUAL_HISTORY_BUFFERS:
      hyp_mutex_unlock (&smmu_virt_op_hist_buffer_mutex.lock);
      break;
    default:
      break;
  }
}

/**
  Resolves the SMMU clock ids.

  Original: 0x8572c844
**/
int
SMMU_init_clock (
  void
  )
{
  uint32  maxDev = SMMU_MASTER_DEV_ID_COUNT;
  uint32  i;

  for (i = 0; i < maxDev; i++) {
    if (Clock_GetClockId (aSMMUClocks[i].szClkName, &aSMMUClocks[i].clkID) != 0) {
      return -1;
    }
  }

  return 0;
}

/**
  Original: 0x8572c8a0
**/
int
SMMU_enable_clock (
  SMMUDeviceId_t  devID
  )
{
  return Clock_EnableClock (aSMMUClocks[devID].clkID);
}

/**
  Original: 0x8572c8b4
**/
int
SMMU_disable_clock (
  SMMUDeviceId_t  devID
  )
{
  return Clock_DisableClock (aSMMUClocks[devID].clkID);
}

/**
  Original: 0x8572c8c8
**/
int
SMMU_IsClockPowerDomainOn (
  SMMUDeviceId_t  devID,
  boolean         *bClkPwrDomainOn
  )
{
  return Clock_IsClockPowerDomainOn (aSMMUClocks[devID].clkID, bClkPwrDomainOn);
}

/**
  Original: 0x8572c8dc
**/
void
SMMU_memory_barrier (
  void
  )
{
  __dsb (0xF);
}

/**
  Points stream-mapping entry `entry` at a context bank (s2crFieldInfo) or,
  for SMMU_SID_TYPE_BYPASS, puts it in bypass.

  Original: 0x8572c8e4
**/
void
SMMU_ConfigStreamToContext (
  SMMUDeviceId_t  smmuDeviceID,
  uint32          entry,
  uint32          s2crFieldInfo,
  uint32          sidType,
  boolean         bEXID
  )
{
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  SMMUAddr_t               baseVirtAddr;
  SMMU_HAL_S2CRn_t         s2crVal;

  pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry (smmuDeviceID);
  baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;

  SMMUHAL_GetS2CRn (baseVirtAddr, entry, &s2crVal);

  if (sidType == SMMU_SID_TYPE_BYPASS) {
    s2crVal.formatted.TYPE = SMMU_S2CR_TYPE_BYPASS;
  } else {
    s2crVal.formatted.TYPE         = SMMU_S2CR_TYPE_TRANSLATION;
    s2crVal.formatted.TRANSIENTCFG = SMMU_S2CR_TRANSIENTCFG_T;
  }

  s2crVal.formatted.FIELD = s2crFieldInfo;
  s2crVal.formatted.SHCFG = SMMU_S2CR_SHCFG_NSH;

  if (bEXID == TRUE) {
    s2crVal.formatted.EXIDVALID = 1;
  }

  SMMUHAL_SetS2CRn (baseVirtAddr, entry, s2crVal);
}

/**
  Original: 0x8572c9b8
**/
int
SMMU_Initialize (
  void
  )
{
  int  rc_clk;

  SMMU_mutex_init ();
  hyp_mutex_init (&hyp_dynamic_log_mutex);

  rc_clk = SMMU_init_clock ();
  if (rc_clk != 0) {
    return SMMU_ERR_INIT_CLOCK_FAILED;
  }

  if (SMMU_HYP_InitVirtBuffer () != 0) {
    return SMMU_ERR_MALLOC_FAILED;
  }

  return SMMU_ERR_OK;
}

/**
  Original: 0x8572c9f8
**/
SMMUAddr_t
SMMU_GetVirtBaseAddress (
  SMMUDeviceId_t  smmuDeviceID
  )
{
  SMMUAddr_t  baseVirtAddr = 0;

  if ((uint32)smmuDeviceID < SMMU_MASTER_DEV_ID_COUNT) {
    SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;

    pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry (smmuDeviceID);
    baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;
  }

  return baseVirtAddr;
}

/**
  Original: 0x8572ca20
**/
SMMUCtxBankConfigEntry_t *
SMMU_GetCBConfigEntry (
  SMMUDeviceId_t  smmuDeviceID,
  uint32_t        ctx_idx
  )
{
  SMMUCtxBankConfigEntry_t  *pCBEntry = NULL;

  if (((uint32)smmuDeviceID < SMMU_MASTER_DEV_ID_COUNT) && (ctx_idx < SMMU_MAX_CTX_BANKS)) {
    SMMUDeviceConfigEntry_t  *pDevEntry;

    pDevEntry = SMMU_GetDeviceConfigEntry (smmuDeviceID);
    pCBEntry  = &pDevEntry->ctxBankConfigEntry[ctx_idx];
  }

  return pCBEntry;
}

/**
  Returns the first context-bank config entry with no client VM.

  Original: 0x8572ca68
**/
SMMUCtxBankConfigEntry_t *
SMMU_findUnusedS1CBConfigEntry (
  SMMUDeviceId_t  smmuDeviceID
  )
{
  SMMUCtxBankConfigEntry_t  *pCBEntry = NULL;

  if ((uint32)smmuDeviceID < SMMU_MASTER_DEV_ID_COUNT) {
    uint32_t                 i;
    SMMUDeviceConfigEntry_t  *pDevEntry;

    pDevEntry = SMMU_GetDeviceConfigEntry (smmuDeviceID);

    for (i = 0; i < SMMU_MAX_CTX_BANKS; i++) {
      SMMUCtxBankConfigEntry_t  *pEntry = &pDevEntry->ctxBankConfigEntry[i];

      if (pEntry->clientVMID == 0) {
        pCBEntry = pEntry;
        break;
      }
    }
  }

  return pCBEntry;
}
