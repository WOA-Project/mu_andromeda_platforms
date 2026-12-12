/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/hyp/SMMU_Dynamic_SID2VMID.c (SC8180X hyp.elf, TZ.XF.5.7).

  Dynamic SID to VM assignment: programs (or removes) non-secure stream
  matching entries at the top of the SMR table, pointing them at the S2
  context bank of the destination VM. Every change is logged in
  hyp_dynamic_sid_log_buf.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define HYP_LOG_INFO  3u

#define HYP_DYNAMIC_LOG_SIZE    100
#define HYP_QTIMER_CNTPCT_ADDR  0x17C23000u /* QTimer frame physical count */
#define SMMU_INVALID_CB_INDEX   0xFFFFFFFFu

#define SMMU_S2CR_TYPE_TRANSLATION  0u

//
// Data
//

/* No address: declared in the stock debug info, not placed in the image. */
SMMU_HAL_SMRn_t  save_smr_reg[60];

/* No address: declared in the stock debug info, not placed in the image. */
SMMU_HAL_S2CRn_t  save_s2cr_reg[60];

/* 0x85775f20 HYP_RW */
uint32  hyp_dynamic_log_index;

/* 0x85775f28 HYP_RW */
hyp_dynamic_log  hyp_dynamic_sid_log_buf[100];

/* 0x85776f00 HYP_RW */
hyp_mutex_t  hyp_dynamic_log_mutex;

//
// Code
//

/**
  Appends an entry to the dynamic SID log (a ring of HYP_DYNAMIC_LOG_SIZE).

  Original: 0x8571d7dc
**/
void
add_hyp_dynamic_entry (
  SMMUDeviceId_t      smmuDeviceId,
  boolean             is_program,
  const uint32        sid,
  uint32              cb,
  ACVirtualMachineId  dest_vmid,
  uint32              smr_index
  )
{
  uint32  index;

  hyp_mutex_lock (&hyp_dynamic_log_mutex.lock);
  index                 = hyp_dynamic_log_index;
  hyp_dynamic_log_index = index + 1;
  if (hyp_dynamic_log_index > HYP_DYNAMIC_LOG_SIZE - 1) {
    hyp_dynamic_log_index = 0;
  }

  hyp_mutex_unlock (&hyp_dynamic_log_mutex.lock);

  hyp_dynamic_sid_log_buf[index].smmu_instance = smmuDeviceId;
  hyp_dynamic_sid_log_buf[index].is_program    = is_program;
  hyp_dynamic_sid_log_buf[index].SID           = sid;
  hyp_dynamic_sid_log_buf[index].CB            = cb;
  hyp_dynamic_sid_log_buf[index].VMID          = dest_vmid;
  hyp_dynamic_sid_log_buf[index].index         = smr_index;
  hyp_dynamic_sid_log_buf[index].timestamp     = *(volatile uint64 *)(uintptr_t)HYP_QTIMER_CNTPCT_ADDR;
}

/**
  Returns the S2 context bank owned by dest_vmid, or SMMU_INVALID_CB_INDEX.

  Original: 0x8571d884. Also inlined into program_ns_entries in stock.
**/
__attribute__ ((always_inline))
uint32
get_ns_cb_index (
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry,
  ACVirtualMachineId       dest_vmid,
  uint32                   total_ns_cb
  )
{
  uint32  cb_index;

  for (cb_index = 0; cb_index < total_ns_cb; cb_index++) {
    if ((pSMMUDeviceConfigEntry->ctxBankConfigEntry[cb_index].eCBType == SMMU_CB_S2_CTX) &&
        (pSMMUDeviceConfigEntry->ctxBankConfigEntry[cb_index].clientVMID == dest_vmid))
    {
      return cb_index;
    }
  }

  return SMMU_INVALID_CB_INDEX;
}

/**
  Clears every NS stream-matching entry that matches a SID of sid_list.

  Original: 0x8571d8d0
**/
IxErrnoType
remove_ns_entries (
  const uint32        *sid_list,
  uint32              num_entries,
  SMMUAddr_t          baseVirtAddr,
  ACVirtualMachineId  dest_vmid,
  SMMUDeviceId_t      smmuDeviceId
  )
{
  uint32                  end_sec_smr;
  uint32                  sid_counter;
  int32                   n_index;
  IxErrnoType             ret = E_FAILURE;
  int32                   last_S2_index;
  SMMU_HAL_Secure_IDR0_t  sec_idr0;
  SMMU_HAL_Secure_IDR1_t  sec_idr1;
  SMMU_HAL_SMRn_t         smr_reg;
  SMMU_HAL_SMRn_t         target_sid;
  SMMU_HAL_S2CRn_t        s2cr_reg;
  uint32                  cb_index;

  last_S2_index = get_nested_sids (smmuDeviceId);
  SMMUHAL_GetSecureIDR0 (baseVirtAddr, &sec_idr0);
  SMMUHAL_GetSecureIDR1 (baseVirtAddr, &sec_idr1);

  end_sec_smr = sec_idr0.formatted.NUMSMRG;

  for (n_index = end_sec_smr - 1; n_index >= last_S2_index; n_index--) {
    SMMUHAL_GetSMRn (baseVirtAddr, n_index, &smr_reg);

    for (sid_counter = 0; sid_counter < num_entries; sid_counter++) {
      target_sid.raw = sid_list[sid_counter];

      if ((smr_reg.formatted.smr_type.type_exid0.ID == target_sid.formatted.smr_type.type_exid0.ID) &&
          (smr_reg.formatted.smr_type.type_exid0.VALID == 1) &&
          (smr_reg.formatted.smr_type.type_exid0.MASK == target_sid.formatted.smr_type.type_exid0.MASK))
      {
        SMMUHAL_GetS2CRn (baseVirtAddr, n_index, &s2cr_reg);
        cb_index = s2cr_reg.formatted.FIELD;

        smr_reg.raw  = 0;
        s2cr_reg.raw = 0;

        SMMUHAL_SetSMRn_raw (baseVirtAddr, n_index, smr_reg);
        SMMUHAL_SetS2CRn (baseVirtAddr, n_index, s2cr_reg);

        add_hyp_dynamic_entry (smmuDeviceId, FALSE, sid_list[sid_counter], cb_index, dest_vmid, n_index);
        ret = E_SUCCESS;
      }
    }
  }

  return ret;
}

/**
  Programs each SID of sid_list into a free NS stream-matching entry, routed
  to the S2 context bank of dest_vmid.

  Original: 0x8571da48
**/
IxErrnoType
program_ns_entries (
  const uint32             *sid_list,
  uint32                   num_entries,
  SMMUAddr_t               baseVirtAddr,
  ACVirtualMachineId       dest_vmid,
  SMMUDeviceId_t           smmuDeviceId,
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry
  )
{
  uint32                  end_sec_smr;
  uint32                  sid_counter = 0;
  int32                   n_index;
  int32                   last_S2_index;
  SMMU_HAL_Secure_IDR0_t  sec_idr0;
  SMMU_HAL_Secure_IDR1_t  sec_idr1;
  SMMU_HAL_SMRn_t         smr_reg;
  SMMU_HAL_SMRn_t         target_sid;
  uint32                  cb_index;
  SMMU_HAL_S2CRn_t        s2cr_reg;
  SMMU_HAL_SMRn_t         new_smr_reg;
  SMMU_HAL_S2CRn_t        new_s2cr_reg;
  uint32                  total_ns_cb;

  last_S2_index = get_nested_sids (smmuDeviceId);
  SMMUHAL_GetSecureIDR0 (baseVirtAddr, &sec_idr0);
  SMMUHAL_GetSecureIDR1 (baseVirtAddr, &sec_idr1);

  total_ns_cb = sec_idr1.formatted.NUMCB;
  end_sec_smr = sec_idr0.formatted.NUMSMRG;

  for (n_index = end_sec_smr - 1; n_index >= last_S2_index; n_index--) {
    SMMUHAL_GetSMRn (baseVirtAddr, n_index, &smr_reg);

    if ((sid_counter < num_entries) && (smr_reg.formatted.smr_type.type_exid0.VALID == 0)) {
      target_sid.raw = sid_list[sid_counter];

      new_smr_reg.raw                                 = 0;
      new_smr_reg.formatted.smr_type.type_exid0.ID    = target_sid.formatted.smr_type.type_exid0.ID;
      new_smr_reg.formatted.smr_type.type_exid0.MASK  = target_sid.formatted.smr_type.type_exid0.MASK;
      new_smr_reg.formatted.smr_type.type_exid0.VALID = 1;
      SMMUHAL_SetSMRn_raw (baseVirtAddr, n_index, new_smr_reg);

      cb_index = get_ns_cb_index (pSMMUDeviceConfigEntry, dest_vmid, total_ns_cb);

      SMMUHAL_GetS2CRn (baseVirtAddr, n_index, &s2cr_reg);
      new_s2cr_reg                 = s2cr_reg;
      new_s2cr_reg.formatted.FIELD = cb_index;
      new_s2cr_reg.formatted.TYPE  = SMMU_S2CR_TYPE_TRANSLATION;
      SMMUHAL_SetS2CRn (baseVirtAddr, n_index, new_s2cr_reg);

      add_hyp_dynamic_entry (smmuDeviceId, TRUE, sid_list[sid_counter], cb_index, dest_vmid, n_index);
      sid_counter++;
    }
  }

  if (sid_counter != num_entries) {
    hyp_log (
      HYP_LOG_INFO,
      "SMMU Dynamic SID Error: Failed to program NS SID, insufficient space, log index %d",
      hyp_dynamic_log_index
      );
    return E_NO_MEMORY;
  }

  return E_SUCCESS;
}

/**
  Assigns (or, for AC_VM_UNMAPPED, removes) the SIDs of sid_list.

  Original: 0x8571dc10
**/
uint64
SMMU_SetDynamicSID2VMID (
  SMMU_Instance_e_type  esmmu_instance,
  uint32                *sid_list,
  uint32                num_entries,
  ACVirtualMachineId    dest_vmid
  )
{
  SMMUDeviceId_t           smmuDeviceId;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  SMMUAddr_t               baseVirtAddr;
  IxErrnoType              errno;

  if ((sid_list == NULL) || (num_entries == 0)) {
    return E_INVALID_ARG;
  }

  smmuDeviceId = SMMU_map_tzDev_to_smmuDev ((tz_device_e_type)esmmu_instance);
  if ((uint32)smmuDeviceId >= SMMU_MASTER_DEV_ID_COUNT) {
    return E_INVALID_ARG;
  }

  pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry (smmuDeviceId);
  baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;

  if (SMMU_enable_clock (smmuDeviceId) != 0) {
    return E_NOT_AVAILABLE;
  }

  SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, smmuDeviceId, 0, 0);

  if (dest_vmid == AC_VM_UNMAPPED) {
    errno = remove_ns_entries (sid_list, num_entries, baseVirtAddr, dest_vmid, smmuDeviceId);
  } else {
    errno = program_ns_entries (sid_list, num_entries, baseVirtAddr, dest_vmid, smmuDeviceId, pSMMUDeviceConfigEntry);
  }

  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, smmuDeviceId, 0, 0);

  if (SMMU_disable_clock (smmuDeviceId) != 0) {
    return E_NOT_AVAILABLE;
  }

  return (uint32)errno;
}

/**
  As SMMU_SetDynamicSID2VMID, for callers that already hold the HWIO mutex.

  Original: 0x8571dd14
**/
uint64
SMMU_SetDynamicSID2VMID_Lockless (
  SMMU_Instance_e_type  esmmu_instance,
  uint32                *sid_list,
  uint32                num_entries,
  ACVirtualMachineId    dest_vmid
  )
{
  SMMUDeviceId_t           smmuDeviceId;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  SMMUAddr_t               baseVirtAddr;
  IxErrnoType              errno;

  if ((sid_list == NULL) || (num_entries == 0)) {
    return E_INVALID_ARG;
  }

  smmuDeviceId = SMMU_map_tzDev_to_smmuDev ((tz_device_e_type)esmmu_instance);
  if ((uint32)smmuDeviceId >= SMMU_MASTER_DEV_ID_COUNT) {
    return E_INVALID_ARG;
  }

  pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry (smmuDeviceId);
  baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;

  if (SMMU_enable_clock (smmuDeviceId) != 0) {
    return E_NOT_AVAILABLE;
  }

  if (dest_vmid == AC_VM_UNMAPPED) {
    errno = remove_ns_entries (sid_list, num_entries, baseVirtAddr, dest_vmid, smmuDeviceId);
  } else {
    errno = program_ns_entries (sid_list, num_entries, baseVirtAddr, dest_vmid, smmuDeviceId, pSMMUDeviceConfigEntry);
  }

  if (SMMU_disable_clock (smmuDeviceId) != 0) {
    return E_NOT_AVAILABLE;
  }

  return (uint32)errno;
}
