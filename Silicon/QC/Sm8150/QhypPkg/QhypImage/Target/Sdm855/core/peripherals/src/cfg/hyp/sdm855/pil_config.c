/** @file
  QHYP port of core/peripherals/src/cfg/hyp/sdm855/pil_config.c (SM8150 hyp.elf, TZ.XF.5.2-577283): data only.

  PIL subsystem table: the subsystems PIL knows and the VMs each one is
  assigned to.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

static const ACVirtualMachineId  ssc_VMs[1];
static const ACVirtualMachineId  gpu_ucode_VMs[1];
static const ACVirtualMachineId  ext_dsp_VMs[1];
static const ACVirtualMachineId  spss_VMs[2];
static const ACVirtualMachineId  cdsp_VMs[1];
static const ACVirtualMachineId  unmapped_VMs[1];
static const ACVirtualMachineId  hyp_VMs[1];

/* 0x8574cef0 HYP_CODE1 */
static const ACVirtualMachineId  ssc_VMs[1] = { AC_VM_SSC_Q6_ELF };

/* 0x8574cef4 HYP_CODE1 */
static const ACVirtualMachineId  gpu_ucode_VMs[1] = { AC_VM_SHARED_GPU_PIL };

/* 0x8574cef8 HYP_CODE1 */
static const ACVirtualMachineId  ext_dsp_VMs[1] = { AC_VM_DSP_EXT };

/* 0x8574cefc HYP_CODE1 */
static const ACVirtualMachineId  spss_VMs[2] = { AC_VM_SPSS_SP, AC_VM_HLOS };

/* 0x8574cf04 HYP_CODE1 */
static const ACVirtualMachineId  cdsp_VMs[1] = { AC_VM_CDSP_Q6_ELF };

/* 0x8574cf08 HYP_CODE1 */
static const ACVirtualMachineId  unmapped_VMs[1] = { AC_VM_HLOS_UNMAPPED };

/* 0x8574cf0c HYP_CODE1 */
static const ACVirtualMachineId  hyp_VMs[1] = { AC_VM_HYP };

#if QHYP_ACPI_PIL

static const ACVirtualMachineId  acpi_VMs[1] = { AC_VM_HLOS };

const int  subsys_info_size = 0x10;

PILSubsys  subsys_info[16] = {
  {
    .parent ={ .cfg             = { .sw_id = 0x13 } },
    .cfg    = {
      .proc             = TZ_PIL_AUTH_ACPI,
      .VMs              = &acpi_VMs,
      .num_VMs          = 1,
      .self_auth        = 1,
      .subsys_bring_up  = acpi_bring_up,
      .subsys_tear_down = acpi_tear_down
    }
  },
#else

/* 0x8574cf10 HYP_CODE1 */
const int  subsys_info_size = 0xf;

/* 0x85761e38 HYP_RW */
PILSubsys  subsys_info[15] = {
#endif
  {
    .parent ={ .cfg             = { .sw_id = 4    } },
    .cfg    = {
      .proc             = TZ_PIL_AUTH_QDSP6_PROC,
      .subsys_bring_up  = lpass_bring_up,
      .subsys_tear_down = lpass_tear_down,
      .subsys_map       = pil_lpass_mem_assign
    }
  },
  {
    .parent ={ .cfg             = { .sw_id = 0x18 } },
    .cfg    = {
      .proc             = TZ_PIL_AUTH_SSC_PROC,
      .VMs              = &ssc_VMs,
      .num_VMs          = 1,
      .subsys_bring_up  = ssc_bring_up,
      .subsys_tear_down = ssc_tear_down
    }
  },
  {
    .parent ={ .cfg             = { .sw_id = 0xe  } },
    .cfg    = {
      .proc             = TZ_PIL_AUTH_VIDEO_PROC,
      .subsys_bring_up  = video_bring_up,
      .subsys_tear_down = video_tear_down,
      .subsys_set_state = video_set_state,
      .subsys_map       = pil_video_mem_assign
    }
  },
  {
    .parent ={ .cfg             = { .sw_id = 0x14 } },
    .cfg    = {
      .proc             = TZ_PIL_AUTH_GPU_UCODE_PROC,
      .VMs              = &gpu_ucode_VMs,
      .num_VMs          = 1,
      .subsys_bring_up  = gpu_ucode_bring_up,
      .subsys_tear_down = gpu_ucode_tear_down,
      .subsys_set_state = gpu_ucode_set_state
    }
  },
  {
    .parent ={ .cfg             = { .sw_id = 0x2c } },
    .cfg    = {
      .proc             = TZ_PIL_AUTH_EXT_DSP_PROC,
      .VMs              = &ext_dsp_VMs,
      .num_VMs          = 1,
      .subsys_bring_up  = ext_dsp_bring_up,
      .subsys_tear_down = ext_dsp_tear_down,
      .subsys_set_state = ext_dsp_set_state
    }
  },
  {
    .parent ={ .cfg             = { .sw_id = 0x2c } },
    .cfg    = {
      .proc             = TZ_PIL_AUTH_PROC_29,
      .VMs              = &ext_dsp_VMs,
      .num_VMs          = 1,
      .subsys_bring_up  = ext_dsp_2_bring_up,
      .subsys_tear_down = ext_dsp_2_tear_down,
      .subsys_set_state = ext_dsp_2_set_state
    }
  },
  {
    .cfg ={
      .proc             = TZ_PIL_AUTH_SPSS_PROC,
      .VMs              = &spss_VMs,
      .num_VMs          = 2,
      .subsys_bring_up  = spss_bring_up,
      .subsys_tear_down = spss_tear_down
    }
  },
  {
    .parent ={ .cfg             = { .sw_id = 0x17 } },
    .cfg    = {
      .proc             = TZ_PIL_AUTH_CDSP_PROC,
      .VMs              = &cdsp_VMs,
      .num_VMs          = 1,
      .subsys_bring_up  = cdsp_bring_up,
      .subsys_tear_down = cdsp_tear_down
    }
  },
  {
    .parent ={ .cfg             = { .sw_id = 0x27 } },
    .cfg    = { .proc = TZ_PIL_AUTH_UEFIFV_PROC, .VMs = &unmapped_VMs, .num_VMs = 1 }
  },
  {
    .parent ={ .cfg             = { .sw_id = 0x1c } },
    .cfg    = { .proc = TZ_PIL_AUTH_ABLFV_PROC, .VMs = &unmapped_VMs, .num_VMs = 1 }
  },
  {
    .parent ={ .cfg             = { .sw_id = 0x28 } },
    .cfg    = {
      .proc             = TZ_PIL_AUTH_NPU_PROC,
      .subsys_bring_up  = npu_bring_up,
      .subsys_tear_down = npu_tear_down,
      .subsys_set_state = npu_set_state,
      .subsys_map       = pil_npu_mem_assign
    }
  },
  {
    .parent ={ .cfg             = { .sw_id = 0x1d } },
    .cfg    = { .proc = TZ_PIL_AUTH_IPA_GSI_PROC, .VMs = &hyp_VMs, .num_VMs = 1 }
  },
  {
    .parent ={ .cfg             = { .sw_id = 0x24 } },
    .cfg    = { .proc = TZ_PIL_AUTH_GSI_QUP_PROC, .VMs = &hyp_VMs, .num_VMs = 1 }
  },
  {
    .parent ={ .cfg             = { .sw_id = 2    } },
    .cfg    = { .proc = TZ_PIL_AUTH_MODEM_SW_PROC, .VMs = &hyp_VMs, .num_VMs = 1 }
  },
  {
    .parent ={ .cfg             = { .sw_id = 0x2d } },
    .cfg    = { .proc = TZ_PIL_AUTH_IPA_UC_PROC, .VMs = &hyp_VMs, .num_VMs = 1 }
  }
};
