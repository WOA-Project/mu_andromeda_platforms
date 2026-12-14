/** @file
  QHYP port of core/peripherals/src/ext_dsp/sdm855/ext_dsp.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  The external DSPs are attached over PCIe; their bring-up, tear-down and
  state changes are delegated to the OEM hypervisor extension (hypx v1.0
  function table). For the first one, the hypervisor also moves the PCIe
  SIDs between HLOS and the external DSP VM, and takes the PCIe address
  space away from HLOS while the DSP runs.

  The second external DSP (TZ_PIL_AUTH_PROC_29) has no stock names: the
  image has no symbols.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define HYPX_VERSION_1_0  0x10000u

//
// PCIe address space HLOS loses while the external DSP runs.
//
#define EXT_DSP_PCIE_BASE  0x40100000ULL
#define EXT_DSP_PCIE_SIZE  0x1FF00000ULL

//
// Code
//

/**
  Take the PCIe address space from HLOS and map it into EL2, then let the
  OEM extension bring the external DSP up.

  As in stock, the PCIe address space is not given back to HLOS when the
  bring-up fails.

  Original: 0x85721ec8
**/
int
ext_dsp_bring_up (
  PILSubsys  *subsys
  )
{
  tz_pil_proc_e_type  proc;
  uintptr_t           start;
  uintptr_t           end;
  VMMapAttr_t         pcie_attr;

  proc  = PILSubsys_getImageID (subsys);
  start = PILSubsys_getMemStart (subsys);
  end   = PILSubsys_getMemEnd (subsys);

  // As in stock, vmParam is left unset.
  pcie_attr.size       = EXT_DSP_PCIE_SIZE;
  pcie_attr.inputAddr  = EXT_DSP_PCIE_BASE;
  pcie_attr.outputAddr = EXT_DSP_PCIE_BASE;
  pcie_attr.perm       = VM_PERM_RW;
  pcie_attr.shareAttr  = VM_SHARE_INNER;
  pcie_attr.cacheAttr  = VM_CACHE_DEVICE_nGnRE;

  if (hypx_version != HYPX_VERSION_1_0) {
    return E_NOT_SUPPORTED;
  }

  if (g_oem_fpt.fpt_v1_0.pil_bringup_callback == NULL) {
    return E_NO_DATA;
  }

  if (SMMU_Config_Ext_DSP (TRUE) != 0) {
    return E_FAILURE;
  }

  if (VMUnmap (AC_VM_HLOS, EXT_DSP_PCIE_BASE, EXT_DSP_PCIE_SIZE) != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "%s: Unable to protect PCIe address space!!", __func__);
    return E_ABORTED;
  }

  if (VMMap (AC_VM_HYP, &pcie_attr) != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "%s: Unable to open up PCIe for EL2!!", __func__);
    return E_ABORTED;
  }

  if (g_oem_fpt.fpt_v1_0.pil_bringup_callback (start, end, proc) == 0) {
    return E_SUCCESS;
  }

  return (SMMU_Config_Ext_DSP (FALSE) == 0) ? E_DSP_ERROR : E_FAILURE;
}

/**
  Let the OEM extension tear the external DSP down, then give the PCIe
  address space back from EL2 to HLOS.

  Original: 0x85722044
**/
int
ext_dsp_tear_down (
  PILSubsys  *subsys
  )
{
  tz_pil_proc_e_type  proc;
  uintptr_t           start;
  uintptr_t           end;
  VMMapAttr_t         pcie_attr;

  proc  = PILSubsys_getImageID (subsys);
  start = PILSubsys_getMemStart (subsys);
  end   = PILSubsys_getMemEnd (subsys);

  // As in stock, vmParam is left unset.
  pcie_attr.size       = EXT_DSP_PCIE_SIZE;
  pcie_attr.inputAddr  = EXT_DSP_PCIE_BASE;
  pcie_attr.outputAddr = EXT_DSP_PCIE_BASE;
  pcie_attr.perm       = VM_PERM_RW;
  pcie_attr.shareAttr  = VM_SHARE_INNER;
  pcie_attr.cacheAttr  = VM_CACHE_DEVICE_nGnRE;

  if (hypx_version != HYPX_VERSION_1_0) {
    return E_NOT_SUPPORTED;
  }

  if (g_oem_fpt.fpt_v1_0.pil_teardown_callback == NULL) {
    return E_NO_DATA;
  }

  if (g_oem_fpt.fpt_v1_0.pil_teardown_callback (start, end, proc) != 0) {
    return E_ABORTED;
  }

  if (VMUnmap (AC_VM_HYP, EXT_DSP_PCIE_BASE, EXT_DSP_PCIE_SIZE) != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "%s: Unable to unprotect PCIe address space!!", __func__);
    return E_ABORTED;
  }

  if (VMMap (AC_VM_HLOS, &pcie_attr) != E_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "%s: Unable to open up PCIe for HLOS!!", __func__);
    return E_ABORTED;
  }

  if (SMMU_Config_Ext_DSP (FALSE) != 0) {
    return E_FAILURE;
  }

  return E_SUCCESS;
}

// Original: 0x8572218c
int
ext_dsp_set_state (
  PILSubsys  *subsys,
  uint32_t   state
  )
{
  tz_pil_proc_e_type  proc;

  proc = PILSubsys_getImageID (subsys);

  if (hypx_version != HYPX_VERSION_1_0) {
    return E_NOT_SUPPORTED;
  }

  if (g_oem_fpt.fpt_v1_0.pil_set_state_callback == NULL) {
    return E_NO_DATA;
  }

  return (g_oem_fpt.fpt_v1_0.pil_set_state_callback (state, proc) != 0) ? E_ABORTED : E_SUCCESS;
}

/**
  Second external DSP: only the OEM extension is involved.

  Original: (SM8150: 0x857221f0, no stock symbol)
**/
int
ext_dsp_2_bring_up (
  PILSubsys  *subsys
  )
{
  tz_pil_proc_e_type  proc;
  uintptr_t           start;
  uintptr_t           end;

  proc  = PILSubsys_getImageID (subsys);
  start = PILSubsys_getMemStart (subsys);
  end   = PILSubsys_getMemEnd (subsys);

  if (hypx_version != HYPX_VERSION_1_0) {
    return E_NOT_SUPPORTED;
  }

  if (g_oem_fpt.fpt_v1_0.pil_bringup_callback == NULL) {
    return E_NO_DATA;
  }

  return (g_oem_fpt.fpt_v1_0.pil_bringup_callback (start, end, proc) != 0) ? E_DSP_ERROR : E_SUCCESS;
}

// Original: (SM8150: 0x85722278, no stock symbol)
int
ext_dsp_2_tear_down (
  PILSubsys  *subsys
  )
{
  tz_pil_proc_e_type  proc;
  uintptr_t           start;
  uintptr_t           end;

  proc  = PILSubsys_getImageID (subsys);
  start = PILSubsys_getMemStart (subsys);
  end   = PILSubsys_getMemEnd (subsys);

  if (hypx_version != HYPX_VERSION_1_0) {
    return E_NOT_SUPPORTED;
  }

  if (g_oem_fpt.fpt_v1_0.pil_teardown_callback == NULL) {
    return E_NO_DATA;
  }

  return (g_oem_fpt.fpt_v1_0.pil_teardown_callback (start, end, proc) != 0) ? E_ABORTED : E_SUCCESS;
}

// Original: (SM8150: 0x85722300, no stock symbol)
int
ext_dsp_2_set_state (
  PILSubsys  *subsys,
  uint32_t   state
  )
{
  tz_pil_proc_e_type  proc;

  proc = PILSubsys_getImageID (subsys);

  if (hypx_version != HYPX_VERSION_1_0) {
    return E_NOT_SUPPORTED;
  }

  if (g_oem_fpt.fpt_v1_0.pil_set_state_callback == NULL) {
    return E_NO_DATA;
  }

  return (g_oem_fpt.fpt_v1_0.pil_set_state_callback (state, proc) != 0) ? E_ABORTED : E_SUCCESS;
}
