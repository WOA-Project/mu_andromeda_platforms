/** @file
  QHYP port of core/kernel/smmu/ACv3.0/common/src/hyp/SMMU_Dynamic_SID2VMID.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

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

// Original: 0x8571d7dc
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
  int64            hyp_dynamic_log_index2;
  uint32           value;
  hyp_dynamic_log  *hyp_dynamic_log2;

  hyp_mutex_lock ((uint32 *)&hyp_dynamic_log_mutex.lock);
  hyp_dynamic_log_index2 = hyp_dynamic_log_index;
  if (hyp_dynamic_log_index + 1 <= 0x63) {
    value = hyp_dynamic_log_index + 1;
  } else {
    value = 0;
  }

  hyp_dynamic_log_index = value;
  hyp_mutex_unlock ((uint32 *)&hyp_dynamic_log_mutex.lock);
  hyp_dynamic_log2                = &hyp_dynamic_sid_log_buf[hyp_dynamic_log_index2];
  hyp_dynamic_log2->is_program    = is_program;
  hyp_dynamic_log2->smmu_instance = smmuDeviceId;
  hyp_dynamic_log2->SID           = sid;
  hyp_dynamic_log2->CB            = cb;
  hyp_dynamic_log2->VMID          = dest_vmid;
  hyp_dynamic_log2->index         = smr_index;
  hyp_dynamic_log2->timestamp     = (*(volatile uint64 *)0x17C23000ULL);
}

// Original: 0x8571d884
uint32
get_ns_cb_index (
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry,
  ACVirtualMachineId       dest_vmid,
  uint32                   total_ns_cb
  )
{
  uint64           ret;
  SMMUCtxBankType  *p_eCBType;
  uint32           result;

  if (!total_ns_cb) {
    return -1;
  }

  ret       = 0;
  p_eCBType = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[0].eCBType;
  result    = -1;
  while (*((_DWORD *)p_eCBType - 2) != dest_vmid || *p_eCBType) {
    ++ret;
    p_eCBType += 36;
    if (ret >= total_ns_cb) {
      return result;
    }
  }

  return ret;
}

// Original: 0x8571d8d0
IxErrnoType
remove_ns_entries (
  const uint32        *sid_list,
  uint32              num_entries,
  SMMUAddr_t          baseVirtAddr,
  ACVirtualMachineId  dest_vmid,
  SMMUDeviceId_t      smmuDeviceId
  )
{
  signed int              nested_sids;
  signed int              index;
  IxErrnoType             ret;
  const uint32            *ptr;
  int64                   value;
  uint32                  value2;
  uint32                  raw_low;
  SMMU_HAL_Secure_IDR1_t  SecureIdr1;
  SMMU_HAL_Secure_IDR0_t  SecureIdr0;
  SMMU_HAL_S2CRn_t        s2cr;
  SMMU_HAL_SMRn_t         smr;

  nested_sids = get_nested_sids (smmuDeviceId);
  SMMUHAL_GetSecureIDR0 (baseVirtAddr, &SecureIdr0);
  SMMUHAL_GetSecureIDR1 (baseVirtAddr, &SecureIdr1);
  if (LOBYTE (SecureIdr0.raw) <= nested_sids) {
    return E_FAILURE;
  }

  index = LOBYTE (SecureIdr0.raw) - 1;
  ret   = E_FAILURE;
  do {
    SMMUHAL_GetSMRn (baseVirtAddr, index, &smr);
    if (num_entries) {
      ptr   = sid_list;
      value = 0;
      do {
        value2 = smr.raw ^ *ptr;
        if (((value2 & 0x7FFF) == 0) && ((smr.raw & 0x80000000) != 0) && ((value2 & 0x7FFF0000) == 0)) {
          SMMUHAL_GetS2CRn (baseVirtAddr, index, &s2cr);
          raw_low  = LOBYTE (s2cr.raw);
          smr.raw  = 0;
          s2cr.raw = 0;
          SMMUHAL_SetSMRn_raw (baseVirtAddr, index, (SMMU_HAL_SMRn_t) { .raw = 0 });
          SMMUHAL_SetS2CRn (baseVirtAddr, index, s2cr);
          add_hyp_dynamic_entry (smmuDeviceId, 0, *ptr, raw_low, dest_vmid, index);
          ret = E_SUCCESS;
        }

        ++value;
        ++ptr;
      } while (value != num_entries);
    }
  } while (index-- > nested_sids);

  return ret;
}

// Original: 0x8571da48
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
  signed int              nested_sids;
  uint64                  raw_low;
  SMMUCtxBankType         *p_eCBType;
  signed int              index;
  uint32                  value;
  SMMUCtxBankType         *smmuCtxBank;
  uint64                  cb;
  SMMUCtxBankType         *smmuCtxBank2;
  SMMU_HAL_Secure_IDR1_t  SecureIdr1;
  SMMU_HAL_Secure_IDR0_t  SecureIdr0;
  SMMU_HAL_S2CRn_t        s2cr;
  SMMU_HAL_SMRn_t         smr;

  nested_sids = get_nested_sids (smmuDeviceId);
  SMMUHAL_GetSecureIDR0 (baseVirtAddr, &SecureIdr0);
  SMMUHAL_GetSecureIDR1 (baseVirtAddr, &SecureIdr1);
  raw_low      = LOBYTE (SecureIdr1.raw);
  p_eCBType    = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[0].eCBType;
  index        = LOBYTE (SecureIdr0.raw);
  value        = 0;
  smmuCtxBank2 = p_eCBType;
  while (index > nested_sids) {
    SMMUHAL_GetSMRn (baseVirtAddr, --index, &smr);
    if ((value < num_entries) && ((smr.raw & 0x80000000) == 0)) {
      smr.raw = sid_list[value] & 0x7FFF7FFF | 0x80000000;
      SMMUHAL_SetSMRn_raw (baseVirtAddr, index, smr);
      if ((_DWORD)raw_low) {
        smmuCtxBank = smmuCtxBank2;
        cb          = 0;
        while (*((_DWORD *)smmuCtxBank - 2) != dest_vmid || *smmuCtxBank) {
          ++cb;
          smmuCtxBank += 36;
          if (cb >= raw_low) {
            goto LABEL_9;
          }
        }
      } else {
LABEL_9:
        LODWORD (cb) = -1;
      }

      SMMUHAL_GetS2CRn (baseVirtAddr, index, &s2cr);
      s2cr.raw = s2cr.raw & 0xFFFCFF00 | (uint8)cb;
      SMMUHAL_SetS2CRn (baseVirtAddr, index, s2cr);
      add_hyp_dynamic_entry (smmuDeviceId, 1u, sid_list[value++], cb, dest_vmid, index);
    }
  }

  if (value == num_entries) {
    return E_SUCCESS;
  }

  hyp_log (
    3u,
    "SMMU Dynamic SID Error: Failed to program NS SID, insufficient space, log index %d",
    hyp_dynamic_log_index
    );
  return E_NO_MEMORY;
}

// Original: 0x8571dc10
uint64
SMMU_SetDynamicSID2VMID (
  SMMU_Instance_e_type  esmmu_instance,
  uint32                *sid_list,
  uint32                num_entries,
  ACVirtualMachineId    dest_vmid
  )
{
  uint64                   result;
  SMMUDeviceId_t           smmuDeviceId;
  SMMUDeviceConfigEntry_t  *DeviceConfigEntry;
  SMMUAddr_t               baseVirtAddr;
  IxErrnoType              status;
  IxErrnoType              ret;

  result = 16;
  if (sid_list && num_entries) {
    smmuDeviceId = SMMU_map_tzDev_to_smmuDev ((tz_device_e_type)esmmu_instance);
    if ((uint32)smmuDeviceId <= SMMU_MMSS_OXILI) {
      DeviceConfigEntry = SMMU_GetDeviceConfigEntry (smmuDeviceId);
      baseVirtAddr      = DeviceConfigEntry->baseVirtAddr;
      if (SMMU_enable_clock (smmuDeviceId)) {
        return 3;
      } else {
        SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, smmuDeviceId, 0, 0);
        if (dest_vmid == AC_VM_UNMAPPED) {
          status = remove_ns_entries (sid_list, num_entries, baseVirtAddr, AC_VM_UNMAPPED, smmuDeviceId);
        } else {
          status = program_ns_entries (sid_list, num_entries, baseVirtAddr, dest_vmid, smmuDeviceId, DeviceConfigEntry);
        }

        ret = status;
        SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, smmuDeviceId, 0, 0);
        if (SMMU_disable_clock (smmuDeviceId)) {
          return 3;
        } else {
          return (uint32)ret;
        }
      }
    } else {
      return 16;
    }
  }

  return result;
}

// Original: 0x8571dd14
uint64
SMMU_SetDynamicSID2VMID_Lockless (
  SMMU_Instance_e_type  esmmu_instance,
  uint32                *sid_list,
  uint32                num_entries,
  ACVirtualMachineId    dest_vmid
  )
{
  uint64                   result;
  SMMUDeviceId_t           smmuDeviceId;
  SMMUDeviceConfigEntry_t  *DeviceConfigEntry;
  SMMUAddr_t               baseVirtAddr;
  IxErrnoType              status;
  IxErrnoType              ret;

  result = 16;
  if (sid_list && num_entries) {
    smmuDeviceId = SMMU_map_tzDev_to_smmuDev ((tz_device_e_type)esmmu_instance);
    if ((uint32)smmuDeviceId <= SMMU_MMSS_OXILI) {
      DeviceConfigEntry = SMMU_GetDeviceConfigEntry (smmuDeviceId);
      baseVirtAddr      = DeviceConfigEntry->baseVirtAddr;
      if (SMMU_enable_clock (smmuDeviceId)) {
        return 3;
      } else {
        if (dest_vmid == AC_VM_UNMAPPED) {
          status = remove_ns_entries (sid_list, num_entries, baseVirtAddr, AC_VM_UNMAPPED, smmuDeviceId);
        } else {
          status = program_ns_entries (sid_list, num_entries, baseVirtAddr, dest_vmid, smmuDeviceId, DeviceConfigEntry);
        }

        ret = status;
        if (SMMU_disable_clock (smmuDeviceId)) {
          return 3;
        } else {
          return (uint32)ret;
        }
      }
    } else {
      return 16;
    }
  }

  return result;
}
