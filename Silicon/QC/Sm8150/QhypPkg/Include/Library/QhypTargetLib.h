/** @file
  QhypTargetLib: the chipset-specific half of the Qhyp hypervisor.

  QhypImage holds the target-independent core (exception vectors, stage 2 MMU,
  SMC dispatch, access control engine, SMMU driver, PIL framework, DAL...).
  Everything that describes one particular SoC lives in a QhypTargetLib
  instance under QhypImage/Target/<Name>/, selected by the platform DSC:

    DEFINE QHYP_TARGET = Sdm1000
    QhypTargetLib|QhypPkg/QhypImage/Target/$(QHYP_TARGET)/QhypTargetLib.inf

  A target library must define the symbols below (their types are declared in
  Qhyp/QhypGlobals.h and Qhyp/QhypProtos.h). Anything else in the target
  folder is private to it.

  DAL / devcfg
    devcfg_target_soc_info_hyp[]   in-image SoC properties, per TCSR soc_number
    DALPROP_PropsInfo_<soc>_hyp    in-image SoC properties (DevCfg_*_data_hyp.c)

  Access control
    ACDeviceMemoryMap, ACDeviceMemoryMapSize, ACSharedVMList,
    uACSharedVMListMapSize, ACTZSecChannels, ACTZSecChannelLength,
    unmapRegions, vmidCfgArr, ACRuleHashTable, ACSHMRuleHashTable,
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
    subsys_info, pil_video_*, ClockTZBSPConfig, Clock_PostInitImage,
    Clock_EnableProcessor, Clock_ResetProcessor, Clock_SetupProcessor

  PMIC / SPMI, SMEM, debug
    pm_get_ship_mode_data, pSpmiBlockInfo,
    smem_targ_hwio_mutex_reg_offsets, smem_ac_host_to_vm_get,
    DCC_LL_CONFIGn, DCC_LL_LOCKn

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QHYP_TARGET_LIB_H_
#define QHYP_TARGET_LIB_H_

//
// The symbols above are declared in Qhyp/QhypGlobals.h and Qhyp/QhypProtos.h.
//

#endif
