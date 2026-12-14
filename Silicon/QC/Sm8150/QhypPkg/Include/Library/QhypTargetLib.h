/** @file
  QhypTargetLib: the chipset-specific half of the Qhyp hypervisor.

  QhypImage holds the target-independent core (exception vectors, stage 2 MMU,
  SMC dispatch, access control engine, SMMU driver, PIL framework, DAL...).
  Everything that describes one particular SoC lives in a QhypTargetLib
  instance under QhypImage/Target/<Name>/, selected by the platform DSC:

    DEFINE QHYP_TARGET = Sdm1000
    QhypTargetLib|QhypPkg/QhypImage/Target/$(QHYP_TARGET)/QhypTargetLib.inf

  Two targets exist, one per stock hyp.elf:
    Sdm1000  SC8180X (sdm1000), TZ.XF.5.7    -DQHYP_SDM1000=1
    Sdm855   SM8150 (sdm855),   TZ.XF.5.2-577283  -DQHYP_SDM855=1
  QHYP_TARGET also sets the define, so the core follows the matching stock
  build (#if QHYP_SDM855 where the two images differ, including the entry
  assembly and the memory layout in Qhyp/QhypLayout.h).

  A target library must define the symbols below (their types are declared in
  Qhyp/QhypGlobals.h and Qhyp/QhypProtos.h). Anything else in the target
  folder is private to it.

  DAL / devcfg
    devcfg_target_soc_info_hyp[]   in-image SoC properties, per TCSR soc_number
    DALPROP_PropsInfo_<soc>_hyp    in-image SoC properties (DevCfg_*_data_hyp.c)

  Access control
    ACDeviceMemoryMap, ACDeviceMemoryMapSize, ACSharedVMList,
    uACSharedVMListMapSize, ACTZSecChannels, ACTZSecChannelLength,
    unmapRegions, uUnmapRegionsCount, vmidCfgArr, uVmidCfgArrCount,
    sidWhitelist, uSidWhitelistCount, debugWhiteList,
    uDebugWhiteListCount, aperture_groups, ACRuleHashTable, ACSHMRuleHashTable,
    ACRemapCPZVmList, ACSmmuTargetSpecificApertureConfiguration,
    AcSmmuTargetApertureUpdate, AcSmmuAutoTargetApertureUpdate
    aop_dest_list, aop_ipa_info_list, uNumDestinations_aop,
    uNumMappings_aop, aop_accesscontrol_tgt_init

  SMMU
    smmu_dev_cb_info, smmu_master_sid_info, aSMMUClocks, numNestedSIDs,
    SMMU_GetDeviceConfigEntry, SMMU_map_tzDev_to_smmuDev,
    SMMU_ContextBankInit, SMMU_InitDevice, get_nested_sids,
    SMMU_Is_Secure_Display_Active,
    hyp_syscall_entry_SMMU_DynamicCfgSyscall,
    hyp_syscall_entry_SMMU_SetGPUPowerDownFlag   (both in the syscall table)

  Peripheral image loading (PIL) and clocks
    subsys_info, subsys_info_size, hyp_image_soc_config, pil_video_*,
    video_program_sec_sid_registers, gpu_ucode_bring_up,
    lpass_program_boot_addr, ClockTZBSPConfig, aClocks, aSources,
    Clock_InitImage, Clock_PostInitImage, Clock_EnableProcessor,
    Clock_ResetProcessor, Clock_SetupProcessor

  PMIC / SPMI, SMEM, debug
    pSpmiBlockInfo, channelMap, ownerMaskMap, periphMap,
    smem_targ_hwio_mutex_reg_offsets, smem_targ_hwio_wonce_reg_offsets,
    smem_targ_hwio_tcsr_base, smem_ac_host_to_vm_get
    Sdm1000 only: pm_get_ship_mode_data, DCC_LL_CONFIGn, DCC_LL_LOCKn
    Sdm855 only: pm_get_sui_periph_data

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QHYP_TARGET_LIB_H_
#define QHYP_TARGET_LIB_H_

//
// The symbols above are declared in Qhyp/QhypGlobals.h and Qhyp/QhypProtos.h.
//

#endif
