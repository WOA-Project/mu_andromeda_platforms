/** @file
  QHYP port of core/peripherals/src/ext_dsp/sdm855/ext_dsp.c (SM8150 hyp.elf, TZ.XF.5.2.2).

  The external DSP is attached over PCIe; its bring-up, tear-down and state
  changes are delegated to the OEM hypervisor extension (hypx v1.0 function
  table), while the hypervisor moves the PCIe SIDs between HLOS and the
  external DSP VM.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define HYPX_VERSION_1_0  0x10000u

//
// Code
//

// Original: 0x857219b8
int
ext_dsp_bring_up (
  PILSubsys  *subsys
  )
{
  uintptr_t  start;
  uintptr_t  end;

  start = PILSubsys_getMemStart (subsys);
  end   = PILSubsys_getMemEnd (subsys);

  if (hypx_version != HYPX_VERSION_1_0) {
    return E_NOT_SUPPORTED;
  }

  if (g_oem_fpt.fpt_v1_0.pil_bringup_callback == NULL) {
    return E_NO_DATA;
  }

  if (SMMU_Config_Ext_DSP (TRUE) != 0) {
    return E_FAILURE;
  }

  if (g_oem_fpt.fpt_v1_0.pil_bringup_callback (start, end) == 0) {
    return E_SUCCESS;
  }

  return (SMMU_Config_Ext_DSP (FALSE) == 0) ? E_ABORTED : E_FAILURE;
}

// Original: 0x85721a64
int
ext_dsp_tear_down (
  PILSubsys  *subsys
  )
{
  uintptr_t  start;
  uintptr_t  end;

  start = PILSubsys_getMemStart (subsys);
  end   = PILSubsys_getMemEnd (subsys);

  if (hypx_version != HYPX_VERSION_1_0) {
    return E_NOT_SUPPORTED;
  }

  if (g_oem_fpt.fpt_v1_0.pil_teardown_callback == NULL) {
    return E_NO_DATA;
  }

  if (g_oem_fpt.fpt_v1_0.pil_teardown_callback (start, end) != 0) {
    return E_ABORTED;
  }

  if (SMMU_Config_Ext_DSP (FALSE) != 0) {
    return E_FAILURE;
  }

  return E_SUCCESS;
}

// Original: 0x85721ae4
int
ext_dsp_set_state (
  PILSubsys  *subsys,
  uint32_t   state
  )
{
  if (hypx_version != HYPX_VERSION_1_0) {
    return E_NOT_SUPPORTED;
  }

  if (g_oem_fpt.fpt_v1_0.pil_set_state_callback == NULL) {
    return E_NO_DATA;
  }

  return (g_oem_fpt.fpt_v1_0.pil_set_state_callback (state) != 0) ? E_ABORTED : E_SUCCESS;
}
