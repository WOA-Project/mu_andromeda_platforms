/** @file
  Layout, SMC and register constants for the Secure Launch setup library.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QC_SECURE_LAUNCH_CONSTANTS_H_
#define QC_SECURE_LAUNCH_CONSTANTS_H_

#include <Protocol/scm_sip_interface.h>

// TZ syscalls issued on the Secure Launch path, named as in tz_syscall_pub.h
// (TZ.XF.5.2.2). The repo's scm_sip_interface.h lacks these, so they are defined
// here from the same TZ_SYSCALL_CREATE_SMC_ID builder.
#ifndef TZ_SVC_SMMU_PROGRAM
#define TZ_SVC_SMMU_PROGRAM  21
#endif

// hyp_image_manager issues these two right before hyp_execute_image, in this
// order. It ignores the result of the first one. It calls the second only
// through hyp_enable_shm_bridge, and only while bSHMBridgeHypEnabled is 0, and a
// failure there cancels the launch (hyp_manager_cancel_launch).
//
// TZ_SMMU_TRANSFER_NS_FAULT_INT_ID moves the SMMU stage-2 global and fault
// interrupts from secure to NS EL2. Neither the device TZ nor the
// TZ.XF.5.2.2-00117 qsee registers it, so TZ rejects it there.
//
// TZ_SHM_BRIDGE_ENABLE (tzbsp_enable_shm_bridge) sets TZ's bSHMBridgeTzEnabled.
// tz_assign then refuses TZ-owned memory and TZ VMs (1, 0x14, 0x15). QcSkExt (the
// VTL1 extension hvaa64 loads) creates and deletes bridges (TZ_SHM_BRIDGE_CREATE /
// TZ_SHM_BRIDGE_DELETE) but never enables the mechanism itself.
#ifndef TZ_SMMU_TRANSFER_NS_FAULT_INT_ID
#define TZ_SMMU_TRANSFER_NS_FAULT_INT_ID  TZ_SYSCALL_CREATE_SMC_ID (TZ_OWNER_SIP, TZ_SVC_SMMU_PROGRAM, 0x4)
#endif
#ifndef TZ_SMMU_TRANSFER_NS_FAULT_INT_PARAM_ID
#define TZ_SMMU_TRANSFER_NS_FAULT_INT_PARAM_ID  TZ_SYSCALL_CREATE_PARAM_ID_0
#endif
#ifndef TZ_SHM_BRIDGE_ENABLE
#define TZ_SHM_BRIDGE_ENABLE  TZ_SYSCALL_CREATE_SMC_ID (TZ_OWNER_SIP, TZ_SVC_MEMORY_PROTECTION, 0x1C)
#endif
#ifndef TZ_SHM_BRIDGE_ENABLE_PARAM_ID
#define TZ_SHM_BRIDGE_ENABLE_PARAM_ID  TZ_SYSCALL_CREATE_PARAM_ID_0
#endif

// Read-only query of the secure halt, DLOAD cookie and APDP debug flags.
#ifndef TZ_INFO_GET_SEC_HALT_STATUS_ID
#define TZ_INFO_GET_SEC_HALT_STATUS_ID  TZ_SYSCALL_CREATE_SMC_ID (TZ_OWNER_SIP, TZ_SVC_INFO, 0x08)
#endif
#ifndef TZ_INFO_GET_SEC_HALT_STATUS_ID_PARAM_ID
#define TZ_INFO_GET_SEC_HALT_STATUS_ID_PARAM_ID  TZ_SYSCALL_CREATE_PARAM_ID_0
#endif

// Build switches for the two launch-time TZ calls, so either can be turned off.
#ifndef QC_SL_ISSUE_SMMU_TRANSFER_NS_FAULT_INT
#define QC_SL_ISSUE_SMMU_TRANSFER_NS_FAULT_INT  1
#endif
#ifndef QC_SL_ISSUE_SHM_BRIDGE_ENABLE
#define QC_SL_ISSUE_SHM_BRIDGE_ENABLE           1
#endif

// SMMU aperture for the GPU PRR setup. The SoC-version aperture select in hyp
// (tables A and B) resolves to this same base, so it is not repeated.
#define QC_SL_SMMU_BASE_ADDR            0x02CA0000
#define QC_SL_SMMU_IDR1_OFFSET          0x24
#define QC_SL_SMMU_IDR1_PAGED           BIT31
#define QC_SL_SMMU_IDR1_NUMPAGE_SHIFT   28
#define QC_SL_SMMU_IDR1_NUMPAGE_MASK    0x7
#define QC_SL_SMMU_IDR1_NUMCB_MASK      0xFF
// hyp uses a fixed 4 KB index step, independent of the page-size bit.
#define QC_SL_SMMU_CB_INDEX_SHIFT       12
#define QC_SL_SMMU_CB_ACTLR_OFFSET      0x4
#define QC_SL_SMMU_CB_ACTLR_BIT         BIT5

#define QC_SL_APPS_SMMU_BASE_ADDR        0x15000000
#define QC_SL_SMMU_IDR0_OFFSET           0x20
#define QC_SL_SMMU_IDR0_NUMSMRG_MASK     0xFF
#define QC_SL_SMMU_TLBIALLNSNH_OFFSET    0x68
#define QC_SL_SMMU_STLBGSYNC_OFFSET      0x70
#define QC_SL_SMMU_STLBGSTATUS_OFFSET    0x74
#define QC_SL_SMMU_STLBGSTATUS_GSACTIVE  BIT0
#define QC_SL_SMMU_SMR(n)                (0x800 + 4 * (n))
#define QC_SL_SMMU_S2CR(n)               (0xC00 + 4 * (n))
#define QC_SL_SMMU_GR1_CBAR(n)           (4 * (n))
#define QC_SL_SMMU_GR1_CBA2R(n)          (0x800 + 4 * (n))
#define QC_SL_SMMU_SMR_VALID             BIT31
#define QC_SL_SMMU_S2CR_TYPE(v)          (((v) >> 16) & 3)
#define QC_SL_SMMU_S2CR_CBNDX(v)         ((v) & 0xFF)
#define QC_SL_SMMU_CBA2R_VA64            BIT0
#define QC_SL_SMMU_CBAR_TYPE(v)          (((v) >> 16) & 3)
#define QC_SL_SMMU_CBAR_TYPE_S2          0
#define QC_SL_SMMU_CBAR_TYPE_S1_BYPASS   1
#define QC_SL_SMMU_CBAR_TYPE_S1_FAULT    2
#define QC_SL_SMMU_CBAR_TYPE_NESTED      3
#define QC_SL_SMMU_CBAR_IRPTNDX_MASK     0xFF000000
#define QC_SL_SMMU_TLB_SYNC_POLL_COUNT   1000

#define QC_SL_DISPLAY_SID                0x0800
#define QC_SL_DISPLAY_SID_MASK           0x0420
// AC_VM_HLOS; the hypervisor requires VMID 3 on NESTED adopted streams.
#define QC_SL_DISPLAY_VMID               3

#endif
