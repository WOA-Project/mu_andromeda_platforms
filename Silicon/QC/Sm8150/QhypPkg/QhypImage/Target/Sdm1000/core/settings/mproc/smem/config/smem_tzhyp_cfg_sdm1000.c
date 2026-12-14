/** @file
  QHYP port of core/settings/mproc/smem/config/smem_tzhyp_cfg_sdm1000.c (SC8180X hyp.elf, TZ.XF.5.7).

  SMEM target configuration: TCSR mutex registers and the SMEM host to VM
  table.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//

/* 0x857469f4 HYP_CODE1 */
const ACVirtualMachineId  smem_host_to_vm_table[11] = {
  AC_VM_HLOS,
  AC_VM_MSS_MSA,
  AC_VM_ADSP_Q6_ELF,
  AC_VM_SSC_Q6_ELF,
  AC_VM_NONE,
  AC_VM_CDSP_Q6_ELF,
  AC_VM_NONE,
  AC_VM_TZ,
  AC_VM_SPSS_SP,
  AC_VM_HYP,
  AC_VM_NONE
};

/* 0x85746a20 HYP_CODE1 */
const uint32  smem_targ_hwio_tcsr_base = 0x1f00000;

/* 0x85746a24 HYP_CODE1 */
const uint32  smem_targ_hwio_mutex_reg_offsets[8] = { 0x40000, 0x41000, 0x42000, 0x43000, 0x44000, 0x45000, 0x46000, 0x47000 };

/* 0x85746a44 HYP_CODE1 */
const uint32  smem_targ_hwio_wonce_reg_offsets[2] = { 0xd4000, 0xd4004 };

//
// Code
//

// Original: 0x85731094
ACVirtualMachineId
smem_ac_host_to_vm_get (
  smem_host_type  host
  )
{
  if ((uint32)host > SMEM_NPU) {
    return AC_VM_NONE;
  } else {
    return smem_host_to_vm_table[host];
  }
}
