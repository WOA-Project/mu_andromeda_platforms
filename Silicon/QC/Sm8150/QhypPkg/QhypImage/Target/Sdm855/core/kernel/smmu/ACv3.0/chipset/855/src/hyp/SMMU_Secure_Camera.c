/** @file
  QHYP port of core/kernel/smmu/ACv3.0/chipset/855/src/hyp/SMMU_Secure_Camera.c (SM8150 hyp.elf, TZ.XF.5.7).

  Secure camera and display SMMU support: switching camera and display masters
  between secure and non-secure context banks, and the dynamic configuration
  and GPU power-down syscalls.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define DAL_SUCCESS  0

//
// Secure state bits (SMMUSecState_t): one per SID group that can be moved
// into a content protection VM.
//
#define SMMU_SEC_PREV  DISPns_ROTns_CPPns_CAMns_PREVsec    // Camera preview
#define SMMU_SEC_CAM   DISPns_ROTns_CPPns_CAMsec_PREVns    // Camera (VFE)
#define SMMU_SEC_CPP   DISPns_ROTns_CPPsec_CAMns_PREVns    // Camera post processor
#define SMMU_SEC_ROT   DISPns_ROTsec_CPPns_CAMns_PREVns    // Rotator
#define SMMU_SEC_DISP  DISPsec_ROTns_CPPns_CAMns_PREVns    // Secure display

//
// SMRn.VALID; the SIDs passed in may omit it.
//
#define SMMU_SMR_VALID  0x80000000u

//
// Largest SID list buffer that can still be rounded up to a page.
//
#define SMMU_SID_LIST_MAX_SIZE  0xFFFFF000u

//
// TZ call moving SIDs between secure and non-secure (same ID and parameter
// layout as the HLOS syscall).
//
#define TZ_SMMU_DYNAMIC_CFG_SMC_ID    0x02000C18u
#define TZ_SMMU_DYNAMIC_CFG_PARAM_ID  0x84u

//
// SMMU_DynamicCfgSyscall result for any failure.
//
#define SMMU_DYNCFG_SMC_FAILURE  ((uint64)-2)

//
// TCSR_SOC_HW_VERSION: the camera CPP and rotator SIDs depend on the
// silicon revision.
//
#define HWIO_TCSR_SOC_HW_VERSION_IN  (*(volatile uint32 *)0x01FC8000ULL)
#define SOC_HW_VERSION_V2            0x60030200

#define SMMU_CAMSS_CPP_SID_V1  0x802011C0u
#define SMMU_CAMSS_CPP_SID_V2  0x802021C0u
#define SMMU_CPP_ROT_SID_V1    0x80001041u
#define SMMU_CPP_ROT_SID_V2    0x80002041u

//
// MDP register blocks HLOS loses while the display is secure.
//
#define MDP_WB_2_WB_BASE   0x0AE66000ULL
#define MDP_WB_2_WB_SIZE   0x1000ULL
#define MDP_VBIF_BASE      0x0AEB0000ULL
#define MDP_VBIF_SIZE      0x2000ULL
#define MDP_VBIF_NRT_BASE  0x0AEB8000ULL
#define MDP_VBIF_NRT_SIZE  0x2000ULL

//
// Local functions
//
static void
find_cb_index (
  ACVirtualMachineId  dest_vmid,
  SMMUCtxBankType     type,
  int                 *index
  );

//
// Data
//

/* 0x857594d8 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_SMMU_SetGPUPowerDownFlag = { .smc_id = 0x2000908, .param_id = 1, .func = SMMU_SetGPUPowerDownFlag };

/* 0x857594f0 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_SMMU_DynamicCfgSyscall = { .smc_id = 0x2000c18, .param_id = 0x84, .func = SMMU_DynamicCfgSyscall };

/* 0x858a9d34 HYP_ZI */
static SMMUSecState_t  g_sec_state;

/* 0x85743a88 HYP_CODE1 */
static const uint32  g_vfe_sids[1] = { 0x86200840 };

/* 0x85743a8c HYP_CODE1 */
static const uint32  g_disp_cpz_sids[1] = { 0x84200801 };

/* 0x85743a90 HYP_CODE1 */
static const uint32  g_disp_hlos_sid[1] = { 0x84200800 };

/* 0x8575ad18 HYP_RW */
static int  g_hlos_ns_disp_cb_idx = -1;

/* 0x8575ad1c HYP_RW */
static int  g_camss_cpp_s1_cb_idx = -1;

/* 0x8575ad20 HYP_RW */
static int  g_cpp_rot_s1_cb_idx = -1;


/* 0x85761d1c HYP_RW */
static uint32  EXT_DSP_PCIE0_SID = 0x80001dfe;

/* 0x85761d20 HYP_RW */
static uint32  EXT_DSP_PCIE1_SID = 0x80001e7e;

/* 0x85761d3c HYP_RW */
static uint32  g_camss_cpp_sid_raw = 0x7fffffff;

/* 0x85761d40 HYP_RW */
static uint32  g_cpp_rot_sid_raw = 0x7fffffff;

/* 0x858acb50 HYP_ZI */
static SMMUSecState_t  g_sec_state;

/* 0x858acb58 HYP_ZI */
static uint32  *g_ext_dsp_sid_1;

/* 0x858acb60 HYP_ZI */
static uint32  *g_ext_dsp_sid_2;

/* 0x858acb68 HYP_ZI */
static uint32  g_ext_dsp_is_secure;

//
// Code
//

/**
  Whether the display SIDs are currently secure.

  Original: 0x8571ddf4
**/
boolean
SMMU_Is_Secure_Display_Active (
  void
  )
{
  boolean  ret;

  SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, SMMU_APPS_TCU, 0, 0);
  ret = ((g_sec_state & SMMU_SEC_DISP) != 0) ? TRUE : FALSE;
  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, SMMU_APPS_TCU, 0, 0);

  return ret;
}

/**
  TZ device whose SIDs a secure state bit stands for.

  Inlined into SMMU_DynamicCfgSyscall in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) tz_device_e_type
lookup_device (
  SMMUSecState_t  mode_mask
  )
{
  tz_device_e_type  ret;

  switch (mode_mask) {
    case SMMU_SEC_CAM:
      ret = TZ_DEVICE_VFE;
      break;
    case SMMU_SEC_CPP:
      ret = TZ_DEVICE_CPP;
      break;
    case SMMU_SEC_ROT:
      ret = TZ_DEVICE_ROT;
      break;
    case SMMU_SEC_PREV:
    case SMMU_SEC_DISP:
      ret = TZ_DEVICE_MDSS;
      break;
    default:
      ret = TZ_DEVICE_MAX;
      break;
  }

  return ret;
}

/**
  memcmp (a, b, sizeof (uint32)) == 0 as stock expands it: one 32-bit
  compare assembled from byte loads. Port helper, because -fno-builtin keeps
  memcmp a call here.
**/
static inline __attribute__ ((always_inline)) boolean
SMMU_SidEqual (
  const uint32  *a,
  const uint32  *b
  )
{
  typedef struct {
    uint32    v;
  } __attribute__ ((packed)) SMMU_UNALIGNED_SID;

  return ((const SMMU_UNALIGNED_SID *)a)->v == ((const SMMU_UNALIGNED_SID *)b)->v;
}

/**
  Find the non-secure context bank of a VM and type, and on the way record
  the HLOS display, CPP and rotator context banks.

  Original: 0x8571ea3c
**/
static void
find_cb_index (
  ACVirtualMachineId  dest_vmid,
  SMMUCtxBankType     type,
  int                 *index
  )
{
  int                       i;
  SMMUDeviceConfigEntry_t   *pSMMUDeviceConfigEntry;
  SMMUCtxBankConfigEntry_t  *pSMMUCtxBankConfigEntry;

  if (index == NULL) {
    return;
  }

  pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry (SMMU_APPS_TCU);

  for (i = 0; i < pSMMUDeviceConfigEntry->numNonSecureCBs; i++) {
    pSMMUCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[i];

    if ((pSMMUCtxBankConfigEntry->clientVMID == dest_vmid) && (pSMMUCtxBankConfigEntry->eCBType == type)) {
      //
      // HLOS and CP pixel have several banks of the type: pick the camera
      // and the display one.
      //
      if (dest_vmid == AC_VM_HLOS) {
        if (SMMU_SidEqual (pSMMUCtxBankConfigEntry->uMaskedSIDs, g_vfe_sids)) {
          *index = i;
          return;
        }
      } else if (dest_vmid == AC_VM_CP_PIXEL) {
        if (SMMU_SidEqual (pSMMUCtxBankConfigEntry->uMaskedSIDs, g_disp_cpz_sids)) {
          *index = i;
          return;
        }
      } else {
        *index = i;
        return;
      }
    } else if ((g_hlos_ns_disp_cb_idx == -1) && (pSMMUCtxBankConfigEntry->clientVMID == AC_VM_HLOS)) {
      if (SMMU_SidEqual (pSMMUCtxBankConfigEntry->uMaskedSIDs, g_disp_hlos_sid)) {
        g_hlos_ns_disp_cb_idx = i;
      }
    } else if ((g_camss_cpp_s1_cb_idx == -1) && (pSMMUCtxBankConfigEntry->clientVMID == AC_VM_HLOS)) {
      if (pSMMUCtxBankConfigEntry->uMaskedSIDs[0] == g_camss_cpp_sid_raw) {
        g_camss_cpp_s1_cb_idx = i;
      }
    } else if ((g_cpp_rot_s1_cb_idx == -1) && (pSMMUCtxBankConfigEntry->clientVMID == AC_VM_CP_PIXEL)) {
      if (pSMMUCtxBankConfigEntry->uMaskedSIDs[0] == g_cpp_rot_sid_raw) {
        g_cpp_rot_s1_cb_idx = i;
      }
    }
  }
}

/**
  Check that every SID belongs to the destination VM's group (the single
  CPP or rotator SID, or the camera / display SIDs) and work out the secure
  state bit the switch affects.

  As in stock, the group search stops at the first match, so only lists of
  one SID can pass.

  Inlined into SMMU_DynamicCfgSyscall in stock (no symbol).

  @retval E_BAD_DATA     A SID outside the group.
  @retval E_INVALID_ARG  Unsupported destination VM.
**/
static inline __attribute__ ((always_inline)) IxErrnoType
validate_sid_list (
  ACVirtualMachineId  dest_vmid,
  uint32              *sid_list_copy,
  uint32              num_sids,
  SMMUSecState_t      *mode_mask
  )
{
  int  matched;
  int  i;
  int  j;

  matched = 0;

  switch (dest_vmid) {
    case AC_VM_HLOS:
    case AC_VM_CP_CAMERA:
      if ((num_sids == 1) && ((sid_list_copy[0] | SMMU_SMR_VALID) == g_camss_cpp_sid_raw)) {
        matched = 1;
      } else {
        for (i = 0; (i < (int)num_sids) && (matched == 0); i++) {
          for (j = 0; j < (int)ARRAY_SIZE (g_vfe_sids); j++) {
            if ((sid_list_copy[i] | SMMU_SMR_VALID) == g_vfe_sids[j]) {
              matched = 1;
              break;
            }
          }
        }
      }

      break;

    case AC_VM_CP_PIXEL:
    case AC_VM_CP_SECDISP:
    case AC_VM_CP_CAMERA_PREVIEW:
      if ((num_sids == 1) && ((sid_list_copy[0] | SMMU_SMR_VALID) == g_cpp_rot_sid_raw)) {
        matched = 1;
      } else {
        for (i = 0; (i < (int)num_sids) && (matched == 0); i++) {
          for (j = 0; j < (int)ARRAY_SIZE (g_disp_cpz_sids); j++) {
            if ((sid_list_copy[i] | SMMU_SMR_VALID) == g_disp_cpz_sids[j]) {
              matched = 1;
              break;
            }
          }
        }
      }

      break;

    default:
      break;
  }

  if ((uint32)matched != num_sids) {
    return E_BAD_DATA;
  }

  switch (dest_vmid) {
    case AC_VM_HLOS:
    case AC_VM_CP_CAMERA:
      if ((num_sids == 1) && ((sid_list_copy[0] | SMMU_SMR_VALID) == g_camss_cpp_sid_raw)) {
        *mode_mask = SMMU_SEC_CPP;
      } else {
        *mode_mask = SMMU_SEC_CAM;
      }

      break;

    case AC_VM_CP_CAMERA_PREVIEW:
      if ((num_sids == 1) && ((sid_list_copy[0] | SMMU_SMR_VALID) == g_cpp_rot_sid_raw)) {
        *mode_mask = SMMU_SEC_ROT;
      } else {
        *mode_mask = SMMU_SEC_PREV;
      }

      break;

    case AC_VM_CP_SECDISP:
      *mode_mask = SMMU_SEC_DISP;
      break;

    case AC_VM_CP_PIXEL:
      if (g_sec_state == SMMU_SEC_DISP) {
        *mode_mask = SMMU_SEC_DISP;
      } else if ((num_sids == 1) && ((sid_list_copy[0] | SMMU_SMR_VALID) == g_cpp_rot_sid_raw)) {
        *mode_mask = SMMU_SEC_ROT;
      } else {
        *mode_mask = SMMU_SEC_PREV;
      }

      break;

    default:
      return E_INVALID_ARG;
  }

  return E_SUCCESS;
}

/**
  Give the MDP register blocks back to HLOS when the display leaves secure
  mode. As in stock, vmParam is left unset.

  Inlined into SMMU_DynamicCfgSyscall in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
SMMUSecureModeSwitchMapMisr (
  void
  )
{
  VMMapAttr_t  misr_map_attr;

  misr_map_attr.size       = MDP_VBIF_SIZE;
  misr_map_attr.inputAddr  = MDP_VBIF_BASE;
  misr_map_attr.outputAddr = MDP_VBIF_BASE;
  misr_map_attr.perm       = VM_PERM_RW;
  misr_map_attr.shareAttr  = VM_SHARE_OUTER;
  misr_map_attr.cacheAttr  = VM_CACHE_DEVICE_nGnRE;
  if (VMMap (AC_VM_HLOS, &misr_map_attr) != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to map MISR IO space into HLOS Stage 2");
  }

  misr_map_attr.size       = MDP_VBIF_NRT_SIZE;
  misr_map_attr.inputAddr  = MDP_VBIF_NRT_BASE;
  misr_map_attr.outputAddr = MDP_VBIF_NRT_BASE;
  if (VMMap (AC_VM_HLOS, &misr_map_attr) != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to map MISR IO space into HLOS Stage 2");
  }

  misr_map_attr.size       = MDP_WB_2_WB_SIZE;
  misr_map_attr.inputAddr  = MDP_WB_2_WB_BASE;
  misr_map_attr.outputAddr = MDP_WB_2_WB_BASE;
  if (VMMap (AC_VM_HLOS, &misr_map_attr) != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_FATAL, "Failed to map MISR IO space into HLOS Stage 2");
  }
}

/**
  Move a group of SIDs into a content protection VM (camera, preview,
  secure display) or back out of it (HLOS, CP pixel).

  The SIDs are moved between the non-secure stage 1 bank and the stage 2
  bank of the CP VM, then TZ is told. If TZ refuses, the move is undone on
  a second pass.

  As in stock, the SID list buffer stays mapped when the copy can't be
  allocated or the list is rejected.

  Inlined into SMMU_DynamicCfgSyscall in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) IxErrnoType
SMMUSecureModeSwitch (
  ACVirtualMachineId  dest_vmid,
  uint32              *sid_list,
  uint32              sid_list_size
  )
{
  /* 0x8575acfc HYP_RW */
  static int  hlos_vfe_s1_cb_idx = -1;
  /* 0x8575ad00 HYP_RW */
  static int  cp_disp_s1_cb_idx = -1;
  /* 0x8575ad04 HYP_RW */
  static int  cp_sec_cam_s2_cb_idx = -1;
  /* 0x8575ad08 HYP_RW */
  static int  cp_sec_cam_prev_s2_cb_idx = -1;
  /* 0x8575ad0c HYP_RW */
  static int  cp_sec_disp_s2_cb_idx = -1;
  /* 0x858acb6c HYP_ZI */
  static int  soc_version;
  /* 0x8575ad10 HYP_RW */
  static int  dsi_config = -1;
  /* 0x8575ad14 HYP_RW */
  static int  secdisp_config = -1;

  DevCfgMemAddr             secdisp_handle[2];
  IxErrnoType               ret;
  SMMUSecState_t            mode_mask;
  boolean                   tz_fail;
  DALSYSPropertyVar         secdisp_prop;
  boolean                   is_hyp_mem;
  VMMapAttr_t               vm_map_attr;
  uint32                    num_sids;
  SMMUDeviceConfigEntry_t   *pSMMUDeviceConfigEntry;
  SMMU_HAL_Secure_IDR0_t    secIDR0;
  int                       i;
  SMMU_HAL_SMRn_t           curSMR;
  int                       j;
  tz_device_e_type          tz_deviceId;
  SMMUCtxBankConfigEntry_t  *pSMMUCtxBankConfigEntry;
  SMMUCtxBankConfigEntry_t  *pNSDispCtxBankConfigEntry;
  uint32                    *sid_list_copy;
  SMMUAddr_t                baseVirtAddr;
  int                       status;
  DevCfgMemAddr             hProp[2];
  DALSYSPropertyVar         prop_var;
  pm_err_flag_type          pm_err;

  num_sids = sid_list_size / sizeof (uint32);
  tz_fail  = FALSE;

  //
  // The camera CPP and rotator SIDs moved with the v2 silicon.
  //
  if (soc_version == 0) {
    soc_version = (int)HWIO_TCSR_SOC_HW_VERSION_IN;
    if (soc_version < SOC_HW_VERSION_V2) {
      g_camss_cpp_sid_raw = SMMU_CAMSS_CPP_SID_V1;
      g_cpp_rot_sid_raw   = SMMU_CPP_ROT_SID_V1;
    } else {
      g_camss_cpp_sid_raw = SMMU_CAMSS_CPP_SID_V2;
      g_cpp_rot_sid_raw   = SMMU_CPP_ROT_SID_V2;
    }
  }

  //
  // Look the context banks up once.
  //
  if (  (hlos_vfe_s1_cb_idx == -1)
     && (cp_disp_s1_cb_idx == -1)
     && (cp_sec_cam_s2_cb_idx == -1)
     && (cp_sec_cam_prev_s2_cb_idx == -1)
     && (cp_sec_disp_s2_cb_idx == -1))
  {
    find_cb_index (AC_VM_HLOS, SMMU_CB_S1_CTX_S2_NESTED, &hlos_vfe_s1_cb_idx);
    find_cb_index (AC_VM_CP_PIXEL, SMMU_CB_S1_CTX_S2_NESTED, &cp_disp_s1_cb_idx);
    find_cb_index (AC_VM_CP_CAMERA, SMMU_CB_S2_CTX, &cp_sec_cam_s2_cb_idx);
    find_cb_index (AC_VM_CP_CAMERA_PREVIEW, SMMU_CB_S2_CTX, &cp_sec_cam_prev_s2_cb_idx);
    find_cb_index (AC_VM_CP_SECDISP, SMMU_CB_S2_CTX, &cp_sec_disp_s2_cb_idx);
  }

  if (  (hlos_vfe_s1_cb_idx == -1)
     || (cp_disp_s1_cb_idx == -1)
     || (g_hlos_ns_disp_cb_idx == -1)
     || (cp_sec_cam_s2_cb_idx == -1)
     || (cp_sec_cam_prev_s2_cb_idx == -1)
     || (cp_sec_disp_s2_cb_idx == -1)
     || (g_camss_cpp_s1_cb_idx == -1)
     || (g_cpp_rot_s1_cb_idx == -1))
  {
    hyp_log (
      HYP_LOG_ERROR,
      "SMMUSecureModeSwitch: Could not find one or more context bank indecies.\n"
      " HLOS=%d\n"
      " CPPix=%d\n"
      " NSMDP = %d\n"
      " SecCamS2=%d\n"
      " SecCamPrev=%d\n"
      " SecDisp=%d\n"
      " CamSSCPP=%d\n"
      " ROT=%d\n",
      hlos_vfe_s1_cb_idx,
      cp_disp_s1_cb_idx,
      g_hlos_ns_disp_cb_idx,
      cp_sec_cam_s2_cb_idx,
      cp_sec_cam_prev_s2_cb_idx,
      cp_sec_disp_s2_cb_idx,
      g_camss_cpp_s1_cb_idx,
      g_cpp_rot_s1_cb_idx
      );
    return E_FAILURE;
  }

  //
  // Secure display configuration from the OEM devcfg, read once. Without
  // it the LM index is 0.
  //
  if ((dsi_config == -1) && (secdisp_config == -1)) {
    if (DALSYS_GetDALPropertyHandleStrEx ("secdisp_config", secdisp_handle, DEVCFG_PROP_INFO_OEM) != DAL_SUCCESS) {
      hyp_log (HYP_LOG_ERROR, "SMMUSecureModeSwitch: Could not find oem secdisp_config devcfg");
      secdisp_config = 0;
    } else if (DALSYS_GetPropertyValue (secdisp_handle, "secdisp_config_LM_idx", 0, &secdisp_prop) != DAL_SUCCESS) {
      hyp_log (HYP_LOG_ERROR, "SMMUSecureModeSwitch: Could not find secdisp_config_LM_idx property");
      secdisp_config = 0;
    } else {
      secdisp_config = secdisp_prop.Val.dwVal;

      if (DALSYS_GetPropertyValue (secdisp_handle, "secdisp_config_dsi", 0, &secdisp_prop) != DAL_SUCCESS) {
        hyp_log (HYP_LOG_ERROR, "SMMUSecureModeSwitch: Could not find secdisp_config_dsi property");
        return E_FAILURE;
      }

      dsi_config = secdisp_prop.Val.dwVal;
    }
  }

  //
  // Copy the HLOS SID list into a TZ shared buffer.
  //
  if (sid_list_size > SMMU_SID_LIST_MAX_SIZE) {
    return E_OUT_OF_RANGE;
  }

  ret = isHypMemory (
          (uint64)(uintptr_t)sid_list & ~(uint64)(SIZE_4KB - 1),
          (sid_list_size + (SIZE_4KB - 1)) & ~(SIZE_4KB - 1),
          &is_hyp_mem
          );
  if ((ret != E_SUCCESS) || (is_hyp_mem == TRUE)) {
    //
    // As in stock, a hypervisor buffer returns ret, which is E_SUCCESS.
    //
    hyp_log (
      HYP_LOG_ERROR,
      "SMMUSecureModeSwitch: HLOS has attempted to pass Hypervisor memory as an indirect pointer - EC: %d is_hyp_mem: %d",
      ret,
      is_hyp_mem
      );
    return ret;
  }

  vm_map_attr.inputAddr  = (uint64_t)(uintptr_t)sid_list;
  vm_map_attr.outputAddr = (uint64_t)(uintptr_t)sid_list;
  vm_map_attr.size       = sid_list_size;
  vm_map_attr.perm       = VM_PERM_R;
  vm_map_attr.shareAttr  = VM_SHARE_INNER;
  vm_map_attr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;

  ret = VMMap (AC_VM_HYP, &vm_map_attr);
  if (ret != E_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "SMMUSecureModeSwitch: Failed to map HLOS supplied SID list buffer");
    return ret;
  }

  sid_list_copy = (uint32 *)hyp_alloc_buffer_shm_bridge (sid_list_size);
  if (sid_list_copy == NULL) {
    return E_NO_MEMORY;
  }

  memscpy (sid_list_copy, sid_list_size, sid_list, sid_list_size);

  ret = validate_sid_list (dest_vmid, sid_list_copy, num_sids, &mode_mask);
  if (ret != E_SUCCESS) {
    hyp_free_buffer_shm_bridge ((uint64 *)sid_list_copy, sid_list_size);
    return ret;
  }

  pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry (SMMU_APPS_TCU);
  baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;

  if ((dest_vmid == AC_VM_HLOS) || (dest_vmid == AC_VM_CP_PIXEL)) {
    //
    // Secure to non-secure: the SIDs leave the CP stage 2 bank for the
    // non-secure stage 1 bank.
    //
    for ( ; ;) {
      if (!tz_fail && ((g_sec_state & mode_mask) == 0)) {
        hyp_log (HYP_LOG_ERROR, "SMMUSecureModeSwitch: SIDs passed in are not currently secure. State = %x, Req=%x.\n", g_sec_state, mode_mask);
        ret = E_INVALID_ARG;
        goto cleanup;
      }

      switch (mode_mask) {
        case SMMU_SEC_PREV:
        case SMMU_SEC_ROT:
          pSMMUCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[cp_sec_cam_prev_s2_cb_idx];
          break;
        case SMMU_SEC_CAM:
        case SMMU_SEC_CPP:
          pSMMUCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[cp_sec_cam_s2_cb_idx];
          break;
        case SMMU_SEC_DISP:
          pSMMUCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[cp_sec_disp_s2_cb_idx];
          break;
        default:
          hyp_log (HYP_LOG_ERROR, "SMMUSecureModeSwitch: Unexpected Mode Encountered!!\n");
          ret = E_FAILURE;
          goto cleanup;
      }

      if (!tz_fail) {
        if (SMMU_SetDynamicSID2VMID_Lockless (SMMU_INSTANCE_VFE, sid_list_copy, num_sids, AC_VM_UNMAPPED) != E_SUCCESS) {
          hyp_log (HYP_LOG_FATAL, "SMMUSecureModeSwitch: Unexpected error while removing SIDs from S2!");
        }

        pSMMUCtxBankConfigEntry->uNumCfgSIDs -= num_sids;
      } else {
        if (SMMU_SetDynamicSID2VMID_Lockless (SMMU_INSTANCE_VFE, sid_list_copy, num_sids, pSMMUCtxBankConfigEntry->clientVMID) != E_SUCCESS) {
          hyp_log (HYP_LOG_FATAL, "SMMUSecureModeSwitch: Unexpected error while attempting to roll back S2 SIDs after TZ returned error!");
        }

        pSMMUCtxBankConfigEntry->uNumCfgSIDs += num_sids;
      }

      if (dest_vmid == AC_VM_HLOS) {
        if (mode_mask == SMMU_SEC_CAM) {
          pNSDispCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[hlos_vfe_s1_cb_idx];
        } else {
          pNSDispCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[g_camss_cpp_s1_cb_idx];
        }
      } else {
        if (mode_mask == SMMU_SEC_DISP) {
          pNSDispCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[cp_disp_s1_cb_idx];
        } else {
          pNSDispCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[g_cpp_rot_s1_cb_idx];
        }
      }

      if (!tz_fail) {
        pNSDispCtxBankConfigEntry->uNumCfgSIDs += num_sids;
        g_sec_state                            &= ~mode_mask;
      } else {
        pNSDispCtxBankConfigEntry->uNumCfgSIDs -= num_sids;
        g_sec_state                            |= mode_mask;
      }

      if (tz_fail) {
        ret = E_NOT_AVAILABLE;
        goto cleanup;
      }

      cache_d_clean_and_inval_region ((v_addr_t)sid_list_copy, sid_list_size);

      tz_deviceId = lookup_device (mode_mask);
      tz_fail     = TRUE;
      status      = hyp_make_smc (
                      TZ_SMMU_DYNAMIC_CFG_SMC_ID,
                      TZ_SMMU_DYNAMIC_CFG_PARAM_ID,
                      AC_VM_MAX,
                      1,
                      1,
                      tz_deviceId,
                      sid_list_copy,
                      sid_list_size,
                      dest_vmid
                      );
      if (status == 0) {
        if (mode_mask == SMMU_SEC_DISP) {
          if (secdisp_config) {
            pm_err = pm_app_sui_protect_pmic (FALSE);
            if (pm_err != PM_ERR_FLAG_SUCCESS) {
              HYP_LOGN (HYP_LOG_FATAL, "SMMUSecureModeSwitch: Failed to Unprotect PMIC regions on SUI exit, Reason=%d", pm_err);
            }
          }

          SMMUSecureModeSwitchMapMisr ();
        }

        ret = E_SUCCESS;
        goto cleanup;
      }
    }
  } else {
    //
    // Non-secure to secure: the SIDs leave the non-secure stage 1 bank for
    // the CP stage 2 bank. None of them may already be in use.
    //
    for ( ; ;) {
      if (!tz_fail) {
        if ((g_sec_state & mode_mask) != 0) {
          hyp_log (HYP_LOG_ERROR, "SMMUSecureModeSwitch: SIDs passed in are already secure. State = %x, Req=%x.\n", g_sec_state, mode_mask);
          ret = E_INVALID_ARG;
          goto cleanup;
        }

        SMMUHAL_GetSecureIDR0 (baseVirtAddr, &secIDR0);

        for (i = secIDR0.formatted.NUMSMRG - 1; i >= 0; i--) {
          SMMUHAL_GetSMRn (baseVirtAddr, i, &curSMR);

          if (curSMR.formatted.smr_type.type_exid0.VALID) {
            for (j = 0; j < (int)num_sids; j++) {
              if ((sid_list_copy[j] | SMMU_SMR_VALID) == curSMR.raw) {
                ret = E_NOT_ALLOWED;
              }
            }
          }
        }

        if (ret == E_NOT_ALLOWED) {
          goto cleanup;
        }
      }

      if (dest_vmid == AC_VM_CP_CAMERA) {
        if (mode_mask == SMMU_SEC_CAM) {
          pNSDispCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[hlos_vfe_s1_cb_idx];
        } else {
          pNSDispCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[g_camss_cpp_s1_cb_idx];
        }
      } else {
        if ((mode_mask == SMMU_SEC_PREV) || (mode_mask == SMMU_SEC_DISP)) {
          pNSDispCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[cp_disp_s1_cb_idx];
        } else {
          pNSDispCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[g_cpp_rot_s1_cb_idx];
        }
      }

      if (!tz_fail) {
        pNSDispCtxBankConfigEntry->uNumCfgSIDs -= num_sids;
      } else {
        pNSDispCtxBankConfigEntry->uNumCfgSIDs += num_sids;
      }

      if (dest_vmid == AC_VM_CP_CAMERA) {
        pSMMUCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[cp_sec_cam_s2_cb_idx];
      } else if (dest_vmid == AC_VM_CP_CAMERA_PREVIEW) {
        pSMMUCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[cp_sec_cam_prev_s2_cb_idx];
      } else if (dest_vmid == AC_VM_CP_SECDISP) {
        pSMMUCtxBankConfigEntry = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[cp_sec_disp_s2_cb_idx];
      } else {
        hyp_log (HYP_LOG_ERROR, "SMMU_DynamicCfgSyscall: Unexpected VMID encountered!!!\n");
        ret = E_FAILURE;
        goto cleanup;
      }

      if (!tz_fail) {
        ret = SMMU_SetDynamicSID2VMID_Lockless (SMMU_INSTANCE_VFE, sid_list_copy, num_sids, dest_vmid);
        if (ret != E_SUCCESS) {
          hyp_log (HYP_LOG_FATAL, "SMMUSecureModeSwitch: Unexpected error while adding SIDs into S2!");
        }

        pSMMUCtxBankConfigEntry->uNumCfgSIDs += num_sids;
      } else {
        ret = SMMU_SetDynamicSID2VMID_Lockless (SMMU_INSTANCE_VFE, sid_list_copy, num_sids, AC_VM_UNMAPPED);
        if (ret != E_SUCCESS) {
          hyp_log (HYP_LOG_FATAL, "SMMUSecureModeSwitch: Unexpected error while attempting to roll back S2 SIDs after TZ returned error!");
        }

        pSMMUCtxBankConfigEntry->uNumCfgSIDs -= num_sids;
      }

      if (!tz_fail) {
        g_sec_state |= mode_mask;
      } else {
        g_sec_state &= ~mode_mask;
      }

      if (tz_fail) {
        ret = E_NOT_AVAILABLE;
        goto cleanup;
      }

      cache_d_clean_and_inval_region ((v_addr_t)sid_list_copy, sid_list_size);

      tz_deviceId = lookup_device (mode_mask);
      tz_fail     = TRUE;
      status      = hyp_make_smc (
                      TZ_SMMU_DYNAMIC_CFG_SMC_ID,
                      TZ_SMMU_DYNAMIC_CFG_PARAM_ID,
                      AC_VM_MAX,
                      1,
                      1,
                      tz_deviceId,
                      sid_list_copy,
                      sid_list_size,
                      dest_vmid
                      );
      if (status == 0) {
        if (mode_mask == SMMU_SEC_DISP) {
          if (VMUnmap (AC_VM_HLOS, MDP_VBIF_BASE, MDP_VBIF_SIZE) != E_SUCCESS) {
            HYP_LOGN (HYP_LOG_FATAL, "SMMUSecureModeSwitch: Failed to unmap MDP_VBIF_BASE space from HLOS Stage 2");
          }

          if (VMUnmap (AC_VM_HLOS, MDP_VBIF_NRT_BASE, MDP_VBIF_NRT_SIZE) != E_SUCCESS) {
            HYP_LOGN (HYP_LOG_FATAL, "SMMUSecureModeSwitch: Failed to unmap MDP_VBIF_NRT_BASE space from HLOS Stage 2");
          }

          if (VMUnmap (AC_VM_HLOS, MDP_WB_2_WB_BASE, MDP_WB_2_WB_SIZE) != E_SUCCESS) {
            HYP_LOGN (HYP_LOG_FATAL, "SMMUSecureModeSwitch: Failed to unmap MDP_WB_2_WB_BASE space from HLOS Stage 2");
          }

          if (secdisp_config) {
            pm_err = pm_app_sui_protect_pmic (TRUE);
            if (pm_err != PM_ERR_FLAG_SUCCESS) {
              HYP_LOGN (HYP_LOG_FATAL, "SMMUSecureModeSwitch: Failed to Protect PMIC regions on SUI entry, Reason=%d", pm_err);
            }
          }
        }

        ret = E_SUCCESS;
        goto cleanup;
      }
    }
  }

cleanup:
  VMUnmap (AC_VM_HYP, vm_map_attr.inputAddr, vm_map_attr.size);
  hyp_free_buffer_shm_bridge ((uint64 *)sid_list_copy, sid_list_size);

  return ret;
}

/**
  HLOS syscall moving camera / display SIDs of the APPS SMMU in or out of
  a content protection VM. Only transitions allowed by the current secure
  state are attempted.

  @return 0, or 0xFFFFFFFFFFFFFFFE with the error in rsp->data[0].

  Original: 0x8571de44
**/
uint64
SMMU_DynamicCfgSyscall (
  SMMU_Instance_e_type  esmmu_instance,
  uint32                *sid_list,
  uint32                sid_list_size,
  ACVirtualMachineId    dest_vmid,
  hyp_smc_rsp_t         *rsp
  )
{
  int             ret;
  SMMUDeviceId_t  smmuDeviceId;

  ret = E_INVALID_ARG;

  smmuDeviceId = SMMU_map_tzDev_to_smmuDev ((tz_device_e_type)esmmu_instance);
  if (smmuDeviceId != SMMU_APPS_TCU) {
    goto exit;
  }

  if (SMMU_enable_clock (smmuDeviceId) != 0) {
    ret = E_ABORTED;
    goto exit;
  }

  SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, smmuDeviceId, 0, 0);

  switch (dest_vmid) {
    case AC_VM_CP_CAMERA:
      if ((g_sec_state == SMMU_SEC_DISP) || ((g_sec_state & (SMMU_SEC_CPP | SMMU_SEC_CAM)) == (SMMU_SEC_CPP | SMMU_SEC_CAM))) {
        ret = E_INVALID_ARG;
        goto done;
      }

      break;

    case AC_VM_CP_CAMERA_PREVIEW:
      if ((g_sec_state == SMMU_SEC_DISP) || ((g_sec_state & (SMMU_SEC_ROT | SMMU_SEC_PREV)) == (SMMU_SEC_ROT | SMMU_SEC_PREV))) {
        ret = E_INVALID_ARG;
        goto done;
      }

      break;

    case AC_VM_CP_SECDISP:
      if (g_sec_state != DISPns_ROTns_CPPns_CAMns_PREVns) {
        ret = E_INVALID_ARG;
        goto done;
      }

      break;

    case AC_VM_HLOS:
      if ((g_sec_state == SMMU_SEC_DISP) || ((g_sec_state & (SMMU_SEC_CPP | SMMU_SEC_CAM)) == 0)) {
        ret = E_INVALID_ARG;
        goto done;
      }

      break;

    case AC_VM_CP_PIXEL:
      if ((g_sec_state & (SMMU_SEC_DISP | SMMU_SEC_ROT | SMMU_SEC_PREV)) == 0) {
        ret = E_INVALID_ARG;
        goto done;
      }

      break;

    default:
      ret = E_INVALID_ARG;
      goto done;
  }

  ret = SMMUSecureModeSwitch (dest_vmid, sid_list, sid_list_size);

done:
  if (ret == E_SUCCESS) {
    hyp_log (HYP_LOG_ERROR, "SMMU_DynamicCfgSyscall: Mode Switch SUCCESS!! -- New Mode = %x\n", g_sec_state);
  } else {
    hyp_log (HYP_LOG_ERROR, "SMMU_DynamicCfgSyscall: Mode Switch FAILURE!! -- ret = %d\n", ret);
  }

  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, smmuDeviceId, 0, 0);

  if (SMMU_disable_clock (smmuDeviceId) != 0) {
    ret = E_ABORTED;
  }

exit:
  if (rsp != NULL) {
    rsp->data[0] = ret;
    rsp->data[1] = 0;
    rsp->data[2] = 0;
  }

  return (ret != E_SUCCESS) ? SMMU_DYNCFG_SMC_FAILURE : 0;
}

/**
  GPU power down notification: not supported.

  Original: 0x8571ea34
**/
uint64
SMMU_SetGPUPowerDownFlag (
  uint32  flag
  )
{
  return 1;
}

/**
  Move the external DSP PCIe SIDs between HLOS (non-secure) and the
  external DSP VM (secure). The SIDs are looked up once in the APPS TCU
  context bank configuration and cached.

  @param[in] secure  TRUE to assign the SIDs to AC_VM_DSP_EXT.

  @retval 0           Success or already in the requested mode.
  @retval 1           The SIDs could not be (un)assigned.
  @retval 2           A SID is still programmed in an SMR.
  @retval E_BAD_DATA  The SIDs are not in the configuration.

  Original: 0x8571f614
**/
int
SMMU_Config_Ext_DSP (
  boolean  secure
  )
{
  SMMUDeviceConfigEntry_t   *pSMMUDeviceConfigEntry;
  SMMUCtxBankConfigEntry_t  *pCtxBank;
  SMMU_HAL_Secure_IDR0_t    secIDR0;
  SMMU_HAL_SMRn_t           smr;
  SMMUAddr_t                baseVirtAddr;
  uint64                    ret1;
  uint64                    ret2;
  uint32                    i;
  uint32                    j;
  int                       k;

  SMMU_mutex_lock (SMMU_MUTEX_TYPE_HWIO, SMMU_APPS_TCU, 0, 0);
  pSMMUDeviceConfigEntry = SMMU_GetDeviceConfigEntry (SMMU_APPS_TCU);
  baseVirtAddr           = pSMMUDeviceConfigEntry->baseVirtAddr;

  if ((g_ext_dsp_sid_1 == NULL) || (g_ext_dsp_sid_2 == NULL)) {
    for (i = 0; i < pSMMUDeviceConfigEntry->numNonSecureCBs; i++) {
      pCtxBank = &pSMMUDeviceConfigEntry->ctxBankConfigEntry[i];
      for (j = 0; j < pCtxBank->uNumCfgSIDs; j++) {
        if (pCtxBank->uMaskedSIDs[j] == EXT_DSP_PCIE0_SID) {
          g_ext_dsp_sid_1 = &pCtxBank->uMaskedSIDs[j];
        }

        if (pCtxBank->uMaskedSIDs[j] == EXT_DSP_PCIE1_SID) {
          g_ext_dsp_sid_2 = &pCtxBank->uMaskedSIDs[j];
        }
      }

      if ((g_ext_dsp_sid_1 != NULL) && (g_ext_dsp_sid_2 != NULL)) {
        break;
      }
    }
  }

  if ((g_ext_dsp_sid_1 == NULL) || (g_ext_dsp_sid_2 == NULL)) {
    HYP_LOGN (HYP_LOG_ERROR, "EXT_DSP Failure: SID(s) not found.");
    SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, SMMU_APPS_TCU, 0, 0);

    return E_BAD_DATA;
  }

  if (secure) {
    if (g_ext_dsp_is_secure) {
      goto done;
    }

    //
    // The SIDs must not be matched by any valid stream mapping any more.
    //
    SMMUHAL_GetSecureIDR0 (baseVirtAddr, &secIDR0);

    for (k = (int)secIDR0.formatted.NUMSMRG - 1; k >= 0; k--) {
      SMMUHAL_GetSMRn (baseVirtAddr, k, &smr);

      if (  ((smr.raw & SMMU_SMR_VALID) != 0)
         && ((smr.raw == EXT_DSP_PCIE0_SID) || (smr.raw == EXT_DSP_PCIE1_SID)))
      {
        HYP_LOGN (HYP_LOG_ERROR, "EXT_DSP NS->Secure Transition Failed: SID(s) still programmed.");
        SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, SMMU_APPS_TCU, 0, 0);

        return E_NOT_ALLOWED;
      }
    }

    ret1 = SMMU_SetDynamicSID2VMID_Lockless (SMMU_INSTANCE_PCIE_0, &EXT_DSP_PCIE0_SID, 1, AC_VM_DSP_EXT);
    ret2 = SMMU_SetDynamicSID2VMID_Lockless (SMMU_INSTANCE_PCIE_1, &EXT_DSP_PCIE1_SID, 1, AC_VM_DSP_EXT);
    if ((ret1 | ret2) != 0) {
      SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, SMMU_APPS_TCU, 0, 0);
      HYP_LOGN (HYP_LOG_FATAL, "EXT_DSP NS->Secure Transition Failed: SID(s) were not programmed.");

      return E_FAILURE;
    }

    *g_ext_dsp_sid_1   &= ~SMMU_SMR_VALID;
    *g_ext_dsp_sid_2   &= ~SMMU_SMR_VALID;
    g_ext_dsp_is_secure = 1;
  } else {
    if (!g_ext_dsp_is_secure) {
      goto done;
    }

    ret1 = SMMU_SetDynamicSID2VMID_Lockless (SMMU_INSTANCE_PCIE_0, &EXT_DSP_PCIE0_SID, 1, AC_VM_UNMAPPED);
    ret2 = SMMU_SetDynamicSID2VMID_Lockless (SMMU_INSTANCE_PCIE_1, &EXT_DSP_PCIE1_SID, 1, AC_VM_UNMAPPED);
    if ((ret1 | ret2) != 0) {
      SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, SMMU_APPS_TCU, 0, 0);
      HYP_LOGN (HYP_LOG_FATAL, "EXT_DSP Secure->NS Transition Failed: SID(s) were not unmapped.");

      return E_FAILURE;
    }

    *g_ext_dsp_sid_1   |= SMMU_SMR_VALID;
    *g_ext_dsp_sid_2   |= SMMU_SMR_VALID;
    g_ext_dsp_is_secure = 0;
  }

  HYP_LOGN (HYP_LOG_ERROR, "EXT_DSP Mode Transition Success! Mode=%d", g_ext_dsp_is_secure);

done:
  SMMU_mutex_unlock (SMMU_MUTEX_TYPE_HWIO, SMMU_APPS_TCU, 0, 0);
  return 0;
}
