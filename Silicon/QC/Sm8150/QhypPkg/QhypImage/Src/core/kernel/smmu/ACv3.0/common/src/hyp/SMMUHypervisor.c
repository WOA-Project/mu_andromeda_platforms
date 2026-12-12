/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/hyp/SMMUHypervisor.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
extern hyp_syscall_entry_t  hyp_syscall_entry_smmu_hyp_boost_tcu_and_close_s1_gate;
static hyp_mutex_t          smmu_hwio_mutex[2];
static hyp_mutex_t          smmu_vbuffer_mutex[2];
static hyp_mutex_t          smmu_ctxt_mutex[48];
static hyp_mutex_t          smmu_tlbipa_mutex[2][128];
static hyp_mutex_t          smmu_tlbvmid_mutex[2][48];
static hyp_mutex_t          smmu_virt_op_hist_buffer_mutex;

/* 0x85759640 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_smmu_hyp_boost_tcu_and_close_s1_gate = { .smc_id = 0x2001502, .param_id = 1, .func = smmu_hyp_boost_tcu_and_close_s1_gate };

/* 0x858b1b80 HYP_ZI */
static hyp_mutex_t  smmu_hwio_mutex[2];

/* 0x858b1c80 HYP_ZI */
static hyp_mutex_t  smmu_vbuffer_mutex[2];

/* 0x858b1d80 HYP_ZI */
static hyp_mutex_t  smmu_ctxt_mutex[48];

/* 0x858b3580 HYP_ZI */
static hyp_mutex_t  smmu_tlbipa_mutex[2][128];

/* 0x858bb580 HYP_ZI */
static hyp_mutex_t  smmu_tlbvmid_mutex[2][48];

/* 0x858be580 HYP_ZI */
static hyp_mutex_t  smmu_virt_op_hist_buffer_mutex;

//
// Code
//

// Original: 0x8572c5f4
uint64
smmu_hyp_boost_tcu_and_close_s1_gate (
  const uint32  vmid
  )
{
  return 4;
}

// Original: 0x8572c5fc
void
SMMU_mutex_init (
  void
  )
{
  int64        value;
  hyp_mutex_t  *lock;
  hyp_mutex_t  *lock2;
  int64        value2;
  hyp_mutex_t  *lock3;
  int64        value3;
  hyp_mutex_t  *hypMutex;
  int64        value4;
  hyp_mutex_t  *lock4;
  int64        value5;
  hyp_mutex_t  *hypMutex2;
  int64        value6;
  hyp_mutex_t  *lock5;

  value = 0;
  lock  = smmu_vbuffer_mutex;
  lock2 = smmu_hwio_mutex;
  do {
    hyp_mutex_init (lock2);
    hyp_mutex_init (lock);
    ++value;
    ++lock2;
    ++lock;
  } while (value != 2);

  value2 = 0;
  lock3  = smmu_ctxt_mutex;
  do {
    hyp_mutex_init (lock3);
    ++value2;
    ++lock3;
  } while (value2 != 48);

  value3   = 0;
  hypMutex = smmu_tlbipa_mutex[0];
  do {
    value4 = 0;
    lock4  = hypMutex;
    do {
      hyp_mutex_init (lock4);
      ++value4;
      ++lock4;
    } while (value4 != 128);

    ++value3;
    hypMutex += 128;
  } while (value3 != 2);

  value5    = 0;
  hypMutex2 = smmu_tlbvmid_mutex[0];
  do {
    value6 = 0;
    lock5  = hypMutex2;
    do {
      hyp_mutex_init (lock5);
      ++value6;
      ++lock5;
    } while (value6 != 48);

    ++value5;
    hypMutex2 += 48;
  } while (value5 != 2);

  hyp_mutex_init (&smmu_virt_op_hist_buffer_mutex);
}

// Original: 0x8572c704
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
      hyp_mutex_lock ((uint32 *)&smmu_hwio_mutex[(uint64)(uint32)eDev].lock);
      break;
    case SMMU_MUTEX_TYPE_CTXT:
      hyp_mutex_lock ((uint32 *)&smmu_ctxt_mutex[(uint64)uVMID].lock);
      break;
    case SMMU_MUTEX_TYPE_TLBIPA:
      hyp_mutex_lock ((uint32 *)&smmu_tlbipa_mutex[(uint64)(uint32)eDev][(uint64)cb].lock);
      break;
    case SMMU_MUTEX_TYPE_TLBVMID:
      hyp_mutex_lock ((uint32 *)&smmu_tlbvmid_mutex[eDev][(uint64)uVMID].lock);
      break;
    case SMMU_MUTEX_TYPE_VIRTUAL_BUFFERS:
      hyp_mutex_lock ((uint32 *)&smmu_vbuffer_mutex[(uint64)(uint32)eDev].lock);
      break;
    case SMMU_MUTEX_TYPE_VIRTUAL_HISTORY_BUFFERS:
      hyp_mutex_lock ((uint32 *)&smmu_virt_op_hist_buffer_mutex.lock);
      break;
    default:
      return;
  }
}

// Original: 0x8572c7a4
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
      hyp_mutex_unlock ((uint32 *)&smmu_hwio_mutex[(uint64)(uint32)eDev].lock);
      break;
    case SMMU_MUTEX_TYPE_CTXT:
      hyp_mutex_unlock ((uint32 *)&smmu_ctxt_mutex[(uint64)uVMID].lock);
      break;
    case SMMU_MUTEX_TYPE_TLBIPA:
      hyp_mutex_unlock ((uint32 *)&smmu_tlbipa_mutex[(uint64)(uint32)eDev][(uint64)cb].lock);
      break;
    case SMMU_MUTEX_TYPE_TLBVMID:
      hyp_mutex_unlock ((uint32 *)&smmu_tlbvmid_mutex[eDev][(uint64)uVMID].lock);
      break;
    case SMMU_MUTEX_TYPE_VIRTUAL_BUFFERS:
      hyp_mutex_unlock ((uint32 *)&smmu_vbuffer_mutex[(uint64)(uint32)eDev].lock);
      break;
    case SMMU_MUTEX_TYPE_VIRTUAL_HISTORY_BUFFERS:
      hyp_mutex_unlock ((uint32 *)&smmu_virt_op_hist_buffer_mutex.lock);
      break;
    default:
      return;
  }
}

// Original: 0x8572c844
int
SMMU_init_clock (
  void
  )
{
  uint64   value;
  ClockId  *p_clkID;
  int      ret;

  value   = 0;
  p_clkID = &aSMMUClocks[0].clkID;
  ret     = -1;
  while (!Clock_GetClockId ((const char *)*(p_clkID - 1), p_clkID)) {
    ++value;
    p_clkID += 2;
    if (value > 1) {
      return 0;
    }
  }

  return ret;
}

// Original: 0x8572c8a0
int
SMMU_enable_clock (
  SMMUDeviceId_t  devID
  )
{
  return Clock_EnableClock (aSMMUClocks[devID].clkID);
}

// Original: 0x8572c8b4
int
SMMU_disable_clock (
  SMMUDeviceId_t  devID
  )
{
  return Clock_DisableClock (aSMMUClocks[devID].clkID);
}

// Original: 0x8572c8c8
int
SMMU_IsClockPowerDomainOn (
  SMMUDeviceId_t  devID,
  boolean         *bClkPwrDomainOn
  )
{
  return Clock_IsClockPowerDomainOn (aSMMUClocks[devID].clkID, bClkPwrDomainOn);
}

// Original: 0x8572c8dc
void
SMMU_memory_barrier (
  void
  )
{
  __dsb (0xFu);
}

// Original: 0x8572c8e4
void
SMMU_ConfigStreamToContext (
  SMMUDeviceId_t  smmuDeviceID,
  uint32          entry,
  uint32          s2crFieldInfo,
  uint32          sidType,
  boolean         bEXID
  )
{
  uint8             byteValue;
  SMMUAddr_t        baseVirtAddr;
  SMMU_HAL_S2CRn_t  smmuHALS2CRn;
  uint32            value;
  uint32            value2;
  int               value3;
  SMMU_HAL_S2CRn_t  s2crVal;

  byteValue    = s2crFieldInfo;
  baseVirtAddr = SMMU_GetDeviceConfigEntry (smmuDeviceID)->baseVirtAddr;
  SMMUHAL_GetS2CRn (baseVirtAddr, entry, &s2crVal);
  smmuHALS2CRn.raw = s2crVal.raw;
  if (sidType == -1) {
    value = s2crVal.raw & 0xFFFCFFFF | 0x10000;
  } else {
    s2crVal.raw &= 0xFFFCFFFF;
    value        = smmuHALS2CRn.raw & 0xCFFCFFFF | 0x30000000;
  }

  value2 = value & 0xFFFFFC00;
  if (bEXID == 1) {
    value3 = 1792;
  } else {
    value3 = 768;
  }

  SMMUHAL_SetS2CRn (baseVirtAddr, entry, (SMMU_HAL_S2CRn_t)(value3 & 0xFFFFFF00 | byteValue | value2));
}

// Original: 0x8572c9b8
int
SMMU_Initialize (
  void
  )
{
  SMMU_mutex_init ();
  hyp_mutex_init (&hyp_dynamic_log_mutex);
  if (SMMU_init_clock ()) {
    return 13;
  }

  if (SMMU_HYP_InitVirtBuffer ()) {
    return 17;
  }

  return 0;
}

// Original: 0x8572c9f8
SMMUAddr_t
SMMU_GetVirtBaseAddress (
  SMMUDeviceId_t  smmuDeviceID
  )
{
  if ((uint32)smmuDeviceID > SMMU_MMSS_OXILI) {
    return 0;
  } else {
    return SMMU_GetDeviceConfigEntry (smmuDeviceID)->baseVirtAddr;
  }
}

// Original: 0x8572ca20
SMMUCtxBankConfigEntry_t *
SMMU_GetCBConfigEntry (
  SMMUDeviceId_t  smmuDeviceID,
  uint32_t        ctx_idx
  )
{
  SMMUCtxBankConfigEntry_t  *result;

  result = 0;
  if (((uint32)smmuDeviceID <= SMMU_MMSS_OXILI) && (ctx_idx <= 0x7F)) {
    return &SMMU_GetDeviceConfigEntry (smmuDeviceID)->ctxBankConfigEntry[ctx_idx];
  }

  return result;
}

// Original: 0x8572ca68
SMMUCtxBankConfigEntry_t *
SMMU_findUnusedS1CBConfigEntry (
  SMMUDeviceId_t  smmuDeviceID
  )
{
  SMMUDeviceConfigEntry_t   *DeviceConfigEntry;
  int                       value;
  SMMUCtxBankConfigEntry_t  *result;

  if ((uint32)smmuDeviceID > SMMU_MMSS_OXILI) {
    return 0;
  }

  DeviceConfigEntry = SMMU_GetDeviceConfigEntry (smmuDeviceID);
  value             = 0;
  for (result = DeviceConfigEntry->ctxBankConfigEntry; result->clientVMID; ++result) {
    if ((uint32)++ value > 0x7F) {
      return 0;
    }
  }

  return result;
}
