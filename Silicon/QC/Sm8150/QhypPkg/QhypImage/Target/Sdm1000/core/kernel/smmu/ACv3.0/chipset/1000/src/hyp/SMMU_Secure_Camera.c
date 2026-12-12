/** @file
  QHYP port of core/kernel/smmu/ACv3.0/chipset/1000/src/hyp/SMMU_Secure_Camera.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static IxErrnoType
SMMUSecureModeSwitch (
  ACVirtualMachineId  dest_vmid,
  uint32              *sid_list,
  uint32              sid_list_size
  );

static void
find_cb_index (
  ACVirtualMachineId  dest_vmid,
  SMMUCtxBankType     type,
  int                 *index
  );

//
// Data
//
static const uint32         g_vfe_sids[1];
static const uint32         g_disp_cpz_sids[1];
static const uint32         g_disp_hlos_sid[1];
extern hyp_syscall_entry_t  hyp_syscall_entry_SMMU_SetGPUPowerDownFlag;
extern hyp_syscall_entry_t  hyp_syscall_entry_SMMU_DynamicCfgSyscall;
static int                  SMMUSecureModeSwitch_hlos_vfe_s1_cb_idx;
static int                  SMMUSecureModeSwitch_cp_disp_s1_cb_idx;
static int                  SMMUSecureModeSwitch_cp_sec_cam_s2_cb_idx;
static int                  SMMUSecureModeSwitch_cp_sec_cam_prev_s2_cb_idx;
static int                  SMMUSecureModeSwitch_cp_sec_disp_s2_cb_idx;
static int                  SMMUSecureModeSwitch_dsi_config;
static int                  SMMUSecureModeSwitch_secdisp_config;
static int                  g_hlos_ns_disp_cb_idx;
static int                  g_camss_cpp_s1_cb_idx;
static int                  g_cpp_rot_s1_cb_idx;
static SMMUSecState_t       g_sec_state;

/* 0x85743a88 HYP_CODE1 */
static const uint32  g_vfe_sids[1] = { 0x84e00a00 };

/* 0x85743a8c HYP_CODE1 */
static const uint32  g_disp_cpz_sids[1] = { 0x84200801 };

/* 0x85743a90 HYP_CODE1 */
static const uint32  g_disp_hlos_sid[1] = { 0x84200800 };

/* 0x857594d8 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_SMMU_SetGPUPowerDownFlag = { .smc_id = 0x2000908, .param_id = 1, .func = SMMU_SetGPUPowerDownFlag };

/* 0x857594f0 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_SMMU_DynamicCfgSyscall = { .smc_id = 0x2000c18, .param_id = 0x84, .func = SMMU_DynamicCfgSyscall };

/* 0x8575acfc HYP_RW */
static int  SMMUSecureModeSwitch_hlos_vfe_s1_cb_idx = -1;

/* 0x8575ad00 HYP_RW */
static int  SMMUSecureModeSwitch_cp_disp_s1_cb_idx = -1;

/* 0x8575ad04 HYP_RW */
static int  SMMUSecureModeSwitch_cp_sec_cam_s2_cb_idx = -1;

/* 0x8575ad08 HYP_RW */
static int  SMMUSecureModeSwitch_cp_sec_cam_prev_s2_cb_idx = -1;

/* 0x8575ad0c HYP_RW */
static int  SMMUSecureModeSwitch_cp_sec_disp_s2_cb_idx = -1;

/* 0x8575ad10 HYP_RW */
static int  SMMUSecureModeSwitch_dsi_config = -1;

/* 0x8575ad14 HYP_RW */
static int  SMMUSecureModeSwitch_secdisp_config = -1;

/* 0x8575ad18 HYP_RW */
static int  g_hlos_ns_disp_cb_idx = -1;

/* 0x8575ad1c HYP_RW */
static int  g_camss_cpp_s1_cb_idx = -1;

/* 0x8575ad20 HYP_RW */
static int  g_cpp_rot_s1_cb_idx = -1;

/* 0x858a9d34 HYP_ZI */
static SMMUSecState_t  g_sec_state;

//
// Code
//

// Original: 0x8571ddf4
boolean
SMMU_Is_Secure_Display_Active (
  void
  )
{
  uint32  ret;

  SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, SMMU_APPS_TCU, 0, 0);
  ret = ((uint32)g_sec_state >> 4) & 1;
  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, SMMU_APPS_TCU, 0, 0);
  return ret;
}

// Original: 0x8571de44
// Note: the stock compiler folded a conditional select, knowing that w20 is in (==3|==A|==D|==11|==1D).
// Note: the stock compiler folded a conditional select, knowing that w20==D.
// Note: the stock compiler folded a conditional select, knowing that w20==A.
// Note: the stock compiler folded a conditional select, knowing that w20 is in (==3|==D).
// Note: the stock compiler folded a conditional select, knowing that w20==11.
// Note: the stock compiler dropped switch cases 3, 5, 6, 7, knowing that w24 is in (1..2|==4|==8|==10).
uint64
SMMU_DynamicCfgSyscall (
  SMMU_Instance_e_type  esmmu_instance,
  uint32                *sid_list,
  uint32                sid_list_size,
  ACVirtualMachineId    dest_vmid,
  hyp_smc_rsp_t         *rsp
  )
{
  IxErrnoType              status;
  int                      s_mmusecure_mode_switch_hlos_vfe_s1_cb_idx;
  int                      s_mmusecure_mode_switch_cp_sec_disp_s2_cb_idx;
  int                      s_mmusecure_mode_switch_cp_disp_s1_cb_idx;
  int                      s_mmusecure_mode_switch_cp_sec_cam_s2_cb_idx;
  int                      mode_mask;
  IxErrnoType              status2;
  uint64                   *alloc_buffer_shm_bridge;
  uint32                   *sid_list2;
  uint32                   num_sids;
  int                      value;
  int                      value2;
  uint32                   *ptr;
  int                      value3;
  uint32                   *ptr2;
  int                      value4;
  uint64                   *buffer;
  uint64                   size2;
  SMMUDeviceConfigEntry_t  *DeviceConfigEntry;
  _BOOL4                   flag;
  uint32                   baseVirtAddr;
  char                     byte_value;
  int                      smmu_set_dynamic_sid2_vmidlockless;
  signed int               raw_low;
  int64                    value5;
  uint32                   *ptr3;
  int                      value6;
  bool                     ofsub;
  int                      *ptr4;
  char                     *str;
  short                    value7;
  int                      *ptr5;
  int64                    value8;
  uint16                   *p_uNumCfgSIDs;
  uint16                   value9;
  SMMUSecState_t           g_sec_state2;
  int                      value10;
  SMMUSecState_t           smmu_sec_state;
  int64                    value11;
  char                     byte_value2;
  int                      *ptr6;
  int                      value12;
  int                      *ptr7;
  SMMUDeviceConfigEntry_t  *smmu_device_config_entry;
  int                      *ptr8;
  int64                    value13;
  SMMUDeviceConfigEntry_t  *smmu_device_config_entry2;
  uint16                   *ptr9;
  uint16                   value14;
  int64                    value15;
  SMMUSecState_t           secIDR0;
  short                    value16;
  int                      value17;
  int                      value18;
  short                    value19;
  SMMUSecState_t           smmuDeviceId;
  int64                    value20;
  int64                    value21;
  int                      *ptr10;
  SMMUDeviceConfigEntry_t  *pSMMUDeviceConfigEntry;
  DALSYSPropertyVar        pDALPropVar;
  VMMapAttr_t              pMapAttrvar;
  SMMU_HAL_SMRn_t          smr;
  SMMU_HAL_Secure_IDR0_t   SecureIdr0;
  boolean                  isHyp[4];
  DALSYSMemAddr            hDALProps[2];

  if (SMMU_map_tzDev_to_smmuDev ((tz_device_e_type)esmmu_instance) == SMMU_APPS_TCU) {
    if (SMMU_enable_clock (SMMU_APPS_TCU)) {
      if (rsp) {
        goto LABEL_10;
      }

      return -2;
    }

    SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, SMMU_APPS_TCU, 0, 0);
    status = E_INVALID_ARG;
    if (dest_vmid <= AC_VM_VIDEO_FW) {
      if (dest_vmid == AC_VM_HLOS) {
        status = E_INVALID_ARG;
        if ((g_sec_state == DISPsec_ROTns_CPPns_CAMns_PREVns) || ((g_sec_state & 6) == 0)) {
          goto LABEL_45;
        }
      } else {
        if (dest_vmid != AC_VM_CP_PIXEL) {
          goto LABEL_45;
        }

        if ((g_sec_state & 0x19) == 0) {
          goto LABEL_26;
        }
      }
    } else {
      switch (dest_vmid) {
        case AC_VM_CP_CAMERA_PREVIEW:
          status = E_INVALID_ARG;
          if ((g_sec_state == DISPsec_ROTns_CPPns_CAMns_PREVns) || ((g_sec_state & 9) == 9)) {
            goto LABEL_45;
          }

          break;
        case AC_VM_CP_SECDISP:
          if (g_sec_state) {
LABEL_26:
            status = E_INVALID_ARG;
            goto LABEL_45;
          }

          break;
        case AC_VM_CP_CAMERA:
          status = E_INVALID_ARG;
          if ((g_sec_state == DISPsec_ROTns_CPPns_CAMns_PREVns) || ((g_sec_state & 6) == 6)) {
            goto LABEL_45;
          }

          break;
        default:
          goto LABEL_45;
      }
    }

    s_mmusecure_mode_switch_hlos_vfe_s1_cb_idx    = SMMUSecureModeSwitch_hlos_vfe_s1_cb_idx;
    s_mmusecure_mode_switch_cp_sec_disp_s2_cb_idx = SMMUSecureModeSwitch_cp_sec_disp_s2_cb_idx;
    s_mmusecure_mode_switch_cp_disp_s1_cb_idx     = SMMUSecureModeSwitch_cp_disp_s1_cb_idx;
    s_mmusecure_mode_switch_cp_sec_cam_s2_cb_idx  = SMMUSecureModeSwitch_cp_sec_cam_s2_cb_idx;
    mode_mask                                     = SMMUSecureModeSwitch_cp_sec_cam_prev_s2_cb_idx;
    if (  (SMMUSecureModeSwitch_cp_sec_disp_s2_cb_idx == -1)
       && ((SMMUSecureModeSwitch_cp_disp_s1_cb_idx & SMMUSecureModeSwitch_hlos_vfe_s1_cb_idx) == 0xFFFFFFFF)
       && ((SMMUSecureModeSwitch_cp_sec_cam_prev_s2_cb_idx & SMMUSecureModeSwitch_cp_sec_cam_s2_cb_idx) == 0xFFFFFFFF))
    {
      find_cb_index (AC_VM_HLOS, SMMU_CB_S1_CTX_S2_NESTED, &SMMUSecureModeSwitch_hlos_vfe_s1_cb_idx);
      find_cb_index (AC_VM_CP_PIXEL, SMMU_CB_S1_CTX_S2_NESTED, &SMMUSecureModeSwitch_cp_disp_s1_cb_idx);
      find_cb_index (AC_VM_CP_CAMERA, SMMU_CB_S2_CTX, &SMMUSecureModeSwitch_cp_sec_cam_s2_cb_idx);
      find_cb_index (
        AC_VM_CP_CAMERA_PREVIEW,
        SMMU_CB_S2_CTX,
        &SMMUSecureModeSwitch_cp_sec_cam_prev_s2_cb_idx
        );
      find_cb_index (AC_VM_CP_SECDISP, SMMU_CB_S2_CTX, &SMMUSecureModeSwitch_cp_sec_disp_s2_cb_idx);
      s_mmusecure_mode_switch_hlos_vfe_s1_cb_idx    = SMMUSecureModeSwitch_hlos_vfe_s1_cb_idx;
      s_mmusecure_mode_switch_cp_disp_s1_cb_idx     = SMMUSecureModeSwitch_cp_disp_s1_cb_idx;
      s_mmusecure_mode_switch_cp_sec_cam_s2_cb_idx  = SMMUSecureModeSwitch_cp_sec_cam_s2_cb_idx;
      mode_mask                                     = SMMUSecureModeSwitch_cp_sec_cam_prev_s2_cb_idx;
      s_mmusecure_mode_switch_cp_sec_disp_s2_cb_idx = SMMUSecureModeSwitch_cp_sec_disp_s2_cb_idx;
    }

    if (  (g_cpp_rot_s1_cb_idx != -1)
       && (g_camss_cpp_s1_cb_idx != -1)
       && (s_mmusecure_mode_switch_cp_sec_disp_s2_cb_idx != -1)
       && (mode_mask != -1)
       && (s_mmusecure_mode_switch_cp_sec_cam_s2_cb_idx != -1)
       && (s_mmusecure_mode_switch_cp_disp_s1_cb_idx != -1)
       && (s_mmusecure_mode_switch_hlos_vfe_s1_cb_idx != -1)
       && (g_hlos_ns_disp_cb_idx != -1))
    {
      if ((SMMUSecureModeSwitch_secdisp_config & SMMUSecureModeSwitch_dsi_config) != 0xFFFFFFFF) {
        goto LABEL_52;
      }

      if (DALSYS_GetDALPropertyHandleStrEx ("secdisp_config", hDALProps, DEVCFG_PROP_INFO_OEM)) {
        hyp_log (3u, "SMMUSecureModeSwitch: Could not find oem secdisp_config devcfg");
      } else {
        if (!DALSYS_GetPropertyValue (hDALProps, "secdisp_config_LM_idx", 0, &pDALPropVar)) {
          SMMUSecureModeSwitch_secdisp_config = pDALPropVar.Val.dwVal;
          if (DALSYS_GetPropertyValue (hDALProps, "secdisp_config_dsi", 0, &pDALPropVar)) {
            hyp_log (3u, "SMMUSecureModeSwitch: Could not find secdisp_config_dsi property");
            status = E_FAILURE;
            goto LABEL_45;
          }

          SMMUSecureModeSwitch_dsi_config = pDALPropVar.Val.dwVal;
LABEL_52:
          if (sid_list_size > 0xFFFFF000) {
            status = E_OUT_OF_RANGE;
            goto LABEL_45;
          }

          status2 = isHypMemory (
                      (uint64)sid_list & 0xFFFFFFFFFFFFF000LL,
                      (sid_list_size + 4095) & 0xFFFFF000,
                      isHyp
                      );
          status = status2;
          if (status2 || (isHyp[0] == 1)) {
            hyp_log (
              3u,
              "SMMUSecureModeSwitch: HLOS has attempted to pass Hypervisor memory as an indirect pointer - EC: %d is_hyp_mem: %d",
              status2,
              isHyp[0]
              );
            if (status) {
              goto LABEL_45;
            }

LABEL_54:
            hyp_log (3u, "SMMU_DynamicCfgSyscall: Mode Switch SUCCESS!! -- New Mode = %x\n", (uint32)g_sec_state);
LABEL_46:
            SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, SMMU_APPS_TCU, 0, 0);
            if (!SMMU_disable_clock (SMMU_APPS_TCU)) {
              goto LABEL_3;
            }

            if (rsp) {
LABEL_10:
              rsp->data[1] = 0;
              rsp->data[2] = 0;
              rsp->data[0] = 6;
              return -2;
            }

            return -2;
          }

          pMapAttrvar.inputAddr         = (uint64_t)sid_list;
          pMapAttrvar.outputAddr        = (uint64_t)sid_list;
          pMapAttrvar.size              = sid_list_size;
          *(_QWORD *) &pMapAttrvar.perm = 0x300000004LL;
          pMapAttrvar.cacheAttr         = VM_CACHE_OUTER_NC_INNER_NC;
          status                        = VMMap (AC_VM_HYP, &pMapAttrvar);
          if (status) {
            hyp_log (3u, "SMMUSecureModeSwitch: Failed to map HLOS supplied SID list buffer");
            goto LABEL_45;
          }

          alloc_buffer_shm_bridge = hyp_alloc_buffer_shm_bridge (sid_list_size);
          sid_list2               = (uint32 *)alloc_buffer_shm_bridge;
          if (!alloc_buffer_shm_bridge) {
            status = E_NO_MEMORY;
            goto LABEL_45;
          }

          num_sids = sid_list_size >> 2;
          memscpy (alloc_buffer_shm_bridge, sid_list_size, sid_list, sid_list_size);
          value = 0;
          if (((1 << dest_vmid) & 0x20020400) != 0) {
            if (num_sids) {
              if ((num_sids != 1) || ((*sid_list2 | 0x80000000) != 0x80002041)) {
                value2 = 0;
                ptr    = sid_list2;
                while ((*ptr | 0x80000000) != 0x84200801) {
                  ++ptr;
                  if (num_sids <= ++value2) {
                    goto LABEL_80;
                  }
                }
              }

LABEL_81:
              value = 1;
LABEL_82:
              if (value != num_sids) {
                status = E_BAD_DATA;
                buffer = (uint64 *)sid_list2;
                size2  = sid_list_size;
                goto LABEL_192;
              }

              value4 = 16;
              if (dest_vmid > AC_VM_VIDEO_FW) {
                if (dest_vmid == AC_VM_CP_CAMERA_PREVIEW) {
                  if ((num_sids == 1) && ((*sid_list2 | 0x80000000) == 0x80002041)) {
                    value4 = 8;
                  } else {
                    value4 = 1;
                  }
                } else if (dest_vmid != AC_VM_CP_SECDISP) {
                  goto LABEL_92;
                }

                DeviceConfigEntry = SMMU_GetDeviceConfigEntry (SMMU_APPS_TCU);
                goto LABEL_103;
              }

              if (dest_vmid != AC_VM_HLOS) {
                if (g_sec_state == DISPsec_ROTns_CPPns_CAMns_PREVns) {
                  value4 = 16;
                } else if ((num_sids == 1) && ((*sid_list2 | 0x80000000) == 0x80002041)) {
                  value4 = 8;
                } else {
                  value4 = 1;
                }

                DeviceConfigEntry = SMMU_GetDeviceConfigEntry (SMMU_APPS_TCU);
                flag              = 0;
                goto LABEL_152;
              }

LABEL_92:
              if ((num_sids == 1) && ((*sid_list2 | 0x80000000) == 0x80000A00)) {
                value4 = 4;
              } else {
                value4 = 2;
              }

              DeviceConfigEntry = SMMU_GetDeviceConfigEntry (SMMU_APPS_TCU);
              flag              = dest_vmid == AC_VM_HLOS;
              if (dest_vmid != AC_VM_HLOS) {
LABEL_103:
                pSMMUDeviceConfigEntry             = DeviceConfigEntry;
                baseVirtAddr                       = DeviceConfigEntry->baseVirtAddr;
                byte_value                         = 0;
                smmu_set_dynamic_sid2_vmidlockless = 0;
                while (1) {
                  if ((byte_value & 1) == 0) {
                    if ((g_sec_state & value4) != 0) {
                      hyp_log (3u, "SMMUSecureModeSwitch: SIDs passed in are already secure. State = %x, Req=%x.\n", g_sec_state, value4);
                      goto LABEL_190;
                    }

                    SMMUHAL_GetSecureIDR0 (baseVirtAddr, &SecureIdr0);
                    raw_low = LOBYTE (SecureIdr0.raw);
                    while (1) {
                      ofsub = __OFSUB__ (raw_low--, 1);
                      if (raw_low < 0 != ofsub) {
                        break;
                      }

                      SMMUHAL_GetSMRn (baseVirtAddr, raw_low, &smr);
                      if (((smr.raw & 0x80000000) != 0) && num_sids) {
                        value5 = 0;
                        ptr3   = sid_list2;
                        do {
                          value6 = *ptr3++;
                          if ((value6 | 0x80000000) == smr.raw) {
                            smmu_set_dynamic_sid2_vmidlockless = 2;
                          }

                          ++value5;
                        } while (value5 != num_sids);
                      }
                    }

                    if (smmu_set_dynamic_sid2_vmidlockless == 2) {
                      break;
                    }
                  }

                  if (dest_vmid == AC_VM_CP_CAMERA) {
                    ptr4 = &g_camss_cpp_s1_cb_idx;
                    if (value4 == 2) {
                      ptr4 = &SMMUSecureModeSwitch_hlos_vfe_s1_cb_idx;
                    }
                  } else {
                    ptr4 = &SMMUSecureModeSwitch_cp_disp_s1_cb_idx;
                    if ((value4 != 1) && (value4 != 16)) {
                      ptr4 = &g_cpp_rot_s1_cb_idx;
                    }
                  }

                  str    = (char *)pSMMUDeviceConfigEntry + 144 * *ptr4;
                  value7 = -(short)num_sids;
                  if ((byte_value & 1) != 0) {
                    value7 = sid_list_size >> 2;
                  }

                  *((_WORD *)str + 137) += value7;
                  if (dest_vmid == AC_VM_CP_CAMERA) {
                    ptr5 = &SMMUSecureModeSwitch_cp_sec_cam_s2_cb_idx;
                  } else if (dest_vmid == AC_VM_CP_CAMERA_PREVIEW) {
                    ptr5 = &SMMUSecureModeSwitch_cp_sec_cam_prev_s2_cb_idx;
                  } else if (dest_vmid == AC_VM_CP_SECDISP) {
                    ptr5 = &SMMUSecureModeSwitch_cp_sec_disp_s2_cb_idx;
                  } else {
                    hyp_log (3u, "SMMU_DynamicCfgSyscall: Unexpected VMID encountered!!!\n");
                    status = E_FAILURE;
                    goto LABEL_191;
                  }

                  value8 = *ptr5;
                  if ((byte_value & 1) != 0) {
                    smmu_set_dynamic_sid2_vmidlockless = SMMU_SetDynamicSID2VMID_Lockless (SMMU_INSTANCE_VFE, sid_list2, num_sids, AC_VM_UNMAPPED);
                    if (smmu_set_dynamic_sid2_vmidlockless) {
                      hyp_log (
                        4u,
                        "SMMUSecureModeSwitch: Unexpected error while attempting to roll back S2 SIDs after TZ returned error!"
                        );
                    }

                    p_uNumCfgSIDs = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[value8].uNumCfgSIDs;
                    value9        = *p_uNumCfgSIDs - num_sids;
                  } else {
                    smmu_set_dynamic_sid2_vmidlockless = SMMU_SetDynamicSID2VMID_Lockless (SMMU_INSTANCE_VFE, sid_list2, num_sids, dest_vmid);
                    if (smmu_set_dynamic_sid2_vmidlockless) {
                      hyp_log (4u, "SMMUSecureModeSwitch: Unexpected error while adding SIDs into S2!");
                    }

                    p_uNumCfgSIDs = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[value8].uNumCfgSIDs;
                    value9        = num_sids + *p_uNumCfgSIDs;
                  }

                  g_sec_state2   = g_sec_state;
                  *p_uNumCfgSIDs = value9;
                  value10        = g_sec_state2 & ~value4;
                  smmu_sec_state = g_sec_state2 | value4;
                  if ((byte_value & 1) != 0) {
                    smmu_sec_state = value10;
                  }

                  g_sec_state = smmu_sec_state;
                  if ((byte_value & 1) != 0) {
                    goto LABEL_187;
                  }

                  cache_d_clean_and_inval_region ((v_addr_t)sid_list2, sid_list_size);
                  value11 = 22;
                  switch (value4) {
                    case 1:
                      goto LABEL_140;
                    case 2:
                      break;
                    case 4:
                      value11 = 26;
                      break;
                    case 8:
                      value11 = 21;
                      break;
                    default:
                      if (value4 == 16) {
LABEL_140:
                        value11 = 1;
                      } else {
                        value11 = 0x7FFFFFFF;
                      }

                      break;
                  }

                  value21    = (uint32)dest_vmid;
                  byte_value = 1;
                  if (!hyp_make_smc (0x2000C18u, 0x84u, 0x7FFFFFFFu, 1u, 1u, value11, sid_list2, sid_list_size, value21)) {
                    goto LABEL_186;
                  }
                }

                status = E_NOT_ALLOWED;
LABEL_191:
                VMUnmap (AC_VM_HYP, pMapAttrvar.inputAddr, pMapAttrvar.size);
                buffer = (uint64 *)sid_list2;
                size2  = sid_list_size;
LABEL_192:
                hyp_free_buffer_shm_bridge (buffer, size2);
                if (status) {
                  goto LABEL_45;
                }

                goto LABEL_54;
              }

LABEL_152:
              byte_value2 = 0;
              ptr6        = &g_cpp_rot_s1_cb_idx;
              if (value4 == 16) {
                ptr6 = &SMMUSecureModeSwitch_cp_disp_s1_cb_idx;
              }

              value12 = value4 != 2 || !flag;
              if (flag) {
                ptr7 = &g_camss_cpp_s1_cb_idx;
              } else {
                ptr7 = ptr6;
              }

              if (!value12) {
                ptr7 = &SMMUSecureModeSwitch_hlos_vfe_s1_cb_idx;
              }

              smmu_device_config_entry = DeviceConfigEntry;
              ptr10                    = ptr7;
              while ((byte_value2 & 1) != 0 || (g_sec_state & value4) != 0) {
                ptr8 = &SMMUSecureModeSwitch_cp_sec_cam_prev_s2_cb_idx;
                switch (value4) {
                  case 1:
                  case 8:
                    goto LABEL_166;
                  case 2:
                  case 4:
                    ptr8 = &SMMUSecureModeSwitch_cp_sec_cam_s2_cb_idx;
                    goto LABEL_166;
                  default:
                    if (value4 != 16) {
                      hyp_log (3u, "SMMUSecureModeSwitch: Unexpected Mode Encountered!!\n");
                      status = E_FAILURE;
                      goto LABEL_191;
                    }

                    ptr8 = &SMMUSecureModeSwitch_cp_sec_disp_s2_cb_idx;
LABEL_166:
                    value13 = *ptr8;
                    if ((byte_value2 & 1) != 0) {
                      if ((uint32)SMMU_SetDynamicSID2VMID_Lockless (
                                    SMMU_INSTANCE_VFE,
                                    sid_list2,
                                    num_sids,
                                    smmu_device_config_entry->ctxBankConfigEntry[value13].clientVMID
                                    ))
                      {
                        hyp_log (
                          4u,
                          "SMMUSecureModeSwitch: Unexpected error while attempting to roll back S2 SIDs after TZ returned error!"
                          );
                      }

                      smmu_device_config_entry2 = smmu_device_config_entry;
                      ptr9                      = &smmu_device_config_entry->ctxBankConfigEntry[value13].uNumCfgSIDs;
                      value14                   = num_sids + *ptr9;
                    } else {
                      if ((uint32)SMMU_SetDynamicSID2VMID_Lockless (SMMU_INSTANCE_VFE, sid_list2, num_sids, AC_VM_UNMAPPED)) {
                        hyp_log (4u, "SMMUSecureModeSwitch: Unexpected error while removing SIDs from S2!");
                      }

                      smmu_device_config_entry2 = smmu_device_config_entry;
                      ptr9                      = &smmu_device_config_entry->ctxBankConfigEntry[value13].uNumCfgSIDs;
                      value14                   = *ptr9 - num_sids;
                    }

                    value15 = (int64)smmu_device_config_entry2 + 144 * *ptr10;
                    secIDR0 = g_sec_state;
                    *ptr9   = value14;
                    value16 = -(short)num_sids;
                    value17 = secIDR0 | value4;
                    if ((byte_value2 & 1) == 0) {
                      value16 = sid_list_size >> 2;
                    }

                    value18 = secIDR0 & ~value4;
                    value19 = value16 + *(_WORD *)(value15 + 274);
                    if ((byte_value2 & 1) != 0) {
                      smmuDeviceId = value17;
                    } else {
                      smmuDeviceId = value18;
                    }

                    *(_WORD *)(value15 + 274) = value19;
                    g_sec_state               = smmuDeviceId;
                    if ((byte_value2 & 1) != 0) {
LABEL_187:
                      status = E_NOT_AVAILABLE;
                      goto LABEL_191;
                    }

                    cache_d_clean_and_inval_region ((v_addr_t)sid_list2, sid_list_size);
                    value20 = 22;
                    switch (value4) {
                      case 1:
                        goto LABEL_182;
                      case 2:
                        break;
                      case 4:
                        value20 = 26;
                        break;
                      case 8:
                        value20 = 21;
                        break;
                      default:
                        if (value4 == 16) {
LABEL_182:
                          value20 = 1;
                        } else {
                          value20 = 0x7FFFFFFF;
                        }

                        break;
                    }

                    value21     = (uint32)dest_vmid;
                    byte_value2 = 1;
                    if (!hyp_make_smc (0x2000C18u, 0x84u, 0x7FFFFFFFu, 1u, 1u, value20, sid_list2, sid_list_size, value21)) {
LABEL_186:
                      status = E_SUCCESS;
                      goto LABEL_191;
                    }

                    break;
                }
              }

              hyp_log (3u, "SMMUSecureModeSwitch: SIDs passed in are not currently secure. State = %x, Req=%x.\n", g_sec_state, value4);
LABEL_190:
              status = E_INVALID_ARG;
              goto LABEL_191;
            }
          } else {
            if (((1 << dest_vmid) & 0x2008) == 0) {
              goto LABEL_82;
            }

            if (num_sids) {
              if ((num_sids != 1) || ((*sid_list2 | 0x80000000) != 0x80000A00)) {
                value3 = 0;
                ptr2   = sid_list2;
                while ((*ptr2 | 0x80000000) != 0x84E00A00) {
                  ++ptr2;
                  if (num_sids <= ++value3) {
                    goto LABEL_80;
                  }
                }
              }

              goto LABEL_81;
            }
          }

LABEL_80:
          value = 0;
          goto LABEL_82;
        }

        hyp_log (3u, "SMMUSecureModeSwitch: Could not find secdisp_config_LM_idx property");
      }

      SMMUSecureModeSwitch_secdisp_config = 0;
      goto LABEL_52;
    }

    hyp_log (
      3u,
      "SMMUSecureModeSwitch: Could not find one or more context bank indecies.\n"
      " HLOS=%d\n"
      " CPPix=%d\n"
      " NSMDP = %d\n"
      " SecCamS2=%d\n"
      " SecCamPrev=%d\n"
      " SecDisp=%d\n"
      " CamSSCPP=%d\n"
      " ROT=%d\n",
      s_mmusecure_mode_switch_hlos_vfe_s1_cb_idx,
      s_mmusecure_mode_switch_cp_disp_s1_cb_idx,
      g_hlos_ns_disp_cb_idx,
      s_mmusecure_mode_switch_cp_sec_cam_s2_cb_idx,
      mode_mask,
      s_mmusecure_mode_switch_cp_sec_disp_s2_cb_idx,
      g_camss_cpp_s1_cb_idx,
      g_cpp_rot_s1_cb_idx
      );
    status = E_FAILURE;
LABEL_45:
    hyp_log (3u, "SMMU_DynamicCfgSyscall: Mode Switch FAILURE!! -- ret = %d\n", (uint32)status);
    goto LABEL_46;
  }

  status = E_INVALID_ARG;
LABEL_3:
  if (rsp) {
    rsp->data[1] = 0;
    rsp->data[2] = 0;
    rsp->data[0] = status;
  }

  if (status) {
    return -2;
  } else {
    return 0;
  }
}

// Original: 0x8571ea34
uint64
SMMU_SetGPUPowerDownFlag (
  uint32  flag
  )
{
  return 1;
}

// Original: 0x8571ea3c
void
find_cb_index (
  ACVirtualMachineId  dest_vmid,
  SMMUCtxBankType     type,
  int                 *index
  )
{
  SMMUDeviceConfigEntry_t  *DeviceConfigEntry;
  int64                    numNonSecureCBs;
  int64                    value;
  uint32                   *uMaskedSIDs;
  int                      value2;

  if (index) {
    DeviceConfigEntry = SMMU_GetDeviceConfigEntry (SMMU_APPS_TCU);
    numNonSecureCBs   = DeviceConfigEntry->numNonSecureCBs;
    if (DeviceConfigEntry->numNonSecureCBs) {
      value       = 0;
      uMaskedSIDs = DeviceConfigEntry->ctxBankConfigEntry[0].uMaskedSIDs;
      do {
        value2 = *(uMaskedSIDs - 4);
        if ((value2 == dest_vmid) && (*(uMaskedSIDs - 2) == type)) {
          if (dest_vmid == AC_VM_CP_PIXEL) {
            if (((uint16)(*(uint8 *)uMaskedSIDs | (*((uint8 *)uMaskedSIDs + 1) << 8))
                 | ((uint16)(*((uint8 *)uMaskedSIDs + 2)
                             | (*((uint8 *)uMaskedSIDs + 3) << 8)) << 16)) == 0x84200801)
            {
              goto LABEL_27;
            }
          } else if (  (dest_vmid != AC_VM_HLOS)
                    || (((uint16)(*(uint8 *)uMaskedSIDs | (*((uint8 *)uMaskedSIDs + 1) << 8))
                         | ((uint16)(*((uint8 *)uMaskedSIDs + 2)
                                     | (*((uint8 *)uMaskedSIDs + 3) << 8)) << 16)) == 0x84E00A00))
          {
LABEL_27:
            *index = value;
            return;
          }
        } else if ((g_hlos_ns_disp_cb_idx == -1) && (value2 == 3)) {
          if (((uint16)(*(uint8 *)uMaskedSIDs | (*((uint8 *)uMaskedSIDs + 1) << 8))
               | ((uint16)(*((uint8 *)uMaskedSIDs + 2) | (*((uint8 *)uMaskedSIDs + 3) << 8)) << 16)) == 0x84200800)
          {
            g_hlos_ns_disp_cb_idx = value;
          }
        } else if ((g_camss_cpp_s1_cb_idx == -1) && (value2 == 3)) {
          if (*uMaskedSIDs == -2147481088) {
            g_camss_cpp_s1_cb_idx = value;
          }
        } else if ((g_cpp_rot_s1_cb_idx == -1) && (value2 == 10) && (*uMaskedSIDs == -2147475391)) {
          g_cpp_rot_s1_cb_idx = value;
        }

        ++value;
        uMaskedSIDs += 36;
      } while (value < numNonSecureCBs);
    }
  }
}
