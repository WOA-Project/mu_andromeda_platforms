/** @file
  Explicit hyp syscall table.

  The stock image collects hyp_syscall_entry_t objects in the linker section
  _hyp_syscall$$Base (SDM1000: 0x85759370..0x85759670, 32 x 0x18 bytes;
  SDM855: 0x85760c00..0x85760f78, 37 x 0x18 bytes) and walks it between
  hyp_syscall_start and hyp_syscall_end. PE/COFF gives no ordering or
  retention guarantee for such a section, so the entries are listed here in
  stock address order instead.
**/

#include <Qhyp/QhypInternal.h>

extern hyp_syscall_entry_t  hyp_syscall_entry_smc_is_svc_avail;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_unmap_apps_region_notif;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_share_rpm_region;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_HYP_TO_TA_SVC_FWD_ID;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_GET_KEY_TO_HYP_ID;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_MEM_PROTECT_TAGVM;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_MEM_PROTECT_SD_CTRL;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_ASSIGN_IO_RANGE;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockHYP_PRNG_GETDATA_ID;
#if !QHYP_SDM855
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_SMMU_TRANSFER_NS_FAULT_INT_ID;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_SECURE_MOR_REGIONS_ID;
#endif
extern hyp_syscall_entry_t  hyp_syscall_entry_smc_mode_switch;
extern hyp_syscall_entry_t  hyp_syscall_entry_smc_set_boot_addr;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_handle_tlb_fault;
extern hyp_syscall_entry_t  hyp_syscall_entry_smc_set_s2_noop_flag;
extern hyp_syscall_entry_t  hyp_syscall_entry_SMMU_SetGPUPowerDownFlag;
extern hyp_syscall_entry_t  hyp_syscall_entry_SMMU_DynamicCfgSyscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_video_set_va_ranges;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_assign;
extern hyp_syscall_entry_t  hyp_syscall_entry_ACAllowAccessToSmmuProtectedRegions;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_create_shm_bridge;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_enable_shm_bridge;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_delete_shm_bridge;
extern hyp_syscall_entry_t  hyp_syscall_entry_pil_init_image_syscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_pil_auth_reset_syscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_pil_mem_area_syscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_pil_unlock_area_syscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_pil_is_subsystem_supported_syscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_pil_is_subsystem_mandated_syscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_pil_set_state_syscall;
extern hyp_syscall_entry_t  hyp_syscall_entry_smmu_hyp_boost_tcu_and_close_s1_gate;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_blsp_modify_ownership;
#if QHYP_SDM855
extern hyp_syscall_entry_t  hyp_syscall_entry_CameraSS_DynamicPHYProtect;
extern hyp_syscall_entry_t  hyp_syscall_entry_CameraSS_DynamicPHYProtectLanes;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_notify_rtic_dtb_location;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_share_el2_report_mem_hlos;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_enable_hlos_mem_protection;
extern hyp_syscall_entry_t  hyp_syscall_entry_blockTZ_SHARE_EL2_REPORT_MEM_RTIC;
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_invalidate_el2_report_mem_hlos;
#endif

hyp_syscall_entry_t *const  hyp_syscall_table[] = {
  &hyp_syscall_entry_smc_is_svc_avail,
  &hyp_syscall_entry_hyp_unmap_apps_region_notif,
  &hyp_syscall_entry_hyp_share_rpm_region,
  &hyp_syscall_entry_blockTZ_HYP_TO_TA_SVC_FWD_ID,
  &hyp_syscall_entry_blockTZ_GET_KEY_TO_HYP_ID,
  &hyp_syscall_entry_blockTZ_MEM_PROTECT_TAGVM,
  &hyp_syscall_entry_blockTZ_MEM_PROTECT_SD_CTRL,
  &hyp_syscall_entry_blockTZ_ASSIGN_IO_RANGE,
  &hyp_syscall_entry_blockHYP_PRNG_GETDATA_ID,
 #if !QHYP_SDM855
  &hyp_syscall_entry_blockTZ_SMMU_TRANSFER_NS_FAULT_INT_ID,
  &hyp_syscall_entry_blockTZ_SECURE_MOR_REGIONS_ID,
 #endif
  &hyp_syscall_entry_smc_mode_switch,
  &hyp_syscall_entry_smc_set_boot_addr,
  &hyp_syscall_entry_hyp_handle_tlb_fault,
  &hyp_syscall_entry_smc_set_s2_noop_flag,
  &hyp_syscall_entry_SMMU_SetGPUPowerDownFlag,
  &hyp_syscall_entry_SMMU_DynamicCfgSyscall,
  &hyp_syscall_entry_video_set_va_ranges,
  &hyp_syscall_entry_hyp_assign,
  &hyp_syscall_entry_ACAllowAccessToSmmuProtectedRegions,
  &hyp_syscall_entry_hyp_create_shm_bridge,
  &hyp_syscall_entry_hyp_enable_shm_bridge,
  &hyp_syscall_entry_hyp_delete_shm_bridge,
  &hyp_syscall_entry_pil_init_image_syscall,
  &hyp_syscall_entry_pil_auth_reset_syscall,
  &hyp_syscall_entry_pil_mem_area_syscall,
  &hyp_syscall_entry_pil_unlock_area_syscall,
  &hyp_syscall_entry_pil_is_subsystem_supported_syscall,
  &hyp_syscall_entry_pil_is_subsystem_mandated_syscall,
  &hyp_syscall_entry_pil_set_state_syscall,
 #if QHYP_SDM855
  &hyp_syscall_entry_CameraSS_DynamicPHYProtect,
  &hyp_syscall_entry_CameraSS_DynamicPHYProtectLanes,
  &hyp_syscall_entry_smmu_hyp_boost_tcu_and_close_s1_gate,
  &hyp_syscall_entry_hyp_notify_rtic_dtb_location,
  &hyp_syscall_entry_hyp_share_el2_report_mem_hlos,
  &hyp_syscall_entry_hyp_enable_hlos_mem_protection,
  &hyp_syscall_entry_blockTZ_SHARE_EL2_REPORT_MEM_RTIC,
  &hyp_syscall_entry_hyp_invalidate_el2_report_mem_hlos,
 #else
  &hyp_syscall_entry_smmu_hyp_boost_tcu_and_close_s1_gate,
 #endif
  &hyp_syscall_entry_hyp_blsp_modify_ownership,
};

const uint32  hyp_syscall_table_count = sizeof (hyp_syscall_table) / sizeof (hyp_syscall_table[0]);

#if QHYP_SDM855
_Static_assert (sizeof (hyp_syscall_table) / sizeof (hyp_syscall_table[0]) == 37, "stock table has 37 entries");
#else
_Static_assert (sizeof (hyp_syscall_table) / sizeof (hyp_syscall_table[0]) == 32, "stock table has 32 entries");
#endif
