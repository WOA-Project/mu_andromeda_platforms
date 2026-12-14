/** @file
  C types of the SC8180X hyp.elf (TZ.XF.5.7), generated from its DWARF by
  Tools/dw2h.py. Every layout is checked with static asserts. Do not edit.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2.2) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QHYP_TYPES_H_
#define QHYP_TYPES_H_

struct DALREG_DriverInfoList;
struct DALREG_DriverInfo;
struct DalDeviceHandle;
struct DalInterface;
struct DalDevice;
struct DalDeviceInfo;
struct DALProps;
struct StringDevice;
struct DALSYSPropStructTblType;
struct SMMUImplDef1ConfigEntry_t;
struct __anon_DEVCFG_TARGET_INFO;
struct __anon_DEVCFG_PLATFORM_SEG_INFO;
union __anon_qhee_fpt_t;
struct qhee_FPT_v1_0;
struct __anon_IAccessControl_vmidPermission;
union __anon_hypx_fpt_t;
struct hypx_FPT_v1_0;
struct qhee_dload_dump_region_info_type;
struct boot_dump_entry_type;
struct DALSYSPropertyVar;
union __anon_1f6a;
struct ram_part_export_table_entry;
struct __anon_ACMapAddrType;
struct usable_ram_partition_table;
struct ram_partition_entry;
struct __anon_HMM_attr_t;
struct __anon_VMMapAttr_t;
struct __anon_VMParam_t;
struct hyp_smc_result_s;
struct __anon_ACDestinationVmAndMemAttrType;
struct __anon_ACMapAttributesType;
struct __anon_VMPageTableAttr_t;
struct hyp_memprot_ipa_info_s;
struct __anon_DalPlatformInfoPlatformInfoType;
struct __anon_hyp_mutex_t;
struct hyp_smc_log_regs_s;
struct hyp_diag_log_s;
struct hyp_log_pos_s;
struct hyp_diag_boot_info_s;
struct __anon_sdi_cpu64_ctxt_regs_type;
struct __anon_dump_table_type;
struct __anon_dump_entry_type;
struct __anon_dump_data_type;
struct __anon_sdi_cpu_ctx_type;
struct __va_list;
struct ctx_reg_s;
struct ctx_x18_x30_s;
struct ctx_x4_x17_s;
struct ctx_gpregs_t_s;
struct hyp_syscall_entry_s;
struct __anon_5e58;
struct tzbsp_syscall_entry_s;
struct tzbsp_smc_rsp_s;
struct smc_result_t_s;
struct hlos_boot_params_s;
struct __anon_hyp_dynamic_stack_usage_log_t;
struct __anon_hyp_tzComm_data_t;
struct __anon_hyp_smc_percore_t;
struct __anon_hyp_smc_int_data_t;
struct __anon_hyp_EL1_SP_Info_t;
struct secure_adsp_table_entry_s;
struct local_hyp_table_entry_s;
struct hyp_memprot_dstVM_perm_info_s;
struct __anon_md_hyp_info_type;
struct __anon_md_global_toc_type;
struct __anon_md_ss_toc_type;
struct __anon_md_ss_region;
struct mem_heap_struct;
struct mem_block_header_struct;
union __anon_a93c;
struct _BIN;
struct _mem_heap_section;
struct mem_magic_number_struct_type;
struct teec_shm;
struct hyp_addr_range_info_s;
struct hyp_msg_tracker_s;
union __anon_c879;
struct teec_context;
struct hyp_memory_node_t;
struct __anon_IMG_ENTRY_PARAMS;
struct __anon_XSDT_ACPI_TABLE;
struct __anon_ACPI_HEADER;
struct __anon_IMG_MEMORY_DESCRIPTOR;
struct __anon_EFI_MEMORY_DESCRIPTOR;
struct __anon_SMC_PARAMETERS_MAP_MEMORY;
struct __anon_SMC_TABLE_HEADER;
struct __anon_SMC_MEMORY_MAPPING;
struct __anon_SMC_PARAMETERS_AUTHENTICATE;
struct __anon_SMC_PARAMETERS_LAUNCH;
struct __anon_SMC_PARAMETERS;
union __anon_e2f2;
struct __anon_SMC_PARAMETERS_CANCEL;
struct __anon_ACPI_SOCD_CSRT_TABLE;
struct __anon_RG_TIMER;
struct __anon_CSRT_RESOURCE_GROUP_HEADER;
struct __anon_RD_TIMER;
struct __anon_CSRT_RESOURCE_DESCRIPTOR_HEADER;
struct _ACPI_SOCDTABLE_SOCD;
struct _ACPI_RESOURCEDESCRIPTOR_RD;
struct __anon_XSDT_INFORMATION;
struct __anon_VMMapPermInfo_t;
struct __anon_mssecapp_auth_req_t;
struct __anon_mssecapp_auth_rsp_t;
union __anon_f731;
struct _ACPI_ACCESSCONTROLNODE;
struct _ACPI_ACENTRY;
struct _ACMemoryInfoType;
struct _ACEntryContext;
struct _AC_NODE_ENTRY_;
struct __anon_LPAE_map_attr_t;
union __anon_LPAE_lower_block_attr_t;
struct __anon_101e5;
struct __anon_10250;
union __anon_LPAE_upper_block_attr_t;
struct __anon_102b9;
struct __anon_102e8;
union __anon_LPAE_table_attr_t;
struct __anon_10333;
struct __anon_CMMU_context_t;
union __anon_TCR_t;
struct __anon_10e61;
struct __anon_10ef9;
struct __anon_LPAE_PT_attr_t;
struct __anon_LPAE_MMU_attr_t;
struct __anon_TranslationResult_t;
struct __anon_11ba9;
struct __anon_11c14;
struct __anon_11c96;
struct __anon_11cc5;
struct __anon_11d1b;
struct __anon_pt_context_t;
struct ipa_table_s;
struct __anon_14ab7;
struct __anon_14b22;
struct __anon_14b9d;
struct __anon_14bcc;
struct __anon_14c22;
struct __anon_hyp_dynamic_log;
union SMMU_HAL_SMRn_t;
struct __anon_14fcc;
union __anon_14fde;
struct __anon_14ff0;
struct __anon_15043;
union SMMU_HAL_S2CRn_t;
struct __anon_150bc;
struct SMMUDeviceConfigEntry_t;
struct SMMUBPAttrCtrlConfigEntry_t;
struct SMMUCtxBankConfigEntry_t;
union SMMU_HAL_Secure_IDR0_t;
struct __anon_15d3c;
union SMMU_HAL_Secure_IDR1_t;
struct __anon_15e3f;
union __anon_16bb6;
struct __anon_16ef2;
struct __anon_16ff8;
union __anon_1700a;
struct __anon_1701c;
struct __anon_1706f;
struct __anon_170c9;
struct PILSubsys_s;
struct PIL_s;
struct __anon_pil_state_vars_t;
struct __anon_PILSource;
struct ElfSource;
struct ElfFile;
struct __anon_region_t;
struct __anon_pil_env_state_t;
struct __anon_pil_cfg_t;
struct secboot_auth_info_type;
struct secboot_verified_info_type;
struct secboot_code_hash_info_type;
struct secboot_metadata_type;
struct _secboot_pbl_profile_marker;
struct __anon_pil_subsys_cfg_t;
struct __anon_pilsubsys_state_vars_t;
struct ElfSegment;
struct __anon_video_va_range_t;
struct __anon_video_seg_info_t;
struct __anon_XSDT_TABLE;
struct __anon_ACPI_HEADER_INFO;
struct __anon_ACPI_TABLE_INFO;
union __anon_215a8;
struct __anon_ACDeviceInfo;
struct __anon_ACRegion;
struct __anon_QUPv3_se_resource_type;
struct __anon_QUPv3_common_resource_type;
struct _IORT;
struct _SMMUV2NODE_SMMU_APPS;
struct _INTERRUPT;
struct _SIDMAPPING;
struct _NAMEDNODE_SDC2;
struct _NAMEDNODE_SDC4;
struct _NAMEDNODE_UFS;
struct _NAMEDNODE_PCI0;
struct _NAMEDNODE_PCI1;
struct _NAMEDNODE_USB3_0;
struct _NAMEDNODE_USB3_1;
struct _NAMEDNODE_MDP;
struct _NAMEDNODE_QGP0;
struct _NAMEDNODE_QGP1;
struct _ACRulesInfo;
struct __anon_ACDestinationInfo;
struct __anon_PILSourceNS;
struct PILMemProtector_s;
struct __anon_spinlock_t;
struct __anon_BBuf;
struct DALInterface;
struct DALClientCtxt;
struct DALDevCtxt;
struct DALDrvCtxt;
struct DALDrvVtbl;
struct DALPropsDir;
union __anon_2e7a1;
struct __anon_DEVCFG_PLATFORM_INFO;
struct __anon_2fade;
union SMMU_HAL_CBn_SCTLR_t;
struct __anon_34dbf;
union __anon_34dd1;
struct __anon_34de3;
struct __anon_34f66;
union SMMU_HAL_CBARn_t;
struct __anon_350d3;
union __anon_350e5;
struct __anon_350f7;
struct __anon_351aa;
struct __anon_3521d;
union SMMU_HAL_CBA2Rn_t;
struct __anon_352ba;
struct __anon_35325;
union SMMU_HAL_AS2CRn_t;
struct __anon_35430;
struct __anon_354e6;
union __anon_354f8;
struct __anon_3550a;
struct __anon_3555d;
struct __anon_355bc;
union SMMU_HAL_IDR2_t;
struct __anon_356c4;
union SMMU_HAL_CR0_t;
struct __anon_357bf;
union SMMU_HAL_ACR_t;
struct __anon_3595a;
union SMMU_HAL_CR2_t;
struct __anon_35a25;
union SMMU_HAL_SCR1_t;
struct __anon_35a80;
struct SMMU_HAL_GFSR_t;
union SMMU_HAL_CBn_FSR_t;
struct __anon_35b63;
union SMMU_HAL_CBn_TTBCR_t;
struct __anon_35c5b;
union __anon_35c6d;
struct __anon_35c7f;
union __anon_35c91;
struct __anon_35ca3;
struct __anon_35d46;
union __anon_35d58;
struct __anon_35d6a;
struct __anon_35e8d;
struct __anon_35f24;
union __anon_35f36;
struct __anon_35f48;
struct __anon_3603b;
union SMMU_HAL_CBn_TCR2_t;
struct __anon_360fa;
union SMMU_HAL_CBn_ACTLR_t;
struct __anon_361e5;
union SMMU_HAL_REG_DYNCLK_CTRL_t;
struct __anon_362cb;
union SMMU_HAL_MICRO_MMU_CTRL_t;
struct __anon_36346;
struct smmu_tlb_info_s;
struct SMMU_CBIntrInfo_t;
struct SMMU_GlbFaultMap_t;
struct SMMU_Clock_t;
struct tbu_tlb_info;
struct tcu_tlb_info;
struct aperture_reg_map_element;
struct __anon_3708c;
union __anon_37399;
struct __anon_3741d;
struct SMMU_MMUContext_t;
union __anon_soc_hw_version_type;
struct __anon_37dcd;
struct smmu_cb_info_s;
struct smmu_dev_cb_info_s;
struct smmu_cfg_s;
struct smmu_master_sid_info_e;
struct __anon_3876a;
struct __anon_38850;
union __anon_38862;
struct __anon_38874;
union __anon_38886;
struct __anon_38898;
struct __anon_3893b;
union __anon_3894d;
struct __anon_3895f;
struct __anon_38a82;
struct __anon_38b19;
union __anon_38b2b;
struct __anon_38b3d;
struct __anon_38c30;
struct __anon_38cea;
struct __anon_38dc0;
struct __anon_38ea6;
union __anon_38eb8;
struct __anon_38eca;
struct __anon_3904d;
struct __anon_391b5;
struct __anon_39865;
struct __anon_39e2e;
union __anon_39e40;
struct __anon_39e52;
struct __anon_39fd5;
struct SMMU_HYP_Virt_Op_t;
struct __anon_3a6c7;
union __anon_3a6d9;
struct __anon_3a6eb;
struct __anon_3a79e;
struct __anon_3a811;
struct __anon_3a8b4;
struct __anon_3a9ba;
union __anon_3a9cc;
struct __anon_3a9de;
struct __anon_3aa31;
struct __anon_3aa86;
struct __anon_3ac44;
struct __anon_3ae3a;
struct __anon_3afa7;
struct __anon_3bfe2;
struct __anon_3c0e3;
union __anon_3c0f5;
struct __anon_3c107;
struct __anon_3c1ba;
struct __anon_3c22d;
struct __anon_3c8a9;
struct __anon_3d523;
union __anon_3d535;
struct __anon_3d547;
struct __anon_3d59a;
struct __anon_3d5f2;
union __anon_3d91d;
struct __anon_3d9b3;
struct __anon_3ddf8;
union __anon_3de0a;
struct __anon_3de1c;
struct __anon_3df9f;
struct __anon_3e107;
struct __anon_3e1ed;
struct __anon_3e253;
union __anon_3e265;
struct __anon_3e277;
struct __anon_3e32a;
struct __anon_3e39d;
struct __anon_3e439;
struct __anon_3e5cc;
struct __anon_3e6cf;
struct __anon_3e78a;
struct __anon_3e850;
struct __anon_3e8c9;
struct __anon_3f65f;
struct __anon_3f875;
union SMMU_HAL_LOCAL_HALT_CTRL_t;
struct __anon_3fc41;
struct SMMUConfig_t;
struct __anon_smem_info_type;
struct __anon_smem_funcs_type;
struct __anon_smem_alloc_params_type;
struct __anon_smem_static_allocs_type;
struct __anon_smem_heap_info_type;
struct __anon_smem_partition_info_type;
struct __anon_smem_partition_header_type;
struct __anon_smem_partition_debug_info_type;
struct __anon_smem_partition_allocation_header_type;
struct __anon_smem_toc_type;
struct __anon_smem_toc_entry_type;
struct __anon_smem_legacy_buf_data_type;
struct __anon_smem_legacy_info_type;
struct __anon_smem_legacy_allocation_table_type;
struct __anon_smem_targ_info_type;
struct __anon_pm_reg_data_type;
struct __anon_pm_spmi_rpu_type;
struct __anon_SpmiBusCfg_ChannelCfg;
struct __anon_SpmiBusCfg_RGConfig;
union __anon_44651;
struct __anon_pm_hyp_map_type;
struct __anon_SpmiDrv;
struct _SpmiBusIsrConfig;
struct __anon_SpmiBusDebugInfo;
struct __anon_BusDbgInfo;
struct __anon_BusErrDbgInfo;
struct __anon_PmicArbHwStatus;
struct __anon_IsrDbgInfo;
struct SpmiInfo;
struct __anon_SpmiDevInfo;
struct __anon_ChannelMapEntry;
struct SpmiDeviceGenerics;
struct __anon_SpmiToken;
struct __anon_SpmiBusCfg_InternalChnlCfg;
struct __anon_ChipInfoCtxtType;
struct __anon_DalPlatformInfoSMemType;
struct DalPlatformInfoSMemPMICType;
struct ClockDrvCtxt;
struct ClockTZBSP;
struct ClockRPMResource;
struct ClockGroup;
struct HAL_clk_ClockDescType;
struct __anon_HAL_clk_RegisterMaskType;
struct HAL_clk_PowerDomainDesc;
struct ClockVersionedGroup;
struct ClockICBRequest;
struct ClockVoltageRequest;
struct Clock;
struct ClockDomain;
struct HAL_clk_ClockDomainDescType;
struct __anon_ClockMuxConfigType;
struct __anon_HAL_clk_ClockMuxConfigType;
struct __anon_ClockHWVersionType;
struct __anon_4c533;
struct __anon_4c55c;
struct ClockSource;
struct __anon_HAL_clk_SourceDescType;
struct ClockPowerDomain;
struct __anon_rpmh_command_set_t;
struct __anon_rpmh_command_t;
struct ClockRegRegion;
struct __anon_4e929;
struct __anon_4e952;
struct __anon_50d47;
struct __anon_50d70;
struct PlatformInfoDrvCtxt;
struct __anon_PlatformInfoKVPSType;
struct __anon_PlatformInfoGlbCtxType;
struct _DALGLB_HEADER;
struct _DAL_LOCK;
struct __anon_ACLogHistory;
struct __anon_ACDestinationAttrType;
struct __anon_ACUnmapAttributesType;
struct ACTZSubsysChannel;
union __anon_53789;
struct _ACMemoryVmInfo;
struct __anon_ACAssignRulesLog;
struct __anon_ACRulesGroup;
struct __anon_ACApertureGroup;
struct __anon_ACVmidCfg;
struct __anon_ACSharedVMType;
struct __anon_ACDeviceMemoryInfo;
struct QList;
struct QNode;
struct ACLockedRegion;
union __anon_5baad;
struct __anon_Elf64_Phdr;
struct __anon_Elf32_Phdr;
struct __anon_Elf64_Rel;
struct __anon_Elf64_Rela;
struct __anon_Elf32_Rel;
struct __anon_Elf32_Rela;
struct __anon_Elf64_Sym;
struct __anon_Elf32_Sym;
struct ElfImage;
struct __anon_ElfRange;
struct __anon_ElfRelInfo;
struct __anon_Elf64_Dyn;
union __anon_5d82c;
struct __anon_Elf32_Dyn;
union __anon_5dbc1;
struct __anon_ElfMagic;
struct __anon_Elf64_Ehdr;
struct __anon_Elf32_Ehdr;
struct ElfSymbol;
struct __anon_QUPv3_se_current_assignments_type;
struct __anon_QUPv3_gpii_current_assignments_type;
struct __anon_QUPv3_se_security_permissions_type;
struct __anon_QUPv3_gpii_security_permissions_type;
struct __anon_QUPv3_private_resources;
union __anon_5f849;
union __anon_6047b;
struct DALEventObject;
struct _DALSYSEventObj;
struct DALSYSConfig;
struct DALRemoteVtbl;
struct DALSYSWorkLoopObj;
struct DALSYSEventObj;
struct DALSYSSyncObj;
struct __anon_bam_smmu_map_type;
struct __anon_bam_ac_map_type;
struct __anon_SpmiTargetConfig;
struct icb_client;
struct rpmh_client_t;

typedef unsigned int uint32;

typedef struct DALREG_DriverInfo DALREG_DriverInfo;

struct DALREG_DriverInfoList {
  uint32               dwLen;
  DALREG_DriverInfo    **pDriverInfo;
};

_Static_assert (sizeof (struct DALREG_DriverInfoList) == 0x10, "DALREG_DriverInfoList");

_Static_assert (__builtin_offsetof (struct DALREG_DriverInfoList, dwLen) == 0x0, "DALREG_DriverInfoList.dwLen");

_Static_assert (__builtin_offsetof (struct DALREG_DriverInfoList, pDriverInfo) == 0x8, "DALREG_DriverInfoList.pDriverInfo");

typedef int DALResult;

typedef uint32 DALDEVICEID;

typedef struct DalDeviceHandle DalDeviceHandle;

struct DALREG_DriverInfo {
  DALResult      (*pfnDALNewFunc)(
    const char *,
    DALDEVICEID,
    DalDeviceHandle **
    );
  uint32         dwNumDevices;
  DALDEVICEID    *pDeviceId;
};

_Static_assert (sizeof (struct DALREG_DriverInfo) == 0x18, "DALREG_DriverInfo");

_Static_assert (__builtin_offsetof (struct DALREG_DriverInfo, pfnDALNewFunc) == 0x0, "DALREG_DriverInfo.pfnDALNewFunc");

_Static_assert (__builtin_offsetof (struct DALREG_DriverInfo, dwNumDevices) == 0x8, "DALREG_DriverInfo.dwNumDevices");

_Static_assert (__builtin_offsetof (struct DALREG_DriverInfo, pDeviceId) == 0x10, "DALREG_DriverInfo.pDeviceId");

typedef struct DalInterface DalInterface;

struct DalDeviceHandle {
  uint32                dwDalHandleId;
  const DalInterface    *pVtbl;
  void                  *pClientCtxt;
};

_Static_assert (sizeof (struct DalDeviceHandle) == 0x18, "DalDeviceHandle");

_Static_assert (__builtin_offsetof (struct DalDeviceHandle, dwDalHandleId) == 0x0, "DalDeviceHandle.dwDalHandleId");

_Static_assert (__builtin_offsetof (struct DalDeviceHandle, pVtbl) == 0x8, "DalDeviceHandle.pVtbl");

_Static_assert (__builtin_offsetof (struct DalDeviceHandle, pClientCtxt) == 0x10, "DalDeviceHandle.pClientCtxt");

typedef struct DalDeviceInfo DalDeviceInfo;

typedef uint32 DalPowerCmd;

typedef uint32 DalPowerDomain;

typedef uint32 DalSysReq;

struct DalDevice {
  DALResult    (*Attach)(
    const char *,
    DALDEVICEID,
    DalDeviceHandle **
    );
  uint32       (*Detach)(
    DalDeviceHandle *
    );
  DALResult    (*Init)(
    DalDeviceHandle *
    );
  DALResult    (*DeInit)(
    DalDeviceHandle *
    );
  DALResult    (*Open)(
    DalDeviceHandle *,
    uint32
    );
  DALResult    (*Close)(
    DalDeviceHandle *
    );
  DALResult    (*Info)(
    DalDeviceHandle *,
    DalDeviceInfo *,
    uint32
    );
  DALResult    (*PowerEvent)(
    DalDeviceHandle *,
    DalPowerCmd,
    DalPowerDomain
    );
  DALResult    (*SysRequest)(
    DalDeviceHandle *,
    DalSysReq,
    const void *,
    uint32,
    void *,
    uint32,
    uint32 *
    );
};

_Static_assert (sizeof (struct DalDevice) == 0x48, "DalDevice");

_Static_assert (__builtin_offsetof (struct DalDevice, Attach) == 0x0, "DalDevice.Attach");

_Static_assert (__builtin_offsetof (struct DalDevice, Detach) == 0x8, "DalDevice.Detach");

_Static_assert (__builtin_offsetof (struct DalDevice, Init) == 0x10, "DalDevice.Init");

_Static_assert (__builtin_offsetof (struct DalDevice, DeInit) == 0x18, "DalDevice.DeInit");

_Static_assert (__builtin_offsetof (struct DalDevice, Open) == 0x20, "DalDevice.Open");

_Static_assert (__builtin_offsetof (struct DalDevice, Close) == 0x28, "DalDevice.Close");

_Static_assert (__builtin_offsetof (struct DalDevice, Info) == 0x30, "DalDevice.Info");

_Static_assert (__builtin_offsetof (struct DalDevice, PowerEvent) == 0x38, "DalDevice.PowerEvent");

_Static_assert (__builtin_offsetof (struct DalDevice, SysRequest) == 0x40, "DalDevice.SysRequest");

struct DalInterface {
  struct DalDevice    DalDevice;
};

_Static_assert (sizeof (struct DalInterface) == 0x48, "DalInterface");

_Static_assert (__builtin_offsetof (struct DalInterface, DalDevice) == 0x0, "DalInterface.DalDevice");

struct DalDeviceInfo {
  uint32    sizeOfActual;
  uint32    Version;
  char      Name[32];
};

_Static_assert (sizeof (struct DalDeviceInfo) == 0x28, "DalDeviceInfo");

_Static_assert (__builtin_offsetof (struct DalDeviceInfo, sizeOfActual) == 0x0, "DalDeviceInfo.sizeOfActual");

_Static_assert (__builtin_offsetof (struct DalDeviceInfo, Version) == 0x4, "DalDeviceInfo.Version");

_Static_assert (__builtin_offsetof (struct DalDeviceInfo, Name) == 0x8, "DalDeviceInfo.Name");

typedef unsigned char byte;

typedef struct StringDevice StringDevice;

struct DALProps {
  const byte            *pDALPROP_PropBin;
  const void            **pDALPROP_StructPtrs;
  const uint32          dwDeviceSize;
  const StringDevice    *pDevices;
};

_Static_assert (sizeof (struct DALProps) == 0x20, "DALProps");

_Static_assert (__builtin_offsetof (struct DALProps, pDALPROP_PropBin) == 0x0, "DALProps.pDALPROP_PropBin");

_Static_assert (__builtin_offsetof (struct DALProps, pDALPROP_StructPtrs) == 0x8, "DALProps.pDALPROP_StructPtrs");

_Static_assert (__builtin_offsetof (struct DALProps, dwDeviceSize) == 0x10, "DALProps.dwDeviceSize");

_Static_assert (__builtin_offsetof (struct DALProps, pDevices) == 0x18, "DALProps.pDevices");

struct StringDevice {
  const char           *pszName;
  uint32               dwHash;
  uint32               dwOffset;
  DALREG_DriverInfo    *pFunctionName;
  uint32               dwNumCollision;
  const uint32         *pdwCollisions;
};

_Static_assert (sizeof (struct StringDevice) == 0x28, "StringDevice");

_Static_assert (__builtin_offsetof (struct StringDevice, pszName) == 0x0, "StringDevice.pszName");

_Static_assert (__builtin_offsetof (struct StringDevice, dwHash) == 0x8, "StringDevice.dwHash");

_Static_assert (__builtin_offsetof (struct StringDevice, dwOffset) == 0xc, "StringDevice.dwOffset");

_Static_assert (__builtin_offsetof (struct StringDevice, pFunctionName) == 0x10, "StringDevice.pFunctionName");

_Static_assert (__builtin_offsetof (struct StringDevice, dwNumCollision) == 0x18, "StringDevice.dwNumCollision");

_Static_assert (__builtin_offsetof (struct StringDevice, pdwCollisions) == 0x20, "StringDevice.pdwCollisions");

typedef unsigned int uint32_t;

struct DALSYSPropStructTblType {
  uint32        dwSize;
  const void    *pStruct;
};

_Static_assert (sizeof (struct DALSYSPropStructTblType) == 0x10, "DALSYSPropStructTblType");

_Static_assert (__builtin_offsetof (struct DALSYSPropStructTblType, dwSize) == 0x0, "DALSYSPropStructTblType.dwSize");

_Static_assert (__builtin_offsetof (struct DALSYSPropStructTblType, pStruct) == 0x8, "DALSYSPropStructTblType.pStruct");

typedef uint32 SMMUAddr_t;

struct SMMUImplDef1ConfigEntry_t {
  SMMUAddr_t    uBaseVirtAddr;
  uint32        uNumFlows;
  uint32        uNumNestedPrefetchEnables;
  uint32        uNumOTReservations;
  uint32        uNumHTWCtrls;
  uint32        uMicroMMUCtrl;
  uint32        uHTWAReqCtrl;
  uint32        uHUMCfg;
  uint32        uFilterCfg;
  uint32        uTLBIFilterCfg;
  uint32        uTC1SPTLBLowerPtrs_0;
  uint32        uaTC1SPTLBLowerPtrsn[15];
  uint32        uTC1BPTLBLowerPtrs_0;
  uint32        uaTC1BPTLBLowerPtrsn[15];
  uint32        uTC1BTLBLowerPtrs_0;
  uint32        uaTC1BTLBLowerPtrsn[15];
  uint32        uTC1L0BFBLowerPtrs_0;
  uint32        uaTC1L0BFBLowerPtrsn[15];
  uint32        uTC1GBBFBLowerPtrs_0;
  uint32        uaTC1GBBFBLowerPtrsn[15];
  uint32        uTC1MBBFBLowerPtrs_0;
  uint32        uaTC1MBBFBLowerPtrsn[15];
  uint32        uTC1KBBFBLowerPtrs_0;
  uint32        uaTC1KBBFBLowerPtrsn[15];
  uint32        uTC1SPTLBSRAMBaseAddr0;
  uint32        uTC1BPTLBSRAMBaseAddr0;
  uint32        uTC1BTLBSRAMBaseAddr0;
  uint32        uTC1GBBFBSRAMBaseAddr0;
  uint32        uTC1MBBFBSRAMBaseAddr0;
  uint32        uTC1KBBFBSRAMBaseAddr0;
  uint32        uTC1BTLBWidth0;
  uint32        uTC1MBBFBWidth0;
  uint32        uTC1KBBFBWidth0;
  uint32        uTC2GBBFBLowerPtrs_0;
  uint32        uaTC2GBBFBLowerPtrsn[15];
  uint32        uNumSS2TBn;
  uint32        uaSS2TBn[128];
  uint32        uNestedPrefetchEnablen[4];
  uint32        uNestedPrefetchCtrl;
  uint32        uSlotManagerDemandReqCtrl;
  uint32        uSlotManagerNestedReqCtrl;
  uint32        uRegSMMUClkCtrl;
  uint32        uTLBISCtrl;
  uint32        uQOSARBCtrl;
  uint32        uQOSARBFBCtrl;
  uint32        uQOSTransSchedulerReservation;
  uint32        uQOSMSDemandHTWReservation;
  uint32        uQOSMSPrefetchHTWReservation;
  uint32        uOTReservationn[2];
  uint32        uPLVLCtrl0;
  uint32        uPLVLCtrl1;
  uint32        PLVLHTWCtrln[2];
};

_Static_assert (sizeof (struct SMMUImplDef1ConfigEntry_t) == 0x4a0, "SMMUImplDef1ConfigEntry_t");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uBaseVirtAddr) == 0x0, "SMMUImplDef1ConfigEntry_t.uBaseVirtAddr");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uNumFlows) == 0x4, "SMMUImplDef1ConfigEntry_t.uNumFlows");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uNumNestedPrefetchEnables) == 0x8, "SMMUImplDef1ConfigEntry_t.uNumNestedPrefetchEnables");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uNumOTReservations) == 0xc, "SMMUImplDef1ConfigEntry_t.uNumOTReservations");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uNumHTWCtrls) == 0x10, "SMMUImplDef1ConfigEntry_t.uNumHTWCtrls");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uMicroMMUCtrl) == 0x14, "SMMUImplDef1ConfigEntry_t.uMicroMMUCtrl");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uHTWAReqCtrl) == 0x18, "SMMUImplDef1ConfigEntry_t.uHTWAReqCtrl");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uHUMCfg) == 0x1c, "SMMUImplDef1ConfigEntry_t.uHUMCfg");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uFilterCfg) == 0x20, "SMMUImplDef1ConfigEntry_t.uFilterCfg");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTLBIFilterCfg) == 0x24, "SMMUImplDef1ConfigEntry_t.uTLBIFilterCfg");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1SPTLBLowerPtrs_0) == 0x28, "SMMUImplDef1ConfigEntry_t.uTC1SPTLBLowerPtrs_0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uaTC1SPTLBLowerPtrsn) == 0x2c, "SMMUImplDef1ConfigEntry_t.uaTC1SPTLBLowerPtrsn");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1BPTLBLowerPtrs_0) == 0x68, "SMMUImplDef1ConfigEntry_t.uTC1BPTLBLowerPtrs_0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uaTC1BPTLBLowerPtrsn) == 0x6c, "SMMUImplDef1ConfigEntry_t.uaTC1BPTLBLowerPtrsn");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1BTLBLowerPtrs_0) == 0xa8, "SMMUImplDef1ConfigEntry_t.uTC1BTLBLowerPtrs_0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uaTC1BTLBLowerPtrsn) == 0xac, "SMMUImplDef1ConfigEntry_t.uaTC1BTLBLowerPtrsn");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1L0BFBLowerPtrs_0) == 0xe8, "SMMUImplDef1ConfigEntry_t.uTC1L0BFBLowerPtrs_0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uaTC1L0BFBLowerPtrsn) == 0xec, "SMMUImplDef1ConfigEntry_t.uaTC1L0BFBLowerPtrsn");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1GBBFBLowerPtrs_0) == 0x128, "SMMUImplDef1ConfigEntry_t.uTC1GBBFBLowerPtrs_0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uaTC1GBBFBLowerPtrsn) == 0x12c, "SMMUImplDef1ConfigEntry_t.uaTC1GBBFBLowerPtrsn");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1MBBFBLowerPtrs_0) == 0x168, "SMMUImplDef1ConfigEntry_t.uTC1MBBFBLowerPtrs_0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uaTC1MBBFBLowerPtrsn) == 0x16c, "SMMUImplDef1ConfigEntry_t.uaTC1MBBFBLowerPtrsn");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1KBBFBLowerPtrs_0) == 0x1a8, "SMMUImplDef1ConfigEntry_t.uTC1KBBFBLowerPtrs_0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uaTC1KBBFBLowerPtrsn) == 0x1ac, "SMMUImplDef1ConfigEntry_t.uaTC1KBBFBLowerPtrsn");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1SPTLBSRAMBaseAddr0) == 0x1e8, "SMMUImplDef1ConfigEntry_t.uTC1SPTLBSRAMBaseAddr0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1BPTLBSRAMBaseAddr0) == 0x1ec, "SMMUImplDef1ConfigEntry_t.uTC1BPTLBSRAMBaseAddr0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1BTLBSRAMBaseAddr0) == 0x1f0, "SMMUImplDef1ConfigEntry_t.uTC1BTLBSRAMBaseAddr0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1GBBFBSRAMBaseAddr0) == 0x1f4, "SMMUImplDef1ConfigEntry_t.uTC1GBBFBSRAMBaseAddr0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1MBBFBSRAMBaseAddr0) == 0x1f8, "SMMUImplDef1ConfigEntry_t.uTC1MBBFBSRAMBaseAddr0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1KBBFBSRAMBaseAddr0) == 0x1fc, "SMMUImplDef1ConfigEntry_t.uTC1KBBFBSRAMBaseAddr0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1BTLBWidth0) == 0x200, "SMMUImplDef1ConfigEntry_t.uTC1BTLBWidth0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1MBBFBWidth0) == 0x204, "SMMUImplDef1ConfigEntry_t.uTC1MBBFBWidth0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC1KBBFBWidth0) == 0x208, "SMMUImplDef1ConfigEntry_t.uTC1KBBFBWidth0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTC2GBBFBLowerPtrs_0) == 0x20c, "SMMUImplDef1ConfigEntry_t.uTC2GBBFBLowerPtrs_0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uaTC2GBBFBLowerPtrsn) == 0x210, "SMMUImplDef1ConfigEntry_t.uaTC2GBBFBLowerPtrsn");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uNumSS2TBn) == 0x24c, "SMMUImplDef1ConfigEntry_t.uNumSS2TBn");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uaSS2TBn) == 0x250, "SMMUImplDef1ConfigEntry_t.uaSS2TBn");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uNestedPrefetchEnablen) == 0x450, "SMMUImplDef1ConfigEntry_t.uNestedPrefetchEnablen");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uNestedPrefetchCtrl) == 0x460, "SMMUImplDef1ConfigEntry_t.uNestedPrefetchCtrl");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uSlotManagerDemandReqCtrl) == 0x464, "SMMUImplDef1ConfigEntry_t.uSlotManagerDemandReqCtrl");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uSlotManagerNestedReqCtrl) == 0x468, "SMMUImplDef1ConfigEntry_t.uSlotManagerNestedReqCtrl");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uRegSMMUClkCtrl) == 0x46c, "SMMUImplDef1ConfigEntry_t.uRegSMMUClkCtrl");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uTLBISCtrl) == 0x470, "SMMUImplDef1ConfigEntry_t.uTLBISCtrl");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uQOSARBCtrl) == 0x474, "SMMUImplDef1ConfigEntry_t.uQOSARBCtrl");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uQOSARBFBCtrl) == 0x478, "SMMUImplDef1ConfigEntry_t.uQOSARBFBCtrl");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uQOSTransSchedulerReservation) == 0x47c, "SMMUImplDef1ConfigEntry_t.uQOSTransSchedulerReservation");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uQOSMSDemandHTWReservation) == 0x480, "SMMUImplDef1ConfigEntry_t.uQOSMSDemandHTWReservation");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uQOSMSPrefetchHTWReservation) == 0x484, "SMMUImplDef1ConfigEntry_t.uQOSMSPrefetchHTWReservation");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uOTReservationn) == 0x488, "SMMUImplDef1ConfigEntry_t.uOTReservationn");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uPLVLCtrl0) == 0x490, "SMMUImplDef1ConfigEntry_t.uPLVLCtrl0");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, uPLVLCtrl1) == 0x494, "SMMUImplDef1ConfigEntry_t.uPLVLCtrl1");

_Static_assert (__builtin_offsetof (struct SMMUImplDef1ConfigEntry_t, PLVLHTWCtrln) == 0x498, "SMMUImplDef1ConfigEntry_t.PLVLHTWCtrln");

typedef struct DALProps DALProps;

typedef struct __anon_DEVCFG_PLATFORM_SEG_INFO DEVCFG_PLATFORM_SEG_INFO;

struct __anon_DEVCFG_TARGET_INFO {
  uint32                      tcsr_soc_info;
  DALProps                    *plinker_soc_seg_sym;
  DEVCFG_PLATFORM_SEG_INFO    *platform_info;
  uint32                      num_platform_type;
};

_Static_assert (sizeof (struct __anon_DEVCFG_TARGET_INFO) == 0x20, "__anon_DEVCFG_TARGET_INFO");

_Static_assert (__builtin_offsetof (struct __anon_DEVCFG_TARGET_INFO, tcsr_soc_info) == 0x0, "__anon_DEVCFG_TARGET_INFO.tcsr_soc_info");

_Static_assert (__builtin_offsetof (struct __anon_DEVCFG_TARGET_INFO, plinker_soc_seg_sym) == 0x8, "__anon_DEVCFG_TARGET_INFO.plinker_soc_seg_sym");

_Static_assert (__builtin_offsetof (struct __anon_DEVCFG_TARGET_INFO, platform_info) == 0x10, "__anon_DEVCFG_TARGET_INFO.platform_info");

_Static_assert (__builtin_offsetof (struct __anon_DEVCFG_TARGET_INFO, num_platform_type) == 0x18, "__anon_DEVCFG_TARGET_INFO.num_platform_type");

enum __anon_DalPlatformInfoPlatformType {
  DALPLATFORMINFO_TYPE_UNKNOWN     = 0,
  DALPLATFORMINFO_TYPE_SURF        = 1,
  DALPLATFORMINFO_TYPE_FFA         = 2,
  DALPLATFORMINFO_TYPE_FLUID       = 3,
  DALPLATFORMINFO_TYPE_FUSION      = 4,
  DALPLATFORMINFO_TYPE_OEM         = 5,
  DALPLATFORMINFO_TYPE_QT          = 6,
  DALPLATFORMINFO_TYPE_CDP         = 1,
  DALPLATFORMINFO_TYPE_MTP         = 8,
  DALPLATFORMINFO_TYPE_MTP_MDM     = 8,
  DALPLATFORMINFO_TYPE_MTP_MSM     = 8,
  DALPLATFORMINFO_TYPE_LIQUID      = 9,
  DALPLATFORMINFO_TYPE_DRAGONBOARD = 10,
  DALPLATFORMINFO_TYPE_QRD         = 11,
  DALPLATFORMINFO_TYPE_EVB         = 12,
  DALPLATFORMINFO_TYPE_HRD         = 13,
  DALPLATFORMINFO_TYPE_DTV         = 14,
  DALPLATFORMINFO_TYPE_RUMI        = 15,
  DALPLATFORMINFO_TYPE_VIRTIO      = 16,
  DALPLATFORMINFO_TYPE_GOBI        = 17,
  DALPLATFORMINFO_TYPE_CBH         = 18,
  DALPLATFORMINFO_TYPE_BTS         = 19,
  DALPLATFORMINFO_TYPE_XPM         = 20,
  DALPLATFORMINFO_TYPE_RCM         = 21,
  DALPLATFORMINFO_TYPE_DMA         = 22,
  DALPLATFORMINFO_TYPE_STP         = 23,
  DALPLATFORMINFO_TYPE_SBC         = 24,
  DALPLATFORMINFO_TYPE_ADP         = 25,
  DALPLATFORMINFO_TYPE_CHI         = 26,
  DALPLATFORMINFO_TYPE_SDP         = 27,
  DALPLATFORMINFO_TYPE_RRP         = 28,
  DALPLATFORMINFO_TYPE_CLS         = 29,
  DALPLATFORMINFO_TYPE_TTP         = 30,
  DALPLATFORMINFO_TYPE_HDK         = 31,
  DALPLATFORMINFO_TYPE_IOT         = 32,
  DALPLATFORMINFO_TYPE_ATP         = 33,
  DALPLATFORMINFO_TYPE_IDP         = 34,
  DALPLATFORMINFO_NUM_TYPES        = 35,
  DALPLATFORMINFO_TYPE_32BITS      = 2147483647,
};

typedef enum __anon_DalPlatformInfoPlatformType DalPlatformInfoPlatformType;

struct __anon_DEVCFG_PLATFORM_SEG_INFO {
  DalPlatformInfoPlatformType    platform_id;
  DALProps                       *plinker_platform_seg_sym;
};

_Static_assert (sizeof (struct __anon_DEVCFG_PLATFORM_SEG_INFO) == 0x10, "__anon_DEVCFG_PLATFORM_SEG_INFO");

_Static_assert (__builtin_offsetof (struct __anon_DEVCFG_PLATFORM_SEG_INFO, platform_id) == 0x0, "__anon_DEVCFG_PLATFORM_SEG_INFO.platform_id");

_Static_assert (__builtin_offsetof (struct __anon_DEVCFG_PLATFORM_SEG_INFO, plinker_platform_seg_sym) == 0x8, "__anon_DEVCFG_PLATFORM_SEG_INFO.plinker_platform_seg_sym");

typedef long long unsigned int uint64;

typedef unsigned char boolean;

enum __anon_AC_ERROR_CODE {
 #if QHYP_SDM855
  AC_SUCCESS                                     = 0,
  AC_FAILURE                                     = 1,
  AC_ERR_VM_CREATE_FAIL                          = 2,
  AC_ERR_VM_MAP_FAIL1                            = 3,
  AC_ERR_RAM_PARTITION_TABLE                     = 4,
  AC_ERR_VM_MAP_FAIL2                            = 5,
  AC_ERR_VM_UNMAP_FAIL1                          = 6,
  AC_ERR_VM_MAP_FAIL3                            = 7,
  AC_ERR_VM_UNMAP_FAIL2                          = 8,
  AC_ERR_TRANSLATION_SET1                        = 9,
  AC_ERR_TRANSLATION_SET2                        = 10,
  AC_ERR_TRANSLATION_SET3                        = 11,
  AC_ERR_VALIDATION_FAIL1                        = 12,
  AC_ERR_INCORRECT_VM                            = 13,
  AC_ERR_IO_ADDRESS_MISMATCH                     = 14,
  AC_ERR_SHARED_MEMORY_SINGLE_SOURCE             = 15,
  AC_ERR_SHARED_MEMORY_SOURCE_MISMATCH           = 16,
  AC_ERR_NOT_SHARED_MEMORY_MULTIPLE_SOURCE_GIVEN = 17,
  AC_ERR_MAPPING_TYPE_NOT_SUPPORTED              = 18,
  AC_ERR_MAPPING_NOT_FOUND                       = 19,
  AC_ERR_REMOVE_MEMORY_FROM_LIST_FAIL            = 20,
  AC_ERR_CLEAR_MEMORY_FAIL                       = 21,
  AC_ERR_IS_DEVICE_MEMORY                        = 22,
  AC_ERR_VMISMAPPED_FAILED                       = 23,
  AC_ERR_UNCACHED_ALLOC_FAILED                   = 24,
  AC_ERR_MEMORY_NOT_OWNED_BY_SOURCE_VM           = 25,
  AC_ERR_TZ_ASSIGN_SMC_FAILED                    = 26,
  AC_ERR_VM_UNMAP_FAIL3                          = 27,
  AC_ERR_VM_MAP_FAIL4                            = 28,
  AC_ERR_MALLOC_FAILED                           = 29,
  AC_ERR_MEMORY_IN_OWNED_BY_TZ                   = 30,
  AC_ERR_MEMORY_IN_USE_BY_TZ                     = 31,
  AC_ERR_XPU_TYPE_NOT_SUPPORTED                  = 32,
  AC_ERR_XPU_REMOVE_MAPPING_FAILED               = 33,
  AC_ERR_XPU_ADD_MAPPING_FAILED                  = 34,
  AC_ERR_MEMORY_NOT_FOUND_IN_LIST                = 35,
  AC_ERR_MEMORY_ALREADY_IN_LIST                  = 36,
  AC_ERR_ADD_MEMORY_FROM_LIST_FAIL               = 37,
  AC_ERR_SIZE_GREATER_THAN_32BITS                = 38,
  AC_ERR_INVALID_INDEX                           = 39,
  AC_ERR_UPDATING_RAM_PARTITION_TABLE            = 40,
  AC_ERR_NOT_4K_ALIGNED                          = 41,
  AC_ERR_MEMORY_NOT_IN_LIST                      = 42,
  AC_ERR_NOT_DDR_MEMORY                          = 43,
  AC_ERR_IPA_OVERFLOW                            = 44,
  AC_ERR_SRC_SIZE_ZERO                           = 45,
  AC_ERR_SRC_LIST_NULL                           = 46,
  AC_ERR_DST_SIZE_ZERO                           = 47,
  AC_ERR_DST_LIST_NULL                           = 48,
  AC_ERR_SID2VM_SMMU_API_FAILED                  = 49,
  AC_ERR_SID_VALIDATION_FAIL                     = 50,
  AC_ERR_UNABLE_TO_XPU_LOCK                      = 51,
  AC_ERR_STRUCT_SIZE_LESS_THAN_EXPECTED          = 52,
  AC_ERR_INVALID_POINTER                         = 53,
  AC_ERR_IPA_LIST_NULL                           = 54,
  AC_ERR_IPA_LIST_SIZE_ZER0                      = 55,
  AC_ERR_MMU_ADD_MAPPING_FAILED                  = 56,
  AC_ERR_MMU_REMOVE_MAPPING_FAILED               = 57,
  AC_ERR_INVALID_PERM_TYPE                       = 58,
  AC_ERR_MPU_LOCK_MEMORY_FAILED                  = 59,
  AC_ERR_MPU_UNLOCK_MEMORY_FAILED                = 60,
  AC_ERR_MPU_UPDATE_LOCKED_MEMORY_FAILED         = 61,
  AC_ERR_USECASE_NOT_SUPPORTED                   = 62,
  AC_ERR_SRC_VM_TZ_INVALID                       = 63,
  AC_ERR_NULL_POINTER                            = 64,
  AC_ERR_TZ_IO_ASSIGN_SMC_FAILED                 = 65,
  AC_ERR_NOT_DEVICE_MEMORY                       = 66,
  AC_ERR_SMMU_CFG_TYPE_INVALID                   = 67,
  AC_ERR_INCORRECT_PERM                          = 68,
  AC_ERR_MEMORY_IS_SHARED                        = 69,
  AC_ERR_CANNOT_CHANGE_HLOS_RO_MEMORY            = 70,
  AC_ERR_UNABLE_TO_XPU_UNLOCK                    = 71,
  AC_ERR_ADD_CLEAR_REGION_FAILED                 = 72,
  AC_ERR_REMOVE_CLEAR_REGION_FAILED              = 73,
  AC_ERR_OVERLAPPING_MEMORY                      = 74,
  AC_ERR_DEVICE_RANGE_CHECK_OVERFLOW             = 75,
  AC_ERR_ITS_A_SECURE_DEVICE                     = 76,
  AC_ERR_NOT_IN_WHITELIST                        = 77,
  AC_ERR_API_FAILED                              = 78,
  AC_ERR_SRC_NUM_INVALID                         = 79,
  AC_ERR_NUM_MAPPING_OVERFLOW                    = 80,
  AC_ERR_DST_NUM_INVALID                         = 81,
  AC_ERR_INCORRECT_DEVICE                        = 82,
  AC_ERR_DEVICE_NOT_FOUND                        = 83,
  AC_ERR_XPU_PARTIAL_MAPPING_NOT_ALLOWED         = 84,
  AC_ERR_HASH_OVERFLOW                           = 85,
  AC_ERR_RULE_NOT_FOUND                          = 86,
  AC_ERR_TZ_SHM_CREATE_SMC_FAILED                = 87,
  AC_ERR_VM_SIZE_OVERFLOW                        = 88,
  AC_ERR_SHM_BRIDGE_NOT_FOUND                    = 89,
  AC_ERR_GETTING_RANDOM_NUMBER                   = 90,
  AC_ERR_CALLER_VM_ID_INCORRECT                  = 91,
  AC_ERR_SHM_RULE_NOT_FOUND                      = 92,
  AC_ERR_MUTEX_ACQUIRE_FAIL                      = 93,
  AC_ERR_MUTEX_RELEASE_FAIL                      = 94,
  AC_ERR_OUTPUT_ADDRESS_MISMATCH                 = 95,
  AC_ERR_DST_VM_TZ_INVALID                       = 96,
  AC_ERR_MPU_UPDATE_LOCK_MEMORY_FAILED           = 97,
  AC_ERR_DDR_MPU_STATIC_CFG_BLACKLIST_UPDATE     = 98,
  AC_ERR_OEM_REGION_CONFIG                       = 99,
  AC_ERR_IPA_LIST_OVERFLOW                       = 100,
  AC_ERR_SRC_LIST_OVERFLOW                       = 101,
  AC_ERR_DST_LIST_OVERFLOW                       = 102,
  AC_ERR_IPA_LIST_SIZE_INVALID                   = 103,
  AC_ERR_SRC_SIZE_INVALID                        = 104,
  AC_ERR_DST_SIZE_INVALID                        = 105,
  AC_ERR_ADDR_REGION_SIZE_ZERO                   = 106,
  AC_ERR_MEMORY_IS_LOCKED                        = 107,
  AC_ERR_VTOP_CONV_FAIL                          = 109,
  AC_ERR_LAST                                    = 110,
  AC_ERR_MAX                                     = 2147483647,
 #else
  AC_SUCCESS                                     = 0,
  AC_FAILURE                                     = 1,
  AC_ERR_VM_CREATE_FAIL                          = 2,
  AC_ERR_VM_MAP_FAIL1                            = 3,
  AC_ERR_RAM_PARTITION_TABLE                     = 4,
  AC_ERR_VM_MAP_FAIL2                            = 5,
  AC_ERR_VM_UNMAP_FAIL1                          = 6,
  AC_ERR_VM_MAP_FAIL3                            = 7,
  AC_ERR_VM_UNMAP_FAIL2                          = 8,
  AC_ERR_TRANSLATION_SET1                        = 9,
  AC_ERR_TRANSLATION_SET2                        = 10,
  AC_ERR_TRANSLATION_SET3                        = 11,
  AC_ERR_VALIDATION_FAIL1                        = 12,
  AC_ERR_INCORRECT_VM                            = 13,
  AC_ERR_IO_ADDRESS_MISMATCH                     = 14,
  AC_ERR_SHARED_MEMORY_SINGLE_SOURCE             = 15,
  AC_ERR_SHARED_MEMORY_SOURCE_MISMATCH           = 16,
  AC_ERR_NOT_SHARED_MEMORY_MULTIPLE_SOURCE_GIVEN = 17,
  AC_ERR_MAPPING_TYPE_NOT_SUPPORTED              = 18,
  AC_ERR_MAPPING_NOT_FOUND                       = 19,
  AC_ERR_REMOVE_MEMORY_FROM_LIST_FAIL            = 20,
  AC_ERR_CLEAR_MEMORY_FAIL                       = 21,
  AC_ERR_IS_DEVICE_MEMORY                        = 22,
  AC_ERR_VMISMAPPED_FAILED                       = 23,
  AC_ERR_UNCACHED_ALLOC_FAILED                   = 24,
  AC_ERR_MEMORY_NOT_OWNED_BY_SOURCE_VM           = 25,
  AC_ERR_TZ_ASSIGN_SMC_FAILED                    = 26,
  AC_ERR_VM_UNMAP_FAIL3                          = 27,
  AC_ERR_VM_MAP_FAIL4                            = 28,
  AC_ERR_MALLOC_FAILED                           = 29,
  AC_ERR_MEMORY_IN_OWNED_BY_TZ                   = 30,
  AC_ERR_MEMORY_IN_USE_BY_TZ                     = 31,
  AC_ERR_XPU_TYPE_NOT_SUPPORTED                  = 32,
  AC_ERR_XPU_REMOVE_MAPPING_FAILED               = 33,
  AC_ERR_XPU_ADD_MAPPING_FAILED                  = 34,
  AC_ERR_MEMORY_NOT_FOUND_IN_LIST                = 35,
  AC_ERR_MEMORY_ALREADY_IN_LIST                  = 36,
  AC_ERR_ADD_MEMORY_FROM_LIST_FAIL               = 37,
  AC_ERR_SIZE_GREATER_THAN_32BITS                = 38,
  AC_ERR_INVALID_INDEX                           = 39,
  AC_ERR_UPDATING_RAM_PARTITION_TABLE            = 40,
  AC_ERR_NOT_4K_ALIGNED                          = 41,
  AC_ERR_MEMORY_NOT_IN_LIST                      = 42,
  AC_ERR_NOT_DDR_MEMORY                          = 43,
  AC_ERR_IPA_OVERFLOW                            = 44,
  AC_ERR_SRC_SIZE_ZERO                           = 45,
  AC_ERR_SRC_LIST_NULL                           = 46,
  AC_ERR_DST_SIZE_ZERO                           = 47,
  AC_ERR_DST_LIST_NULL                           = 48,
  AC_ERR_SID2VM_SMMU_API_FAILED                  = 49,
  AC_ERR_SID_VALIDATION_FAIL                     = 50,
  AC_ERR_UNABLE_TO_XPU_LOCK                      = 51,
  AC_ERR_STRUCT_SIZE_LESS_THAN_EXPECTED          = 52,
  AC_ERR_INVALID_POINTER                         = 53,
  AC_ERR_IPA_LIST_NULL                           = 54,
  AC_ERR_IPA_LIST_SIZE_ZER0                      = 55,
  AC_ERR_MMU_ADD_MAPPING_FAILED                  = 56,
  AC_ERR_MMU_REMOVE_MAPPING_FAILED               = 57,
  AC_ERR_INVALID_PERM_TYPE                       = 58,
  AC_ERR_MPU_LOCK_MEMORY_FAILED                  = 59,
  AC_ERR_MPU_UNLOCK_MEMORY_FAILED                = 60,
  AC_ERR_MPU_UPDATE_LOCKED_MEMORY_FAILED         = 61,
  AC_ERR_USECASE_NOT_SUPPORTED                   = 62,
  AC_ERR_SRC_VM_TZ_INVALID                       = 63,
  AC_ERR_NULL_POINTER                            = 64,
  AC_ERR_TZ_IO_ASSIGN_SMC_FAILED                 = 65,
  AC_ERR_NOT_DEVICE_MEMORY                       = 66,
  AC_ERR_SMMU_CFG_TYPE_INVALID                   = 67,
  AC_ERR_INCORRECT_PERM                          = 68,
  AC_ERR_MEMORY_IS_SHARED                        = 69,
  AC_ERR_CANNOT_CHANGE_HLOS_RO_MEMORY            = 70,
  AC_ERR_UNABLE_TO_XPU_UNLOCK                    = 71,
  AC_ERR_ADD_CLEAR_REGION_FAILED                 = 72,
  AC_ERR_REMOVE_CLEAR_REGION_FAILED              = 73,
  AC_ERR_OVERLAPPING_MEMORY                      = 74,
  AC_ERR_DEVICE_RANGE_CHECK_OVERFLOW             = 75,
  AC_ERR_ITS_A_SECURE_DEVICE                     = 76,
  AC_ERR_NOT_IN_WHITELIST                        = 77,
  AC_ERR_API_FAILED                              = 78,
  AC_ERR_SRC_NUM_INVALID                         = 79,
  AC_ERR_NUM_MAPPING_OVERFLOW                    = 80,
  AC_ERR_DST_NUM_INVALID                         = 81,
  AC_ERR_INCORRECT_DEVICE                        = 82,
  AC_ERR_DEVICE_NOT_FOUND                        = 83,
  AC_ERR_XPU_PARTIAL_MAPPING_NOT_ALLOWED         = 84,
  AC_ERR_HASH_OVERFLOW                           = 85,
  AC_ERR_RULE_NOT_FOUND                          = 86,
  AC_ERR_TZ_SHM_CREATE_SMC_FAILED                = 87,
  AC_ERR_VM_SIZE_OVERFLOW                        = 88,
  AC_ERR_SHM_BRIDGE_NOT_FOUND                    = 89,
  AC_ERR_GETTING_RANDOM_NUMBER                   = 90,
  AC_ERR_CALLER_VM_ID_INCORRECT                  = 91,
  AC_ERR_SHM_RULE_NOT_FOUND                      = 92,
  AC_ERR_MUTEX_ACQUIRE_FAIL                      = 93,
  AC_ERR_MUTEX_RELEASE_FAIL                      = 94,
  AC_ERR_OUTPUT_ADDRESS_MISMATCH                 = 95,
  AC_ERR_DST_VM_TZ_INVALID                       = 96,
  AC_ERR_MPU_UPDATE_LOCK_MEMORY_FAILED           = 97,
  AC_ERR_DDR_MPU_STATIC_CFG_BLACKLIST_UPDATE     = 98,
  AC_ERR_OEM_REGION_CONFIG                       = 99,
  AC_ERR_IPA_LIST_OVERFLOW                       = 100,
  AC_ERR_SRC_LIST_OVERFLOW                       = 101,
  AC_ERR_DST_LIST_OVERFLOW                       = 102,
  AC_ERR_IPA_LIST_SIZE_INVALID                   = 103,
  AC_ERR_SRC_SIZE_INVALID                        = 104,
  AC_ERR_DST_SIZE_INVALID                        = 105,
  AC_ERR_ADDR_REGION_SIZE_ZERO                   = 106,
  AC_ERR_MEMORY_IS_LOCKED                        = 107,
  AC_ERR_NOT_HLOS_MEMORY                         = 108,
  AC_ERR_VTOP_CONV_FAIL                          = 109,
  AC_ERR_XPU_CLOCK_CONFIG_FAILED                 = 110,
  AC_ERR_LAST                                    = 111,
  AC_ERR_MAX                                     = 2147483647,
 #endif
};

typedef enum __anon_AC_ERROR_CODE AC_ERROR_CODE;

typedef struct __anon_IAccessControl_vmidPermission IAccessControl_vmidPermission;

typedef IAccessControl_vmidPermission ACVmidPermissionType;

typedef unsigned long long size_t;

typedef unsigned long long uint64_t;

#if QHYP_SDM855
struct qhee_FPT_v1_0 {
  AC_ERROR_CODE    (*hypx_lock_region_func)(
    const IAccessControl_vmidPermission *,
    size_t,
    uint64,
    uint64,
    uint32,
    uint64 *
    );
  AC_ERROR_CODE    (*hypx_unlock_region_func)(
    uint64 *
    );
  void             (*hypx_log_func)(
    const char *,
    ...
    );
  void             (*hypx_error_fatal_func)(
    void
    );
};

#else
struct qhee_FPT_v1_0 {
  int              (*hypx_el2_map_func)(
    uint64,
    uint64,
    boolean
    );
  AC_ERROR_CODE    (*hypx_lock_region_func)(
    const ACVmidPermissionType *,
    size_t,
    uint64_t,
    uint64_t,
    uint32_t,
    uint64_t *
    );
  AC_ERROR_CODE    (*hypx_unlock_region_func)(
    uint64_t
    );
  void             (*hypx_log_func)(
    const char *,
    ...
    );
  void             (*hypx_error_fatal_func)(
    void
    );
  unsigned int     (*hypx_get_secstate_func)(
    void
    );
};

#endif

#if QHYP_SDM855
_Static_assert (sizeof (struct qhee_FPT_v1_0) == 0x20, "qhee_FPT_v1_0");
#else
_Static_assert (sizeof (struct qhee_FPT_v1_0) == 0x30, "qhee_FPT_v1_0");
#endif

#if QHYP_SDM855
#else
_Static_assert (__builtin_offsetof (struct qhee_FPT_v1_0, hypx_el2_map_func) == 0x0, "qhee_FPT_v1_0.hypx_el2_map_func");
#endif

#if QHYP_SDM855
_Static_assert (__builtin_offsetof (struct qhee_FPT_v1_0, hypx_lock_region_func) == 0x0, "qhee_FPT_v1_0.hypx_lock_region_func");
#else
_Static_assert (__builtin_offsetof (struct qhee_FPT_v1_0, hypx_lock_region_func) == 0x8, "qhee_FPT_v1_0.hypx_lock_region_func");
#endif

#if QHYP_SDM855
_Static_assert (__builtin_offsetof (struct qhee_FPT_v1_0, hypx_unlock_region_func) == 0x8, "qhee_FPT_v1_0.hypx_unlock_region_func");
#else
_Static_assert (__builtin_offsetof (struct qhee_FPT_v1_0, hypx_unlock_region_func) == 0x10, "qhee_FPT_v1_0.hypx_unlock_region_func");
#endif

#if QHYP_SDM855
_Static_assert (__builtin_offsetof (struct qhee_FPT_v1_0, hypx_log_func) == 0x10, "qhee_FPT_v1_0.hypx_log_func");
#else
_Static_assert (__builtin_offsetof (struct qhee_FPT_v1_0, hypx_log_func) == 0x18, "qhee_FPT_v1_0.hypx_log_func");
#endif

#if QHYP_SDM855
_Static_assert (__builtin_offsetof (struct qhee_FPT_v1_0, hypx_error_fatal_func) == 0x18, "qhee_FPT_v1_0.hypx_error_fatal_func");
#else
_Static_assert (__builtin_offsetof (struct qhee_FPT_v1_0, hypx_error_fatal_func) == 0x20, "qhee_FPT_v1_0.hypx_error_fatal_func");
#endif

#if QHYP_SDM855
#else
_Static_assert (__builtin_offsetof (struct qhee_FPT_v1_0, hypx_get_secstate_func) == 0x28, "qhee_FPT_v1_0.hypx_get_secstate_func");
#endif

union __anon_qhee_fpt_t {
  struct qhee_FPT_v1_0    fpt_v1_0;
  void                    *raw[32];
};

_Static_assert (sizeof (union __anon_qhee_fpt_t) == 0x100, "__anon_qhee_fpt_t");

struct __anon_IAccessControl_vmidPermission {
  uint32_t    vmid;
  uint32_t    perm;
};

_Static_assert (sizeof (struct __anon_IAccessControl_vmidPermission) == 0x8, "__anon_IAccessControl_vmidPermission");

_Static_assert (__builtin_offsetof (struct __anon_IAccessControl_vmidPermission, vmid) == 0x0, "__anon_IAccessControl_vmidPermission.vmid");

_Static_assert (__builtin_offsetof (struct __anon_IAccessControl_vmidPermission, perm) == 0x4, "__anon_IAccessControl_vmidPermission.perm");

struct hypx_FPT_v1_0 {
 #if QHYP_SDM855
  uint64    (*hypx_smc_callback)(
    uint64,
    uint64,
    uint64,
    uint64,
    uint64,
    uint64,
    uint64
    );
 #else
  uint64    (*hypx_smc_callback)(
    uint64,
    uint64,
    uint64,
    uint64,
    uint64,
    uint64,
    uint64,
    uint64 *,
    uint64 *,
    uint64 *
    );
 #endif
  int    (*pil_bringup_callback)(
    uint64,
    uint64
    );
  int    (*pil_teardown_callback)(
    uint64,
    uint64
    );
  int    (*pil_set_state_callback)(
    uint32
    );
};

_Static_assert (sizeof (struct hypx_FPT_v1_0) == 0x20, "hypx_FPT_v1_0");

_Static_assert (__builtin_offsetof (struct hypx_FPT_v1_0, hypx_smc_callback) == 0x0, "hypx_FPT_v1_0.hypx_smc_callback");

_Static_assert (__builtin_offsetof (struct hypx_FPT_v1_0, pil_bringup_callback) == 0x8, "hypx_FPT_v1_0.pil_bringup_callback");

_Static_assert (__builtin_offsetof (struct hypx_FPT_v1_0, pil_teardown_callback) == 0x10, "hypx_FPT_v1_0.pil_teardown_callback");

_Static_assert (__builtin_offsetof (struct hypx_FPT_v1_0, pil_set_state_callback) == 0x18, "hypx_FPT_v1_0.pil_set_state_callback");

union __anon_hypx_fpt_t {
  struct hypx_FPT_v1_0    fpt_v1_0;
  void                    *raw[32];
};

_Static_assert (sizeof (union __anon_hypx_fpt_t) == 0x100, "__anon_hypx_fpt_t");

struct boot_dump_entry_type {
  uint64    region_source;
  uint64    region_destination;
  uint64    region_size;
};

_Static_assert (sizeof (struct boot_dump_entry_type) == 0x18, "boot_dump_entry_type");

_Static_assert (__builtin_offsetof (struct boot_dump_entry_type, region_source) == 0x0, "boot_dump_entry_type.region_source");

_Static_assert (__builtin_offsetof (struct boot_dump_entry_type, region_destination) == 0x8, "boot_dump_entry_type.region_destination");

_Static_assert (__builtin_offsetof (struct boot_dump_entry_type, region_size) == 0x10, "boot_dump_entry_type.region_size");

typedef struct boot_dump_entry_type boot_dump_entry_type;

struct qhee_dload_dump_region_info_type {
  uint32                  magic_num;
  uint32                  version_num;
  uint32                  num_of_entries;
  uint32                  reserved_1;
  boot_dump_entry_type    boot_dump_entry[10];
};

_Static_assert (sizeof (struct qhee_dload_dump_region_info_type) == 0x100, "qhee_dload_dump_region_info_type");

_Static_assert (__builtin_offsetof (struct qhee_dload_dump_region_info_type, magic_num) == 0x0, "qhee_dload_dump_region_info_type.magic_num");

_Static_assert (__builtin_offsetof (struct qhee_dload_dump_region_info_type, version_num) == 0x4, "qhee_dload_dump_region_info_type.version_num");

_Static_assert (__builtin_offsetof (struct qhee_dload_dump_region_info_type, num_of_entries) == 0x8, "qhee_dload_dump_region_info_type.num_of_entries");

_Static_assert (__builtin_offsetof (struct qhee_dload_dump_region_info_type, reserved_1) == 0xc, "qhee_dload_dump_region_info_type.reserved_1");

_Static_assert (__builtin_offsetof (struct qhee_dload_dump_region_info_type, boot_dump_entry) == 0x10, "qhee_dload_dump_region_info_type.boot_dump_entry");

union __anon_1f6a {
  byte          *pbVal;
  char          *pszVal;
  uint32        dwVal;
  uint32        *pdwVal;
  const void    *pStruct;
};

_Static_assert (sizeof (union __anon_1f6a) == 0x8, "__anon_1f6a");

struct DALSYSPropertyVar {
  uint32               dwType;
  uint32               dwLen;
  union __anon_1f6a    Val;
};

_Static_assert (sizeof (struct DALSYSPropertyVar) == 0x10, "DALSYSPropertyVar");

_Static_assert (__builtin_offsetof (struct DALSYSPropertyVar, dwType) == 0x0, "DALSYSPropertyVar.dwType");

_Static_assert (__builtin_offsetof (struct DALSYSPropertyVar, dwLen) == 0x4, "DALSYSPropertyVar.dwLen");

_Static_assert (__builtin_offsetof (struct DALSYSPropertyVar, Val) == 0x8, "DALSYSPropertyVar.Val");

struct ram_part_export_table_entry {
  uint64    address;
  uint64    length;
};

_Static_assert (sizeof (struct ram_part_export_table_entry) == 0x10, "ram_part_export_table_entry");

_Static_assert (__builtin_offsetof (struct ram_part_export_table_entry, address) == 0x0, "ram_part_export_table_entry.address");

_Static_assert (__builtin_offsetof (struct ram_part_export_table_entry, length) == 0x8, "ram_part_export_table_entry.length");

enum __anon_ACVirtualMachineId {
 #if QHYP_SDM855
  AC_VM_NONE              = 0,
  AC_VM_TZ                = 1,
  AC_VM_RPM               = 2,
  AC_VM_HLOS              = 3,
  AC_VM_HYP               = 4,
  AC_VM_SSC_Q6_ELF        = 5,
  AC_VM_ADSP_Q6_ELF       = 6,
  AC_VM_SSC_HLOS          = 7,
  AC_VM_CP_TOUCH          = 8,
  AC_VM_CP_BITSTREAM      = 9,
  AC_VM_CP_PIXEL          = 10,
  AC_VM_CP_NON_PIXEL      = 11,
  AC_VM_VIDEO_FW          = 12,
  AC_VM_CP_CAMERA         = 13,
  AC_VM_HLOS_UNMAPPED     = 14,
  AC_VM_MSS_MSA           = 15,
  AC_VM_MSS_NONMSA        = 16,
  AC_VM_CP_SECDISP        = 17,
  AC_VM_CP_APP            = 18,
  AC_VM_UNMAPPED          = 19,
  AC_VM_TZ_UNMAPPED       = 20,
  AC_VM_TZ_STATIC         = 21,
  AC_VM_LPASS             = 22,
  AC_VM_ALL               = 23,
  AC_VM_WLAN              = 24,
  AC_VM_WLAN_COPYENG      = 25,
  AC_VM_SPSS_SP           = 26,
  AC_VM_SPSS_NONSP        = 27,
  AC_VM_FUSION_MODEM      = 28,
  AC_VM_CP_CAMERA_PREVIEW = 29,
  AC_VM_CDSP_Q6_ELF       = 30,
  RESERVED2               = 31,
  AC_VM_CVP_FW            = 31,
  AC_VM_HLOS_GSI          = 32,
  AC_VM_ADSP_SHARED       = 33,
  AC_VM_SPSS_SP_SHARED    = 34,
  AC_VM_KERNEL_PROTECTION = 35,
  AC_VM_SPSS_HLOS_SHARED  = 36,
  AC_VM_ADSP_HEAP         = 37,
  AC_VM_SHARED_GPU_PIL    = 38,
  AC_VM_NPU_FW            = 40,
  AC_VM_CP_NPU            = 41,
  AC_VM_CP_CDSP           = 42,
  AC_VM_MSS_NAV           = 43,
  AC_VM_WLAN_DSP          = 44,
  AC_VM_GUEST_OS_MLVM     = 45,
  AC_VM_DSP_EXT           = 46,
  AC_VM_LAST              = 47,
  AC_VM_MAX               = 2147483647,
 #else
  AC_VM_NONE              = 0,
  AC_VM_TZ                = 1,
  AC_VM_RPM               = 2,
  AC_VM_HLOS              = 3,
  AC_VM_HYP               = 4,
  AC_VM_SSC_Q6_ELF        = 5,
  AC_VM_ADSP_Q6_ELF       = 6,
  AC_VM_SSC_HLOS          = 7,
  AC_VM_CP_TOUCH          = 8,
  AC_VM_CP_BITSTREAM      = 9,
  AC_VM_CP_PIXEL          = 10,
  AC_VM_CP_NON_PIXEL      = 11,
  AC_VM_VIDEO_FW          = 12,
  AC_VM_CP_CAMERA         = 13,
  AC_VM_HLOS_UNMAPPED     = 14,
  AC_VM_MSS_MSA           = 15,
  AC_VM_MSS_NONMSA        = 16,
  AC_VM_CP_SECDISP        = 17,
  AC_VM_CP_APP            = 18,
  AC_VM_UNMAPPED          = 19,
  AC_VM_TZ_UNMAPPED       = 20,
  AC_VM_TZ_STATIC         = 21,
  AC_VM_LPASS             = 22,
  AC_VM_ALL               = 23,
  AC_VM_WLAN              = 24,
  AC_VM_WLAN_COPYENG      = 25,
  AC_VM_SPSS_SP           = 26,
  AC_VM_SPSS_NONSP        = 27,
  AC_VM_FUSION_MODEM      = 28,
  AC_VM_CP_CAMERA_PREVIEW = 29,
  AC_VM_CDSP_Q6_ELF       = 30,
  RESERVED2               = 31,
  AC_VM_CVP_FW            = 31,
  AC_VM_HLOS_GSI          = 32,
  AC_VM_ADSP_SHARED       = 33,
  AC_VM_SPSS_SP_SHARED    = 34,
  AC_VM_KERNEL_PROTECTION = 35,
  AC_VM_SPSS_HLOS_SHARED  = 36,
  AC_VM_ADSP_HEAP         = 37,
  AC_VM_SHARED_GPU_PIL    = 38,
  AC_VM_NPU_FW            = 40,
  AC_VM_CP_NPU            = 41,
  AC_VM_CP_CDSP           = 42,
  AC_VM_MSS_NAV           = 43,
  AC_VM_WLAN_DSP          = 44,
  AC_VM_GUEST_OS_MLVM     = 45,
  AC_VM_DSP_EXT           = 46,
  AC_VM_AUDIO_MDF         = 47,
  AC_VM_LAST              = 48,
  AC_VM_MAX               = 2147483647,
 #endif
};

/* Highest VM id: the stock range checks are written against the last enumerator. */
#if QHYP_SDM855
#define AC_VM_HIGHEST  AC_VM_DSP_EXT
#else
#define AC_VM_HIGHEST  AC_VM_AUDIO_MDF
#endif

enum __anon_IxErrnoType {
  E_SUCCESS             = 0,
  E_FAILURE             = 1,
  E_NOT_ALLOWED         = 2,
  E_NOT_AVAILABLE       = 3,
  E_NOT_SUPPORTED       = 4,
  E_CANCELED            = 5,
  E_ABORTED             = 6,
  E_INTERRUPTED         = 7,
  E_DEADLOCK            = 8,
  E_AGAIN               = 9,
  E_RESET               = 10,
  E_WOULD_BLOCK         = 11,
  E_IN_PROGRESS         = 12,
  E_ALREADY_DONE        = 13,
  E_NO_DSM_ITEMS        = 14,
  E_NO_MEMORY           = 15,
  E_INVALID_ARG         = 16,
  E_OUT_OF_RANGE        = 17,
  E_BAD_ADDRESS         = 18,
  E_NO_DATA             = 19,
  E_BAD_DATA            = 20,
  E_DATA_INVALID        = 21,
  E_DATA_EXPIRED        = 22,
  E_DATA_TOO_LARGE      = 23,
  E_NO_DEV              = 24,
  E_DEV_FAILURE         = 25,
  E_NV_READ_ERR         = 26,
  E_NV_WRITE_ERR        = 27,
  E_EFS_ERROR           = 28,
  E_DSP_ERROR           = 29,
  E_TIMER_EXP           = 30,
  E_VERSION_MISMATCH    = 31,
  E_TASK_SIG_ERR        = 32,
  E_TASK_Q_FULL         = 33,
  E_PROT_Q_FULL         = 34,
  E_PROT_TX_Q_FULL      = 35,
  E_PROT_RX_Q_FULL      = 36,
  E_PROT_UNKN_CMD       = 37,
  E_PROT_UNKN_IND       = 38,
  E_PROT_UNKN_MSG       = 39,
  E_PROT_UNKN_SIG       = 40,
  E_NO_ENTRY            = 41,
  E_FILENAME_TOO_LONG   = 42,
  E_DIR_NOT_EMPTY       = 43,
  E_IS_DIR              = 44,
  E_EOF                 = 45,
  E_XDEV                = 46,
  E_BAD_F               = 47,
  E_MAX_OPEN_FILES      = 48,
  E_BAD_FMT             = 49,
  E_FILE_EXISTS         = 50,
  E_EFS_FULL            = 51,
  E_NOT_DIR             = 52,
  E_NOT_EFS_ITEM        = 53,
  E_ALREADY_OPEN        = 54,
  E_BUSY                = 55,
  E_OUT_OF_NODES        = 56,
  E_SQL_INTERNAL        = 57,
  E_SQL_BUSY            = 58,
  E_SQL_LOCKED          = 59,
  E_SQL_READONLY        = 60,
  E_SQL_IOERR           = 61,
  E_SQL_CORRUPT         = 62,
  E_SQL_NOTFOUND        = 63,
  E_SQL_FULL            = 64,
  E_SQL_CANTOPEN        = 65,
  E_SQL_PROTOCOL        = 66,
  E_SQL_EMPTY           = 67,
  E_SQL_SCHEMA          = 68,
  E_SQL_CONSTRAINT      = 69,
  E_SQL_MISMATCH        = 70,
  E_SQL_MISUSE          = 71,
  E_SQL_NOLFS           = 72,
  E_SQL_FORMAT          = 73,
  E_SQL_NOTADB          = 74,
  E_SQL_ROW             = 75,
  E_SQL_DONE            = 76,
  E_NO_ATTR             = 77,
  E_INVALID_ITEM        = 78,
  E_NO_NET              = 100,
  E_NOT_SOCKET          = 101,
  E_NO_PROTO_OPT        = 102,
  E_SHUTDOWN            = 103,
  E_CONN_REFUSED        = 104,
  E_CONN_ABORTED        = 105,
  E_IS_CONNECTED        = 106,
  E_NET_UNREACH         = 107,
  E_HOST_UNREACH        = 108,
  E_NO_ROUTE            = 109,
  E_ADDR_IN_USE         = 110,
  E_DB_INVALID          = 111,
  E_FLOW_NOT_IN_ZONE    = 112,
  E_ZONE_NOT_IN_DB      = 113,
  E_BUF_OVERFLOW        = 114,
  E_DB_OVERFLOW         = 116,
  E_DB_NO_OVERWRITE     = 117,
  E_NOT_FOUND           = 118,
  E_NO_RIGHTS           = 119,
  E_HASH_VERIF_FAIL     = 120,
  E_INVALID_STORE_PSWD  = 121,
  E_MACHINE_ID_MISMATCH = 122,
  E_CONTINUE            = 200,
  IxSUCCESS             = 0,
  IxFAILED              = 1,
  IxNOMEMORY            = 2,
  IxBADPARAM            = 3,
  IxNOTSUPPORTED        = 4,
  E_RESERVED            = 2147483647,
};

enum __anon_VMPerm_t {
 #if QHYP_SDM855
  VM_PERM_X                 = 1,
  VM_PERM_W                 = 2,
  VM_PERM_R                 = 4,
  VM_PERM_RWX               = 7,
  VM_PERM_RW                = 6,
  VM_PERM_RX                = 5,
  VM_PERM_WX                = 3,
  VM_PERM_DEFAULT           = 7,
  VM_PERM_FORCE_ENUM_32_BIT = 2147483647,
 #else
  VM_PERM_X                 = 1,
  VM_PERM_W                 = 2,
  VM_PERM_R                 = 4,
  VM_PERM_RWX               = 7,
  VM_PERM_RW                = 6,
  VM_PERM_RX                = 5,
  VM_PERM_WX                = 3,
  VM_PERM_DEFAULT           = 7,
  VM_PERM_TYPE_END          = 8,
  VM_PERM_FORCE_ENUM_32_BIT = 2147483647,
 #endif
};

enum __anon_VMShare_t {
 #if QHYP_SDM855
  VM_SHARE_NONE              = 0,
  VM_SHARE_OUTER             = 2,
  VM_SHARE_INNER             = 3,
  VM_SHARE_DEFAULT           = 0,
  VM_SHARE_FORCE_ENUM_32_BIT = 2147483647,
 #else
  VM_SHARE_NONE              = 0,
  VM_SHARE_OUTER             = 2,
  VM_SHARE_INNER             = 3,
  VM_SHARE_DEFAULT           = 0,
  VM_SHARE_PARTIAL           = 4,
  VM_SHARE_TYPE_END          = 5,
  VM_SHARE_FORCE_ENUM_32_BIT = 2147483647,
 #endif
};

enum __anon_VMCache_t {
 #if QHYP_SDM855
  VM_CACHE_DEVICE_nGnRnE     = 0,
  VM_CACHE_DEVICE_nGnRE      = 1,
  VM_CACHE_DEVICE_nGRE       = 2,
  VM_CACHE_DEVICE_GRE        = 3,
  VM_CACHE_OUTER_NC_INNER_NC = 5,
  VM_CACHE_OUTER_NC_INNER_WT = 6,
  VM_CACHE_OUTER_NC_INNER_WB = 7,
  VM_CACHE_OUTER_WT_INNER_NC = 9,
  VM_CACHE_OUTER_WT_INNER_WT = 10,
  VM_CACHE_OUTER_WT_INNER_WB = 11,
  VM_CACHE_OUTER_WB_INNER_NC = 13,
  VM_CACHE_OUTER_WB_INNER_WT = 14,
  VM_CACHE_OUTER_WB_INNER_WB = 15,
  VM_CACHE_DEFAULT           = 15,
  VM_CACHE_FORCE_ENUM_32_BIT = 2147483647,
 #else
  VM_CACHE_DEVICE_nGnRnE     = 0,
  VM_CACHE_DEVICE_nGnRE      = 1,
  VM_CACHE_DEVICE_nGRE       = 2,
  VM_CACHE_DEVICE_GRE        = 3,
  VM_CACHE_OUTER_NC_INNER_NC = 5,
  VM_CACHE_OUTER_NC_INNER_WT = 6,
  VM_CACHE_OUTER_NC_INNER_WB = 7,
  VM_CACHE_OUTER_WT_INNER_NC = 9,
  VM_CACHE_OUTER_WT_INNER_WT = 10,
  VM_CACHE_OUTER_WT_INNER_WB = 11,
  VM_CACHE_OUTER_WB_INNER_NC = 13,
  VM_CACHE_OUTER_WB_INNER_WT = 14,
  VM_CACHE_OUTER_WB_INNER_WB = 15,
  VM_CACHE_DEFAULT           = 15,
  VM_CACHE_PARTIAL           = 16,
  VM_CACHE_TYPE_END          = 17,
  VM_CACHE_FORCE_ENUM_32_BIT = 2147483647,
 #endif
};

enum __anon_VMFlags_t {
  VM_FLAGS_NONE              = 0,
  VM_FLAGS_VERIFY_OWNER      = 1,
  VM_FLAGS_DEFAULT           = 0,
  VM_FLAGS_FORCE_ENUM_32_BIT = 2147483647,
};

enum __anon_ACMemoryShareabilityType {
  AC_MEMORY_SHAREABLE_NONE          = 0,
  AC_MEMORY_SHAREABLE_OUTER         = 2,
  AC_MEMORY_SHAREABLE_INNER         = 3,
  AC_MEMORY_SHAREABLE_DEFAULT       = 0,
  AC_MEMORY_SHAREABLE_SUPPORTED_MAX = 1,
  AC_MEMORY_SHAREABLE_SIZE          = 2147483647,
};

enum __anon_ACMemoryAttributesType {
  AC_CACHE_DEVICE_nGnRnE       = 0,
  AC_CACHE_DEVICE_nGnRE        = 1,
  AC_CACHE_DEVICE_nGRE         = 2,
  AC_CACHE_DEVICE_GRE          = 3,
  AC_CACHE_OUTER_NC_INNER_NC   = 5,
  AC_CACHE_OUTER_NC_INNER_WT   = 6,
  AC_CACHE_OUTER_NC_INNER_WB   = 7,
  AC_CACHE_OUTER_WT_INNER_NC   = 9,
  AC_CACHE_OUTER_WT_INNER_WT   = 10,
  AC_CACHE_OUTER_WT_INNER_WB   = 11,
  AC_CACHE_OUTER_WB_INNER_NC   = 13,
  AC_CACHE_OUTER_WB_INNER_WT   = 14,
  AC_CACHE_OUTER_WB_INNER_WB   = 15,
  AC_MEMORY_ATTR_DEFAULT       = 15,
  AC_MEMORY_ATTR_SUPPORTED_MAX = 16,
  AC_MEMORY_ATTR_UNSUPPORTED   = 2147483647,
};

enum __anon_2622 {
  DEVCFG_PROP_INFO_SOC      = 0,
  DEVCFG_PROP_INFO_PLATFORM = 1,
  DEVCFG_PROP_INFO_INTERNAL = 2,
  DEVCFG_PROP_INFO_OEM      = 3,
};

enum __anon_el1_register_saving_foramt_version {
  QHEE  = 1,
  COG   = 2,
  TPH   = 3,
  MAX   = 7,
  INVAL = 15,
};

enum __anon_2755 {
  SMC_INTERRUPTED                   = 1,
  SMC_SUCCESS                       = 0,
  SMC_ERR_UNKNOWN_SMC_ID            = -1,
  SMC_ERR_SYSCALL_FAILED            = -2,
  SMC_ERR_SYSCALL_NOT_AVAILABLE     = -3,
  SMC_ERR_RESERVED_FIELD_MBZ        = -4,
  SMC_ERR_NUM_ARGS_MISMATCH         = -5,
  SMC_ERR_INDIRECT_PARAM_PTR_NOT_NS = -6,
  SMC_ERR_BUF_LEN_NOT_FOUND         = -7,
  SMC_ERR_BUF_PTR_NOT_NS            = -8,
  SMC_ERR_NO_MEMORY                 = -9,
  SMC_ERR_PARAM_ID_MISMATCH         = -10,
  SMC_ERR_BUF_PTR_INVALID           = -11,
  SMC_ERR_BUSY                      = -12,
  SMC_ERR_SESSION_ID_MISMATCH       = -13,
  SMC_ERR_NOT_FOUND_IN_HYP          = -14,
  SMC_ERR_TEE_SERVICE_NOT_FOUND     = -15,
  SMC_ERR_STANDARD_CALL_NOT_ALLOWED = -16,
  SMC_ERR_SYSCALL_NOT_SUPPORTED     = -1,
  SMC_ERR_AARCH64_NOT_SUPPORTED     = -1,
  SMC_ERR_FAILURE                   = -2147483647,
};

enum __anon_27dd {
  PM_ERR_FLAG_SUCCESS                = 0,
  PM_ERR_FLAG__SUCCESS               = 0,
  PM_ERR_FLAG_FAILURE                = 1,
  PM_ERR_FLAG_INVALID_PARAMETER      = 2,
  PM_ERR_FLAG__INVALID_POINTER       = 2,
  PM_ERR_FLAG_FEATURE_NOT_SUPPORTED  = 4,
  PM_ERR_FLAG__FEATURE_NOT_SUPPORTED = 4,
  PM_ERR_FLAG_DATA_VERIFY_ERR        = 8,
  PM_ERR_FLAG_INVALID_CONFIG_SETTING = 16,
  PM_ERR_FLAG_INVALID_PERIPHERAL     = 32,
  PM_ERR_FLAG_PERIPHERAL_ERR         = 64,
  PM_ERR_FLAG_BUS_ERR                = 128,
  PM_ERR_FLAG_OS_ERR                 = 256,
  PM_ERR_FLAG_INVALID                = 32768,
};

enum __anon_283b {
  SMEM_MEM_FIRST                              = 0,
  SMEM_RESERVED_PROC_COMM                     = 0,
  SMEM_FIRST_FIXED_BUFFER                     = 0,
  SMEM_HEAP_INFO                              = 1,
  SMEM_ALLOCATION_TABLE                       = 2,
  SMEM_VERSION_INFO                           = 3,
  SMEM_HW_RESET_DETECT                        = 4,
  SMEM_RESERVED_AARM_WARM_BOOT                = 5,
  SMEM_DIAG_ERR_MESSAGE                       = 6,
  SMEM_SPINLOCK_ARRAY                         = 7,
  SMEM_MEMORY_BARRIER_LOCATION                = 8,
  SMEM_LAST_FIXED_BUFFER                      = 8,
  SMEM_AARM_PARTITION_TABLE                   = 9,
  SMEM_AARM_BAD_BLOCK_TABLE                   = 10,
  SMEM_ERR_CRASH_LOG_ADSP                     = 11,
  SMEM_BOOT_BOARD_INFO                        = 12,
  SMEM_CHANNEL_ALLOC_TBL                      = 13,
  SMEM_SMD_BASE_ID                            = 14,
  SMEM_SMEM_LOG_IDX                           = 78,
  SMEM_SMEM_LOG_EVENTS                        = 79,
  SMEM_RESERVED_SMEM_STATIC_LOG_IDX           = 80,
  SMEM_XBL_LOADER_CORE_INFO                   = 80,
  SMEM_RESERVED_SMEM_STATIC_LOG_EVENTS        = 81,
  SMEM_CHARGER_BATTERY_INFO                   = 81,
  SMEM_RESERVED_SMEM_SLOW_CLOCK_SYNC          = 82,
  SMEM_WLAN_CONFIG                            = 82,
  SMEM_RESERVED_SMEM_SLOW_CLOCK_VALUE         = 83,
  SMEM_RESERVED_BIO_LED_BUF                   = 84,
  SMEM_SMSM_SHARED_STATE                      = 85,
  SMEM_RESERVED_SMSM_INT_INFO                 = 86,
  SMEM_RESERVED_SMSM_SLEEP_DELAY              = 87,
  SMEM_RESERVED_SMSM_LIMIT_SLEEP              = 88,
  SMEM_RESERVED_SLEEP_POWER_COLLAPSE_DISABLED = 89,
  SMEM_RESERVED_KEYPAD_KEYS_PRESSED           = 90,
  SMEM_RESERVED_KEYPAD_STATE_UPDATED          = 91,
  SMEM_RESERVED_KEYPAD_STATE_IDX              = 92,
  SMEM_RESERVED_GPIO_INT                      = 93,
  SMEM_ID_SMP2P_BASE_CDSP                     = 94,
  SMEM_RESERVED_SMD_PROFILES                  = 102,
  SMEM_RESERVED_TSSC_BUSY                     = 103,
  SMEM_RESERVED_HS_SUSPEND_FILTER_INFO        = 104,
  SMEM_RESERVED_BATT_INFO                     = 105,
  SMEM_RESERVED_APPS_BOOT_MODE                = 106,
  SMEM_VERSION_FIRST                          = 107,
  SMEM_VERSION_SMD                            = 107,
  SMEM_VERSION_SMD_BRIDGE                     = 108,
  SMEM_VERSION_SMSM                           = 109,
  SMEM_VERSION_SMD_NWAY_LOOP                  = 110,
  SMEM_VERSION_LAST                           = 131,
  SMEM_RESERVED_OSS_RRCASN1_BUF1              = 132,
  SMEM_RESERVED_OSS_RRCASN1_BUF2              = 133,
  SMEM_ID_VENDOR0                             = 134,
  SMEM_ID_VENDOR1                             = 135,
  SMEM_ID_VENDOR2                             = 136,
  SMEM_HW_SW_BUILD_ID                         = 137,
  SMEM_RESERVED_SMD_BLOCK_PORT_BASE_ID        = 138,
  SMEM_RESERVED_SMD_BLOCK_PORT_PROC0_HEAP     = 202,
  SMEM_RESERVED_SMD_BLOCK_PORT_PROC1_HEAP     = 266,
  SMEM_I2C_MUTEX                              = 330,
  SMEM_SCLK_CONVERSION                        = 331,
  SMEM_RESERVED_SMD_SMSM_INTR_MUX             = 332,
  SMEM_SMSM_CPU_INTR_MASK                     = 333,
  SMEM_RESERVED_APPS_DEM_SLAVE_DATA           = 334,
  SMEM_RESERVED_QDSP6_DEM_SLAVE_DATA          = 335,
  SMEM_VSENSE_DATA                            = 336,
  SMEM_RESERVED_CLKREGIM_SOURCES              = 337,
  SMEM_SMD_FIFO_BASE_ID                       = 338,
  SMEM_USABLE_RAM_PARTITION_TABLE             = 402,
  SMEM_POWER_ON_STATUS_INFO                   = 403,
  SMEM_DAL_AREA                               = 404,
  SMEM_SMEM_LOG_POWER_IDX                     = 405,
  SMEM_SMEM_LOG_POWER_WRAP                    = 406,
  SMEM_SMEM_LOG_POWER_EVENTS                  = 407,
  SMEM_ERR_CRASH_LOG                          = 408,
  SMEM_ERR_F3_TRACE_LOG                       = 409,
  SMEM_SMD_BRIDGE_ALLOC_TABLE                 = 410,
  SMEM_SMD_FEATURE_SET                        = 411,
  SMEM_RESERVED_SD_IMG_UPGRADE_STATUS         = 412,
  SMEM_SEFS_INFO                              = 413,
  SMEM_RESERVED_RESET_LOG                     = 414,
  SMEM_RESERVED_RESET_LOG_SYMBOLS             = 415,
  SMEM_MODEM_SW_BUILD_ID                      = 416,
  SMEM_SMEM_LOG_MPROC_WRAP                    = 417,
  SMEM_RESERVED_BOOT_INFO_FOR_APPS            = 418,
  SMEM_SMSM_SIZE_INFO                         = 419,
  SMEM_SMD_LOOPBACK_REGISTER                  = 420,
  SMEM_SSR_REASON_MSS0                        = 421,
  SMEM_SSR_REASON_WCNSS0                      = 422,
  SMEM_SSR_REASON_LPASS0                      = 423,
  SMEM_SSR_REASON_DSPS0                       = 424,
  SMEM_SSR_REASON_VCODEC0                     = 425,
  SMEM_VOICE                                  = 426,
  SMEM_ID_SMP2P_BASE_APPS                     = 427,
  SMEM_ID_SMP2P_BASE_MODEM                    = 435,
  SMEM_ID_SMP2P_BASE_ADSP                     = 443,
  SMEM_ID_SMP2P_BASE_WCN                      = 451,
  SMEM_ID_SMP2P_BASE_RPM                      = 459,
  SMEM_FLASH_DEVICE_INFO                      = 467,
  SMEM_BAM_PIPE_MEMORY                        = 468,
  SMEM_IMAGE_VERSION_TABLE                    = 469,
  SMEM_LC_DEBUGGER                            = 470,
  SMEM_FLASH_NAND_DEV_INFO                    = 471,
  SMEM_A2_BAM_DESCRIPTOR_FIFO                 = 472,
  SMEM_CPR_CONFIG                             = 473,
  SMEM_CLOCK_INFO                             = 474,
  SMEM_IPC_INFO                               = 475,
  SMEM_RF_EEPROM_DATA                         = 476,
  SMEM_COEX_MDM_WCN                           = 477,
  SMEM_GLINK_NATIVE_XPORT_DESCRIPTOR          = 478,
  SMEM_GLINK_NATIVE_XPORT_FIFO_0              = 479,
  SMEM_GLINK_NATIVE_XPORT_FIFO_1              = 480,
  SMEM_ID_SMP2P_BASE_SSC                      = 481,
  SMEM_ID_SMP2P_BASE_TZ                       = 489,
  SMEM_IPA_FILTER_TABLE                       = 497,
  SMEM_MEM_LAST                               = 497,
  SMEM_INVALID                                = 498,
};

struct __anon_ACMapAddrType {
  uint64    uSize;
  uint64    uInputAddr;
  uint64    uOutputAddr;
};

_Static_assert (sizeof (struct __anon_ACMapAddrType) == 0x18, "__anon_ACMapAddrType");

_Static_assert (__builtin_offsetof (struct __anon_ACMapAddrType, uSize) == 0x0, "__anon_ACMapAddrType.uSize");

_Static_assert (__builtin_offsetof (struct __anon_ACMapAddrType, uInputAddr) == 0x8, "__anon_ACMapAddrType.uInputAddr");

_Static_assert (__builtin_offsetof (struct __anon_ACMapAddrType, uOutputAddr) == 0x10, "__anon_ACMapAddrType.uOutputAddr");

typedef unsigned char uint8_t;

typedef uint8_t uint8;

struct ram_partition_entry {
  char      name[16];
  uint64    start_address;
  uint64    length;
  uint32    partition_attribute;
  uint32    partition_category;
  uint32    partition_domain;
  uint32    partition_type;
  uint32    num_partitions;
  uint32    hw_info;
  uint8     highest_bank_bit;
  uint8     reserve0;
  uint8     reserve1;
  uint8     reserve2;
  uint32    reserved5;
  uint64    available_length;
};

_Static_assert (sizeof (struct ram_partition_entry) == 0x48, "ram_partition_entry");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, name) == 0x0, "ram_partition_entry.name");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, start_address) == 0x10, "ram_partition_entry.start_address");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, length) == 0x18, "ram_partition_entry.length");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, partition_attribute) == 0x20, "ram_partition_entry.partition_attribute");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, partition_category) == 0x24, "ram_partition_entry.partition_category");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, partition_domain) == 0x28, "ram_partition_entry.partition_domain");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, partition_type) == 0x2c, "ram_partition_entry.partition_type");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, num_partitions) == 0x30, "ram_partition_entry.num_partitions");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, hw_info) == 0x34, "ram_partition_entry.hw_info");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, highest_bank_bit) == 0x38, "ram_partition_entry.highest_bank_bit");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, reserve0) == 0x39, "ram_partition_entry.reserve0");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, reserve1) == 0x3a, "ram_partition_entry.reserve1");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, reserve2) == 0x3b, "ram_partition_entry.reserve2");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, reserved5) == 0x3c, "ram_partition_entry.reserved5");

_Static_assert (__builtin_offsetof (struct ram_partition_entry, available_length) == 0x40, "ram_partition_entry.available_length");

struct usable_ram_partition_table {
  uint32                        magic1;
  uint32                        magic2;
  uint32                        version;
  uint32                        reserved1;
  uint32                        num_partitions;
  uint32                        reserved2;
  struct ram_partition_entry    ram_part_entry[32];
};

_Static_assert (sizeof (struct usable_ram_partition_table) == 0x918, "usable_ram_partition_table");

_Static_assert (__builtin_offsetof (struct usable_ram_partition_table, magic1) == 0x0, "usable_ram_partition_table.magic1");

_Static_assert (__builtin_offsetof (struct usable_ram_partition_table, magic2) == 0x4, "usable_ram_partition_table.magic2");

_Static_assert (__builtin_offsetof (struct usable_ram_partition_table, version) == 0x8, "usable_ram_partition_table.version");

_Static_assert (__builtin_offsetof (struct usable_ram_partition_table, reserved1) == 0xc, "usable_ram_partition_table.reserved1");

_Static_assert (__builtin_offsetof (struct usable_ram_partition_table, num_partitions) == 0x10, "usable_ram_partition_table.num_partitions");

_Static_assert (__builtin_offsetof (struct usable_ram_partition_table, reserved2) == 0x14, "usable_ram_partition_table.reserved2");

_Static_assert (__builtin_offsetof (struct usable_ram_partition_table, ram_part_entry) == 0x18, "usable_ram_partition_table.ram_part_entry");

struct __anon_HMM_attr_t {
  uint64_t    va;
  uint64_t    pa;
  uint64_t    size;
  uint32_t    perm;
};

_Static_assert (sizeof (struct __anon_HMM_attr_t) == 0x20, "__anon_HMM_attr_t");

_Static_assert (__builtin_offsetof (struct __anon_HMM_attr_t, va) == 0x0, "__anon_HMM_attr_t.va");

_Static_assert (__builtin_offsetof (struct __anon_HMM_attr_t, pa) == 0x8, "__anon_HMM_attr_t.pa");

_Static_assert (__builtin_offsetof (struct __anon_HMM_attr_t, size) == 0x10, "__anon_HMM_attr_t.size");

_Static_assert (__builtin_offsetof (struct __anon_HMM_attr_t, perm) == 0x18, "__anon_HMM_attr_t.perm");

typedef enum __anon_VMPerm_t VMPerm_t;

typedef enum __anon_VMShare_t VMShare_t;

typedef enum __anon_VMCache_t VMCache_t;

typedef enum __anon_VMFlags_t VMFlags_t;

struct __anon_VMParam_t {
  VMFlags_t    vmFlags;
};

_Static_assert (sizeof (struct __anon_VMParam_t) == 0x4, "__anon_VMParam_t");

_Static_assert (__builtin_offsetof (struct __anon_VMParam_t, vmFlags) == 0x0, "__anon_VMParam_t.vmFlags");

typedef struct __anon_VMParam_t VMParam_t;

struct __anon_VMMapAttr_t {
  uint64_t     size;
  uint64_t     inputAddr;
  uint64_t     outputAddr;
  VMPerm_t     perm;
  VMShare_t    shareAttr;
  VMCache_t    cacheAttr;
  VMParam_t    vmParam;
};

_Static_assert (sizeof (struct __anon_VMMapAttr_t) == 0x28, "__anon_VMMapAttr_t");

_Static_assert (__builtin_offsetof (struct __anon_VMMapAttr_t, size) == 0x0, "__anon_VMMapAttr_t.size");

_Static_assert (__builtin_offsetof (struct __anon_VMMapAttr_t, inputAddr) == 0x8, "__anon_VMMapAttr_t.inputAddr");

_Static_assert (__builtin_offsetof (struct __anon_VMMapAttr_t, outputAddr) == 0x10, "__anon_VMMapAttr_t.outputAddr");

_Static_assert (__builtin_offsetof (struct __anon_VMMapAttr_t, perm) == 0x18, "__anon_VMMapAttr_t.perm");

_Static_assert (__builtin_offsetof (struct __anon_VMMapAttr_t, shareAttr) == 0x1c, "__anon_VMMapAttr_t.shareAttr");

_Static_assert (__builtin_offsetof (struct __anon_VMMapAttr_t, cacheAttr) == 0x20, "__anon_VMMapAttr_t.cacheAttr");

_Static_assert (__builtin_offsetof (struct __anon_VMMapAttr_t, vmParam) == 0x24, "__anon_VMMapAttr_t.vmParam");

struct hyp_smc_result_s {
  uint64    data[3];
};

_Static_assert (sizeof (struct hyp_smc_result_s) == 0x18, "hyp_smc_result_s");

_Static_assert (__builtin_offsetof (struct hyp_smc_result_s, data) == 0x0, "hyp_smc_result_s.data");

typedef enum __anon_ACVirtualMachineId ACVirtualMachineId;

typedef enum __anon_ACMemoryShareabilityType ACMemoryShareabilityType;

typedef enum __anon_ACMemoryAttributesType ACMemoryAttributesType;

struct __anon_ACDestinationVmAndMemAttrType {
  ACVirtualMachineId          eDestinationVm;
  uint32                      uPermissions;
  ACMemoryShareabilityType    eShareability;
  ACMemoryAttributesType      eMemAttributes;
  uint64                      ctx;
  uint32                      uCtxSize;
};

_Static_assert (sizeof (struct __anon_ACDestinationVmAndMemAttrType) == 0x20, "__anon_ACDestinationVmAndMemAttrType");

_Static_assert (__builtin_offsetof (struct __anon_ACDestinationVmAndMemAttrType, eDestinationVm) == 0x0, "__anon_ACDestinationVmAndMemAttrType.eDestinationVm");

_Static_assert (__builtin_offsetof (struct __anon_ACDestinationVmAndMemAttrType, uPermissions) == 0x4, "__anon_ACDestinationVmAndMemAttrType.uPermissions");

_Static_assert (__builtin_offsetof (struct __anon_ACDestinationVmAndMemAttrType, eShareability) == 0x8, "__anon_ACDestinationVmAndMemAttrType.eShareability");

_Static_assert (__builtin_offsetof (struct __anon_ACDestinationVmAndMemAttrType, eMemAttributes) == 0xc, "__anon_ACDestinationVmAndMemAttrType.eMemAttributes");

_Static_assert (__builtin_offsetof (struct __anon_ACDestinationVmAndMemAttrType, ctx) == 0x10, "__anon_ACDestinationVmAndMemAttrType.ctx");

_Static_assert (__builtin_offsetof (struct __anon_ACDestinationVmAndMemAttrType, uCtxSize) == 0x18, "__anon_ACDestinationVmAndMemAttrType.uCtxSize");

struct __anon_ACMapAttributesType {
  uint64                      uSize;
  uint64                      uInputAddr;
  uint64                      uOutputAddr;
  uint32                      uPermissions;
  ACMemoryShareabilityType    eShareability;
  ACMemoryAttributesType      eMemAttributes;
};

_Static_assert (sizeof (struct __anon_ACMapAttributesType) == 0x28, "__anon_ACMapAttributesType");

_Static_assert (__builtin_offsetof (struct __anon_ACMapAttributesType, uSize) == 0x0, "__anon_ACMapAttributesType.uSize");

_Static_assert (__builtin_offsetof (struct __anon_ACMapAttributesType, uInputAddr) == 0x8, "__anon_ACMapAttributesType.uInputAddr");

_Static_assert (__builtin_offsetof (struct __anon_ACMapAttributesType, uOutputAddr) == 0x10, "__anon_ACMapAttributesType.uOutputAddr");

_Static_assert (__builtin_offsetof (struct __anon_ACMapAttributesType, uPermissions) == 0x18, "__anon_ACMapAttributesType.uPermissions");

_Static_assert (__builtin_offsetof (struct __anon_ACMapAttributesType, eShareability) == 0x1c, "__anon_ACMapAttributesType.eShareability");

_Static_assert (__builtin_offsetof (struct __anon_ACMapAttributesType, eMemAttributes) == 0x20, "__anon_ACMapAttributesType.eMemAttributes");

struct __anon_VMPageTableAttr_t {
  uint32_t    inputBitSize;
  uint32_t    outputBitSize;
};

_Static_assert (sizeof (struct __anon_VMPageTableAttr_t) == 0x8, "__anon_VMPageTableAttr_t");

_Static_assert (__builtin_offsetof (struct __anon_VMPageTableAttr_t, inputBitSize) == 0x0, "__anon_VMPageTableAttr_t.inputBitSize");

_Static_assert (__builtin_offsetof (struct __anon_VMPageTableAttr_t, outputBitSize) == 0x4, "__anon_VMPageTableAttr_t.outputBitSize");

struct hyp_memprot_ipa_info_s {
  uint64    IPAaddr;
  uint64    IPAsize;
} __attribute__ ((packed));

_Static_assert (sizeof (struct hyp_memprot_ipa_info_s) == 0x10, "hyp_memprot_ipa_info_s");

_Static_assert (__builtin_offsetof (struct hyp_memprot_ipa_info_s, IPAaddr) == 0x0, "hyp_memprot_ipa_info_s.IPAaddr");

_Static_assert (__builtin_offsetof (struct hyp_memprot_ipa_info_s, IPAsize) == 0x8, "hyp_memprot_ipa_info_s.IPAsize");

struct __anon_DalPlatformInfoPlatformInfoType {
  DalPlatformInfoPlatformType    platform;
  uint32                         version;
  uint32                         subtype;
  boolean                        fusion;
};

_Static_assert (sizeof (struct __anon_DalPlatformInfoPlatformInfoType) == 0x10, "__anon_DalPlatformInfoPlatformInfoType");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoPlatformInfoType, platform) == 0x0, "__anon_DalPlatformInfoPlatformInfoType.platform");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoPlatformInfoType, version) == 0x4, "__anon_DalPlatformInfoPlatformInfoType.version");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoPlatformInfoType, subtype) == 0x8, "__anon_DalPlatformInfoPlatformInfoType.subtype");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoPlatformInfoType, fusion) == 0xc, "__anon_DalPlatformInfoPlatformInfoType.fusion");

struct __anon_hyp_mutex_t {
  volatile uint32    lock;
  unsigned char      __pad0[124];
};

_Static_assert (sizeof (struct __anon_hyp_mutex_t) == 0x80, "__anon_hyp_mutex_t");

_Static_assert (__builtin_offsetof (struct __anon_hyp_mutex_t, lock) == 0x0, "__anon_hyp_mutex_t.lock");

enum hyp_smc_log_enum_s {
  E_HYP_SMCLOG_EMPTY = 0,
  E_HYP_SMCLOG_64ENT = 1,
  E_HYP_SMCLOG_64RTN = 2,
  E_HYP_SMCLOG_32ENT = 3,
  E_HYP_SMCLOG_32RTN = 4,
  E_HYP_SMCLOG_NBCAL = 5,
  E_HYP_SMCLOG_NBRTN = 6,
  E_HYP_SMCLOG_BKCAL = 7,
  E_HYP_SMCLOG_BKRTN = 8,
  E_HYP_SMCLOG_RESUM = 9,
};

typedef enum hyp_smc_log_enum_s hyp_smc_log_enum_t;

typedef uint64 el2_reg_t;

struct hyp_smc_log_regs_s {
  hyp_smc_log_enum_t    status;
  uint32                cpuid;
  el2_reg_t             x0;
  el2_reg_t             x1;
  el2_reg_t             x2;
  el2_reg_t             x3;
  el2_reg_t             x4;
  el2_reg_t             x5;
  el2_reg_t             x6;
  el2_reg_t             x7;
  el2_reg_t             x8;
  el2_reg_t             x9;
  el2_reg_t             x10;
  el2_reg_t             x11;
  el2_reg_t             x12;
  el2_reg_t             x13;
  el2_reg_t             x14;
  el2_reg_t             x15;
  el2_reg_t             x16;
  el2_reg_t             x17;
  el2_reg_t             x18;
  el2_reg_t             x19;
  el2_reg_t             x20;
  el2_reg_t             x21;
  el2_reg_t             x22;
  el2_reg_t             x23;
  el2_reg_t             x24;
  el2_reg_t             x25;
  el2_reg_t             x26;
  el2_reg_t             x27;
  el2_reg_t             x28;
  el2_reg_t             x29;
  el2_reg_t             x30;
  uint32                counter_low;
  uint32                counter_high;
};

_Static_assert (sizeof (struct hyp_smc_log_regs_s) == 0x108, "hyp_smc_log_regs_s");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, status) == 0x0, "hyp_smc_log_regs_s.status");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, cpuid) == 0x4, "hyp_smc_log_regs_s.cpuid");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x0) == 0x8, "hyp_smc_log_regs_s.x0");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x1) == 0x10, "hyp_smc_log_regs_s.x1");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x2) == 0x18, "hyp_smc_log_regs_s.x2");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x3) == 0x20, "hyp_smc_log_regs_s.x3");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x4) == 0x28, "hyp_smc_log_regs_s.x4");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x5) == 0x30, "hyp_smc_log_regs_s.x5");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x6) == 0x38, "hyp_smc_log_regs_s.x6");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x7) == 0x40, "hyp_smc_log_regs_s.x7");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x8) == 0x48, "hyp_smc_log_regs_s.x8");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x9) == 0x50, "hyp_smc_log_regs_s.x9");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x10) == 0x58, "hyp_smc_log_regs_s.x10");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x11) == 0x60, "hyp_smc_log_regs_s.x11");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x12) == 0x68, "hyp_smc_log_regs_s.x12");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x13) == 0x70, "hyp_smc_log_regs_s.x13");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x14) == 0x78, "hyp_smc_log_regs_s.x14");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x15) == 0x80, "hyp_smc_log_regs_s.x15");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x16) == 0x88, "hyp_smc_log_regs_s.x16");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x17) == 0x90, "hyp_smc_log_regs_s.x17");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x18) == 0x98, "hyp_smc_log_regs_s.x18");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x19) == 0xa0, "hyp_smc_log_regs_s.x19");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x20) == 0xa8, "hyp_smc_log_regs_s.x20");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x21) == 0xb0, "hyp_smc_log_regs_s.x21");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x22) == 0xb8, "hyp_smc_log_regs_s.x22");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x23) == 0xc0, "hyp_smc_log_regs_s.x23");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x24) == 0xc8, "hyp_smc_log_regs_s.x24");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x25) == 0xd0, "hyp_smc_log_regs_s.x25");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x26) == 0xd8, "hyp_smc_log_regs_s.x26");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x27) == 0xe0, "hyp_smc_log_regs_s.x27");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x28) == 0xe8, "hyp_smc_log_regs_s.x28");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x29) == 0xf0, "hyp_smc_log_regs_s.x29");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, x30) == 0xf8, "hyp_smc_log_regs_s.x30");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, counter_low) == 0x100, "hyp_smc_log_regs_s.counter_low");

_Static_assert (__builtin_offsetof (struct hyp_smc_log_regs_s, counter_high) == 0x104, "hyp_smc_log_regs_s.counter_high");

typedef unsigned short uint16_t;

typedef uint16_t uint16;

struct hyp_log_pos_s {
  uint16    wrap;
  uint16    offset;
};

_Static_assert (sizeof (struct hyp_log_pos_s) == 0x4, "hyp_log_pos_s");

_Static_assert (__builtin_offsetof (struct hyp_log_pos_s, wrap) == 0x0, "hyp_log_pos_s.wrap");

_Static_assert (__builtin_offsetof (struct hyp_log_pos_s, offset) == 0x2, "hyp_log_pos_s.offset");

typedef struct hyp_log_pos_s hyp_log_pos_t;

struct hyp_diag_boot_info_s {
  uint32    warm_entry_cnt;
  uint32    warm_exit_cnt;
  uint32    warmboot_marker;
};

_Static_assert (sizeof (struct hyp_diag_boot_info_s) == 0xc, "hyp_diag_boot_info_s");

_Static_assert (__builtin_offsetof (struct hyp_diag_boot_info_s, warm_entry_cnt) == 0x0, "hyp_diag_boot_info_s.warm_entry_cnt");

_Static_assert (__builtin_offsetof (struct hyp_diag_boot_info_s, warm_exit_cnt) == 0x4, "hyp_diag_boot_info_s.warm_exit_cnt");

_Static_assert (__builtin_offsetof (struct hyp_diag_boot_info_s, warmboot_marker) == 0x8, "hyp_diag_boot_info_s.warmboot_marker");

typedef struct hyp_diag_boot_info_s hyp_diag_boot_info_t;

struct hyp_diag_log_s {
  uint32                  magic_num;
  uint32                  cpu_count;
  uint32                  ring_off;
  hyp_log_pos_t           log_pos;
  uint32                  log_len;
  uint32                  s2_fault_counter;
  hyp_diag_boot_info_t    boot_info[8];
  char                    *log_buf_p;
};

_Static_assert (sizeof (struct hyp_diag_log_s) == 0x80, "hyp_diag_log_s");

_Static_assert (__builtin_offsetof (struct hyp_diag_log_s, magic_num) == 0x0, "hyp_diag_log_s.magic_num");

_Static_assert (__builtin_offsetof (struct hyp_diag_log_s, cpu_count) == 0x4, "hyp_diag_log_s.cpu_count");

_Static_assert (__builtin_offsetof (struct hyp_diag_log_s, ring_off) == 0x8, "hyp_diag_log_s.ring_off");

_Static_assert (__builtin_offsetof (struct hyp_diag_log_s, log_pos) == 0xc, "hyp_diag_log_s.log_pos");

_Static_assert (__builtin_offsetof (struct hyp_diag_log_s, log_len) == 0x10, "hyp_diag_log_s.log_len");

_Static_assert (__builtin_offsetof (struct hyp_diag_log_s, s2_fault_counter) == 0x14, "hyp_diag_log_s.s2_fault_counter");

_Static_assert (__builtin_offsetof (struct hyp_diag_log_s, boot_info) == 0x18, "hyp_diag_log_s.boot_info");

_Static_assert (__builtin_offsetof (struct hyp_diag_log_s, log_buf_p) == 0x78, "hyp_diag_log_s.log_buf_p");

struct __anon_sdi_cpu64_ctxt_regs_type {
  el2_reg_t    x0;
  el2_reg_t    x1;
  el2_reg_t    x2;
  el2_reg_t    x3;
  el2_reg_t    x4;
  el2_reg_t    x5;
  el2_reg_t    x6;
  el2_reg_t    x7;
  el2_reg_t    x8;
  el2_reg_t    x9;
  el2_reg_t    x10;
  el2_reg_t    x11;
  el2_reg_t    x12;
  el2_reg_t    x13;
  el2_reg_t    x14;
  el2_reg_t    x15;
  el2_reg_t    x16;
  el2_reg_t    x17;
  el2_reg_t    x18;
  el2_reg_t    x19;
  el2_reg_t    x20;
  el2_reg_t    x21;
  el2_reg_t    x22;
  el2_reg_t    x23;
  el2_reg_t    x24;
  el2_reg_t    x25;
  el2_reg_t    x26;
  el2_reg_t    x27;
  el2_reg_t    x28;
  el2_reg_t    x29;
  el2_reg_t    x30;
  el2_reg_t    pc;
  el2_reg_t    currentEL;
  el2_reg_t    sp_el3;
  el2_reg_t    elr_el3;
  el2_reg_t    spsr_el3;
  el2_reg_t    sp_el2;
  el2_reg_t    elr_el2;
  el2_reg_t    spsr_el2;
  el2_reg_t    sp_el1;
  el2_reg_t    elr_el1;
  el2_reg_t    spsr_el1;
  el2_reg_t    sp_el0;
  el2_reg_t    esr_el2;
  el2_reg_t    far_el2;
  el2_reg_t    hpfar_el2;
  el2_reg_t    hcr_el2;
  el2_reg_t    __reserved5;
};

_Static_assert (sizeof (struct __anon_sdi_cpu64_ctxt_regs_type) == 0x180, "__anon_sdi_cpu64_ctxt_regs_type");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x0) == 0x0, "__anon_sdi_cpu64_ctxt_regs_type.x0");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x1) == 0x8, "__anon_sdi_cpu64_ctxt_regs_type.x1");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x2) == 0x10, "__anon_sdi_cpu64_ctxt_regs_type.x2");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x3) == 0x18, "__anon_sdi_cpu64_ctxt_regs_type.x3");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x4) == 0x20, "__anon_sdi_cpu64_ctxt_regs_type.x4");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x5) == 0x28, "__anon_sdi_cpu64_ctxt_regs_type.x5");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x6) == 0x30, "__anon_sdi_cpu64_ctxt_regs_type.x6");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x7) == 0x38, "__anon_sdi_cpu64_ctxt_regs_type.x7");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x8) == 0x40, "__anon_sdi_cpu64_ctxt_regs_type.x8");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x9) == 0x48, "__anon_sdi_cpu64_ctxt_regs_type.x9");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x10) == 0x50, "__anon_sdi_cpu64_ctxt_regs_type.x10");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x11) == 0x58, "__anon_sdi_cpu64_ctxt_regs_type.x11");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x12) == 0x60, "__anon_sdi_cpu64_ctxt_regs_type.x12");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x13) == 0x68, "__anon_sdi_cpu64_ctxt_regs_type.x13");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x14) == 0x70, "__anon_sdi_cpu64_ctxt_regs_type.x14");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x15) == 0x78, "__anon_sdi_cpu64_ctxt_regs_type.x15");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x16) == 0x80, "__anon_sdi_cpu64_ctxt_regs_type.x16");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x17) == 0x88, "__anon_sdi_cpu64_ctxt_regs_type.x17");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x18) == 0x90, "__anon_sdi_cpu64_ctxt_regs_type.x18");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x19) == 0x98, "__anon_sdi_cpu64_ctxt_regs_type.x19");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x20) == 0xa0, "__anon_sdi_cpu64_ctxt_regs_type.x20");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x21) == 0xa8, "__anon_sdi_cpu64_ctxt_regs_type.x21");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x22) == 0xb0, "__anon_sdi_cpu64_ctxt_regs_type.x22");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x23) == 0xb8, "__anon_sdi_cpu64_ctxt_regs_type.x23");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x24) == 0xc0, "__anon_sdi_cpu64_ctxt_regs_type.x24");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x25) == 0xc8, "__anon_sdi_cpu64_ctxt_regs_type.x25");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x26) == 0xd0, "__anon_sdi_cpu64_ctxt_regs_type.x26");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x27) == 0xd8, "__anon_sdi_cpu64_ctxt_regs_type.x27");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x28) == 0xe0, "__anon_sdi_cpu64_ctxt_regs_type.x28");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x29) == 0xe8, "__anon_sdi_cpu64_ctxt_regs_type.x29");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, x30) == 0xf0, "__anon_sdi_cpu64_ctxt_regs_type.x30");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, pc) == 0xf8, "__anon_sdi_cpu64_ctxt_regs_type.pc");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, currentEL) == 0x100, "__anon_sdi_cpu64_ctxt_regs_type.currentEL");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, sp_el3) == 0x108, "__anon_sdi_cpu64_ctxt_regs_type.sp_el3");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, elr_el3) == 0x110, "__anon_sdi_cpu64_ctxt_regs_type.elr_el3");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, spsr_el3) == 0x118, "__anon_sdi_cpu64_ctxt_regs_type.spsr_el3");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, sp_el2) == 0x120, "__anon_sdi_cpu64_ctxt_regs_type.sp_el2");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, elr_el2) == 0x128, "__anon_sdi_cpu64_ctxt_regs_type.elr_el2");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, spsr_el2) == 0x130, "__anon_sdi_cpu64_ctxt_regs_type.spsr_el2");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, sp_el1) == 0x138, "__anon_sdi_cpu64_ctxt_regs_type.sp_el1");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, elr_el1) == 0x140, "__anon_sdi_cpu64_ctxt_regs_type.elr_el1");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, spsr_el1) == 0x148, "__anon_sdi_cpu64_ctxt_regs_type.spsr_el1");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, sp_el0) == 0x150, "__anon_sdi_cpu64_ctxt_regs_type.sp_el0");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, esr_el2) == 0x158, "__anon_sdi_cpu64_ctxt_regs_type.esr_el2");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, far_el2) == 0x160, "__anon_sdi_cpu64_ctxt_regs_type.far_el2");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, hpfar_el2) == 0x168, "__anon_sdi_cpu64_ctxt_regs_type.hpfar_el2");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, hcr_el2) == 0x170, "__anon_sdi_cpu64_ctxt_regs_type.hcr_el2");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu64_ctxt_regs_type, __reserved5) == 0x178, "__anon_sdi_cpu64_ctxt_regs_type.__reserved5");

struct __anon_dump_entry_type {
  uint32    id;
  char      name[32];
  uint32    type;
  uint64    addr;
};

_Static_assert (sizeof (struct __anon_dump_entry_type) == 0x30, "__anon_dump_entry_type");

_Static_assert (__builtin_offsetof (struct __anon_dump_entry_type, id) == 0x0, "__anon_dump_entry_type.id");

_Static_assert (__builtin_offsetof (struct __anon_dump_entry_type, name) == 0x4, "__anon_dump_entry_type.name");

_Static_assert (__builtin_offsetof (struct __anon_dump_entry_type, type) == 0x24, "__anon_dump_entry_type.type");

_Static_assert (__builtin_offsetof (struct __anon_dump_entry_type, addr) == 0x28, "__anon_dump_entry_type.addr");

typedef struct __anon_dump_entry_type dump_entry_type;

struct __anon_dump_table_type {
  uint32             version;
  uint32             num_entries;
  dump_entry_type    entries[8];
};

_Static_assert (sizeof (struct __anon_dump_table_type) == 0x188, "__anon_dump_table_type");

_Static_assert (__builtin_offsetof (struct __anon_dump_table_type, version) == 0x0, "__anon_dump_table_type.version");

_Static_assert (__builtin_offsetof (struct __anon_dump_table_type, num_entries) == 0x4, "__anon_dump_table_type.num_entries");

_Static_assert (__builtin_offsetof (struct __anon_dump_table_type, entries) == 0x8, "__anon_dump_table_type.entries");

struct __anon_dump_data_type {
  uint32    version;
  uint32    magic;
  char      name[32];
  uint64    addr;
  uint64    len;
};

_Static_assert (sizeof (struct __anon_dump_data_type) == 0x38, "__anon_dump_data_type");

_Static_assert (__builtin_offsetof (struct __anon_dump_data_type, version) == 0x0, "__anon_dump_data_type.version");

_Static_assert (__builtin_offsetof (struct __anon_dump_data_type, magic) == 0x4, "__anon_dump_data_type.magic");

_Static_assert (__builtin_offsetof (struct __anon_dump_data_type, name) == 0x8, "__anon_dump_data_type.name");

_Static_assert (__builtin_offsetof (struct __anon_dump_data_type, addr) == 0x28, "__anon_dump_data_type.addr");

_Static_assert (__builtin_offsetof (struct __anon_dump_data_type, len) == 0x30, "__anon_dump_data_type.len");

typedef struct __anon_sdi_cpu64_ctxt_regs_type sdi_cpu64_ctxt_regs_type;

struct __anon_sdi_cpu_ctx_type {
  uint32                      status[4];
  sdi_cpu64_ctxt_regs_type    cpu_regs;
};

_Static_assert (sizeof (struct __anon_sdi_cpu_ctx_type) == 0x190, "__anon_sdi_cpu_ctx_type");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu_ctx_type, status) == 0x0, "__anon_sdi_cpu_ctx_type.status");

_Static_assert (__builtin_offsetof (struct __anon_sdi_cpu_ctx_type, cpu_regs) == 0x10, "__anon_sdi_cpu_ctx_type.cpu_regs");

struct __va_list {
  void    *__stack;
  void    *__gr_top;
  void    *__vr_top;
  int     __gr_offs;
  int     __vr_offs;
};

_Static_assert (sizeof (struct __va_list) == 0x20, "__va_list");

_Static_assert (__builtin_offsetof (struct __va_list, __stack) == 0x0, "__va_list.__stack");

_Static_assert (__builtin_offsetof (struct __va_list, __gr_top) == 0x8, "__va_list.__gr_top");

_Static_assert (__builtin_offsetof (struct __va_list, __vr_top) == 0x10, "__va_list.__vr_top");

_Static_assert (__builtin_offsetof (struct __va_list, __gr_offs) == 0x18, "__va_list.__gr_offs");

_Static_assert (__builtin_offsetof (struct __va_list, __vr_offs) == 0x1c, "__va_list.__vr_offs");

struct ctx_x18_x30_s {
  el2_reg_t    x18;
  el2_reg_t    x19;
  el2_reg_t    x20;
  el2_reg_t    x21;
  el2_reg_t    x22;
  el2_reg_t    x23;
  el2_reg_t    x24;
  el2_reg_t    x25;
  el2_reg_t    x26;
  el2_reg_t    x27;
  el2_reg_t    x28;
  el2_reg_t    x29;
  el2_reg_t    x30;
  el2_reg_t    reserved;
};

_Static_assert (sizeof (struct ctx_x18_x30_s) == 0x70, "ctx_x18_x30_s");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, x18) == 0x0, "ctx_x18_x30_s.x18");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, x19) == 0x8, "ctx_x18_x30_s.x19");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, x20) == 0x10, "ctx_x18_x30_s.x20");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, x21) == 0x18, "ctx_x18_x30_s.x21");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, x22) == 0x20, "ctx_x18_x30_s.x22");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, x23) == 0x28, "ctx_x18_x30_s.x23");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, x24) == 0x30, "ctx_x18_x30_s.x24");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, x25) == 0x38, "ctx_x18_x30_s.x25");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, x26) == 0x40, "ctx_x18_x30_s.x26");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, x27) == 0x48, "ctx_x18_x30_s.x27");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, x28) == 0x50, "ctx_x18_x30_s.x28");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, x29) == 0x58, "ctx_x18_x30_s.x29");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, x30) == 0x60, "ctx_x18_x30_s.x30");

_Static_assert (__builtin_offsetof (struct ctx_x18_x30_s, reserved) == 0x68, "ctx_x18_x30_s.reserved");

typedef struct ctx_x18_x30_s ctx_x18_x30_t;

struct ctx_x4_x17_s {
  el2_reg_t    x4;
  el2_reg_t    x5;
  el2_reg_t    x6;
  el2_reg_t    x7;
  el2_reg_t    x8;
  el2_reg_t    x9;
  el2_reg_t    x10;
  el2_reg_t    x11;
  el2_reg_t    x12;
  el2_reg_t    x13;
  el2_reg_t    x14;
  el2_reg_t    x15;
  el2_reg_t    x16;
  el2_reg_t    x17;
};

_Static_assert (sizeof (struct ctx_x4_x17_s) == 0x70, "ctx_x4_x17_s");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x4) == 0x0, "ctx_x4_x17_s.x4");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x5) == 0x8, "ctx_x4_x17_s.x5");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x6) == 0x10, "ctx_x4_x17_s.x6");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x7) == 0x18, "ctx_x4_x17_s.x7");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x8) == 0x20, "ctx_x4_x17_s.x8");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x9) == 0x28, "ctx_x4_x17_s.x9");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x10) == 0x30, "ctx_x4_x17_s.x10");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x11) == 0x38, "ctx_x4_x17_s.x11");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x12) == 0x40, "ctx_x4_x17_s.x12");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x13) == 0x48, "ctx_x4_x17_s.x13");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x14) == 0x50, "ctx_x4_x17_s.x14");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x15) == 0x58, "ctx_x4_x17_s.x15");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x16) == 0x60, "ctx_x4_x17_s.x16");

_Static_assert (__builtin_offsetof (struct ctx_x4_x17_s, x17) == 0x68, "ctx_x4_x17_s.x17");

typedef struct ctx_x4_x17_s ctx_x4_x17_t;

struct ctx_gpregs_t_s {
  el2_reg_t    func_id;
  el2_reg_t    param_list_id;
  el2_reg_t    param0;
  el2_reg_t    param1;
  el2_reg_t    param2;
  el2_reg_t    param3;
  el2_reg_t    session_id;
  el2_reg_t    hyp_client_id;
  el2_reg_t    param4;
  el2_reg_t    param5;
  el2_reg_t    param6;
  el2_reg_t    param7;
  el2_reg_t    param8;
  el2_reg_t    param9;
};

_Static_assert (sizeof (struct ctx_gpregs_t_s) == 0x70, "ctx_gpregs_t_s");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, func_id) == 0x0, "ctx_gpregs_t_s.func_id");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, param_list_id) == 0x8, "ctx_gpregs_t_s.param_list_id");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, param0) == 0x10, "ctx_gpregs_t_s.param0");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, param1) == 0x18, "ctx_gpregs_t_s.param1");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, param2) == 0x20, "ctx_gpregs_t_s.param2");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, param3) == 0x28, "ctx_gpregs_t_s.param3");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, session_id) == 0x30, "ctx_gpregs_t_s.session_id");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, hyp_client_id) == 0x38, "ctx_gpregs_t_s.hyp_client_id");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, param4) == 0x40, "ctx_gpregs_t_s.param4");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, param5) == 0x48, "ctx_gpregs_t_s.param5");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, param6) == 0x50, "ctx_gpregs_t_s.param6");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, param7) == 0x58, "ctx_gpregs_t_s.param7");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, param8) == 0x60, "ctx_gpregs_t_s.param8");

_Static_assert (__builtin_offsetof (struct ctx_gpregs_t_s, param9) == 0x68, "ctx_gpregs_t_s.param9");

typedef struct ctx_gpregs_t_s ctx_gpregs_t;

struct ctx_reg_s {
  ctx_x18_x30_t    smc64_callee_saved;
  ctx_x4_x17_t     smc32_callee_saved;
  ctx_gpregs_t     in;
};

_Static_assert (sizeof (struct ctx_reg_s) == 0x150, "ctx_reg_s");

_Static_assert (__builtin_offsetof (struct ctx_reg_s, smc64_callee_saved) == 0x0, "ctx_reg_s.smc64_callee_saved");

_Static_assert (__builtin_offsetof (struct ctx_reg_s, smc32_callee_saved) == 0x70, "ctx_reg_s.smc32_callee_saved");

_Static_assert (__builtin_offsetof (struct ctx_reg_s, in) == 0xe0, "ctx_reg_s.in");

typedef uint64 (*hyp_syscall_func_t)(
  );

struct hyp_syscall_entry_s {
  uint32                reserved;
  uint32                smc_id;
  uint32                param_id;
  uint32                flags;
  hyp_syscall_func_t    func;
};

_Static_assert (sizeof (struct hyp_syscall_entry_s) == 0x18, "hyp_syscall_entry_s");

_Static_assert (__builtin_offsetof (struct hyp_syscall_entry_s, reserved) == 0x0, "hyp_syscall_entry_s.reserved");

_Static_assert (__builtin_offsetof (struct hyp_syscall_entry_s, smc_id) == 0x4, "hyp_syscall_entry_s.smc_id");

_Static_assert (__builtin_offsetof (struct hyp_syscall_entry_s, param_id) == 0x8, "hyp_syscall_entry_s.param_id");

_Static_assert (__builtin_offsetof (struct hyp_syscall_entry_s, flags) == 0xc, "hyp_syscall_entry_s.flags");

_Static_assert (__builtin_offsetof (struct hyp_syscall_entry_s, func) == 0x10, "hyp_syscall_entry_s.func");

struct __anon_5e58 {
  const void    **start;
  const void    **end;
};

_Static_assert (sizeof (struct __anon_5e58) == 0x10, "__anon_5e58");

_Static_assert (__builtin_offsetof (struct __anon_5e58, start) == 0x0, "__anon_5e58.start");

_Static_assert (__builtin_offsetof (struct __anon_5e58, end) == 0x8, "__anon_5e58.end");

enum __anon_VMMapStatus_t {
  VM_UNMAPPED                = 0,
  VM_MAPPED                  = 1,
  VM_PARTIAL_MAPPED          = 2,
  VM_INVALID_MAP_STATUS      = 3,
  VM_MAPPED_NON_IDEM         = 4,
  VM_PARTIAL_MAPPED_NON_IDEM = 5,
  VM_TABLE_OUT_OF_MEM        = 6,
};

enum smc_processing_status_e {
  E_SMC_DONE_PROCESSING = 0,
  E_SMC_CONT_PROCESSING = 1,
};

enum hyp_msg_rouing_e {
  MSG_ROUTE_TO_TZ      = 0,
  MSG_ROUTE_TO_LOCAL   = 1,
  MSG_ROUTE_TO_EL1     = 2,
  MSG_ROUTE_TO_APP_MGR = 3,
  MSG_ROUTE_TO_NULL    = 4,
};

typedef int (*tzbsp_syscall_func_t)(
  );

struct tzbsp_syscall_entry_s {
  uint32                  mink_service_id;
  uint32                  smc_id;
  uint32                  param_id;
  uint32                  flags;
  tzbsp_syscall_func_t    func;
};

_Static_assert (sizeof (struct tzbsp_syscall_entry_s) == 0x18, "tzbsp_syscall_entry_s");

_Static_assert (__builtin_offsetof (struct tzbsp_syscall_entry_s, mink_service_id) == 0x0, "tzbsp_syscall_entry_s.mink_service_id");

_Static_assert (__builtin_offsetof (struct tzbsp_syscall_entry_s, smc_id) == 0x4, "tzbsp_syscall_entry_s.smc_id");

_Static_assert (__builtin_offsetof (struct tzbsp_syscall_entry_s, param_id) == 0x8, "tzbsp_syscall_entry_s.param_id");

_Static_assert (__builtin_offsetof (struct tzbsp_syscall_entry_s, flags) == 0xc, "tzbsp_syscall_entry_s.flags");

_Static_assert (__builtin_offsetof (struct tzbsp_syscall_entry_s, func) == 0x10, "tzbsp_syscall_entry_s.func");

typedef unsigned long long uintptr_t;

typedef uintptr_t uintnt;

struct tzbsp_smc_rsp_s {
  uintnt    rsp[6];
  uintnt    return_to_tee;
};

_Static_assert (sizeof (struct tzbsp_smc_rsp_s) == 0x38, "tzbsp_smc_rsp_s");

_Static_assert (__builtin_offsetof (struct tzbsp_smc_rsp_s, rsp) == 0x0, "tzbsp_smc_rsp_s.rsp");

_Static_assert (__builtin_offsetof (struct tzbsp_smc_rsp_s, return_to_tee) == 0x30, "tzbsp_smc_rsp_s.return_to_tee");

typedef struct hyp_smc_result_s hyp_smc_rsp_t;

struct smc_result_t_s {
  el2_reg_t        ret;
  hyp_smc_rsp_t    rsp;
  el2_reg_t        sp;
  el2_reg_t        reserved;
};

_Static_assert (sizeof (struct smc_result_t_s) == 0x30, "smc_result_t_s");

_Static_assert (__builtin_offsetof (struct smc_result_t_s, ret) == 0x0, "smc_result_t_s.ret");

_Static_assert (__builtin_offsetof (struct smc_result_t_s, rsp) == 0x8, "smc_result_t_s.rsp");

_Static_assert (__builtin_offsetof (struct smc_result_t_s, sp) == 0x20, "smc_result_t_s.sp");

_Static_assert (__builtin_offsetof (struct smc_result_t_s, reserved) == 0x28, "smc_result_t_s.reserved");

struct hlos_boot_params_s {
  uintptr_t    el1_x0;
  uintptr_t    el1_x1;
  uintptr_t    el1_x2;
  uintptr_t    el1_x3;
  uintptr_t    el1_x4;
  uintptr_t    el1_x5;
  uintptr_t    el1_x6;
  uintptr_t    el1_x7;
  uintptr_t    el1_x8;
  uintptr_t    el1_elr;
};

_Static_assert (sizeof (struct hlos_boot_params_s) == 0x50, "hlos_boot_params_s");

_Static_assert (__builtin_offsetof (struct hlos_boot_params_s, el1_x0) == 0x0, "hlos_boot_params_s.el1_x0");

_Static_assert (__builtin_offsetof (struct hlos_boot_params_s, el1_x1) == 0x8, "hlos_boot_params_s.el1_x1");

_Static_assert (__builtin_offsetof (struct hlos_boot_params_s, el1_x2) == 0x10, "hlos_boot_params_s.el1_x2");

_Static_assert (__builtin_offsetof (struct hlos_boot_params_s, el1_x3) == 0x18, "hlos_boot_params_s.el1_x3");

_Static_assert (__builtin_offsetof (struct hlos_boot_params_s, el1_x4) == 0x20, "hlos_boot_params_s.el1_x4");

_Static_assert (__builtin_offsetof (struct hlos_boot_params_s, el1_x5) == 0x28, "hlos_boot_params_s.el1_x5");

_Static_assert (__builtin_offsetof (struct hlos_boot_params_s, el1_x6) == 0x30, "hlos_boot_params_s.el1_x6");

_Static_assert (__builtin_offsetof (struct hlos_boot_params_s, el1_x7) == 0x38, "hlos_boot_params_s.el1_x7");

_Static_assert (__builtin_offsetof (struct hlos_boot_params_s, el1_x8) == 0x40, "hlos_boot_params_s.el1_x8");

_Static_assert (__builtin_offsetof (struct hlos_boot_params_s, el1_elr) == 0x48, "hlos_boot_params_s.el1_elr");

enum __anon_stack_usage_operation {
  ALLOC  = 1,
  FREE   = 2,
  RETURN = 3,
};

typedef enum __anon_stack_usage_operation stack_usage_operation;

struct __anon_hyp_dynamic_stack_usage_log_t {
  uint8                    cpuid;
  uint8                    stackid;
  uint8                    pad;
  uint8                    pad2;
  stack_usage_operation    operation;
  uint64                   sp;
};

_Static_assert (sizeof (struct __anon_hyp_dynamic_stack_usage_log_t) == 0x10, "__anon_hyp_dynamic_stack_usage_log_t");

_Static_assert (__builtin_offsetof (struct __anon_hyp_dynamic_stack_usage_log_t, cpuid) == 0x0, "__anon_hyp_dynamic_stack_usage_log_t.cpuid");

_Static_assert (__builtin_offsetof (struct __anon_hyp_dynamic_stack_usage_log_t, stackid) == 0x1, "__anon_hyp_dynamic_stack_usage_log_t.stackid");

_Static_assert (__builtin_offsetof (struct __anon_hyp_dynamic_stack_usage_log_t, pad) == 0x2, "__anon_hyp_dynamic_stack_usage_log_t.pad");

_Static_assert (__builtin_offsetof (struct __anon_hyp_dynamic_stack_usage_log_t, pad2) == 0x3, "__anon_hyp_dynamic_stack_usage_log_t.pad2");

_Static_assert (__builtin_offsetof (struct __anon_hyp_dynamic_stack_usage_log_t, operation) == 0x4, "__anon_hyp_dynamic_stack_usage_log_t.operation");

_Static_assert (__builtin_offsetof (struct __anon_hyp_dynamic_stack_usage_log_t, sp) == 0x8, "__anon_hyp_dynamic_stack_usage_log_t.sp");

typedef struct ctx_reg_s ctx_reg_t;

struct __anon_hyp_smc_percore_t {
  uint64       sp_percore;
  uint64       dynamic_sp;
  uint64       int_handler;
  el2_reg_t    *resume_data;
  ctx_reg_t    *ctx_p;
  uint64       sid;
};

_Static_assert (sizeof (struct __anon_hyp_smc_percore_t) == 0x30, "__anon_hyp_smc_percore_t");

_Static_assert (__builtin_offsetof (struct __anon_hyp_smc_percore_t, sp_percore) == 0x0, "__anon_hyp_smc_percore_t.sp_percore");

_Static_assert (__builtin_offsetof (struct __anon_hyp_smc_percore_t, dynamic_sp) == 0x8, "__anon_hyp_smc_percore_t.dynamic_sp");

_Static_assert (__builtin_offsetof (struct __anon_hyp_smc_percore_t, int_handler) == 0x10, "__anon_hyp_smc_percore_t.int_handler");

_Static_assert (__builtin_offsetof (struct __anon_hyp_smc_percore_t, resume_data) == 0x18, "__anon_hyp_smc_percore_t.resume_data");

_Static_assert (__builtin_offsetof (struct __anon_hyp_smc_percore_t, ctx_p) == 0x20, "__anon_hyp_smc_percore_t.ctx_p");

_Static_assert (__builtin_offsetof (struct __anon_hyp_smc_percore_t, sid) == 0x28, "__anon_hyp_smc_percore_t.sid");

typedef struct __anon_hyp_smc_percore_t hyp_smc_percore_t;

struct __anon_hyp_smc_int_data_t {
  uint64       sid;
  uint64       sp;
  el2_reg_t    *resume_data;
  uint32       smc_id;
  uint8        sp_id;
};

_Static_assert (sizeof (struct __anon_hyp_smc_int_data_t) == 0x20, "__anon_hyp_smc_int_data_t");

_Static_assert (__builtin_offsetof (struct __anon_hyp_smc_int_data_t, sid) == 0x0, "__anon_hyp_smc_int_data_t.sid");

_Static_assert (__builtin_offsetof (struct __anon_hyp_smc_int_data_t, sp) == 0x8, "__anon_hyp_smc_int_data_t.sp");

_Static_assert (__builtin_offsetof (struct __anon_hyp_smc_int_data_t, resume_data) == 0x10, "__anon_hyp_smc_int_data_t.resume_data");

_Static_assert (__builtin_offsetof (struct __anon_hyp_smc_int_data_t, smc_id) == 0x18, "__anon_hyp_smc_int_data_t.smc_id");

_Static_assert (__builtin_offsetof (struct __anon_hyp_smc_int_data_t, sp_id) == 0x1c, "__anon_hyp_smc_int_data_t.sp_id");

typedef struct __anon_hyp_smc_int_data_t hyp_smc_int_data_t;

struct __anon_hyp_tzComm_data_t {
  hyp_smc_percore_t     percore_stg[8];
  hyp_smc_int_data_t    session_list[1];
  el2_reg_t             *resume_data;
  uint64                resume_addr;
  uint32                dynamic_stack_usage[9];
  uint8                 dynamic_sp_id[8];
  uint32                int_smc_id;
  uint32                executing_id[8];
  uint32                cur_int_session_ind;
};

_Static_assert (sizeof (struct __anon_hyp_tzComm_data_t) == 0x208, "__anon_hyp_tzComm_data_t");

_Static_assert (__builtin_offsetof (struct __anon_hyp_tzComm_data_t, percore_stg) == 0x0, "__anon_hyp_tzComm_data_t.percore_stg");

_Static_assert (__builtin_offsetof (struct __anon_hyp_tzComm_data_t, session_list) == 0x180, "__anon_hyp_tzComm_data_t.session_list");

_Static_assert (__builtin_offsetof (struct __anon_hyp_tzComm_data_t, resume_data) == 0x1a0, "__anon_hyp_tzComm_data_t.resume_data");

_Static_assert (__builtin_offsetof (struct __anon_hyp_tzComm_data_t, resume_addr) == 0x1a8, "__anon_hyp_tzComm_data_t.resume_addr");

_Static_assert (__builtin_offsetof (struct __anon_hyp_tzComm_data_t, dynamic_stack_usage) == 0x1b0, "__anon_hyp_tzComm_data_t.dynamic_stack_usage");

_Static_assert (__builtin_offsetof (struct __anon_hyp_tzComm_data_t, dynamic_sp_id) == 0x1d4, "__anon_hyp_tzComm_data_t.dynamic_sp_id");

_Static_assert (__builtin_offsetof (struct __anon_hyp_tzComm_data_t, int_smc_id) == 0x1dc, "__anon_hyp_tzComm_data_t.int_smc_id");

_Static_assert (__builtin_offsetof (struct __anon_hyp_tzComm_data_t, executing_id) == 0x1e0, "__anon_hyp_tzComm_data_t.executing_id");

_Static_assert (__builtin_offsetof (struct __anon_hyp_tzComm_data_t, cur_int_session_ind) == 0x200, "__anon_hyp_tzComm_data_t.cur_int_session_ind");

struct __anon_hyp_EL1_SP_Info_t {
  uint64    percore_sp_stg[8];
};

_Static_assert (sizeof (struct __anon_hyp_EL1_SP_Info_t) == 0x40, "__anon_hyp_EL1_SP_Info_t");

_Static_assert (__builtin_offsetof (struct __anon_hyp_EL1_SP_Info_t, percore_sp_stg) == 0x0, "__anon_hyp_EL1_SP_Info_t.percore_sp_stg");

struct secure_adsp_table_entry_s {
  uint64    address;
  uint64    size;
  uint32    is_old_entry;
  uint32    is_done;
};

_Static_assert (sizeof (struct secure_adsp_table_entry_s) == 0x18, "secure_adsp_table_entry_s");

_Static_assert (__builtin_offsetof (struct secure_adsp_table_entry_s, address) == 0x0, "secure_adsp_table_entry_s.address");

_Static_assert (__builtin_offsetof (struct secure_adsp_table_entry_s, size) == 0x8, "secure_adsp_table_entry_s.size");

_Static_assert (__builtin_offsetof (struct secure_adsp_table_entry_s, is_old_entry) == 0x10, "secure_adsp_table_entry_s.is_old_entry");

_Static_assert (__builtin_offsetof (struct secure_adsp_table_entry_s, is_done) == 0x14, "secure_adsp_table_entry_s.is_done");

struct local_hyp_table_entry_s {
  uint64    address;
  uint64    size;
};

_Static_assert (sizeof (struct local_hyp_table_entry_s) == 0x10, "local_hyp_table_entry_s");

_Static_assert (__builtin_offsetof (struct local_hyp_table_entry_s, address) == 0x0, "local_hyp_table_entry_s.address");

_Static_assert (__builtin_offsetof (struct local_hyp_table_entry_s, size) == 0x8, "local_hyp_table_entry_s.size");

struct hyp_memprot_dstVM_perm_info_s {
  uint32    dstVM;
  uint32    dstVMperm;
  uint64    ctx;
  uint32    ctxsize;
};

_Static_assert (sizeof (struct hyp_memprot_dstVM_perm_info_s) == 0x18, "hyp_memprot_dstVM_perm_info_s");

_Static_assert (__builtin_offsetof (struct hyp_memprot_dstVM_perm_info_s, dstVM) == 0x0, "hyp_memprot_dstVM_perm_info_s.dstVM");

_Static_assert (__builtin_offsetof (struct hyp_memprot_dstVM_perm_info_s, dstVMperm) == 0x4, "hyp_memprot_dstVM_perm_info_s.dstVMperm");

_Static_assert (__builtin_offsetof (struct hyp_memprot_dstVM_perm_info_s, ctx) == 0x8, "hyp_memprot_dstVM_perm_info_s.ctx");

_Static_assert (__builtin_offsetof (struct hyp_memprot_dstVM_perm_info_s, ctxsize) == 0x10, "hyp_memprot_dstVM_perm_info_s.ctxsize");

typedef struct __anon_md_global_toc_type md_global_toc_type;

struct __anon_md_ss_region {
  uint8     region_name[16];
  uint32    Seq_num;
  uint32    md_valid;
  uint64    region_base_address;
  uint64    region_size;
};

_Static_assert (sizeof (struct __anon_md_ss_region) == 0x28, "__anon_md_ss_region");

_Static_assert (__builtin_offsetof (struct __anon_md_ss_region, region_name) == 0x0, "__anon_md_ss_region.region_name");

_Static_assert (__builtin_offsetof (struct __anon_md_ss_region, Seq_num) == 0x10, "__anon_md_ss_region.Seq_num");

_Static_assert (__builtin_offsetof (struct __anon_md_ss_region, md_valid) == 0x14, "__anon_md_ss_region.md_valid");

_Static_assert (__builtin_offsetof (struct __anon_md_ss_region, region_base_address) == 0x18, "__anon_md_ss_region.region_base_address");

_Static_assert (__builtin_offsetof (struct __anon_md_ss_region, region_size) == 0x20, "__anon_md_ss_region.region_size");

typedef struct __anon_md_ss_region md_ss_region;

struct __anon_md_hyp_info_type {
  uint32                md_init_status;
  uint32                md_error;
  md_global_toc_type    *global_toc;
  md_ss_region (*md_regions)[1];
};

_Static_assert (sizeof (struct __anon_md_hyp_info_type) == 0x18, "__anon_md_hyp_info_type");

_Static_assert (__builtin_offsetof (struct __anon_md_hyp_info_type, md_init_status) == 0x0, "__anon_md_hyp_info_type.md_init_status");

_Static_assert (__builtin_offsetof (struct __anon_md_hyp_info_type, md_error) == 0x4, "__anon_md_hyp_info_type.md_error");

_Static_assert (__builtin_offsetof (struct __anon_md_hyp_info_type, global_toc) == 0x8, "__anon_md_hyp_info_type.global_toc");

_Static_assert (__builtin_offsetof (struct __anon_md_hyp_info_type, md_regions) == 0x10, "__anon_md_hyp_info_type.md_regions");

struct __anon_md_ss_toc_type {
  uint32    md_ss_toc_init;
  uint32    md_ss_enable_status;
  uint32    encryption_status;
  uint32    encryption_required;
  uint32    ss_region_count;
  uint64    md_ss_smem_regions_baseptr;
};

_Static_assert (sizeof (struct __anon_md_ss_toc_type) == 0x20, "__anon_md_ss_toc_type");

_Static_assert (__builtin_offsetof (struct __anon_md_ss_toc_type, md_ss_toc_init) == 0x0, "__anon_md_ss_toc_type.md_ss_toc_init");

_Static_assert (__builtin_offsetof (struct __anon_md_ss_toc_type, md_ss_enable_status) == 0x4, "__anon_md_ss_toc_type.md_ss_enable_status");

_Static_assert (__builtin_offsetof (struct __anon_md_ss_toc_type, encryption_status) == 0x8, "__anon_md_ss_toc_type.encryption_status");

_Static_assert (__builtin_offsetof (struct __anon_md_ss_toc_type, encryption_required) == 0xc, "__anon_md_ss_toc_type.encryption_required");

_Static_assert (__builtin_offsetof (struct __anon_md_ss_toc_type, ss_region_count) == 0x10, "__anon_md_ss_toc_type.ss_region_count");

_Static_assert (__builtin_offsetof (struct __anon_md_ss_toc_type, md_ss_smem_regions_baseptr) == 0x18, "__anon_md_ss_toc_type.md_ss_smem_regions_baseptr");

typedef struct __anon_md_ss_toc_type md_ss_toc_type;

struct __anon_md_global_toc_type {
  uint32            md_toc_init;
  uint32            md_revision;
  uint32            md_enable_status;
  md_ss_toc_type    md_ss_toc[9];
};

_Static_assert (sizeof (struct __anon_md_global_toc_type) == 0x130, "__anon_md_global_toc_type");

_Static_assert (__builtin_offsetof (struct __anon_md_global_toc_type, md_toc_init) == 0x0, "__anon_md_global_toc_type.md_toc_init");

_Static_assert (__builtin_offsetof (struct __anon_md_global_toc_type, md_revision) == 0x4, "__anon_md_global_toc_type.md_revision");

_Static_assert (__builtin_offsetof (struct __anon_md_global_toc_type, md_enable_status) == 0x8, "__anon_md_global_toc_type.md_enable_status");

_Static_assert (__builtin_offsetof (struct __anon_md_global_toc_type, md_ss_toc) == 0x10, "__anon_md_global_toc_type.md_ss_toc");

enum __anon_md_subsys_type {
  MD_SS_HLOS    = 0,
  MD_SS_QSEE    = 1,
  MD_SS_QHEE    = 2,
  MD_SS_MPSS    = 3,
  MD_SS_CNSS    = 4,
  MD_SS_LPASS   = 5,
  MD_SS_SLPI    = 6,
  MD_SS_CSS     = 7,
  MD_SS_SP      = 8,
  MD_SS_MAX     = 9,
  MD_SS_UNKNOWN = 2147483647,
};

typedef struct mem_block_header_struct mem_block_header_type;

typedef int (*mem_lock_fnc_type)(
  void *
  );

typedef int (*mem_free_fnc_type)(
  void *
  );

struct _BIN {
  mem_block_header_type    *firstNode;
  mem_block_header_type    *lastNode;
  uint16                   binToUseForMalloc;
  uint32                   totalNodes;
};

_Static_assert (sizeof (struct _BIN) == 0x18, "_BIN");

_Static_assert (__builtin_offsetof (struct _BIN, firstNode) == 0x0, "_BIN.firstNode");

_Static_assert (__builtin_offsetof (struct _BIN, lastNode) == 0x8, "_BIN.lastNode");

_Static_assert (__builtin_offsetof (struct _BIN, binToUseForMalloc) == 0x10, "_BIN.binToUseForMalloc");

_Static_assert (__builtin_offsetof (struct _BIN, totalNodes) == 0x14, "_BIN.totalNodes");

typedef struct _BIN binStruct;

struct _mem_heap_section {
  mem_block_header_type    *start_addr;
  uint32                   size;
  mem_block_header_type    *last_block;
};

_Static_assert (sizeof (struct _mem_heap_section) == 0x18, "_mem_heap_section");

_Static_assert (__builtin_offsetof (struct _mem_heap_section, start_addr) == 0x0, "_mem_heap_section.start_addr");

_Static_assert (__builtin_offsetof (struct _mem_heap_section, size) == 0x8, "_mem_heap_section.size");

_Static_assert (__builtin_offsetof (struct _mem_heap_section, last_block) == 0x10, "_mem_heap_section.last_block");

typedef struct _mem_heap_section mem_heap_section;

struct mem_heap_struct {
  uint32                   magic_num;
  mem_block_header_type    *first_block;
  mem_block_header_type    *next_block;
  uint32                   total_blocks;
  uint32                   total_bytes;
  uint32                   used_bytes;
  uint32                   max_used;
  uint32                   max_request;
  mem_lock_fnc_type        lock_fnc_ptr;
  mem_free_fnc_type        free_fnc_ptr;
  binStruct                BIN[16];
  uint32                   legacy_check;
  void                     *memheap_crit_sect;
  uint16                   magic_num_free;
  uint16                   magic_num_used;
  uint16                   magic_num_index;
  mem_heap_section         sections[4];
  uint16                   number_of_sections;
};

_Static_assert (sizeof (struct mem_heap_struct) == 0x240, "mem_heap_struct");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, magic_num) == 0x0, "mem_heap_struct.magic_num");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, first_block) == 0x8, "mem_heap_struct.first_block");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, next_block) == 0x10, "mem_heap_struct.next_block");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, total_blocks) == 0x18, "mem_heap_struct.total_blocks");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, total_bytes) == 0x1c, "mem_heap_struct.total_bytes");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, used_bytes) == 0x20, "mem_heap_struct.used_bytes");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, max_used) == 0x24, "mem_heap_struct.max_used");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, max_request) == 0x28, "mem_heap_struct.max_request");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, lock_fnc_ptr) == 0x30, "mem_heap_struct.lock_fnc_ptr");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, free_fnc_ptr) == 0x38, "mem_heap_struct.free_fnc_ptr");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, BIN) == 0x40, "mem_heap_struct.BIN");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, legacy_check) == 0x1c0, "mem_heap_struct.legacy_check");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, memheap_crit_sect) == 0x1c8, "mem_heap_struct.memheap_crit_sect");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, magic_num_free) == 0x1d0, "mem_heap_struct.magic_num_free");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, magic_num_used) == 0x1d2, "mem_heap_struct.magic_num_used");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, magic_num_index) == 0x1d4, "mem_heap_struct.magic_num_index");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, sections) == 0x1d8, "mem_heap_struct.sections");

_Static_assert (__builtin_offsetof (struct mem_heap_struct, number_of_sections) == 0x238, "mem_heap_struct.number_of_sections");

union __anon_a93c {
  uint32    next_freeBlk_forw_offset;
  uint32    caller_ptr;
};

_Static_assert (sizeof (union __anon_a93c) == 0x4, "__anon_a93c");

struct mem_block_header_struct {
  uint16           header_guard;
  unsigned char    extra;
  // Plain char in stock, which is unsigned on AArch64 ELF but signed here.
  unsigned char    section_index            : 4;
  unsigned char    start_flag               : 1;
  unsigned char    free_flag                : 1;
  unsigned char    next_freeBlk_offset_sign : 1;
  unsigned char    last_flag                : 1;
  uint32           forw_offset;
  uint32           prev_block_forw_offset;
  union {
    uint32    next_freeBlk_forw_offset;
    uint32    caller_ptr;
  };
};

_Static_assert (sizeof (struct mem_block_header_struct) == 0x10, "mem_block_header_struct");

_Static_assert (__builtin_offsetof (struct mem_block_header_struct, header_guard) == 0x0, "mem_block_header_struct.header_guard");

_Static_assert (__builtin_offsetof (struct mem_block_header_struct, extra) == 0x2, "mem_block_header_struct.extra");

_Static_assert (__builtin_offsetof (struct mem_block_header_struct, forw_offset) == 0x4, "mem_block_header_struct.forw_offset");

_Static_assert (__builtin_offsetof (struct mem_block_header_struct, prev_block_forw_offset) == 0x8, "mem_block_header_struct.prev_block_forw_offset");

struct mem_magic_number_struct_type {
  uint32    *magic_num;
  uint16    *magic_num_index_array;
  uint16    magic_num_index;
};

_Static_assert (sizeof (struct mem_magic_number_struct_type) == 0x18, "mem_magic_number_struct_type");

_Static_assert (__builtin_offsetof (struct mem_magic_number_struct_type, magic_num) == 0x0, "mem_magic_number_struct_type.magic_num");

_Static_assert (__builtin_offsetof (struct mem_magic_number_struct_type, magic_num_index_array) == 0x8, "mem_magic_number_struct_type.magic_num_index_array");

_Static_assert (__builtin_offsetof (struct mem_magic_number_struct_type, magic_num_index) == 0x10, "mem_magic_number_struct_type.magic_num_index");

enum __anon_af1c {
  E_HYP_VIRT_SMMU      = 0,
  E_HYP_VIRT_DCC       = 1,
  E_HYP_VIRT_SUPPORTED = 2,
  E_HYP_VIRT_MAX       = 2147483647,
};

enum SMMUDeviceId_t {
  SMMU_APPS_TCU            = 0,
  SMMU_MMSS_OXILI          = 1,
  SMMU_MASTER_DEV_ID_COUNT = 2,
  SMMU_MASTER_DEV_ID_SIZE  = 2147483647,
};

struct teec_shm {
  void      *buffer;
  uint64    size;
  uint64    flags;
  void      *imp;
};

_Static_assert (sizeof (struct teec_shm) == 0x20, "teec_shm");

_Static_assert (__builtin_offsetof (struct teec_shm, buffer) == 0x0, "teec_shm.buffer");

_Static_assert (__builtin_offsetof (struct teec_shm, size) == 0x8, "teec_shm.size");

_Static_assert (__builtin_offsetof (struct teec_shm, flags) == 0x10, "teec_shm.flags");

_Static_assert (__builtin_offsetof (struct teec_shm, imp) == 0x18, "teec_shm.imp");

struct hyp_addr_range_info_s {
  uint64    addr_start;
  uint32    size;
};

_Static_assert (sizeof (struct hyp_addr_range_info_s) == 0x10, "hyp_addr_range_info_s");

_Static_assert (__builtin_offsetof (struct hyp_addr_range_info_s, addr_start) == 0x0, "hyp_addr_range_info_s.addr_start");

_Static_assert (__builtin_offsetof (struct hyp_addr_range_info_s, size) == 0x8, "hyp_addr_range_info_s.size");

enum hyp_msg_state_e {
  MSG_STATE_NULL        = 0,
  MSG_STATE_INIT        = 1,
  MSG_STATE_LOCAL       = 2,
  MSG_STATE_SENT        = 3,
  MSG_STAGE_INTERRUPTED = 4,
};

typedef enum hyp_msg_state_e hyp_msg_state_t;

typedef struct hyp_syscall_entry_s hyp_syscall_entry_t;

struct hyp_msg_tracker_s {
  uint32                 msg_id;
  uint32                 avmid;
  hyp_msg_state_t        state;
  uint32                 policy;
  hyp_syscall_entry_t    *syscall_ref;
};

_Static_assert (sizeof (struct hyp_msg_tracker_s) == 0x18, "hyp_msg_tracker_s");

_Static_assert (__builtin_offsetof (struct hyp_msg_tracker_s, msg_id) == 0x0, "hyp_msg_tracker_s.msg_id");

_Static_assert (__builtin_offsetof (struct hyp_msg_tracker_s, avmid) == 0x4, "hyp_msg_tracker_s.avmid");

_Static_assert (__builtin_offsetof (struct hyp_msg_tracker_s, state) == 0x8, "hyp_msg_tracker_s.state");

_Static_assert (__builtin_offsetof (struct hyp_msg_tracker_s, policy) == 0xc, "hyp_msg_tracker_s.policy");

_Static_assert (__builtin_offsetof (struct hyp_msg_tracker_s, syscall_ref) == 0x10, "hyp_msg_tracker_s.syscall_ref");

union __anon_c879 {
  uint32    next_freeBlk_forw_offset;
  uint32    caller_ptr;
};

_Static_assert (sizeof (union __anon_c879) == 0x4, "__anon_c879");

struct teec_context {
  void    *context;
};

_Static_assert (sizeof (struct teec_context) == 0x8, "teec_context");

_Static_assert (__builtin_offsetof (struct teec_context, context) == 0x0, "teec_context.context");

typedef struct hyp_memory_node_t hyp_memory_node_t;

struct hyp_memory_node_t {
  hyp_memory_node_t    *next;
  uint64_t             address;
  uint64_t             size;
};

_Static_assert (sizeof (struct hyp_memory_node_t) == 0x18, "hyp_memory_node_t");

_Static_assert (__builtin_offsetof (struct hyp_memory_node_t, next) == 0x0, "hyp_memory_node_t.next");

_Static_assert (__builtin_offsetof (struct hyp_memory_node_t, address) == 0x8, "hyp_memory_node_t.address");

_Static_assert (__builtin_offsetof (struct hyp_memory_node_t, size) == 0x10, "hyp_memory_node_t.size");

typedef struct __anon_XSDT_ACPI_TABLE XSDT_ACPI_TABLE;

typedef struct __anon_IMG_MEMORY_DESCRIPTOR IMG_MEMORY_DESCRIPTOR;

struct __anon_IMG_ENTRY_PARAMS {
  UINT16                   MajorVersion;
  UINT16                   MinorVersion;
  UINT16                   TableSize;
  UINT16                   Reserved1;
  UINT32                   Reserved2;
  UINT32                   NumberOfConfigurationEntries;
  XSDT_ACPI_TABLE          *ConfigurationTable;
  UINT32                   MemoryRegionsCount;
  UINT32                   MemoryRegionsEntrySize;
  IMG_MEMORY_DESCRIPTOR    *MemoryRegions;
  UINT64                   ImgDataSize;
  UINT64                   ImgDataPtr;
  UINT32                   ConfigFlags;
  UINT32                   Reserved3;
  VOID                     *Reserved4;
};

_Static_assert (sizeof (struct __anon_IMG_ENTRY_PARAMS) == 0x48, "__anon_IMG_ENTRY_PARAMS");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, MajorVersion) == 0x0, "__anon_IMG_ENTRY_PARAMS.MajorVersion");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, MinorVersion) == 0x2, "__anon_IMG_ENTRY_PARAMS.MinorVersion");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, TableSize) == 0x4, "__anon_IMG_ENTRY_PARAMS.TableSize");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, Reserved1) == 0x6, "__anon_IMG_ENTRY_PARAMS.Reserved1");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, Reserved2) == 0x8, "__anon_IMG_ENTRY_PARAMS.Reserved2");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, NumberOfConfigurationEntries) == 0xc, "__anon_IMG_ENTRY_PARAMS.NumberOfConfigurationEntries");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, ConfigurationTable) == 0x10, "__anon_IMG_ENTRY_PARAMS.ConfigurationTable");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, MemoryRegionsCount) == 0x18, "__anon_IMG_ENTRY_PARAMS.MemoryRegionsCount");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, MemoryRegionsEntrySize) == 0x1c, "__anon_IMG_ENTRY_PARAMS.MemoryRegionsEntrySize");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, MemoryRegions) == 0x20, "__anon_IMG_ENTRY_PARAMS.MemoryRegions");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, ImgDataSize) == 0x28, "__anon_IMG_ENTRY_PARAMS.ImgDataSize");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, ImgDataPtr) == 0x30, "__anon_IMG_ENTRY_PARAMS.ImgDataPtr");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, ConfigFlags) == 0x38, "__anon_IMG_ENTRY_PARAMS.ConfigFlags");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, Reserved3) == 0x3c, "__anon_IMG_ENTRY_PARAMS.Reserved3");

_Static_assert (__builtin_offsetof (struct __anon_IMG_ENTRY_PARAMS, Reserved4) == 0x40, "__anon_IMG_ENTRY_PARAMS.Reserved4");

struct __anon_ACPI_HEADER {
  UINT32    Signature;
  UINT32    Length;
  UINT8     Revision;
  UINT8     Checksum;
  UINT8     OEMID[6];
  UINT64    OEMTableID;
  UINT32    OEMRevision;
  UINT32    CreatorID;
  UINT32    CreatorRevision;
} __attribute__ ((packed));

_Static_assert (sizeof (struct __anon_ACPI_HEADER) == 0x24, "__anon_ACPI_HEADER");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_HEADER, Signature) == 0x0, "__anon_ACPI_HEADER.Signature");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_HEADER, Length) == 0x4, "__anon_ACPI_HEADER.Length");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_HEADER, Revision) == 0x8, "__anon_ACPI_HEADER.Revision");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_HEADER, Checksum) == 0x9, "__anon_ACPI_HEADER.Checksum");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_HEADER, OEMID) == 0xa, "__anon_ACPI_HEADER.OEMID");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_HEADER, OEMTableID) == 0x10, "__anon_ACPI_HEADER.OEMTableID");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_HEADER, OEMRevision) == 0x18, "__anon_ACPI_HEADER.OEMRevision");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_HEADER, CreatorID) == 0x1c, "__anon_ACPI_HEADER.CreatorID");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_HEADER, CreatorRevision) == 0x20, "__anon_ACPI_HEADER.CreatorRevision");

typedef struct __anon_ACPI_HEADER ACPI_HEADER;

struct __anon_XSDT_ACPI_TABLE {
  ACPI_HEADER    header;
 #if QHYP_SDM855
  UINT64         *description_header[];
 #else
  UINT64         *description_header[1];
 #endif
} __attribute__ ((packed));

#if QHYP_SDM855
_Static_assert (sizeof (struct __anon_XSDT_ACPI_TABLE) == 0x24, "__anon_XSDT_ACPI_TABLE");
#else
_Static_assert (sizeof (struct __anon_XSDT_ACPI_TABLE) == 0x2c, "__anon_XSDT_ACPI_TABLE");
#endif

_Static_assert (__builtin_offsetof (struct __anon_XSDT_ACPI_TABLE, header) == 0x0, "__anon_XSDT_ACPI_TABLE.header");

_Static_assert (__builtin_offsetof (struct __anon_XSDT_ACPI_TABLE, description_header) == 0x24, "__anon_XSDT_ACPI_TABLE.description_header");

typedef uint64_t EFI_PHYSICAL_ADDRESS;

typedef uint64_t EFI_VIRTUAL_ADDRESS;

struct __anon_EFI_MEMORY_DESCRIPTOR {
  UINT32                  Type;
  EFI_PHYSICAL_ADDRESS    PhysicalStart;
  EFI_VIRTUAL_ADDRESS     VirtualStart;
  UINT64                  NumberOfPages;
  UINT64                  Attribute;
};

_Static_assert (sizeof (struct __anon_EFI_MEMORY_DESCRIPTOR) == 0x28, "__anon_EFI_MEMORY_DESCRIPTOR");

_Static_assert (__builtin_offsetof (struct __anon_EFI_MEMORY_DESCRIPTOR, Type) == 0x0, "__anon_EFI_MEMORY_DESCRIPTOR.Type");

_Static_assert (__builtin_offsetof (struct __anon_EFI_MEMORY_DESCRIPTOR, PhysicalStart) == 0x8, "__anon_EFI_MEMORY_DESCRIPTOR.PhysicalStart");

_Static_assert (__builtin_offsetof (struct __anon_EFI_MEMORY_DESCRIPTOR, VirtualStart) == 0x10, "__anon_EFI_MEMORY_DESCRIPTOR.VirtualStart");

_Static_assert (__builtin_offsetof (struct __anon_EFI_MEMORY_DESCRIPTOR, NumberOfPages) == 0x18, "__anon_EFI_MEMORY_DESCRIPTOR.NumberOfPages");

_Static_assert (__builtin_offsetof (struct __anon_EFI_MEMORY_DESCRIPTOR, Attribute) == 0x20, "__anon_EFI_MEMORY_DESCRIPTOR.Attribute");

typedef struct __anon_EFI_MEMORY_DESCRIPTOR EFI_MEMORY_DESCRIPTOR;

struct __anon_IMG_MEMORY_DESCRIPTOR {
  EFI_MEMORY_DESCRIPTOR    EfiMemory;
  UINT64                   Flags;
};

_Static_assert (sizeof (struct __anon_IMG_MEMORY_DESCRIPTOR) == 0x30, "__anon_IMG_MEMORY_DESCRIPTOR");

_Static_assert (__builtin_offsetof (struct __anon_IMG_MEMORY_DESCRIPTOR, EfiMemory) == 0x0, "__anon_IMG_MEMORY_DESCRIPTOR.EfiMemory");

_Static_assert (__builtin_offsetof (struct __anon_IMG_MEMORY_DESCRIPTOR, Flags) == 0x28, "__anon_IMG_MEMORY_DESCRIPTOR.Flags");

enum __anon_IMG_LAUNCH_ACTION {
  HYP_IMG_VERSION      = 1,
  HYP_IMG_AUTHENTICATE = 2,
  HYP_IMG_MAP_MEMORY   = 3,
  HYP_IMG_LAUNCH       = 4,
  HYP_IMG_CANCEL       = 5,
  HYP_IMG_INVALID      = 6,
};

enum _RD_TIMER_TYPE {
  UnknownTimer = 0,
  QWdogTimer   = 1,
};

enum __anon_e06c {
  EfiReservedMemoryType      = 0,
  EfiLoaderCode              = 1,
  EfiLoaderData              = 2,
  EfiBootServicesCode        = 3,
  EfiBootServicesData        = 4,
  EfiRuntimeServicesCode     = 5,
  EfiRuntimeServicesData     = 6,
  EfiConventionalMemory      = 7,
  EfiUnusableMemory          = 8,
  EfiACPIReclaimMemory       = 9,
  EfiACPIMemoryNVS           = 10,
  EfiMemoryMappedIO          = 11,
  EfiMemoryMappedIOPortSpace = 12,
  EfiPalCode                 = 13,
  EfiMaxMemoryType           = 14,
};

struct __anon_SMC_TABLE_HEADER {
  UINT16    MajorVersion;
  UINT16    MinorVersion;
  UINT32    Size;
  UINT32    Action;
  UINT32    Reserved;
};

_Static_assert (sizeof (struct __anon_SMC_TABLE_HEADER) == 0x10, "__anon_SMC_TABLE_HEADER");

_Static_assert (__builtin_offsetof (struct __anon_SMC_TABLE_HEADER, MajorVersion) == 0x0, "__anon_SMC_TABLE_HEADER.MajorVersion");

_Static_assert (__builtin_offsetof (struct __anon_SMC_TABLE_HEADER, MinorVersion) == 0x2, "__anon_SMC_TABLE_HEADER.MinorVersion");

_Static_assert (__builtin_offsetof (struct __anon_SMC_TABLE_HEADER, Size) == 0x4, "__anon_SMC_TABLE_HEADER.Size");

_Static_assert (__builtin_offsetof (struct __anon_SMC_TABLE_HEADER, Action) == 0x8, "__anon_SMC_TABLE_HEADER.Action");

_Static_assert (__builtin_offsetof (struct __anon_SMC_TABLE_HEADER, Reserved) == 0xc, "__anon_SMC_TABLE_HEADER.Reserved");

typedef struct __anon_SMC_TABLE_HEADER SMC_TABLE_HEADER;

typedef struct __anon_SMC_MEMORY_MAPPING SMC_MEMORY_MAPPING;

struct __anon_SMC_PARAMETERS_MAP_MEMORY {
  SMC_TABLE_HEADER      Header;
  UINT32                MemoryMappingCount;
  UINT32                MemoryMappingSize;
  UINT32                MemoryMappingVersion;
  SMC_MEMORY_MAPPING    *MemoryMappings;
};

_Static_assert (sizeof (struct __anon_SMC_PARAMETERS_MAP_MEMORY) == 0x28, "__anon_SMC_PARAMETERS_MAP_MEMORY");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_MAP_MEMORY, Header) == 0x0, "__anon_SMC_PARAMETERS_MAP_MEMORY.Header");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_MAP_MEMORY, MemoryMappingCount) == 0x10, "__anon_SMC_PARAMETERS_MAP_MEMORY.MemoryMappingCount");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_MAP_MEMORY, MemoryMappingSize) == 0x14, "__anon_SMC_PARAMETERS_MAP_MEMORY.MemoryMappingSize");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_MAP_MEMORY, MemoryMappingVersion) == 0x18, "__anon_SMC_PARAMETERS_MAP_MEMORY.MemoryMappingVersion");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_MAP_MEMORY, MemoryMappings) == 0x20, "__anon_SMC_PARAMETERS_MAP_MEMORY.MemoryMappings");

struct __anon_SMC_MEMORY_MAPPING {
  UINT64       VirtualAddress;
  UINT64       PhysicalAddress;
  UINT64       Size;
  VMPerm_t     PermAttr;
  VMCache_t    CacheAttr;
  UINT64       Flags;
};

_Static_assert (sizeof (struct __anon_SMC_MEMORY_MAPPING) == 0x28, "__anon_SMC_MEMORY_MAPPING");

_Static_assert (__builtin_offsetof (struct __anon_SMC_MEMORY_MAPPING, VirtualAddress) == 0x0, "__anon_SMC_MEMORY_MAPPING.VirtualAddress");

_Static_assert (__builtin_offsetof (struct __anon_SMC_MEMORY_MAPPING, PhysicalAddress) == 0x8, "__anon_SMC_MEMORY_MAPPING.PhysicalAddress");

_Static_assert (__builtin_offsetof (struct __anon_SMC_MEMORY_MAPPING, Size) == 0x10, "__anon_SMC_MEMORY_MAPPING.Size");

_Static_assert (__builtin_offsetof (struct __anon_SMC_MEMORY_MAPPING, PermAttr) == 0x18, "__anon_SMC_MEMORY_MAPPING.PermAttr");

_Static_assert (__builtin_offsetof (struct __anon_SMC_MEMORY_MAPPING, CacheAttr) == 0x1c, "__anon_SMC_MEMORY_MAPPING.CacheAttr");

_Static_assert (__builtin_offsetof (struct __anon_SMC_MEMORY_MAPPING, Flags) == 0x20, "__anon_SMC_MEMORY_MAPPING.Flags");

struct __anon_SMC_PARAMETERS_AUTHENTICATE {
  SMC_TABLE_HEADER    Header;
  UINT64              ImageBase;
  UINT64              ImageSize;
  UINT64              TzAppDataBase;
  UINT64              TzAppDataSize;
};

_Static_assert (sizeof (struct __anon_SMC_PARAMETERS_AUTHENTICATE) == 0x30, "__anon_SMC_PARAMETERS_AUTHENTICATE");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_AUTHENTICATE, Header) == 0x0, "__anon_SMC_PARAMETERS_AUTHENTICATE.Header");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_AUTHENTICATE, ImageBase) == 0x10, "__anon_SMC_PARAMETERS_AUTHENTICATE.ImageBase");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_AUTHENTICATE, ImageSize) == 0x18, "__anon_SMC_PARAMETERS_AUTHENTICATE.ImageSize");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_AUTHENTICATE, TzAppDataBase) == 0x20, "__anon_SMC_PARAMETERS_AUTHENTICATE.TzAppDataBase");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_AUTHENTICATE, TzAppDataSize) == 0x28, "__anon_SMC_PARAMETERS_AUTHENTICATE.TzAppDataSize");

struct __anon_SMC_PARAMETERS_LAUNCH {
  SMC_TABLE_HEADER    Header;
  UINT64              ImageBase;
  UINT64              ImageSize;
  UINT64              ImgDataBase;
  UINT64              ImgDataSize;
  UINT64              ImageEntry;
};

_Static_assert (sizeof (struct __anon_SMC_PARAMETERS_LAUNCH) == 0x38, "__anon_SMC_PARAMETERS_LAUNCH");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_LAUNCH, Header) == 0x0, "__anon_SMC_PARAMETERS_LAUNCH.Header");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_LAUNCH, ImageBase) == 0x10, "__anon_SMC_PARAMETERS_LAUNCH.ImageBase");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_LAUNCH, ImageSize) == 0x18, "__anon_SMC_PARAMETERS_LAUNCH.ImageSize");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_LAUNCH, ImgDataBase) == 0x20, "__anon_SMC_PARAMETERS_LAUNCH.ImgDataBase");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_LAUNCH, ImgDataSize) == 0x28, "__anon_SMC_PARAMETERS_LAUNCH.ImgDataSize");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_LAUNCH, ImageEntry) == 0x30, "__anon_SMC_PARAMETERS_LAUNCH.ImageEntry");

typedef struct __anon_SMC_PARAMETERS_AUTHENTICATE SMC_PARAMETERS_AUTHENTICATE;

typedef struct __anon_SMC_PARAMETERS_MAP_MEMORY SMC_PARAMETERS_MAP_MEMORY;

typedef struct __anon_SMC_PARAMETERS_LAUNCH SMC_PARAMETERS_LAUNCH;

struct __anon_SMC_PARAMETERS_CANCEL {
  SMC_TABLE_HEADER    Header;
};

_Static_assert (sizeof (struct __anon_SMC_PARAMETERS_CANCEL) == 0x10, "__anon_SMC_PARAMETERS_CANCEL");

_Static_assert (__builtin_offsetof (struct __anon_SMC_PARAMETERS_CANCEL, Header) == 0x0, "__anon_SMC_PARAMETERS_CANCEL.Header");

typedef struct __anon_SMC_PARAMETERS_CANCEL SMC_PARAMETERS_CANCEL;

union __anon_e2f2 {
  SMC_TABLE_HEADER               Header;
  SMC_PARAMETERS_AUTHENTICATE    Authenticate;
  SMC_PARAMETERS_MAP_MEMORY      MapMemory;
  SMC_PARAMETERS_LAUNCH          Launch;
  SMC_PARAMETERS_CANCEL          Cancel;
};

_Static_assert (sizeof (union __anon_e2f2) == 0x38, "__anon_e2f2");

struct __anon_SMC_PARAMETERS {
  union {
    SMC_TABLE_HEADER               Header;
    SMC_PARAMETERS_AUTHENTICATE    Authenticate;
    SMC_PARAMETERS_MAP_MEMORY      MapMemory;
    SMC_PARAMETERS_LAUNCH          Launch;
    SMC_PARAMETERS_CANCEL          Cancel;
  };
};

_Static_assert (sizeof (struct __anon_SMC_PARAMETERS) == 0x38, "__anon_SMC_PARAMETERS");

struct __anon_CSRT_RESOURCE_GROUP_HEADER {
  UINT32    Length;
  UINT32    VendorId;
  UINT32    SubvendorId;
  UINT16    DeviceId;
  UINT16    SubdeviceId;
  UINT16    Revision;
  UINT16    Reserved;
  UINT32    SharedInfoLength;
};

_Static_assert (sizeof (struct __anon_CSRT_RESOURCE_GROUP_HEADER) == 0x18, "__anon_CSRT_RESOURCE_GROUP_HEADER");

_Static_assert (__builtin_offsetof (struct __anon_CSRT_RESOURCE_GROUP_HEADER, Length) == 0x0, "__anon_CSRT_RESOURCE_GROUP_HEADER.Length");

_Static_assert (__builtin_offsetof (struct __anon_CSRT_RESOURCE_GROUP_HEADER, VendorId) == 0x4, "__anon_CSRT_RESOURCE_GROUP_HEADER.VendorId");

_Static_assert (__builtin_offsetof (struct __anon_CSRT_RESOURCE_GROUP_HEADER, SubvendorId) == 0x8, "__anon_CSRT_RESOURCE_GROUP_HEADER.SubvendorId");

_Static_assert (__builtin_offsetof (struct __anon_CSRT_RESOURCE_GROUP_HEADER, DeviceId) == 0xc, "__anon_CSRT_RESOURCE_GROUP_HEADER.DeviceId");

_Static_assert (__builtin_offsetof (struct __anon_CSRT_RESOURCE_GROUP_HEADER, SubdeviceId) == 0xe, "__anon_CSRT_RESOURCE_GROUP_HEADER.SubdeviceId");

_Static_assert (__builtin_offsetof (struct __anon_CSRT_RESOURCE_GROUP_HEADER, Revision) == 0x10, "__anon_CSRT_RESOURCE_GROUP_HEADER.Revision");

_Static_assert (__builtin_offsetof (struct __anon_CSRT_RESOURCE_GROUP_HEADER, Reserved) == 0x12, "__anon_CSRT_RESOURCE_GROUP_HEADER.Reserved");

_Static_assert (__builtin_offsetof (struct __anon_CSRT_RESOURCE_GROUP_HEADER, SharedInfoLength) == 0x14, "__anon_CSRT_RESOURCE_GROUP_HEADER.SharedInfoLength");

typedef struct __anon_CSRT_RESOURCE_GROUP_HEADER CSRT_RESOURCE_GROUP_HEADER;

struct __anon_CSRT_RESOURCE_DESCRIPTOR_HEADER {
  UINT32    Length;
  UINT16    ResourceType;
  UINT16    ResourceSubType;
  UINT32    ResourceID;
};

_Static_assert (sizeof (struct __anon_CSRT_RESOURCE_DESCRIPTOR_HEADER) == 0xc, "__anon_CSRT_RESOURCE_DESCRIPTOR_HEADER");

_Static_assert (__builtin_offsetof (struct __anon_CSRT_RESOURCE_DESCRIPTOR_HEADER, Length) == 0x0, "__anon_CSRT_RESOURCE_DESCRIPTOR_HEADER.Length");

_Static_assert (__builtin_offsetof (struct __anon_CSRT_RESOURCE_DESCRIPTOR_HEADER, ResourceType) == 0x4, "__anon_CSRT_RESOURCE_DESCRIPTOR_HEADER.ResourceType");

_Static_assert (__builtin_offsetof (struct __anon_CSRT_RESOURCE_DESCRIPTOR_HEADER, ResourceSubType) == 0x6, "__anon_CSRT_RESOURCE_DESCRIPTOR_HEADER.ResourceSubType");

_Static_assert (__builtin_offsetof (struct __anon_CSRT_RESOURCE_DESCRIPTOR_HEADER, ResourceID) == 0x8, "__anon_CSRT_RESOURCE_DESCRIPTOR_HEADER.ResourceID");

typedef struct __anon_CSRT_RESOURCE_DESCRIPTOR_HEADER CSRT_RESOURCE_DESCRIPTOR_HEADER;

typedef enum _RD_TIMER_TYPE RD_TIMER_TYPE;

struct __anon_RD_TIMER {
  CSRT_RESOURCE_DESCRIPTOR_HEADER    Header;
  RD_TIMER_TYPE                      Type;
  UINT64                             BaseAddress;
  UINT32                             Frequency;
  UINT32                             Gsi;
};

_Static_assert (sizeof (struct __anon_RD_TIMER) == 0x20, "__anon_RD_TIMER");

_Static_assert (__builtin_offsetof (struct __anon_RD_TIMER, Header) == 0x0, "__anon_RD_TIMER.Header");

_Static_assert (__builtin_offsetof (struct __anon_RD_TIMER, Type) == 0xc, "__anon_RD_TIMER.Type");

_Static_assert (__builtin_offsetof (struct __anon_RD_TIMER, BaseAddress) == 0x10, "__anon_RD_TIMER.BaseAddress");

_Static_assert (__builtin_offsetof (struct __anon_RD_TIMER, Frequency) == 0x18, "__anon_RD_TIMER.Frequency");

_Static_assert (__builtin_offsetof (struct __anon_RD_TIMER, Gsi) == 0x1c, "__anon_RD_TIMER.Gsi");

typedef struct __anon_RD_TIMER RD_TIMER;

struct __anon_RG_TIMER {
  CSRT_RESOURCE_GROUP_HEADER    Header;
  RD_TIMER                      Timer1;
};

_Static_assert (sizeof (struct __anon_RG_TIMER) == 0x38, "__anon_RG_TIMER");

_Static_assert (__builtin_offsetof (struct __anon_RG_TIMER, Header) == 0x0, "__anon_RG_TIMER.Header");

_Static_assert (__builtin_offsetof (struct __anon_RG_TIMER, Timer1) == 0x18, "__anon_RG_TIMER.Timer1");

typedef struct __anon_RG_TIMER RG_TIMER;

struct _ACPI_RESOURCEDESCRIPTOR_RD {
  UINT32    Length;
  UINT16    ResourceType;
  UINT16    ResourceSubType;
  UINT32    ResourceId;
  UINT16    Revision;
  UINT16    Reserved;
  UINT32    NumSMMUNodes;
  UINT32    SMMUNodesOffset;
  UINT32    NumVMConfigNodes;
  UINT32    VMConfigNodesOffset;
  UINT32    NumVMAssignRules;
  UINT32    VMAssignRulesOffset;
  UINT32    NumSMCEntries;
  UINT32    SMCEntriesOffset;
  UINT32    NumSKExtTables;
  UINT32    SKExtTablesOffset;
  UINT32    NumACConfigNodes;
  UINT32    ACConfigNodesOffset;
} __attribute__ ((packed));

_Static_assert (sizeof (struct _ACPI_RESOURCEDESCRIPTOR_RD) == 0x40, "_ACPI_RESOURCEDESCRIPTOR_RD");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, Length) == 0x0, "_ACPI_RESOURCEDESCRIPTOR_RD.Length");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, ResourceType) == 0x4, "_ACPI_RESOURCEDESCRIPTOR_RD.ResourceType");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, ResourceSubType) == 0x6, "_ACPI_RESOURCEDESCRIPTOR_RD.ResourceSubType");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, ResourceId) == 0x8, "_ACPI_RESOURCEDESCRIPTOR_RD.ResourceId");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, Revision) == 0xc, "_ACPI_RESOURCEDESCRIPTOR_RD.Revision");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, Reserved) == 0xe, "_ACPI_RESOURCEDESCRIPTOR_RD.Reserved");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, NumSMMUNodes) == 0x10, "_ACPI_RESOURCEDESCRIPTOR_RD.NumSMMUNodes");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, SMMUNodesOffset) == 0x14, "_ACPI_RESOURCEDESCRIPTOR_RD.SMMUNodesOffset");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, NumVMConfigNodes) == 0x18, "_ACPI_RESOURCEDESCRIPTOR_RD.NumVMConfigNodes");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, VMConfigNodesOffset) == 0x1c, "_ACPI_RESOURCEDESCRIPTOR_RD.VMConfigNodesOffset");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, NumVMAssignRules) == 0x20, "_ACPI_RESOURCEDESCRIPTOR_RD.NumVMAssignRules");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, VMAssignRulesOffset) == 0x24, "_ACPI_RESOURCEDESCRIPTOR_RD.VMAssignRulesOffset");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, NumSMCEntries) == 0x28, "_ACPI_RESOURCEDESCRIPTOR_RD.NumSMCEntries");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, SMCEntriesOffset) == 0x2c, "_ACPI_RESOURCEDESCRIPTOR_RD.SMCEntriesOffset");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, NumSKExtTables) == 0x30, "_ACPI_RESOURCEDESCRIPTOR_RD.NumSKExtTables");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, SKExtTablesOffset) == 0x34, "_ACPI_RESOURCEDESCRIPTOR_RD.SKExtTablesOffset");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, NumACConfigNodes) == 0x38, "_ACPI_RESOURCEDESCRIPTOR_RD.NumACConfigNodes");

_Static_assert (__builtin_offsetof (struct _ACPI_RESOURCEDESCRIPTOR_RD, ACConfigNodesOffset) == 0x3c, "_ACPI_RESOURCEDESCRIPTOR_RD.ACConfigNodesOffset");

typedef struct _ACPI_RESOURCEDESCRIPTOR_RD ACPI_RESOURCEDESCRIPTOR_RD;

struct _ACPI_SOCDTABLE_SOCD {
  UINT32                        Length;
  UINT32                        VendorId;
  UINT32                        SubVendorId;
  UINT16                        DeviceId;
  UINT16                        SubDeviceId;
  UINT16                        Revision;
  UINT16                        Reserved;
  UINT32                        SharedInfoLength;
  ACPI_RESOURCEDESCRIPTOR_RD    ResourceDescriptors_rd;
} __attribute__ ((packed));

_Static_assert (sizeof (struct _ACPI_SOCDTABLE_SOCD) == 0x58, "_ACPI_SOCDTABLE_SOCD");

_Static_assert (__builtin_offsetof (struct _ACPI_SOCDTABLE_SOCD, Length) == 0x0, "_ACPI_SOCDTABLE_SOCD.Length");

_Static_assert (__builtin_offsetof (struct _ACPI_SOCDTABLE_SOCD, VendorId) == 0x4, "_ACPI_SOCDTABLE_SOCD.VendorId");

_Static_assert (__builtin_offsetof (struct _ACPI_SOCDTABLE_SOCD, SubVendorId) == 0x8, "_ACPI_SOCDTABLE_SOCD.SubVendorId");

_Static_assert (__builtin_offsetof (struct _ACPI_SOCDTABLE_SOCD, DeviceId) == 0xc, "_ACPI_SOCDTABLE_SOCD.DeviceId");

_Static_assert (__builtin_offsetof (struct _ACPI_SOCDTABLE_SOCD, SubDeviceId) == 0xe, "_ACPI_SOCDTABLE_SOCD.SubDeviceId");

_Static_assert (__builtin_offsetof (struct _ACPI_SOCDTABLE_SOCD, Revision) == 0x10, "_ACPI_SOCDTABLE_SOCD.Revision");

_Static_assert (__builtin_offsetof (struct _ACPI_SOCDTABLE_SOCD, Reserved) == 0x12, "_ACPI_SOCDTABLE_SOCD.Reserved");

_Static_assert (__builtin_offsetof (struct _ACPI_SOCDTABLE_SOCD, SharedInfoLength) == 0x14, "_ACPI_SOCDTABLE_SOCD.SharedInfoLength");

_Static_assert (__builtin_offsetof (struct _ACPI_SOCDTABLE_SOCD, ResourceDescriptors_rd) == 0x18, "_ACPI_SOCDTABLE_SOCD.ResourceDescriptors_rd");

typedef struct _ACPI_SOCDTABLE_SOCD ACPI_SOCDTABLE_SOCD;

struct __anon_ACPI_SOCD_CSRT_TABLE {
  ACPI_HEADER            CsrtHeader;
  RG_TIMER               Timer1;
  ACPI_SOCDTABLE_SOCD    SocData;
} __attribute__ ((packed));

_Static_assert (sizeof (struct __anon_ACPI_SOCD_CSRT_TABLE) == 0xb4, "__anon_ACPI_SOCD_CSRT_TABLE");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_SOCD_CSRT_TABLE, CsrtHeader) == 0x0, "__anon_ACPI_SOCD_CSRT_TABLE.CsrtHeader");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_SOCD_CSRT_TABLE, Timer1) == 0x24, "__anon_ACPI_SOCD_CSRT_TABLE.Timer1");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_SOCD_CSRT_TABLE, SocData) == 0x5c, "__anon_ACPI_SOCD_CSRT_TABLE.SocData");

struct __anon_XSDT_INFORMATION {
  size_t    xsdt_table_size;
  void      *BaseAddress;
  UINT32    number_of_tables;
} __attribute__ ((packed));

_Static_assert (sizeof (struct __anon_XSDT_INFORMATION) == 0x14, "__anon_XSDT_INFORMATION");

_Static_assert (__builtin_offsetof (struct __anon_XSDT_INFORMATION, xsdt_table_size) == 0x0, "__anon_XSDT_INFORMATION.xsdt_table_size");

_Static_assert (__builtin_offsetof (struct __anon_XSDT_INFORMATION, BaseAddress) == 0x8, "__anon_XSDT_INFORMATION.BaseAddress");

_Static_assert (__builtin_offsetof (struct __anon_XSDT_INFORMATION, number_of_tables) == 0x10, "__anon_XSDT_INFORMATION.number_of_tables");

typedef enum __anon_VMMapStatus_t VMMapStatus_t;

struct __anon_VMMapPermInfo_t {
  VMMapStatus_t    mapStatus;
  uint32_t         perm;
  VMShare_t        shareAttr;
  VMCache_t        cacheAttr;
};

_Static_assert (sizeof (struct __anon_VMMapPermInfo_t) == 0x10, "__anon_VMMapPermInfo_t");

_Static_assert (__builtin_offsetof (struct __anon_VMMapPermInfo_t, mapStatus) == 0x0, "__anon_VMMapPermInfo_t.mapStatus");

_Static_assert (__builtin_offsetof (struct __anon_VMMapPermInfo_t, perm) == 0x4, "__anon_VMMapPermInfo_t.perm");

_Static_assert (__builtin_offsetof (struct __anon_VMMapPermInfo_t, shareAttr) == 0x8, "__anon_VMMapPermInfo_t.shareAttr");

_Static_assert (__builtin_offsetof (struct __anon_VMMapPermInfo_t, cacheAttr) == 0xc, "__anon_VMMapPermInfo_t.cacheAttr");

enum __anon_f26c : unsigned long long {
  QSEE_APP_ID      = 60929,
  QSEE_LISTENER_ID = 60930,
  QSEE_APP_STATE   = 60931,
  QSEE_NONE        = 60932,
  QSEE_GENERAL     = 60933,
  QSEE_RESERVED    = -1,
};

struct __anon_mssecapp_auth_req_t {
  uint32    commandId;
  uint32    reserved1;
  uint64    imagePtr;
  uint32    imageSize;
  uint32    reserved2;
  uint64    dataPtr;
  uint32    dataSize;
};

_Static_assert (sizeof (struct __anon_mssecapp_auth_req_t) == 0x28, "__anon_mssecapp_auth_req_t");

_Static_assert (__builtin_offsetof (struct __anon_mssecapp_auth_req_t, commandId) == 0x0, "__anon_mssecapp_auth_req_t.commandId");

_Static_assert (__builtin_offsetof (struct __anon_mssecapp_auth_req_t, reserved1) == 0x4, "__anon_mssecapp_auth_req_t.reserved1");

_Static_assert (__builtin_offsetof (struct __anon_mssecapp_auth_req_t, imagePtr) == 0x8, "__anon_mssecapp_auth_req_t.imagePtr");

_Static_assert (__builtin_offsetof (struct __anon_mssecapp_auth_req_t, imageSize) == 0x10, "__anon_mssecapp_auth_req_t.imageSize");

_Static_assert (__builtin_offsetof (struct __anon_mssecapp_auth_req_t, reserved2) == 0x14, "__anon_mssecapp_auth_req_t.reserved2");

_Static_assert (__builtin_offsetof (struct __anon_mssecapp_auth_req_t, dataPtr) == 0x18, "__anon_mssecapp_auth_req_t.dataPtr");

_Static_assert (__builtin_offsetof (struct __anon_mssecapp_auth_req_t, dataSize) == 0x20, "__anon_mssecapp_auth_req_t.dataSize");

typedef struct __anon_VMMapAttr_t VMMapAttr_t;

struct __anon_mssecapp_auth_rsp_t {
  uint32         commandId;
  uint32         status;
  uint64         imgLaunchAddr;
  uint32         tableSize;
  uint32         reserved;
  VMMapAttr_t    pEL2MappingTable;
};

_Static_assert (sizeof (struct __anon_mssecapp_auth_rsp_t) == 0x40, "__anon_mssecapp_auth_rsp_t");

_Static_assert (__builtin_offsetof (struct __anon_mssecapp_auth_rsp_t, commandId) == 0x0, "__anon_mssecapp_auth_rsp_t.commandId");

_Static_assert (__builtin_offsetof (struct __anon_mssecapp_auth_rsp_t, status) == 0x4, "__anon_mssecapp_auth_rsp_t.status");

_Static_assert (__builtin_offsetof (struct __anon_mssecapp_auth_rsp_t, imgLaunchAddr) == 0x8, "__anon_mssecapp_auth_rsp_t.imgLaunchAddr");

_Static_assert (__builtin_offsetof (struct __anon_mssecapp_auth_rsp_t, tableSize) == 0x10, "__anon_mssecapp_auth_rsp_t.tableSize");

_Static_assert (__builtin_offsetof (struct __anon_mssecapp_auth_rsp_t, reserved) == 0x14, "__anon_mssecapp_auth_rsp_t.reserved");

_Static_assert (__builtin_offsetof (struct __anon_mssecapp_auth_rsp_t, pEL2MappingTable) == 0x18, "__anon_mssecapp_auth_rsp_t.pEL2MappingTable");

union __anon_f731 {
  SMC_TABLE_HEADER               Header;
  SMC_PARAMETERS_AUTHENTICATE    Authenticate;
  SMC_PARAMETERS_MAP_MEMORY      MapMemory;
  SMC_PARAMETERS_LAUNCH          Launch;
  SMC_PARAMETERS_CANCEL          Cancel;
};

_Static_assert (sizeof (union __anon_f731) == 0x38, "__anon_f731");

enum __anon_fd8d {
  AC_SMMU           = 0,
  AC_MASTER_XPU     = 1,
  AC_OTHER          = 2,
  AC_SMMU_NO_INIT   = 3,
  AC_SMMU_NO_ATTACH = 4,
  AC_SEC            = 5,
  AC_LAST           = 6,
  AC_MAX            = 2147483647,
};

struct _ACPI_ACCESSCONTROLNODE {
  UINT32    ACNodeSize;
  UINT16    Revision;
  UINT16    Reserved0;
  UINT8     Vmid;
  UINT8     VmType;
  UINT16    Reserved2;
  UINT32    ACEntriesValidCount;
  UINT32    ACEntriesOffset;
} __attribute__ ((packed));

_Static_assert (sizeof (struct _ACPI_ACCESSCONTROLNODE) == 0x14, "_ACPI_ACCESSCONTROLNODE");

_Static_assert (__builtin_offsetof (struct _ACPI_ACCESSCONTROLNODE, ACNodeSize) == 0x0, "_ACPI_ACCESSCONTROLNODE.ACNodeSize");

_Static_assert (__builtin_offsetof (struct _ACPI_ACCESSCONTROLNODE, Revision) == 0x4, "_ACPI_ACCESSCONTROLNODE.Revision");

_Static_assert (__builtin_offsetof (struct _ACPI_ACCESSCONTROLNODE, Reserved0) == 0x6, "_ACPI_ACCESSCONTROLNODE.Reserved0");

_Static_assert (__builtin_offsetof (struct _ACPI_ACCESSCONTROLNODE, Vmid) == 0x8, "_ACPI_ACCESSCONTROLNODE.Vmid");

_Static_assert (__builtin_offsetof (struct _ACPI_ACCESSCONTROLNODE, VmType) == 0x9, "_ACPI_ACCESSCONTROLNODE.VmType");

_Static_assert (__builtin_offsetof (struct _ACPI_ACCESSCONTROLNODE, Reserved2) == 0xa, "_ACPI_ACCESSCONTROLNODE.Reserved2");

_Static_assert (__builtin_offsetof (struct _ACPI_ACCESSCONTROLNODE, ACEntriesValidCount) == 0xc, "_ACPI_ACCESSCONTROLNODE.ACEntriesValidCount");

_Static_assert (__builtin_offsetof (struct _ACPI_ACCESSCONTROLNODE, ACEntriesOffset) == 0x10, "_ACPI_ACCESSCONTROLNODE.ACEntriesOffset");

struct _ACPI_ACENTRY {
  UINT64    PhysicalAddress;
  UINT64    Size;
  UINT8     ACPermissions;
  UINT8     MemoryType;
  UINT16    Reserved1;
  UINT32    Reserved2;
} __attribute__ ((packed));

_Static_assert (sizeof (struct _ACPI_ACENTRY) == 0x18, "_ACPI_ACENTRY");

_Static_assert (__builtin_offsetof (struct _ACPI_ACENTRY, PhysicalAddress) == 0x0, "_ACPI_ACENTRY.PhysicalAddress");

_Static_assert (__builtin_offsetof (struct _ACPI_ACENTRY, Size) == 0x8, "_ACPI_ACENTRY.Size");

_Static_assert (__builtin_offsetof (struct _ACPI_ACENTRY, ACPermissions) == 0x10, "_ACPI_ACENTRY.ACPermissions");

_Static_assert (__builtin_offsetof (struct _ACPI_ACENTRY, MemoryType) == 0x11, "_ACPI_ACENTRY.MemoryType");

_Static_assert (__builtin_offsetof (struct _ACPI_ACENTRY, Reserved1) == 0x12, "_ACPI_ACENTRY.Reserved1");

_Static_assert (__builtin_offsetof (struct _ACPI_ACENTRY, Reserved2) == 0x14, "_ACPI_ACENTRY.Reserved2");

typedef uint32_t bool32;

struct _ACMemoryInfoType {
  uint32                      uTzPerm;
  uint64                      uSize;
  uint64                      uMemoryStart;
  uint64                      uSharedVmMask;
  uint64                      uReadVmMask;
  uint64                      uWriteVmMask;
  ACVirtualMachineId          eCallerVmId;
  bool32                      uInUse;
  uint64                      uHandle;
  struct _ACMemoryInfoType    *pNext;
};

_Static_assert (sizeof (struct _ACMemoryInfoType) == 0x48, "_ACMemoryInfoType");

_Static_assert (__builtin_offsetof (struct _ACMemoryInfoType, uTzPerm) == 0x0, "_ACMemoryInfoType.uTzPerm");

_Static_assert (__builtin_offsetof (struct _ACMemoryInfoType, uSize) == 0x8, "_ACMemoryInfoType.uSize");

_Static_assert (__builtin_offsetof (struct _ACMemoryInfoType, uMemoryStart) == 0x10, "_ACMemoryInfoType.uMemoryStart");

_Static_assert (__builtin_offsetof (struct _ACMemoryInfoType, uSharedVmMask) == 0x18, "_ACMemoryInfoType.uSharedVmMask");

_Static_assert (__builtin_offsetof (struct _ACMemoryInfoType, uReadVmMask) == 0x20, "_ACMemoryInfoType.uReadVmMask");

_Static_assert (__builtin_offsetof (struct _ACMemoryInfoType, uWriteVmMask) == 0x28, "_ACMemoryInfoType.uWriteVmMask");

_Static_assert (__builtin_offsetof (struct _ACMemoryInfoType, eCallerVmId) == 0x30, "_ACMemoryInfoType.eCallerVmId");

_Static_assert (__builtin_offsetof (struct _ACMemoryInfoType, uInUse) == 0x34, "_ACMemoryInfoType.uInUse");

_Static_assert (__builtin_offsetof (struct _ACMemoryInfoType, uHandle) == 0x38, "_ACMemoryInfoType.uHandle");

_Static_assert (__builtin_offsetof (struct _ACMemoryInfoType, pNext) == 0x40, "_ACMemoryInfoType.pNext");

typedef struct _ACPI_ACENTRY ACPI_ACENTRY;

struct _ACEntryContext {
  UINT32          u32Current;
  UINT32          u32Max;
  UINT32          u32ErrorEntry;
  ACPI_ACENTRY    *pACEntry;
};

_Static_assert (sizeof (struct _ACEntryContext) == 0x18, "_ACEntryContext");

_Static_assert (__builtin_offsetof (struct _ACEntryContext, u32Current) == 0x0, "_ACEntryContext.u32Current");

_Static_assert (__builtin_offsetof (struct _ACEntryContext, u32Max) == 0x4, "_ACEntryContext.u32Max");

_Static_assert (__builtin_offsetof (struct _ACEntryContext, u32ErrorEntry) == 0x8, "_ACEntryContext.u32ErrorEntry");

_Static_assert (__builtin_offsetof (struct _ACEntryContext, pACEntry) == 0x10, "_ACEntryContext.pACEntry");

struct __anon_101e5 {
  unsigned int    AttrIndx : 3;
  unsigned int    NS       : 1;
  unsigned int    AP       : 2;
  unsigned int    SH       : 2;
  unsigned int    AF       : 1;
  unsigned int    nG       : 1;
};

_Static_assert (sizeof (struct __anon_101e5) == 0x4, "__anon_101e5");

struct __anon_10250 {
  unsigned int    MemAttr : 4;
  unsigned int    HAP     : 2;
  unsigned int    SH      : 2;
  unsigned int    AF      : 1;
};

_Static_assert (sizeof (struct __anon_10250) == 0x4, "__anon_10250");

union __anon_LPAE_lower_block_attr_t {
  struct __anon_101e5    S1;
  struct __anon_10250    S2;
  uint16_t               raw;
};

_Static_assert (sizeof (union __anon_LPAE_lower_block_attr_t) == 0x4, "__anon_LPAE_lower_block_attr_t");

typedef union __anon_LPAE_lower_block_attr_t LPAE_lower_block_attr_t;

struct __anon_102b9 {
  unsigned int    PXN : 1;
  unsigned int    XN  : 1;
};

_Static_assert (sizeof (struct __anon_102b9) == 0x4, "__anon_102b9");

struct __anon_102e8 {
  unsigned int    rsv0 : 1;
  unsigned int    XN   : 1;
};

_Static_assert (sizeof (struct __anon_102e8) == 0x4, "__anon_102e8");

union __anon_LPAE_upper_block_attr_t {
  struct __anon_102b9    S1;
  struct __anon_102e8    S2;
  uint8_t                raw;
};

_Static_assert (sizeof (union __anon_LPAE_upper_block_attr_t) == 0x4, "__anon_LPAE_upper_block_attr_t");

typedef union __anon_LPAE_upper_block_attr_t LPAE_upper_block_attr_t;

struct __anon_10333 {
  unsigned int    PXN : 1;
  unsigned int    XN  : 1;
  unsigned int    AP  : 1;
  unsigned int    NS  : 1;
};

_Static_assert (sizeof (struct __anon_10333) == 0x4, "__anon_10333");

union __anon_LPAE_table_attr_t {
  struct __anon_10333    S1;
  uint8_t                raw;
};

_Static_assert (sizeof (union __anon_LPAE_table_attr_t) == 0x4, "__anon_LPAE_table_attr_t");

typedef union __anon_LPAE_table_attr_t LPAE_table_attr_t;

struct __anon_LPAE_map_attr_t {
  uint64_t                   input_addr;
  uint64_t                   output_addr;
  uint64_t                   size;
  LPAE_lower_block_attr_t    lower_block_attr;
  LPAE_upper_block_attr_t    upper_block_attr;
  LPAE_table_attr_t          table_attr;
};

_Static_assert (sizeof (struct __anon_LPAE_map_attr_t) == 0x28, "__anon_LPAE_map_attr_t");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_map_attr_t, input_addr) == 0x0, "__anon_LPAE_map_attr_t.input_addr");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_map_attr_t, output_addr) == 0x8, "__anon_LPAE_map_attr_t.output_addr");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_map_attr_t, size) == 0x10, "__anon_LPAE_map_attr_t.size");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_map_attr_t, lower_block_attr) == 0x18, "__anon_LPAE_map_attr_t.lower_block_attr");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_map_attr_t, upper_block_attr) == 0x1c, "__anon_LPAE_map_attr_t.upper_block_attr");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_map_attr_t, table_attr) == 0x20, "__anon_LPAE_map_attr_t.table_attr");

typedef struct __anon_LPAE_map_attr_t LPAE_map_attr_t;

struct _AC_NODE_ENTRY_ {
  ACVirtualMachineId    vm_id;
  LPAE_map_attr_t       lpae_attrib;
};

_Static_assert (sizeof (struct _AC_NODE_ENTRY_) == 0x30, "_AC_NODE_ENTRY_");

_Static_assert (__builtin_offsetof (struct _AC_NODE_ENTRY_, vm_id) == 0x0, "_AC_NODE_ENTRY_.vm_id");

_Static_assert (__builtin_offsetof (struct _AC_NODE_ENTRY_, lpae_attrib) == 0x8, "_AC_NODE_ENTRY_.lpae_attrib");

struct __anon_10e61 {
  unsigned int    T0SZ  : 6;
  unsigned int    SL0   : 2;
  unsigned int    IRGN0 : 2;
  unsigned int    ORGN0 : 2;
  unsigned int    SH0   : 2;
  unsigned int    TG0   : 2;
  unsigned int    PS    : 3;
  unsigned int    RES0  : 12;
  unsigned int    RES1  : 1;
};

_Static_assert (sizeof (struct __anon_10e61) == 0x4, "__anon_10e61");

struct __anon_10ef9 {
  unsigned int    T0SZ   : 6;
  unsigned int    RES0_0 : 2;
  unsigned int    IRGN0  : 2;
  unsigned int    ORGN0  : 2;
  unsigned int    SH0    : 2;
  unsigned int    TG0    : 2;
  unsigned int    PS     : 3;
  unsigned int    RES0_1 : 1;
  unsigned int    TBI    : 1;
  unsigned int    RES0_2 : 2;
  unsigned int    RES1_0 : 1;
  unsigned int    RES0_3 : 7;
  unsigned int    RES1_1 : 1;
};

_Static_assert (sizeof (struct __anon_10ef9) == 0x4, "__anon_10ef9");

union __anon_TCR_t {
  struct __anon_10e61    EL1S2;
  struct __anon_10ef9    EL2;
  uint32_t               raw;
};

_Static_assert (sizeof (union __anon_TCR_t) == 0x4, "__anon_TCR_t");

typedef union __anon_TCR_t TCR_t;

struct __anon_CMMU_context_t {
  boolean    stage2Translation;
  void       *ttbr;
  TCR_t      tcr;
  boolean    enabled;
};

_Static_assert (sizeof (struct __anon_CMMU_context_t) == 0x18, "__anon_CMMU_context_t");

_Static_assert (__builtin_offsetof (struct __anon_CMMU_context_t, stage2Translation) == 0x0, "__anon_CMMU_context_t.stage2Translation");

_Static_assert (__builtin_offsetof (struct __anon_CMMU_context_t, ttbr) == 0x8, "__anon_CMMU_context_t.ttbr");

_Static_assert (__builtin_offsetof (struct __anon_CMMU_context_t, tcr) == 0x10, "__anon_CMMU_context_t.tcr");

_Static_assert (__builtin_offsetof (struct __anon_CMMU_context_t, enabled) == 0x14, "__anon_CMMU_context_t.enabled");

struct __anon_LPAE_PT_attr_t {
  uint32_t    input_bit_size;
  uint32_t    output_bit_size;
  uint32_t    start_level;
  uint32_t    granule_size;
  void        *pt_base;
};

_Static_assert (sizeof (struct __anon_LPAE_PT_attr_t) == 0x18, "__anon_LPAE_PT_attr_t");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_PT_attr_t, input_bit_size) == 0x0, "__anon_LPAE_PT_attr_t.input_bit_size");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_PT_attr_t, output_bit_size) == 0x4, "__anon_LPAE_PT_attr_t.output_bit_size");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_PT_attr_t, start_level) == 0x8, "__anon_LPAE_PT_attr_t.start_level");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_PT_attr_t, granule_size) == 0xc, "__anon_LPAE_PT_attr_t.granule_size");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_PT_attr_t, pt_base) == 0x10, "__anon_LPAE_PT_attr_t.pt_base");

typedef void (*LPAE_tlb_inval_by_addr_t)(
  uint64_t,
  void *
  );

typedef void (*LPAE_pt_update_t)(
  void *
  );

struct __anon_LPAE_MMU_attr_t {
  LPAE_tlb_inval_by_addr_t    tlb_inval;
  LPAE_pt_update_t            pre_update;
  LPAE_pt_update_t            post_update;
  void                        *mmu_ctxt;
  int                         uncached;
};

_Static_assert (sizeof (struct __anon_LPAE_MMU_attr_t) == 0x28, "__anon_LPAE_MMU_attr_t");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_MMU_attr_t, tlb_inval) == 0x0, "__anon_LPAE_MMU_attr_t.tlb_inval");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_MMU_attr_t, pre_update) == 0x8, "__anon_LPAE_MMU_attr_t.pre_update");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_MMU_attr_t, post_update) == 0x10, "__anon_LPAE_MMU_attr_t.post_update");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_MMU_attr_t, mmu_ctxt) == 0x18, "__anon_LPAE_MMU_attr_t.mmu_ctxt");

_Static_assert (__builtin_offsetof (struct __anon_LPAE_MMU_attr_t, uncached) == 0x20, "__anon_LPAE_MMU_attr_t.uncached");

struct __anon_TranslationResult_t {
  uint64_t     phyAddr;
  uint8_t      memAttr;
  VMShare_t    shareAttr;
  boolean      mapped;
};

_Static_assert (sizeof (struct __anon_TranslationResult_t) == 0x18, "__anon_TranslationResult_t");

_Static_assert (__builtin_offsetof (struct __anon_TranslationResult_t, phyAddr) == 0x0, "__anon_TranslationResult_t.phyAddr");

_Static_assert (__builtin_offsetof (struct __anon_TranslationResult_t, memAttr) == 0x8, "__anon_TranslationResult_t.memAttr");

_Static_assert (__builtin_offsetof (struct __anon_TranslationResult_t, shareAttr) == 0xc, "__anon_TranslationResult_t.shareAttr");

_Static_assert (__builtin_offsetof (struct __anon_TranslationResult_t, mapped) == 0x10, "__anon_TranslationResult_t.mapped");

struct __anon_11ba9 {
  unsigned int    AttrIndx : 3;
  unsigned int    NS       : 1;
  unsigned int    AP       : 2;
  unsigned int    SH       : 2;
  unsigned int    AF       : 1;
  unsigned int    nG       : 1;
};

_Static_assert (sizeof (struct __anon_11ba9) == 0x4, "__anon_11ba9");

struct __anon_11c14 {
  unsigned int    MemAttr : 4;
  unsigned int    HAP     : 2;
  unsigned int    SH      : 2;
  unsigned int    AF      : 1;
};

_Static_assert (sizeof (struct __anon_11c14) == 0x4, "__anon_11c14");

struct __anon_11c96 {
  unsigned int    PXN : 1;
  unsigned int    XN  : 1;
};

_Static_assert (sizeof (struct __anon_11c96) == 0x4, "__anon_11c96");

struct __anon_11cc5 {
  unsigned int    rsv0 : 1;
  unsigned int    XN   : 1;
};

_Static_assert (sizeof (struct __anon_11cc5) == 0x4, "__anon_11cc5");

struct __anon_11d1b {
  unsigned int    PXN : 1;
  unsigned int    XN  : 1;
  unsigned int    AP  : 1;
  unsigned int    NS  : 1;
};

_Static_assert (sizeof (struct __anon_11d1b) == 0x4, "__anon_11d1b");

typedef struct __anon_LPAE_PT_attr_t LPAE_PT_attr_t;

typedef struct __anon_LPAE_MMU_attr_t LPAE_MMU_attr_t;

typedef struct __anon_hyp_mutex_t hyp_mutex_t;

struct __anon_pt_context_t {
  LPAE_PT_attr_t     attr;
  LPAE_MMU_attr_t    mmu_attr[8];
  unsigned int       mmu_num;
  int                uncached;
  int                tlb_inval_required;
  hyp_mutex_t        *mutex;
};

_Static_assert (sizeof (struct __anon_pt_context_t) == 0x170, "__anon_pt_context_t");

_Static_assert (__builtin_offsetof (struct __anon_pt_context_t, attr) == 0x0, "__anon_pt_context_t.attr");

_Static_assert (__builtin_offsetof (struct __anon_pt_context_t, mmu_attr) == 0x18, "__anon_pt_context_t.mmu_attr");

_Static_assert (__builtin_offsetof (struct __anon_pt_context_t, mmu_num) == 0x158, "__anon_pt_context_t.mmu_num");

_Static_assert (__builtin_offsetof (struct __anon_pt_context_t, uncached) == 0x15c, "__anon_pt_context_t.uncached");

_Static_assert (__builtin_offsetof (struct __anon_pt_context_t, tlb_inval_required) == 0x160, "__anon_pt_context_t.tlb_inval_required");

_Static_assert (__builtin_offsetof (struct __anon_pt_context_t, mutex) == 0x168, "__anon_pt_context_t.mutex");

enum __anon_ac_vmid_classifier_t {
  VMTYPE_EL2_TREGIME     = 0,
  VMTYPE_NORMAL_NESTED   = 1,
  VMTYPE_NORMAL_S2ONLY   = 2,
  VMTYPE_HEADLESS_NESTED = 3,
  VMTYPE_HEADLESS_S2ONLY = 4,
  VMTYPE_MSMPU           = 5,
  VMTYPE_OTHER           = 6,
};

enum __anon_pt_level_t {
  PT_LEVEL_1GB = 0,
  PT_LEVEL_2MB = 1,
  PT_LEVEL_4KB = 2,
  PT_LEVEL_NUM = 3,
};

enum __anon_pt_block_type_t {
  PT_BLOCK_TYPE_INVALID    = 0,
  PT_BLOCK_TYPE_SINGLE     = 1,
  PT_BLOCK_TYPE_CONTIGUOUS = 2,
};

struct ipa_table_s {
  uint64_t    ipa_start;
  uint64_t    pa_start;
  uint32      size;
} __attribute__ ((packed));

_Static_assert (sizeof (struct ipa_table_s) == 0x14, "ipa_table_s");

_Static_assert (__builtin_offsetof (struct ipa_table_s, ipa_start) == 0x0, "ipa_table_s.ipa_start");

_Static_assert (__builtin_offsetof (struct ipa_table_s, pa_start) == 0x8, "ipa_table_s.pa_start");

_Static_assert (__builtin_offsetof (struct ipa_table_s, size) == 0x10, "ipa_table_s.size");

struct __anon_14ab7 {
  unsigned int    AttrIndx : 3;
  unsigned int    NS       : 1;
  unsigned int    AP       : 2;
  unsigned int    SH       : 2;
  unsigned int    AF       : 1;
  unsigned int    nG       : 1;
};

_Static_assert (sizeof (struct __anon_14ab7) == 0x4, "__anon_14ab7");

struct __anon_14b22 {
  unsigned int    MemAttr : 4;
  unsigned int    HAP     : 2;
  unsigned int    SH      : 2;
  unsigned int    AF      : 1;
};

_Static_assert (sizeof (struct __anon_14b22) == 0x4, "__anon_14b22");

struct __anon_14b9d {
  unsigned int    PXN : 1;
  unsigned int    XN  : 1;
};

_Static_assert (sizeof (struct __anon_14b9d) == 0x4, "__anon_14b9d");

struct __anon_14bcc {
  unsigned int    rsv0 : 1;
  unsigned int    XN   : 1;
};

_Static_assert (sizeof (struct __anon_14bcc) == 0x4, "__anon_14bcc");

struct __anon_14c22 {
  unsigned int    PXN : 1;
  unsigned int    XN  : 1;
  unsigned int    AP  : 1;
  unsigned int    NS  : 1;
};

_Static_assert (sizeof (struct __anon_14c22) == 0x4, "__anon_14c22");

typedef enum SMMUDeviceId_t SMMUDeviceId_t;

struct __anon_hyp_dynamic_log {
  SMMUDeviceId_t        smmu_instance;
  uint32                SID;
  uint32                CB;
  ACVirtualMachineId    VMID;
  uint32                index;
  uint64                timestamp;
  boolean               is_program;
};

_Static_assert (sizeof (struct __anon_hyp_dynamic_log) == 0x28, "__anon_hyp_dynamic_log");

_Static_assert (__builtin_offsetof (struct __anon_hyp_dynamic_log, smmu_instance) == 0x0, "__anon_hyp_dynamic_log.smmu_instance");

_Static_assert (__builtin_offsetof (struct __anon_hyp_dynamic_log, SID) == 0x4, "__anon_hyp_dynamic_log.SID");

_Static_assert (__builtin_offsetof (struct __anon_hyp_dynamic_log, CB) == 0x8, "__anon_hyp_dynamic_log.CB");

_Static_assert (__builtin_offsetof (struct __anon_hyp_dynamic_log, VMID) == 0xc, "__anon_hyp_dynamic_log.VMID");

_Static_assert (__builtin_offsetof (struct __anon_hyp_dynamic_log, index) == 0x10, "__anon_hyp_dynamic_log.index");

_Static_assert (__builtin_offsetof (struct __anon_hyp_dynamic_log, timestamp) == 0x18, "__anon_hyp_dynamic_log.timestamp");

_Static_assert (__builtin_offsetof (struct __anon_hyp_dynamic_log, is_program) == 0x20, "__anon_hyp_dynamic_log.is_program");

struct __anon_14ff0 {
  unsigned int    ID       : 15;
  unsigned int    reserved : 1;
  unsigned int    MASK     : 15;
  unsigned int    VALID    : 1;
};

_Static_assert (sizeof (struct __anon_14ff0) == 0x4, "__anon_14ff0");

struct __anon_15043 {
  unsigned int    ID   : 16;
  unsigned int    MASK : 16;
};

_Static_assert (sizeof (struct __anon_15043) == 0x4, "__anon_15043");

union __anon_14fde {
  struct __anon_14ff0    type_exid0;
  struct __anon_15043    type_exid1;
};

_Static_assert (sizeof (union __anon_14fde) == 0x4, "__anon_14fde");

struct __anon_14fcc {
  union __anon_14fde    smr_type;
};

_Static_assert (sizeof (struct __anon_14fcc) == 0x4, "__anon_14fcc");

_Static_assert (__builtin_offsetof (struct __anon_14fcc, smr_type) == 0x0, "__anon_14fcc.smr_type");

union SMMU_HAL_SMRn_t {
  struct __anon_14fcc    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_SMRn_t) == 0x4, "SMMU_HAL_SMRn_t");

struct __anon_150bc {
  unsigned int    FIELD        : 8;
  unsigned int    SHCFG        : 2;
  unsigned int    EXIDVALID    : 1;
  unsigned int    MTCFG        : 1;
  unsigned int    MEMATTR      : 4;
  unsigned int    TYPE         : 2;
  unsigned int    NSCFG        : 2;
  unsigned int    RACFG        : 2;
  unsigned int    WACFG        : 2;
  unsigned int    PRIVCFG      : 2;
  unsigned int    INSTCFG      : 2;
  unsigned int    TRANSIENTCFG : 2;
  unsigned int    reserved2    : 2;
};

_Static_assert (sizeof (struct __anon_150bc) == 0x4, "__anon_150bc");

union SMMU_HAL_S2CRn_t {
  struct __anon_150bc    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_S2CRn_t) == 0x4, "SMMU_HAL_S2CRn_t");

enum smmu_arch_type {
  SMMU_ARCH_MMU500  = 0,
  SMMU_ARCH_QSMMUv2 = 1,
};

enum SMMUCtxBankType {
  SMMU_CB_S2_CTX           = 0,
  SMMU_CB_S1_CTX_S2_BYPASS = 1,
  SMMU_CB_S1_CTX_S2_FAULT  = 2,
  SMMU_CB_S1_CTX_S2_NESTED = 3,
};

enum __anon_SMMU_Instance_e_type {
  SMMU_INSTANCE_VIDEO      = 0,
  SMMU_INSTANCE_MDP        = 1,
  SMMU_INSTANCE_LPASS_Q6   = 2,
  SMMU_INSTANCE_LPASS_CORE = 6,
  SMMU_INSTANCE_PCIE_0     = 11,
  SMMU_INSTANCE_PCIE_1     = 12,
  SMMU_INSTANCE_GPU        = 18,
  SMMU_INSTANCE_ROT        = 21,
  SMMU_INSTANCE_VFE        = 22,
  SMMU_INSTANCE_ANOC0      = 23,
  SMMU_INSTANCE_ANOC1      = 24,
  SMMU_INSTANCE_ANOC2      = 25,
  SMMU_INSTANCE_CPP        = 26,
  SMMU_INSTANCE_JPEG       = 27,
  SMMU_INSTANCE_COUNT      = 28,
  SMMU_INSTANCE_MAX        = 2147483647,
};

enum __anon_tz_device_e_type {
  TZ_DEVICE_VIDEO      = 0,
  TZ_DEVICE_MDSS       = 1,
  TZ_DEVICE_LPASS      = 2,
  TZ_DEVICE_MDSS_BOOT  = 3,
  TZ_DEVICE_USB1_HS    = 4,
  TZ_DEVICE_OCMEM      = 5,
  TZ_DEVICE_LPASS_CORE = 6,
  TZ_DEVICE_VPU        = 7,
  TZ_DEVICE_COPSS_SMMU = 8,
  TZ_DEVICE_USB3_0     = 9,
  TZ_DEVICE_USB3_1     = 10,
  TZ_DEVICE_PCIE_0     = 11,
  TZ_DEVICE_PCIE_1     = 12,
  TZ_DEVICE_BCSS       = 13,
  TZ_DEVICE_VCAP       = 14,
  TZ_DEVICE_PCIE20     = 15,
  TZ_DEVICE_IPA        = 16,
  TZ_DEVICE_APPS       = 17,
  TZ_DEVICE_GPU        = 18,
  TZ_DEVICE_UFS        = 19,
  TZ_DEVICE_ICE        = 20,
  TZ_DEVICE_ROT        = 21,
  TZ_DEVICE_VFE        = 22,
  TZ_DEVICE_ANOC0      = 23,
  TZ_DEVICE_ANOC1      = 24,
  TZ_DEVICE_ANOC2      = 25,
  TZ_DEVICE_CPP        = 26,
  TZ_DEVICE_JPEG       = 27,
  TZ_DEVICE_SLPI       = 28,
  TZ_DEVICE_RPM        = 29,
  TZ_DEVICE_MODEM      = 30,
  TZ_DEVICE_GPU_UCODE  = 31,
  TZ_DEVICE_MMNOC      = 32,
  TZ_DEVICE_SP         = 33,
  TZ_DEVICE_CDSP       = 34,
  TZ_DEVICE_MSS_NAV    = 35,
  TZ_DEVICE_NPU        = 36,
  TZ_DEVICE_COUNT      = 37,
  TZ_DEVICE_MAX        = 2147483647,
};

enum __anon_155ea {
  SMMU_MUTEX_TYPE_HWIO                    = 0,
  SMMU_MUTEX_TYPE_CTXT                    = 1,
  SMMU_MUTEX_TYPE_TLBIPA                  = 2,
  SMMU_MUTEX_TYPE_TLBVMID                 = 3,
  SMMU_MUTEX_TYPE_VIRTUAL_BUFFERS         = 4,
  SMMU_MUTEX_TYPE_VIRTUAL_HISTORY_BUFFERS = 5,
  SMMU_MUTEX_TYPE_SIZE                    = 2147483647,
};

typedef enum smmu_arch_type smmu_arch_type_t;

struct SMMUBPAttrCtrlConfigEntry_t {
  ACVirtualMachineId    clientVMID;
 #if QHYP_SDM855
  uint32                uMaskedSIDs[10];
 #else
  uint32                uMaskedSIDs[11];
 #endif
};

#if QHYP_SDM855
_Static_assert (sizeof (struct SMMUBPAttrCtrlConfigEntry_t) == 0x2c, "SMMUBPAttrCtrlConfigEntry_t");
#else
_Static_assert (sizeof (struct SMMUBPAttrCtrlConfigEntry_t) == 0x30, "SMMUBPAttrCtrlConfigEntry_t");
#endif

_Static_assert (__builtin_offsetof (struct SMMUBPAttrCtrlConfigEntry_t, clientVMID) == 0x0, "SMMUBPAttrCtrlConfigEntry_t.clientVMID");

_Static_assert (__builtin_offsetof (struct SMMUBPAttrCtrlConfigEntry_t, uMaskedSIDs) == 0x4, "SMMUBPAttrCtrlConfigEntry_t.uMaskedSIDs");

typedef struct SMMUBPAttrCtrlConfigEntry_t SMMUBPAttrCtrlConfigEntry_t;

typedef enum SMMUCtxBankType SMMUCtxBankType;

struct SMMUCtxBankConfigEntry_t {
  ACVirtualMachineId    clientVMID;
  uint8                 interruptIndex;
  uint8                 Valid;
  uint8                 secure;
  SMMUCtxBankType       eCBType;
  uint8                 uS2NestedCBIndex;
  uint8                 uIPABitWidth;
  uint16                uNumCfgSIDs;
 #if QHYP_SDM855
  uint32                uMaskedSIDs[30];
 #else
  uint32                uMaskedSIDs[32];
 #endif
};

#if QHYP_SDM855
_Static_assert (sizeof (struct SMMUCtxBankConfigEntry_t) == 0x88, "SMMUCtxBankConfigEntry_t");
#else
_Static_assert (sizeof (struct SMMUCtxBankConfigEntry_t) == 0x90, "SMMUCtxBankConfigEntry_t");
#endif

_Static_assert (__builtin_offsetof (struct SMMUCtxBankConfigEntry_t, clientVMID) == 0x0, "SMMUCtxBankConfigEntry_t.clientVMID");

_Static_assert (__builtin_offsetof (struct SMMUCtxBankConfigEntry_t, interruptIndex) == 0x4, "SMMUCtxBankConfigEntry_t.interruptIndex");

_Static_assert (__builtin_offsetof (struct SMMUCtxBankConfigEntry_t, Valid) == 0x5, "SMMUCtxBankConfigEntry_t.Valid");

_Static_assert (__builtin_offsetof (struct SMMUCtxBankConfigEntry_t, secure) == 0x6, "SMMUCtxBankConfigEntry_t.secure");

_Static_assert (__builtin_offsetof (struct SMMUCtxBankConfigEntry_t, eCBType) == 0x8, "SMMUCtxBankConfigEntry_t.eCBType");

_Static_assert (__builtin_offsetof (struct SMMUCtxBankConfigEntry_t, uS2NestedCBIndex) == 0xc, "SMMUCtxBankConfigEntry_t.uS2NestedCBIndex");

_Static_assert (__builtin_offsetof (struct SMMUCtxBankConfigEntry_t, uIPABitWidth) == 0xd, "SMMUCtxBankConfigEntry_t.uIPABitWidth");

_Static_assert (__builtin_offsetof (struct SMMUCtxBankConfigEntry_t, uNumCfgSIDs) == 0xe, "SMMUCtxBankConfigEntry_t.uNumCfgSIDs");

_Static_assert (__builtin_offsetof (struct SMMUCtxBankConfigEntry_t, uMaskedSIDs) == 0x10, "SMMUCtxBankConfigEntry_t.uMaskedSIDs");

typedef struct SMMUCtxBankConfigEntry_t SMMUCtxBankConfigEntry_t;

struct SMMUDeviceConfigEntry_t {
  SMMUAddr_t                     baseVirtAddr;
  const char                     szDevName[12];
  smmu_arch_type_t               smmuArch;
  uint8                          numNonSecureCBs;
  uint8                          numSecureCBs;
  uint16                         numSMRGroupOverride;
  uint8                          numCBGroupOverride;
  uint8                          numIRPTOverride;
 #if QHYP_SDM855
  uint16                         secureMastersList[21];
 #else
  uint16                         secureMastersList[20];
 #endif
  SMMUBPAttrCtrlConfigEntry_t    BPAttrCtrlConfigEntry[4];
 #if QHYP_SDM855
  SMMUCtxBankConfigEntry_t       ctxBankConfigEntry[80];
 #else
  SMMUCtxBankConfigEntry_t       ctxBankConfigEntry[128];
 #endif
};

#if QHYP_SDM855
_Static_assert (sizeof (struct SMMUDeviceConfigEntry_t) == 0x2b74, "SMMUDeviceConfigEntry_t");
#else
_Static_assert (sizeof (struct SMMUDeviceConfigEntry_t) == 0x4904, "SMMUDeviceConfigEntry_t");
#endif

_Static_assert (__builtin_offsetof (struct SMMUDeviceConfigEntry_t, baseVirtAddr) == 0x0, "SMMUDeviceConfigEntry_t.baseVirtAddr");

_Static_assert (__builtin_offsetof (struct SMMUDeviceConfigEntry_t, szDevName) == 0x4, "SMMUDeviceConfigEntry_t.szDevName");

_Static_assert (__builtin_offsetof (struct SMMUDeviceConfigEntry_t, smmuArch) == 0x10, "SMMUDeviceConfigEntry_t.smmuArch");

_Static_assert (__builtin_offsetof (struct SMMUDeviceConfigEntry_t, numNonSecureCBs) == 0x14, "SMMUDeviceConfigEntry_t.numNonSecureCBs");

_Static_assert (__builtin_offsetof (struct SMMUDeviceConfigEntry_t, numSecureCBs) == 0x15, "SMMUDeviceConfigEntry_t.numSecureCBs");

_Static_assert (__builtin_offsetof (struct SMMUDeviceConfigEntry_t, numSMRGroupOverride) == 0x16, "SMMUDeviceConfigEntry_t.numSMRGroupOverride");

_Static_assert (__builtin_offsetof (struct SMMUDeviceConfigEntry_t, numCBGroupOverride) == 0x18, "SMMUDeviceConfigEntry_t.numCBGroupOverride");

_Static_assert (__builtin_offsetof (struct SMMUDeviceConfigEntry_t, numIRPTOverride) == 0x19, "SMMUDeviceConfigEntry_t.numIRPTOverride");

_Static_assert (__builtin_offsetof (struct SMMUDeviceConfigEntry_t, secureMastersList) == 0x1a, "SMMUDeviceConfigEntry_t.secureMastersList");

_Static_assert (__builtin_offsetof (struct SMMUDeviceConfigEntry_t, BPAttrCtrlConfigEntry) == 0x44, "SMMUDeviceConfigEntry_t.BPAttrCtrlConfigEntry");

#if QHYP_SDM855
_Static_assert (__builtin_offsetof (struct SMMUDeviceConfigEntry_t, ctxBankConfigEntry) == 0xf4, "SMMUDeviceConfigEntry_t.ctxBankConfigEntry");
#else
_Static_assert (__builtin_offsetof (struct SMMUDeviceConfigEntry_t, ctxBankConfigEntry) == 0x104, "SMMUDeviceConfigEntry_t.ctxBankConfigEntry");
#endif

struct __anon_15d3c {
  unsigned int    NUMSMRG  : 8;
  unsigned int    EXIDS    : 1;
  unsigned int    NUMSIDB  : 4;
  unsigned int    BTM      : 1;
  unsigned int    CTTW     : 1;
  unsigned int    reserved : 1;
  unsigned int    NUMIRPT  : 8;
  unsigned int    PTFS     : 2;
  unsigned int    ATOSNS   : 1;
  unsigned int    SMS      : 1;
  unsigned int    NTS      : 1;
  unsigned int    S2TS     : 1;
  unsigned int    S1TS     : 1;
  unsigned int    SES      : 1;
};

_Static_assert (sizeof (struct __anon_15d3c) == 0x4, "__anon_15d3c");

union SMMU_HAL_Secure_IDR0_t {
  struct __anon_15d3c    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_Secure_IDR0_t) == 0x4, "SMMU_HAL_Secure_IDR0_t");

struct __anon_15e3f {
  unsigned int    NUMCB       : 8;
  unsigned int    NUMSSDNDXB  : 4;
  unsigned int    SSDTP       : 2;
  unsigned int    reserved    : 1;
  unsigned int    SMCD        : 1;
  unsigned int    NUMS2CB     : 8;
  unsigned int    reserved2   : 4;
  unsigned int    NUMPAGENDXB : 3;
  unsigned int    PAGESIZE    : 1;
};

_Static_assert (sizeof (struct __anon_15e3f) == 0x4, "__anon_15e3f");

union SMMU_HAL_Secure_IDR1_t {
  struct __anon_15e3f    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_Secure_IDR1_t) == 0x4, "SMMU_HAL_Secure_IDR1_t");

enum SMMUSecState_t {
  DISPns_ROTns_CPPns_CAMns_PREVns     = 0,
  DISPns_ROTns_CPPns_CAMns_PREVsec    = 1,
  DISPns_ROTns_CPPns_CAMsec_PREVns    = 2,
  DISPns_ROTns_CPPns_CAMsec_PREVsec   = 3,
  DISPns_ROTns_CPPsec_CAMns_PREVns    = 4,
  DISPns_ROTns_CPPsec_CAMns_PREVsec   = 5,
  DISPns_ROTns_CPPsec_CAMsec_PREVns   = 6,
  DISPns_ROTns_CPPsec_CAMsec_PREVsec  = 7,
  DISPns_ROTsec_CPPns_CAMns_PREVns    = 8,
  DISPns_ROTsec_CPPns_CAMns_PREVsec   = 9,
  DISPns_ROTsec_CPPns_CAMsec_PREVns   = 10,
  DISPns_ROTsec_CPPns_CAMsec_PREVsec  = 11,
  DISPns_ROTsec_CPPsec_CAMns_PREVns   = 12,
  DISPns_ROTsec_CPPsec_CAMns_PREVsec  = 13,
  DISPns_ROTsec_CPPsec_CAMsec_PREVns  = 14,
  DISPns_ROTsec_CPPsec_CAMsec_PREVsec = 15,
  DISPsec_ROTns_CPPns_CAMns_PREVns    = 16,
  SMMU_SEC_INVALID_STATE              = 17,
};

union __anon_16bb6 {
  byte          *pbVal;
  char          *pszVal;
  uint32        dwVal;
  uint32        *pdwVal;
  const void    *pStruct;
};

_Static_assert (sizeof (union __anon_16bb6) == 0x8, "__anon_16bb6");

struct __anon_16ef2 {
  unsigned int    NUMSMRG  : 8;
  unsigned int    EXIDS    : 1;
  unsigned int    NUMSIDB  : 4;
  unsigned int    BTM      : 1;
  unsigned int    CTTW     : 1;
  unsigned int    reserved : 1;
  unsigned int    NUMIRPT  : 8;
  unsigned int    PTFS     : 2;
  unsigned int    ATOSNS   : 1;
  unsigned int    SMS      : 1;
  unsigned int    NTS      : 1;
  unsigned int    S2TS     : 1;
  unsigned int    S1TS     : 1;
  unsigned int    SES      : 1;
};

_Static_assert (sizeof (struct __anon_16ef2) == 0x4, "__anon_16ef2");

struct __anon_1701c {
  unsigned int    ID       : 15;
  unsigned int    reserved : 1;
  unsigned int    MASK     : 15;
  unsigned int    VALID    : 1;
};

_Static_assert (sizeof (struct __anon_1701c) == 0x4, "__anon_1701c");

struct __anon_1706f {
  unsigned int    ID   : 16;
  unsigned int    MASK : 16;
};

_Static_assert (sizeof (struct __anon_1706f) == 0x4, "__anon_1706f");

union __anon_1700a {
  struct __anon_1701c    type_exid0;
  struct __anon_1706f    type_exid1;
};

_Static_assert (sizeof (union __anon_1700a) == 0x4, "__anon_1700a");

struct __anon_16ff8 {
  union __anon_1700a    smr_type;
};

_Static_assert (sizeof (struct __anon_16ff8) == 0x4, "__anon_16ff8");

_Static_assert (__builtin_offsetof (struct __anon_16ff8, smr_type) == 0x0, "__anon_16ff8.smr_type");

struct __anon_170c9 {
  unsigned int    NUMCB       : 8;
  unsigned int    NUMSSDNDXB  : 4;
  unsigned int    SSDTP       : 2;
  unsigned int    reserved    : 1;
  unsigned int    SMCD        : 1;
  unsigned int    NUMS2CB     : 8;
  unsigned int    reserved2   : 4;
  unsigned int    NUMPAGENDXB : 3;
  unsigned int    PAGESIZE    : 1;
};

_Static_assert (sizeof (struct __anon_170c9) == 0x4, "__anon_170c9");

enum __anon_secboot_fuse_info_used_type {
  SECBOOT_FUSE_INFO_NONE                       = 0,
  SECBOOT_OEM_HW_FUSE_INFO                     = 1,
  SECBOOT_OEM_CONFIG_FUSE_INFO                 = 2,
  SECBOOT_OEM_IMAGE_FUSE_INFO                  = 4,
  SECBOOT_OEM_SECAPP_FUSE_INFO                 = 8,
  SECBOOT_OEM_DP_FUSE_INFO                     = 16,
  SECBOOT_OEM_DEFERRED_FUSE_INFO               = 128,
  SECBOOT_QTI_PRODUCTION_FUSE_INFO             = 1048576,
  SECBOOT_QTI_TEST_FUSE_INFO                   = 2097152,
  SECBOOT_QTI_DP_FUSE_INFO                     = 524288,
  SECBOOT_OEM_HW_QTI_PRODCUTION_FUSE_INFO      = 1048577,
  SECBOOT_OEM_CONFIG_QTI_PRODCUTION_FUSE_INFO  = 1048578,
  SECBOOT_OEM_IMAGE_QTI_PRODCUTION_FUSE_INFO   = 1048580,
  SECBOOT_OEM_SECAPP_QTI_PRODCUTION_FUSE_INFO  = 1048584,
  SECBOOT_OEM_DP_FUSE_QTI_PRODCUTION_FUSE_INFO = 1048592,
  SECBOOT_OEM_HW_QTI_TEST_FUSE_INFO            = 2097153,
  SECBOOT_OEM_CONFIG_QTI_TEST_FUSE_INFO        = 2097154,
  SECBOOT_OEM_IMAGE_QTI_TEST_FUSE_INFO         = 2097156,
  SECBOOT_OEM_SECAPP_QTI_TEST_FUSE_INFO        = 2097160,
  SECBOOT_OEM_DP_FUSE_QTI_TEST_FUSE_INFO       = 2097168,
  SECBOOT_OEM_HW_QTI_DP_FUSE_INFO              = 524289,
  SECBOOT_OEM_CONFIG_QTI_DP_FUSE_INFO          = 524290,
  SECBOOT_OEM_IMAGE_QTI_DP_FUSE_INFO           = 524292,
  SECBOOT_OEM_SECAPP_QTI_DP_FUSE_INFO          = 524296,
  SECBOOT_OEM_DP_FUSE_QTI_DP_FUSE_INFO         = 524304,
};

enum __anon_tz_pil_proc_e_type {
  TZ_PIL_AUTH_MODEM_PROC       = 0,
  TZ_PIL_AUTH_QDSP6_PROC       = 1,
  TZ_PIL_AUTH_SPS_PROC         = 2,
  TZ_PIL_AUTH_EXEC             = 3,
  TZ_PIL_AUTH_MODEM_SW_PROC    = 4,
  TZ_PIL_AUTH_MODEM_FW_PROC    = 5,
  TZ_PIL_AUTH_WLAN_PROC        = 6,
  TZ_PIL_AUTH_SEC_APP          = 7,
  TZ_PIL_AUTH_GNSS_PROC        = 8,
  TZ_PIL_AUTH_VIDEO_PROC       = 9,
  TZ_PIL_AUTH_VPU_PROC         = 10,
  TZ_PIL_AUTH_BCSS_PROC        = 11,
  TZ_PIL_AUTH_SSC_PROC         = 12,
  TZ_PIL_AUTH_GPU_UCODE_PROC   = 13,
  TZ_PIL_AUTH_SPSS_PROC        = 14,
  TZ_PIL_AUTH_IPA_GSI_PROC     = 15,
  TZ_PIL_AUTH_SEC_TEE          = 16,
  TZ_PIL_AUTH_SEC_LIB          = 17,
  TZ_PIL_AUTH_CDSP_PROC        = 18,
  TZ_PIL_AUTH_GSI_QUP_PROC     = 19,
  TZ_PIL_AUTH_UEFIFV_PROC      = 20,
  TZ_PIL_AUTH_ABLFV_PROC       = 21,
  TZ_PIL_AUTH_ACPI             = 22,
  TZ_PIL_AUTH_NPU_PROC         = 23,
  TZ_PIL_AUTH_EXT_DSP_PROC     = 24,
  TZ_PIL_AUTH_DAM_APP_PROC     = 25,
  TZ_PIL_AUTH_CVP_PROC         = 26,
  TZ_PIL_AUTH_IPA_UC_PROC      = 27,
  TZ_PIL_AUTH_UNSUPPORTED_PROC = 28,
};

enum __anon_pil_mem_owner_t {
  PIL_HLOS   = 0,
  PIL_IMAGE  = 1,
  PIL_SUBSYS = 2,
};

enum __anon_pilsubsys_state_t {
  PILSUBSYS_STATE_INIT              = 0,
  PILSUBSYS_STATE_VERIFIED_METADATA = 1,
  PILSUBSYS_STATE_MEM_RANGE_SET     = 2,
  PILSUBSYS_STATE_UNMAPPED          = 3,
  PILSUBSYS_STATE_SEGMENTS_VERIFIED = 4,
  PILSUBSYS_STATE_RUNNING           = 5,
};

enum __anon_17a33 {
  TZ_SUBSYS_STATE_SUSPEND                 = 0,
  TZ_SUBSYS_STATE_RESUME                  = 1,
  TZ_SUBSYS_STATE_VENUS_RESTORE_THRESHOLD = 2,
};

typedef int int32_t;

typedef struct ElfSource ElfSource;

struct ElfSource {
  int32_t    (*getData)(
    void **,
    ElfSource *,
    size_t,
    size_t
    );
  void       (*freeData)(
    ElfSource *,
    const void *
    );
};

_Static_assert (sizeof (struct ElfSource) == 0x10, "ElfSource");

_Static_assert (__builtin_offsetof (struct ElfSource, getData) == 0x0, "ElfSource.getData");

_Static_assert (__builtin_offsetof (struct ElfSource, freeData) == 0x8, "ElfSource.freeData");

struct __anon_PILSource {
  ElfSource    elfSource;
  void         *ptr;
  size_t       size;
};

_Static_assert (sizeof (struct __anon_PILSource) == 0x20, "__anon_PILSource");

_Static_assert (__builtin_offsetof (struct __anon_PILSource, elfSource) == 0x0, "__anon_PILSource.elfSource");

_Static_assert (__builtin_offsetof (struct __anon_PILSource, ptr) == 0x10, "__anon_PILSource.ptr");

_Static_assert (__builtin_offsetof (struct __anon_PILSource, size) == 0x18, "__anon_PILSource.size");

typedef struct __anon_PILSource PILSource;

struct ElfFile {
  _Bool         is64;
  size_t        ehSize;
  uint32_t      machine;
  uint64_t      entry;
  uint32_t      flags;
  size_t        phentSize;
  uint64_t      phOff;
  const void    *pht;
  size_t        phNum;
  ElfSource     *source;
};

_Static_assert (sizeof (struct ElfFile) == 0x50, "ElfFile");

_Static_assert (__builtin_offsetof (struct ElfFile, is64) == 0x0, "ElfFile.is64");

_Static_assert (__builtin_offsetof (struct ElfFile, ehSize) == 0x8, "ElfFile.ehSize");

_Static_assert (__builtin_offsetof (struct ElfFile, machine) == 0x10, "ElfFile.machine");

_Static_assert (__builtin_offsetof (struct ElfFile, entry) == 0x18, "ElfFile.entry");

_Static_assert (__builtin_offsetof (struct ElfFile, flags) == 0x20, "ElfFile.flags");

_Static_assert (__builtin_offsetof (struct ElfFile, phentSize) == 0x28, "ElfFile.phentSize");

_Static_assert (__builtin_offsetof (struct ElfFile, phOff) == 0x30, "ElfFile.phOff");

_Static_assert (__builtin_offsetof (struct ElfFile, pht) == 0x38, "ElfFile.pht");

_Static_assert (__builtin_offsetof (struct ElfFile, phNum) == 0x40, "ElfFile.phNum");

_Static_assert (__builtin_offsetof (struct ElfFile, source) == 0x48, "ElfFile.source");

typedef struct ElfFile ElfFile;

struct __anon_region_t {
  uint64_t    start;
  uint64_t    end;
};

_Static_assert (sizeof (struct __anon_region_t) == 0x10, "__anon_region_t");

_Static_assert (__builtin_offsetof (struct __anon_region_t, start) == 0x0, "__anon_region_t.start");

_Static_assert (__builtin_offsetof (struct __anon_region_t, end) == 0x8, "__anon_region_t.end");

typedef struct __anon_region_t region_t;

struct __anon_pil_env_state_t {
 #if QHYP_SDM1000
  uint32    temp;
 #endif
};

#if QHYP_SDM855
//
// Empty in stock (size 0); only used as the zero-length env_state array.
//
#else
_Static_assert (sizeof (struct __anon_pil_env_state_t) == 0x4, "__anon_pil_env_state_t");
#endif

#if QHYP_SDM855
#else
_Static_assert (__builtin_offsetof (struct __anon_pil_env_state_t, temp) == 0x0, "__anon_pil_env_state_t.temp");
#endif

typedef struct __anon_pil_env_state_t pil_env_state_t;

struct __anon_pil_state_vars_t {
  PILSource          es;
  ElfFile            ef;
  uintptr_t          paddr_start;
  uintptr_t          paddr_end;
  region_t           mem;
 #if QHYP_SDM855
  //
  // Empty in this build; the MSVC ABI would give an empty struct 4 bytes.
  //
  pil_env_state_t    env_state[0];
 #else
  pil_env_state_t    env_state;
 #endif
};

#if QHYP_SDM855
_Static_assert (sizeof (struct __anon_pil_state_vars_t) == 0x90, "__anon_pil_state_vars_t");
#else
_Static_assert (sizeof (struct __anon_pil_state_vars_t) == 0x98, "__anon_pil_state_vars_t");
#endif

_Static_assert (__builtin_offsetof (struct __anon_pil_state_vars_t, es) == 0x0, "__anon_pil_state_vars_t.es");

_Static_assert (__builtin_offsetof (struct __anon_pil_state_vars_t, ef) == 0x20, "__anon_pil_state_vars_t.ef");

_Static_assert (__builtin_offsetof (struct __anon_pil_state_vars_t, paddr_start) == 0x70, "__anon_pil_state_vars_t.paddr_start");

_Static_assert (__builtin_offsetof (struct __anon_pil_state_vars_t, paddr_end) == 0x78, "__anon_pil_state_vars_t.paddr_end");

_Static_assert (__builtin_offsetof (struct __anon_pil_state_vars_t, mem) == 0x80, "__anon_pil_state_vars_t.mem");

_Static_assert (__builtin_offsetof (struct __anon_pil_state_vars_t, env_state) == 0x90, "__anon_pil_state_vars_t.env_state");

typedef struct __anon_pil_state_vars_t pil_state_vars_t;

typedef struct PIL_s _PIL;

typedef struct secboot_auth_info_type secboot_auth_info_type;

struct __anon_pil_cfg_t {
  unsigned int    sw_id;
 #if QHYP_SDM855
  int             (*get_rollback_ver)(
    _PIL *,
    uint32_t,
    uint32_t *
    );
  int             (*set_rollback_ver)(
    _PIL *,
    uint32_t,
    uint32_t
    );
 #else
  int             (*get_rollback_ver)(
    _PIL *,
    uint32_t,
    const secboot_auth_info_type *,
    uint32_t *
    );
  int             (*set_rollback_ver)(
    _PIL *,
    uint32_t,
    const secboot_auth_info_type *,
    uint32_t
    );
 #endif
};

_Static_assert (sizeof (struct __anon_pil_cfg_t) == 0x18, "__anon_pil_cfg_t");

_Static_assert (__builtin_offsetof (struct __anon_pil_cfg_t, sw_id) == 0x0, "__anon_pil_cfg_t.sw_id");

_Static_assert (__builtin_offsetof (struct __anon_pil_cfg_t, get_rollback_ver) == 0x8, "__anon_pil_cfg_t.get_rollback_ver");

_Static_assert (__builtin_offsetof (struct __anon_pil_cfg_t, set_rollback_ver) == 0x10, "__anon_pil_cfg_t.set_rollback_ver");

typedef struct __anon_pil_cfg_t pil_cfg_t;

struct PIL_s {
  pil_state_vars_t    state_vars;
  pil_cfg_t           cfg;
};

#if QHYP_SDM855
_Static_assert (sizeof (struct PIL_s) == 0xa8, "PIL_s");
#else
_Static_assert (sizeof (struct PIL_s) == 0xb0, "PIL_s");
#endif

_Static_assert (__builtin_offsetof (struct PIL_s, state_vars) == 0x0, "PIL_s.state_vars");

#if QHYP_SDM855
_Static_assert (__builtin_offsetof (struct PIL_s, cfg) == 0x90, "PIL_s.cfg");
#else
_Static_assert (__builtin_offsetof (struct PIL_s, cfg) == 0x98, "PIL_s.cfg");
#endif

typedef enum __anon_tz_pil_proc_e_type tz_pil_proc_e_type;

typedef enum __anon_pil_mem_owner_t pil_mem_owner_t;

struct __anon_pil_subsys_cfg_t {
  const tz_pil_proc_e_type    proc;
  const ACVirtualMachineId    *VMs;
  const int                   num_VMs;
  const _Bool                 secure;
  const _Bool                 noclear;
  _Bool                       self_auth;
  int                         (*subsys_bring_up)(
    struct PILSubsys_s *
    );
  int                         (*subsys_tear_down)(
    struct PILSubsys_s *
    );
  int                         (*subsys_set_state)(
    struct PILSubsys_s *,
    uint32_t
    );
  int                         (*subsys_map)(
    struct PILSubsys_s *,
    pil_mem_owner_t
    );
};

_Static_assert (sizeof (struct __anon_pil_subsys_cfg_t) == 0x38, "__anon_pil_subsys_cfg_t");

_Static_assert (__builtin_offsetof (struct __anon_pil_subsys_cfg_t, proc) == 0x0, "__anon_pil_subsys_cfg_t.proc");

_Static_assert (__builtin_offsetof (struct __anon_pil_subsys_cfg_t, VMs) == 0x8, "__anon_pil_subsys_cfg_t.VMs");

_Static_assert (__builtin_offsetof (struct __anon_pil_subsys_cfg_t, num_VMs) == 0x10, "__anon_pil_subsys_cfg_t.num_VMs");

_Static_assert (__builtin_offsetof (struct __anon_pil_subsys_cfg_t, secure) == 0x14, "__anon_pil_subsys_cfg_t.secure");

_Static_assert (__builtin_offsetof (struct __anon_pil_subsys_cfg_t, noclear) == 0x15, "__anon_pil_subsys_cfg_t.noclear");

_Static_assert (__builtin_offsetof (struct __anon_pil_subsys_cfg_t, self_auth) == 0x16, "__anon_pil_subsys_cfg_t.self_auth");

_Static_assert (__builtin_offsetof (struct __anon_pil_subsys_cfg_t, subsys_bring_up) == 0x18, "__anon_pil_subsys_cfg_t.subsys_bring_up");

_Static_assert (__builtin_offsetof (struct __anon_pil_subsys_cfg_t, subsys_tear_down) == 0x20, "__anon_pil_subsys_cfg_t.subsys_tear_down");

_Static_assert (__builtin_offsetof (struct __anon_pil_subsys_cfg_t, subsys_set_state) == 0x28, "__anon_pil_subsys_cfg_t.subsys_set_state");

_Static_assert (__builtin_offsetof (struct __anon_pil_subsys_cfg_t, subsys_map) == 0x30, "__anon_pil_subsys_cfg_t.subsys_map");

typedef struct __anon_pil_subsys_cfg_t pil_subsys_cfg_t;

typedef enum __anon_pilsubsys_state_t pilsubsys_state_t;

struct __anon_pilsubsys_state_vars_t {
  pilsubsys_state_t    state;
  pil_mem_owner_t      mem_owner;
};

_Static_assert (sizeof (struct __anon_pilsubsys_state_vars_t) == 0x8, "__anon_pilsubsys_state_vars_t");

_Static_assert (__builtin_offsetof (struct __anon_pilsubsys_state_vars_t, state) == 0x0, "__anon_pilsubsys_state_vars_t.state");

_Static_assert (__builtin_offsetof (struct __anon_pilsubsys_state_vars_t, mem_owner) == 0x4, "__anon_pilsubsys_state_vars_t.mem_owner");

typedef struct __anon_pilsubsys_state_vars_t pilsubsys_state_vars_t;

struct PILSubsys_s {
  _PIL                      parent;
  pil_subsys_cfg_t          cfg;
  pilsubsys_state_vars_t    state_vars;
};

#if QHYP_SDM855
_Static_assert (sizeof (struct PILSubsys_s) == 0xe8, "PILSubsys_s");
#else
_Static_assert (sizeof (struct PILSubsys_s) == 0xf0, "PILSubsys_s");
#endif

_Static_assert (__builtin_offsetof (struct PILSubsys_s, parent) == 0x0, "PILSubsys_s.parent");

#if QHYP_SDM855
_Static_assert (__builtin_offsetof (struct PILSubsys_s, cfg) == 0xa8, "PILSubsys_s.cfg");
#else
_Static_assert (__builtin_offsetof (struct PILSubsys_s, cfg) == 0xb0, "PILSubsys_s.cfg");
#endif

#if QHYP_SDM855
_Static_assert (__builtin_offsetof (struct PILSubsys_s, state_vars) == 0xe0, "PILSubsys_s.state_vars");
#else
_Static_assert (__builtin_offsetof (struct PILSubsys_s, state_vars) == 0xe8, "PILSubsys_s.state_vars");
#endif

struct secboot_code_hash_info_type {
  uintnt    code_address;
  uint32    code_length;
  uint32    image_hash_length;
  uint8     image_hash[48];
};

_Static_assert (sizeof (struct secboot_code_hash_info_type) == 0x40, "secboot_code_hash_info_type");

_Static_assert (__builtin_offsetof (struct secboot_code_hash_info_type, code_address) == 0x0, "secboot_code_hash_info_type.code_address");

_Static_assert (__builtin_offsetof (struct secboot_code_hash_info_type, code_length) == 0x8, "secboot_code_hash_info_type.code_length");

_Static_assert (__builtin_offsetof (struct secboot_code_hash_info_type, image_hash_length) == 0xc, "secboot_code_hash_info_type.image_hash_length");

_Static_assert (__builtin_offsetof (struct secboot_code_hash_info_type, image_hash) == 0x10, "secboot_code_hash_info_type.image_hash");

typedef struct secboot_code_hash_info_type secboot_image_hash_info_type;

struct secboot_metadata_type {
  uint32    major_version;
  uint32    minor_version;
  uint32    sw_id;
  uint32    hw_id;
  uint32    oem_id;
  uint32    model_id;
  uint32    secondary_sw_id;
  uint32    flags;
  uint32    soc_vers[12];
  uint32    serial_num[8];
  uint32    root_cert_sel;
  uint32    anti_rollback;
};

_Static_assert (sizeof (struct secboot_metadata_type) == 0x78, "secboot_metadata_type");

_Static_assert (__builtin_offsetof (struct secboot_metadata_type, major_version) == 0x0, "secboot_metadata_type.major_version");

_Static_assert (__builtin_offsetof (struct secboot_metadata_type, minor_version) == 0x4, "secboot_metadata_type.minor_version");

_Static_assert (__builtin_offsetof (struct secboot_metadata_type, sw_id) == 0x8, "secboot_metadata_type.sw_id");

_Static_assert (__builtin_offsetof (struct secboot_metadata_type, hw_id) == 0xc, "secboot_metadata_type.hw_id");

_Static_assert (__builtin_offsetof (struct secboot_metadata_type, oem_id) == 0x10, "secboot_metadata_type.oem_id");

_Static_assert (__builtin_offsetof (struct secboot_metadata_type, model_id) == 0x14, "secboot_metadata_type.model_id");

_Static_assert (__builtin_offsetof (struct secboot_metadata_type, secondary_sw_id) == 0x18, "secboot_metadata_type.secondary_sw_id");

_Static_assert (__builtin_offsetof (struct secboot_metadata_type, flags) == 0x1c, "secboot_metadata_type.flags");

_Static_assert (__builtin_offsetof (struct secboot_metadata_type, soc_vers) == 0x20, "secboot_metadata_type.soc_vers");

_Static_assert (__builtin_offsetof (struct secboot_metadata_type, serial_num) == 0x50, "secboot_metadata_type.serial_num");

_Static_assert (__builtin_offsetof (struct secboot_metadata_type, root_cert_sel) == 0x70, "secboot_metadata_type.root_cert_sel");

_Static_assert (__builtin_offsetof (struct secboot_metadata_type, anti_rollback) == 0x74, "secboot_metadata_type.anti_rollback");

typedef struct secboot_metadata_type secboot_metadata_type;

struct _secboot_pbl_profile_marker {
  uint32    secboot_pbl_authenticate_init_entry;
  uint32    secboot_pbl_parse_cert_buffer;
  uint32    secboot_pbl_hash_certificates;
  uint32    secboot_pbl_verify_cert_chain;
  uint32    secboot_pbl_verify_image_signature;
  uint32    secboot_pbl_authenticate_close;
};

_Static_assert (sizeof (struct _secboot_pbl_profile_marker) == 0x18, "_secboot_pbl_profile_marker");

_Static_assert (__builtin_offsetof (struct _secboot_pbl_profile_marker, secboot_pbl_authenticate_init_entry) == 0x0, "_secboot_pbl_profile_marker.secboot_pbl_authenticate_init_entry");

_Static_assert (__builtin_offsetof (struct _secboot_pbl_profile_marker, secboot_pbl_parse_cert_buffer) == 0x4, "_secboot_pbl_profile_marker.secboot_pbl_parse_cert_buffer");

_Static_assert (__builtin_offsetof (struct _secboot_pbl_profile_marker, secboot_pbl_hash_certificates) == 0x8, "_secboot_pbl_profile_marker.secboot_pbl_hash_certificates");

_Static_assert (__builtin_offsetof (struct _secboot_pbl_profile_marker, secboot_pbl_verify_cert_chain) == 0xc, "_secboot_pbl_profile_marker.secboot_pbl_verify_cert_chain");

_Static_assert (__builtin_offsetof (struct _secboot_pbl_profile_marker, secboot_pbl_verify_image_signature) == 0x10, "_secboot_pbl_profile_marker.secboot_pbl_verify_image_signature");

_Static_assert (__builtin_offsetof (struct _secboot_pbl_profile_marker, secboot_pbl_authenticate_close) == 0x14, "_secboot_pbl_profile_marker.secboot_pbl_authenticate_close");

typedef struct _secboot_pbl_profile_marker secboot_pbl_profile_marker_type;

struct secboot_verified_info_type {
  uint32                             version_id;
  uint64                             sw_id;
  uint32                             enable_debug;
  secboot_image_hash_info_type       image_hash_info;
  uint32                             enable_root_key_control;
  secboot_metadata_type              metadata;
  secboot_pbl_profile_marker_type    secboot_timestamps;
};

_Static_assert (sizeof (struct secboot_verified_info_type) == 0xf0, "secboot_verified_info_type");

_Static_assert (__builtin_offsetof (struct secboot_verified_info_type, version_id) == 0x0, "secboot_verified_info_type.version_id");

_Static_assert (__builtin_offsetof (struct secboot_verified_info_type, sw_id) == 0x8, "secboot_verified_info_type.sw_id");

_Static_assert (__builtin_offsetof (struct secboot_verified_info_type, enable_debug) == 0x10, "secboot_verified_info_type.enable_debug");

_Static_assert (__builtin_offsetof (struct secboot_verified_info_type, image_hash_info) == 0x18, "secboot_verified_info_type.image_hash_info");

_Static_assert (__builtin_offsetof (struct secboot_verified_info_type, enable_root_key_control) == 0x58, "secboot_verified_info_type.enable_root_key_control");

_Static_assert (__builtin_offsetof (struct secboot_verified_info_type, metadata) == 0x5c, "secboot_verified_info_type.metadata");

_Static_assert (__builtin_offsetof (struct secboot_verified_info_type, secboot_timestamps) == 0xd4, "secboot_verified_info_type.secboot_timestamps");

typedef struct secboot_verified_info_type secboot_verified_info_type;

typedef enum __anon_secboot_fuse_info_used_type secboot_fuse_info_used_type;

struct secboot_auth_info_type {
  secboot_verified_info_type     verified_info;
  secboot_fuse_info_used_type    fuse_info_used;
  uint8                          root_hash[48];
  uint8                          app_id[8];
};

_Static_assert (sizeof (struct secboot_auth_info_type) == 0x130, "secboot_auth_info_type");

_Static_assert (__builtin_offsetof (struct secboot_auth_info_type, verified_info) == 0x0, "secboot_auth_info_type.verified_info");

_Static_assert (__builtin_offsetof (struct secboot_auth_info_type, fuse_info_used) == 0xf0, "secboot_auth_info_type.fuse_info_used");

_Static_assert (__builtin_offsetof (struct secboot_auth_info_type, root_hash) == 0xf4, "secboot_auth_info_type.root_hash");

_Static_assert (__builtin_offsetof (struct secboot_auth_info_type, app_id) == 0x124, "secboot_auth_info_type.app_id");

enum __anon_191c8 {
 #if QHYP_SDM855
  CLOCK_PROCESSOR_LPASS  = 0,
  CLOCK_PROCESSOR_MODEM  = 1,
  CLOCK_PROCESSOR_WCN    = 2,
  CLOCK_PROCESSOR_MAPLE  = 3,
  CLOCK_PROCESSOR_BCSS   = 4,
  CLOCK_PROCESSOR_RPM    = 5,
  CLOCK_PROCESSOR_SSC    = 6,
  CLOCK_PROCESSOR_SPSS   = 7,
  CLOCK_PROCESSOR_TURING = 8,
  CLOCK_PROCESSOR_AOP    = 9,
 #else
  CLOCK_PROCESSOR_LPASS  = 0,
  CLOCK_PROCESSOR_MODEM  = 1,
  CLOCK_PROCESSOR_WCN    = 2,
  CLOCK_PROCESSOR_MAPLE  = 3,
  CLOCK_PROCESSOR_BCSS   = 4,
  CLOCK_PROCESSOR_RPM    = 5,
  CLOCK_PROCESSOR_SSC    = 6,
  CLOCK_PROCESSOR_SPSS   = 7,
  CLOCK_PROCESSOR_TURING = 8,
  CLOCK_PROCESSOR_AOP    = 9,
  CLOCK_PROCESSOR_NPU    = 10,
 #endif
};

enum ElfStatus {
  ELFFILE_SUCCESS            = 0,
  ELFFILE_ERROR              = 1,
  ELFFILE_LOOKUP             = 2,
  ELFFILE_RELOC_OUT_OF_RANGE = 3,
  ELFFILE_MALLOC_FAILURE     = 4,
};

struct ElfSegment {
  uint64_t    offset;
  uint64_t    filesz;
  uint64_t    memsz;
  uint64_t    vaddr;
  uint64_t    paddr;
  uint64_t    flags;
  uint64_t    align;
  uint32_t    type;
};

_Static_assert (sizeof (struct ElfSegment) == 0x40, "ElfSegment");

_Static_assert (__builtin_offsetof (struct ElfSegment, offset) == 0x0, "ElfSegment.offset");

_Static_assert (__builtin_offsetof (struct ElfSegment, filesz) == 0x8, "ElfSegment.filesz");

_Static_assert (__builtin_offsetof (struct ElfSegment, memsz) == 0x10, "ElfSegment.memsz");

_Static_assert (__builtin_offsetof (struct ElfSegment, vaddr) == 0x18, "ElfSegment.vaddr");

_Static_assert (__builtin_offsetof (struct ElfSegment, paddr) == 0x20, "ElfSegment.paddr");

_Static_assert (__builtin_offsetof (struct ElfSegment, flags) == 0x28, "ElfSegment.flags");

_Static_assert (__builtin_offsetof (struct ElfSegment, align) == 0x30, "ElfSegment.align");

_Static_assert (__builtin_offsetof (struct ElfSegment, type) == 0x38, "ElfSegment.type");

struct __anon_video_va_range_t {
  uintnt    start;
  uintnt    end;
};

_Static_assert (sizeof (struct __anon_video_va_range_t) == 0x10, "__anon_video_va_range_t");

_Static_assert (__builtin_offsetof (struct __anon_video_va_range_t, start) == 0x0, "__anon_video_va_range_t.start");

_Static_assert (__builtin_offsetof (struct __anon_video_va_range_t, end) == 0x8, "__anon_video_va_range_t.end");

enum __anon_video_start_state_t {
  V_SUCCESS       = 0,
  V_FW_NOT_LOADED = 1,
  V_ALREADY_UP    = 2,
};

typedef struct ElfSegment ElfSegment;

struct __anon_video_seg_info_t {
  ElfSegment    seg;
  int           needsMapping;
};

_Static_assert (sizeof (struct __anon_video_seg_info_t) == 0x48, "__anon_video_seg_info_t");

_Static_assert (__builtin_offsetof (struct __anon_video_seg_info_t, seg) == 0x0, "__anon_video_seg_info_t.seg");

_Static_assert (__builtin_offsetof (struct __anon_video_seg_info_t, needsMapping) == 0x40, "__anon_video_seg_info_t.needsMapping");

struct __anon_XSDT_TABLE {
  UINT32    signature;
  UINT64    baseAddress;
  UINT32    filesize;
  UINT32    memsize;
} __attribute__ ((packed));

_Static_assert (sizeof (struct __anon_XSDT_TABLE) == 0x14, "__anon_XSDT_TABLE");

_Static_assert (__builtin_offsetof (struct __anon_XSDT_TABLE, signature) == 0x0, "__anon_XSDT_TABLE.signature");

_Static_assert (__builtin_offsetof (struct __anon_XSDT_TABLE, baseAddress) == 0x4, "__anon_XSDT_TABLE.baseAddress");

_Static_assert (__builtin_offsetof (struct __anon_XSDT_TABLE, filesize) == 0xc, "__anon_XSDT_TABLE.filesize");

_Static_assert (__builtin_offsetof (struct __anon_XSDT_TABLE, memsize) == 0x10, "__anon_XSDT_TABLE.memsize");

struct __anon_ACPI_HEADER_INFO {
  UINT32    signature;
  UINT32    number_of_tables;
} __attribute__ ((packed));

_Static_assert (sizeof (struct __anon_ACPI_HEADER_INFO) == 0x8, "__anon_ACPI_HEADER_INFO");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_HEADER_INFO, signature) == 0x0, "__anon_ACPI_HEADER_INFO.signature");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_HEADER_INFO, number_of_tables) == 0x4, "__anon_ACPI_HEADER_INFO.number_of_tables");

struct __anon_ACPI_TABLE_INFO {
  UINT32    offset;
  UINT32    filesize;
  UINT32    memsize;
} __attribute__ ((packed));

_Static_assert (sizeof (struct __anon_ACPI_TABLE_INFO) == 0xc, "__anon_ACPI_TABLE_INFO");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_TABLE_INFO, offset) == 0x0, "__anon_ACPI_TABLE_INFO.offset");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_TABLE_INFO, filesize) == 0x4, "__anon_ACPI_TABLE_INFO.filesize");

_Static_assert (__builtin_offsetof (struct __anon_ACPI_TABLE_INFO, memsize) == 0x8, "__anon_ACPI_TABLE_INFO.memsize");

enum __anon_21464 {
  kBlockFree    = 1,
  kBlockUsed    = 0,
  kStartBlock   = 1,
  kLastBlock    = 1,
  kMinChunkSize = 16,
};

enum __anon_21488 {
  kUseLegacyImpl = 0,
  kUseBINsImpl   = 2,
};

union __anon_215a8 {
  uint32    next_freeBlk_forw_offset;
  uint32    caller_ptr;
};

_Static_assert (sizeof (union __anon_215a8) == 0x4, "__anon_215a8");

enum __anon_HAL_vmidmt_InstanceType {
 #if QHYP_SDM855
  HAL_VMIDMT_CRYPTO0_AXI           = 0,
  HAL_VMIDMT_CRYPTO1_AXI           = 1,
  HAL_VMIDMT_CRYPTO0_BAM           = 2,
  HAL_VMIDMT_CRYPTO0_CRYPTO        = 2,
  HAL_VMIDMT_CRYPTO1_BAM           = 3,
  HAL_VMIDMT_DEHR                  = 4,
  HAL_VMIDMT_DEHR_BIMC_WRAPPER     = 4,
  HAL_VMIDMT_LPASS_DM              = 5,
  HAL_VMIDMT_LPASS_LPAIF           = 6,
  HAL_VMIDMT_LPASS_MIDI            = 7,
  HAL_VMIDMT_LPASS_Q6AHB           = 8,
  HAL_VMIDMT_LPASS_Q6AXI           = 9,
  HAL_VMIDMT_LPASS_RESAMPLER       = 10,
  HAL_VMIDMT_LPASS_SLIMBUS         = 11,
  HAL_VMIDMT_CAMERA_SS             = 12,
  HAL_VMIDMT_CAMSS_VBIF_JPEG       = 13,
  HAL_VMIDMT_CAMSS_VBIF_VFE        = 14,
  HAL_VMIDMT_MMSS_DDR              = 15,
  HAL_VMIDMT_OCMEM                 = 16,
  HAL_VMIDMT_OXILI                 = 17,
  HAL_VMIDMT_VENUS_CPUSS           = 18,
  HAL_VMIDMT_VENUS_VBIF            = 19,
  HAL_VMIDMT_MSS_A2BAM             = 20,
  HAL_VMIDMT_MSS_NAV_CE            = 21,
  HAL_VMIDMT_MSS_Q6                = 22,
  HAL_VMIDMT_BAM_DMA               = 23,
  HAL_VMIDMT_BAM_BLSP1_DMA         = 24,
  HAL_VMIDMT_BLSP1_BLSP_BAM        = 24,
  HAL_VMIDMT_QUPV3_0               = 24,
  HAL_VMIDMT_QUPV3_WEST            = 24,
  HAL_VMIDMT_BAM_BLSP2_DMA         = 25,
  HAL_VMIDMT_BLSP2_BLSP_BAM        = 25,
  HAL_VMIDMT_QUPV3_1               = 25,
  HAL_VMIDMT_QUPV3_EAST1           = 25,
  HAL_VMIDMT_BAM_SDCC1             = 26,
  HAL_VMIDMT_BAM_SDCC2             = 27,
  HAL_VMIDMT_BAM_SDCC3             = 28,
  HAL_VMIDMT_BAM_SDCC4             = 29,
  HAL_VMIDMT_SDC_SDCC4_BAM         = 29,
  HAL_VMIDMT_TSIF                  = 30,
  HAL_VMIDMT_USB1_HS               = 31,
  HAL_VMIDMT_USB2_HSIC             = 32,
  HAL_VMIDMT_QDSS_VMIDDAP          = 33,
  HAL_VMIDMT_QDSS_VMIDETR          = 34,
  HAL_VMIDMT_RPM_MSGRAM            = 35,
  HAL_VMIDMT_RPM                   = 35,
  HAL_VMIDMT_AOP                   = 35,
  HAL_VMIDMT_SPDM_WRAPPER          = 36,
  HAL_VMIDMT_USB30                 = 37,
  HAL_VMIDMT_PRONTO                = 38,
  HAL_VMIDMT_QPIC_BAM              = 39,
  HAL_VMIDMT_QPIC                  = 39,
  HAL_VMIDMT_IPA                   = 40,
  HAL_VMIDMT_IPA_0_IPA             = 40,
  HAL_VMIDMT_IPA_WRAPPER           = 40,
  HAL_VMIDMT_APCS                  = 41,
  HAL_VMIDMT_CRYPTO2_AXI           = 42,
  HAL_VMIDMT_CRYPTO2_BAM           = 43,
  HAL_VMIDMT_EMAC                  = 44,
  HAL_VMIDMT_LPASS_HDMI            = 45,
  HAL_VMIDMT_LPASS_SPDIF           = 46,
  HAL_VMIDMT_VENUS_VBIF2           = 47,
  HAL_VMIDMT_MMSS_VPU_MAPLE        = 48,
  HAL_VMIDMT_USB_HS_SEC            = 49,
  HAL_VMIDMT_SATA                  = 50,
  HAL_VMIDMT_PCIE20                = 51,
  HAL_VMIDMT_PCIE_0_PCIE20         = 51,
  HAL_VMIDMT_PCIE0                 = 52,
  HAL_VMIDMT_PCIE1                 = 53,
  HAL_VMIDMT_USB3_HSIC             = 54,
  HAL_VMIDMT_UFS                   = 55,
  HAL_VMIDMT_LPASS_SB1             = 56,
  HAL_VMIDMT_SSC_BLSP_BAM          = 57,
  HAL_VMIDMT_SSC_SSC_BLSP_BAM      = 57,
  HAL_VMIDMT_SSC_QUPV3             = 57,
  HAL_VMIDMT_LPASS_SENSOR_BLSP_BAM = 58,
  HAL_VMIDMT_SSC_SDC               = 59,
  HAL_VMIDMT_LPASS_SSC_SDC         = 60,
  HAL_VMIDMT_SPMI                  = 61,
  HAL_VMIDMT_BAM_BLSP3_DMA         = 62,
  HAL_VMIDMT_QUPV3_SOUTH           = 25,
  HAL_VMIDMT_QUPV3_NORTH           = 24,
  HAL_VMIDMT_QUPV3_2               = 62,
  HAL_VMIDMT_QUPV3_EAST            = 62,
  HAL_VMIDMT_QSPI                  = 63,
  HAL_VMIDMT_LPASS_RXTX            = 64,
  HAL_VMIDMT_LPASS_WSA             = 65,
  HAL_VMIDMT_LPASS_VA              = 66,
  HAL_VMIDMT_MSS_NAV               = 67,
  HAL_VMIDMT_PCNOC_SNOC1           = 68,
  HAL_VMIDMT_PCNOC_SNOC2           = 69,
  HAL_VMIDMT_PCNOC_SNOC3           = 70,
  HAL_VMIDMT_PCNOC_SNOC4           = 71,
  HAL_VMIDMT_DEHR_BIMC             = 72,
  HAL_VMIDMT_COUNT                 = 73,
  HAL_VMIDMT_SIZE                  = 2147483647,
 #else
  HAL_VMIDMT_CRYPTO0_AXI           = 0,
  HAL_VMIDMT_CRYPTO1_AXI           = 1,
  HAL_VMIDMT_CRYPTO0_BAM           = 2,
  HAL_VMIDMT_CRYPTO0_CRYPTO        = 2,
  HAL_VMIDMT_CRYPTO1_BAM           = 3,
  HAL_VMIDMT_DEHR                  = 4,
  HAL_VMIDMT_DEHR_BIMC_WRAPPER     = 4,
  HAL_VMIDMT_LPASS_DM              = 5,
  HAL_VMIDMT_LPASS_LPAIF           = 6,
  HAL_VMIDMT_LPASS_MIDI            = 7,
  HAL_VMIDMT_LPASS_Q6AHB           = 8,
  HAL_VMIDMT_LPASS_Q6AXI           = 9,
  HAL_VMIDMT_LPASS_RESAMPLER       = 10,
  HAL_VMIDMT_LPASS_SLIMBUS         = 11,
  HAL_VMIDMT_CAMERA_SS             = 12,
  HAL_VMIDMT_CAMSS_VBIF_JPEG       = 13,
  HAL_VMIDMT_CAMSS_VBIF_VFE        = 14,
  HAL_VMIDMT_MMSS_DDR              = 15,
  HAL_VMIDMT_OCMEM                 = 16,
  HAL_VMIDMT_OXILI                 = 17,
  HAL_VMIDMT_VENUS_CPUSS           = 18,
  HAL_VMIDMT_VENUS_VBIF            = 19,
  HAL_VMIDMT_MSS_A2BAM             = 20,
  HAL_VMIDMT_MSS_NAV_CE            = 21,
  HAL_VMIDMT_MSS_Q6                = 22,
  HAL_VMIDMT_BAM_DMA               = 23,
  HAL_VMIDMT_BAM_BLSP1_DMA         = 24,
  HAL_VMIDMT_BLSP1_BLSP_BAM        = 24,
  HAL_VMIDMT_QUPV3_0               = 24,
  HAL_VMIDMT_QUPV3_WEST            = 24,
  HAL_VMIDMT_BAM_BLSP2_DMA         = 25,
  HAL_VMIDMT_BLSP2_BLSP_BAM        = 25,
  HAL_VMIDMT_QUPV3_1               = 25,
  HAL_VMIDMT_QUPV3_EAST1           = 25,
  HAL_VMIDMT_BAM_SDCC1             = 26,
  HAL_VMIDMT_BAM_SDCC2             = 27,
  HAL_VMIDMT_BAM_SDCC3             = 28,
  HAL_VMIDMT_BAM_SDCC4             = 29,
  HAL_VMIDMT_SDC_SDCC4_BAM         = 29,
  HAL_VMIDMT_TSIF                  = 30,
  HAL_VMIDMT_USB1_HS               = 31,
  HAL_VMIDMT_USB2_HSIC             = 32,
  HAL_VMIDMT_QDSS_VMIDDAP          = 33,
  HAL_VMIDMT_QDSS_VMIDETR          = 34,
  HAL_VMIDMT_RPM_MSGRAM            = 35,
  HAL_VMIDMT_RPM                   = 35,
  HAL_VMIDMT_AOP                   = 35,
  HAL_VMIDMT_SPDM_WRAPPER          = 36,
  HAL_VMIDMT_USB30                 = 37,
  HAL_VMIDMT_PRONTO                = 38,
  HAL_VMIDMT_QPIC_BAM              = 39,
  HAL_VMIDMT_QPIC                  = 39,
  HAL_VMIDMT_IPA                   = 40,
  HAL_VMIDMT_IPA_0_IPA             = 40,
  HAL_VMIDMT_IPA_WRAPPER           = 40,
  HAL_VMIDMT_APCS                  = 41,
  HAL_VMIDMT_CRYPTO2_AXI           = 42,
  HAL_VMIDMT_CRYPTO2_BAM           = 43,
  HAL_VMIDMT_EMAC                  = 44,
  HAL_VMIDMT_LPASS_HDMI            = 45,
  HAL_VMIDMT_LPASS_SPDIF           = 46,
  HAL_VMIDMT_VENUS_VBIF2           = 47,
  HAL_VMIDMT_MMSS_VPU_MAPLE        = 48,
  HAL_VMIDMT_USB_HS_SEC            = 49,
  HAL_VMIDMT_SATA                  = 50,
  HAL_VMIDMT_PCIE20                = 51,
  HAL_VMIDMT_PCIE_0_PCIE20         = 51,
  HAL_VMIDMT_PCIE0                 = 52,
  HAL_VMIDMT_PCIE1                 = 53,
  HAL_VMIDMT_USB3_HSIC             = 54,
  HAL_VMIDMT_UFS                   = 55,
  HAL_VMIDMT_LPASS_SB1             = 56,
  HAL_VMIDMT_SSC_BLSP_BAM          = 57,
  HAL_VMIDMT_SSC_SSC_BLSP_BAM      = 57,
  HAL_VMIDMT_SSC_QUPV3             = 57,
  HAL_VMIDMT_LPASS_SENSOR_BLSP_BAM = 58,
  HAL_VMIDMT_SSC_SDC               = 59,
  HAL_VMIDMT_LPASS_SSC_SDC         = 60,
  HAL_VMIDMT_SPMI                  = 61,
  HAL_VMIDMT_SPMI_FETCHER          = 61,
  HAL_VMIDMT_BAM_BLSP3_DMA         = 62,
  HAL_VMIDMT_QUPV3_SOUTH           = 25,
  HAL_VMIDMT_QUPV3_NORTH           = 24,
  HAL_VMIDMT_QUPV3_2               = 62,
  HAL_VMIDMT_QUPV3_EAST            = 62,
  HAL_VMIDMT_QSPI                  = 63,
  HAL_VMIDMT_LPASS_RXTX            = 64,
  HAL_VMIDMT_LPASS_WSA             = 65,
  HAL_VMIDMT_LPASS_VA              = 66,
  HAL_VMIDMT_PCNOC_SNOC1           = 67,
  HAL_VMIDMT_PCNOC_SNOC2           = 68,
  HAL_VMIDMT_PCNOC_SNOC3           = 69,
  HAL_VMIDMT_PCNOC_SNOC4           = 70,
  HAL_VMIDMT_COUNT                 = 71,
  HAL_VMIDMT_SIZE                  = 2147483647,
 #endif
};

typedef enum __anon_HAL_vmidmt_InstanceType HAL_vmidmt_InstanceType;

typedef enum __anon_SMMU_Instance_e_type SMMU_Instance_e_type;

typedef struct __anon_ACRegion ACRegion;

struct __anon_ACDeviceInfo {
  HAL_vmidmt_InstanceType    eVmidmtInstance;
  SMMU_Instance_e_type       eSmmuInstance;
  ACRegion                   *pMappings;
  uint32                     *pExternalSidList;
  uint32                     *pInternalSidList;
  uint32                     uNumMappings;
  uint32                     uNumExternalSids;
  uint32                     uNumInternalSids;
};

_Static_assert (sizeof (struct __anon_ACDeviceInfo) == 0x30, "__anon_ACDeviceInfo");

_Static_assert (__builtin_offsetof (struct __anon_ACDeviceInfo, eVmidmtInstance) == 0x0, "__anon_ACDeviceInfo.eVmidmtInstance");

_Static_assert (__builtin_offsetof (struct __anon_ACDeviceInfo, eSmmuInstance) == 0x4, "__anon_ACDeviceInfo.eSmmuInstance");

_Static_assert (__builtin_offsetof (struct __anon_ACDeviceInfo, pMappings) == 0x8, "__anon_ACDeviceInfo.pMappings");

_Static_assert (__builtin_offsetof (struct __anon_ACDeviceInfo, pExternalSidList) == 0x10, "__anon_ACDeviceInfo.pExternalSidList");

_Static_assert (__builtin_offsetof (struct __anon_ACDeviceInfo, pInternalSidList) == 0x18, "__anon_ACDeviceInfo.pInternalSidList");

_Static_assert (__builtin_offsetof (struct __anon_ACDeviceInfo, uNumMappings) == 0x20, "__anon_ACDeviceInfo.uNumMappings");

_Static_assert (__builtin_offsetof (struct __anon_ACDeviceInfo, uNumExternalSids) == 0x24, "__anon_ACDeviceInfo.uNumExternalSids");

_Static_assert (__builtin_offsetof (struct __anon_ACDeviceInfo, uNumInternalSids) == 0x28, "__anon_ACDeviceInfo.uNumInternalSids");

struct __anon_ACRegion {
  uint64    uMemoryStart;
  uint64    uMemorySize;
};

_Static_assert (sizeof (struct __anon_ACRegion) == 0x10, "__anon_ACRegion");

_Static_assert (__builtin_offsetof (struct __anon_ACRegion, uMemoryStart) == 0x0, "__anon_ACRegion.uMemoryStart");

_Static_assert (__builtin_offsetof (struct __anon_ACRegion, uMemorySize) == 0x8, "__anon_ACRegion.uMemorySize");

enum __anon_QUPV3_PERIPHID {
  PERIPH_ENUM_MIN  = 0,
  QUPV3_0_SE0      = 0,
  QUPV3_0_SE1      = 1,
  QUPV3_0_SE2      = 2,
  QUPV3_0_SE3      = 3,
  QUPV3_0_SE4      = 4,
  QUPV3_0_SE5      = 5,
  QUPV3_0_SE6      = 6,
  QUPV3_0_SE7      = 7,
  QUPV3_1_SE0      = 8,
  QUPV3_1_SE1      = 9,
  QUPV3_1_SE2      = 10,
  QUPV3_1_SE3      = 11,
  QUPV3_1_SE4      = 12,
  QUPV3_1_SE5      = 13,
  QUPV3_1_SE6      = 14,
  QUPV3_1_SE7      = 15,
  QUPV3_2_SE0      = 16,
  QUPV3_2_SE1      = 17,
  QUPV3_2_SE2      = 18,
  QUPV3_2_SE3      = 19,
  QUPV3_2_SE4      = 20,
  QUPV3_2_SE5      = 21,
  QUPV3_2_SE6      = 22,
  QUPV3_2_SE7      = 23,
  QUPV3_SSC_SE0    = 24,
  QUPV3_SSC_SE1    = 25,
  QUPV3_SSC_SE2    = 26,
  QUPV3_SSC_SE3    = 27,
  QUPV3_SSC_SE4    = 28,
  QUPV3_SSC_SE5    = 29,
  QUPV3_SSC_SE6    = 30,
  QUPV3_SSC_SE7    = 31,
  QUPV3_SE_END     = 32,
  QUPV3_GPII_START = 32,
  QUPV3_0_GPII0    = 32,
  QUPV3_0_GPII1    = 33,
  QUPV3_0_GPII2    = 34,
  QUPV3_0_GPII3    = 35,
  QUPV3_0_GPII4    = 36,
  QUPV3_0_GPII5    = 37,
  QUPV3_0_GPII6    = 38,
  QUPV3_0_GPII7    = 39,
  QUPV3_0_GPII8    = 40,
  QUPV3_0_GPII9    = 41,
  QUPV3_0_GPII10   = 42,
  QUPV3_0_GPII11   = 43,
  QUPV3_0_GPII12   = 44,
  QUPV3_0_GPII13   = 45,
  QUPV3_0_GPII14   = 46,
  QUPV3_0_GPII15   = 47,
  QUPV3_1_GPII0    = 48,
  QUPV3_1_GPII1    = 49,
  QUPV3_1_GPII2    = 50,
  QUPV3_1_GPII3    = 51,
  QUPV3_1_GPII4    = 52,
  QUPV3_1_GPII5    = 53,
  QUPV3_1_GPII6    = 54,
  QUPV3_1_GPII7    = 55,
  QUPV3_1_GPII8    = 56,
  QUPV3_1_GPII9    = 57,
  QUPV3_1_GPII10   = 58,
  QUPV3_1_GPII11   = 59,
  QUPV3_1_GPII12   = 60,
  QUPV3_1_GPII13   = 61,
  QUPV3_1_GPII14   = 62,
  QUPV3_1_GPII15   = 63,
  QUPV3_2_GPII0    = 64,
  QUPV3_2_GPII1    = 65,
  QUPV3_2_GPII2    = 66,
  QUPV3_2_GPII3    = 67,
  QUPV3_2_GPII4    = 68,
  QUPV3_2_GPII5    = 69,
  QUPV3_2_GPII6    = 70,
  QUPV3_2_GPII7    = 71,
  QUPV3_2_GPII8    = 72,
  QUPV3_2_GPII9    = 73,
  QUPV3_2_GPII10   = 74,
  QUPV3_2_GPII11   = 75,
  QUPV3_2_GPII12   = 76,
  QUPV3_2_GPII13   = 77,
  QUPV3_2_GPII14   = 78,
  QUPV3_2_GPII15   = 79,
  QUPV3_SSC_GPII0  = 80,
  QUPV3_SSC_GPII1  = 81,
  QUPV3_SSC_GPII2  = 82,
  QUPV3_SSC_GPII3  = 83,
  QUPV3_SSC_GPII4  = 84,
  QUPV3_SSC_GPII5  = 85,
  QUPV3_SSC_GPII6  = 86,
  QUPV3_SSC_GPII7  = 87,
  QUPV3_SSC_GPII8  = 88,
  QUPV3_SSC_GPII9  = 89,
  QUPV3_SSC_GPII10 = 90,
  QUPV3_SSC_GPII11 = 91,
  QUPV3_SSC_GPII12 = 92,
  QUPV3_SSC_GPII13 = 93,
  QUPV3_SSC_GPII14 = 94,
  QUPV3_SSC_GPII15 = 95,
  PERIPH_MAX_ID    = 96,
};

typedef enum __anon_QUPV3_PERIPHID QUPV3_PERIPHID;

struct __anon_QUPv3_se_resource_type {
  QUPV3_PERIPHID    periph;
  uint8             *pBase;
  uint32            uQupIdx;
  const char        *sClockName;
};

_Static_assert (sizeof (struct __anon_QUPv3_se_resource_type) == 0x20, "__anon_QUPv3_se_resource_type");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_se_resource_type, periph) == 0x0, "__anon_QUPv3_se_resource_type.periph");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_se_resource_type, pBase) == 0x8, "__anon_QUPv3_se_resource_type.pBase");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_se_resource_type, uQupIdx) == 0x10, "__anon_QUPv3_se_resource_type.uQupIdx");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_se_resource_type, sClockName) == 0x18, "__anon_QUPv3_se_resource_type.sClockName");

struct __anon_QUPv3_common_resource_type {
  uint8         *pBase;
  const char    *sDeviceName;
  const char    *sSecDeviceName;
};

_Static_assert (sizeof (struct __anon_QUPv3_common_resource_type) == 0x18, "__anon_QUPv3_common_resource_type");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_common_resource_type, pBase) == 0x0, "__anon_QUPv3_common_resource_type.pBase");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_common_resource_type, sDeviceName) == 0x8, "__anon_QUPv3_common_resource_type.sDeviceName");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_common_resource_type, sSecDeviceName) == 0x10, "__anon_QUPv3_common_resource_type.sSecDeviceName");

struct _INTERRUPT {
  uint32    GSIV;
  uint32    InterruptFlags;
};

_Static_assert (sizeof (struct _INTERRUPT) == 0x8, "_INTERRUPT");

_Static_assert (__builtin_offsetof (struct _INTERRUPT, GSIV) == 0x0, "_INTERRUPT.GSIV");

_Static_assert (__builtin_offsetof (struct _INTERRUPT, InterruptFlags) == 0x4, "_INTERRUPT.InterruptFlags");

typedef struct _INTERRUPT INTERRUPT;

struct _SIDMAPPING {
  uint32    InputBase;
  uint32    NumIDs;
  uint32    OutputBase;
  uint32    OutputReference;
  uint32    Flags;
};

_Static_assert (sizeof (struct _SIDMAPPING) == 0x14, "_SIDMAPPING");

_Static_assert (__builtin_offsetof (struct _SIDMAPPING, InputBase) == 0x0, "_SIDMAPPING.InputBase");

_Static_assert (__builtin_offsetof (struct _SIDMAPPING, NumIDs) == 0x4, "_SIDMAPPING.NumIDs");

_Static_assert (__builtin_offsetof (struct _SIDMAPPING, OutputBase) == 0x8, "_SIDMAPPING.OutputBase");

_Static_assert (__builtin_offsetof (struct _SIDMAPPING, OutputReference) == 0xc, "_SIDMAPPING.OutputReference");

_Static_assert (__builtin_offsetof (struct _SIDMAPPING, Flags) == 0x10, "_SIDMAPPING.Flags");

typedef struct _SIDMAPPING SIDMAPPING;

struct _SMMUV2NODE_SMMU_APPS {
  uint8         Type;
  uint16        Length;
  uint8         Revision;
  uint32        Reserved;
  uint32        NumberofMappings;
  uint32        MappingsOffset;
  uint64        BaseAddress;
  uint64        Span;
  uint32        Model;
  uint32        Flags;
  uint32        GlobalIntOffset;
  uint32        NumContextInterrupts;
  uint32        ContextIntOffset;
  uint32        NumPMuinterrupts;
  uint32        PMuintOffset;
  uint32        NSGIRPT_GSIV;
  uint32        NSGIRPT_FLAGS;
  uint32        NSGCFGIRPT_GSIV;
  uint32        NSGCFGIRPT_FLAGS;
  INTERRUPT     ContextInterrupts[128];
  INTERRUPT     PMuinterrupts[9];
  SIDMAPPING    SIDMappings[1];
} __attribute__ ((packed, aligned (1)));

_Static_assert (sizeof (struct _SMMUV2NODE_SMMU_APPS) == 0x4a8, "_SMMUV2NODE_SMMU_APPS");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, Type) == 0x0, "_SMMUV2NODE_SMMU_APPS.Type");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, Length) == 0x1, "_SMMUV2NODE_SMMU_APPS.Length");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, Revision) == 0x3, "_SMMUV2NODE_SMMU_APPS.Revision");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, Reserved) == 0x4, "_SMMUV2NODE_SMMU_APPS.Reserved");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, NumberofMappings) == 0x8, "_SMMUV2NODE_SMMU_APPS.NumberofMappings");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, MappingsOffset) == 0xc, "_SMMUV2NODE_SMMU_APPS.MappingsOffset");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, BaseAddress) == 0x10, "_SMMUV2NODE_SMMU_APPS.BaseAddress");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, Span) == 0x18, "_SMMUV2NODE_SMMU_APPS.Span");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, Model) == 0x20, "_SMMUV2NODE_SMMU_APPS.Model");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, Flags) == 0x24, "_SMMUV2NODE_SMMU_APPS.Flags");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, GlobalIntOffset) == 0x28, "_SMMUV2NODE_SMMU_APPS.GlobalIntOffset");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, NumContextInterrupts) == 0x2c, "_SMMUV2NODE_SMMU_APPS.NumContextInterrupts");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, ContextIntOffset) == 0x30, "_SMMUV2NODE_SMMU_APPS.ContextIntOffset");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, NumPMuinterrupts) == 0x34, "_SMMUV2NODE_SMMU_APPS.NumPMuinterrupts");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, PMuintOffset) == 0x38, "_SMMUV2NODE_SMMU_APPS.PMuintOffset");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, NSGIRPT_GSIV) == 0x3c, "_SMMUV2NODE_SMMU_APPS.NSGIRPT_GSIV");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, NSGIRPT_FLAGS) == 0x40, "_SMMUV2NODE_SMMU_APPS.NSGIRPT_FLAGS");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, NSGCFGIRPT_GSIV) == 0x44, "_SMMUV2NODE_SMMU_APPS.NSGCFGIRPT_GSIV");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, NSGCFGIRPT_FLAGS) == 0x48, "_SMMUV2NODE_SMMU_APPS.NSGCFGIRPT_FLAGS");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, ContextInterrupts) == 0x4c, "_SMMUV2NODE_SMMU_APPS.ContextInterrupts");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, PMuinterrupts) == 0x44c, "_SMMUV2NODE_SMMU_APPS.PMuinterrupts");

_Static_assert (__builtin_offsetof (struct _SMMUV2NODE_SMMU_APPS, SIDMappings) == 0x494, "_SMMUV2NODE_SMMU_APPS.SIDMappings");

typedef struct _SMMUV2NODE_SMMU_APPS SMMUV2NODE_SMMU_APPS;

struct _NAMEDNODE_SDC2 {
  uint8         Type;
  uint16        Length;
  uint8         Revision;
  uint32        Reserved;
  uint32        NumberofMappings;
  uint32        MappingsOffset;
  uint32        NodeFlags;
  uint32        CacheCoherency;
  uint8         AllocationHints;
  uint16        Reserved1;
  uint8         MemAccessFlags;
  uint8         DeviceMemAddressSize;
  uint8         DevObjectName[32];
  SIDMAPPING    SIDMappings[1];
} __attribute__ ((packed, aligned (1)));

_Static_assert (sizeof (struct _NAMEDNODE_SDC2) == 0x51, "_NAMEDNODE_SDC2");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, Type) == 0x0, "_NAMEDNODE_SDC2.Type");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, Length) == 0x1, "_NAMEDNODE_SDC2.Length");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, Revision) == 0x3, "_NAMEDNODE_SDC2.Revision");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, Reserved) == 0x4, "_NAMEDNODE_SDC2.Reserved");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, NumberofMappings) == 0x8, "_NAMEDNODE_SDC2.NumberofMappings");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, MappingsOffset) == 0xc, "_NAMEDNODE_SDC2.MappingsOffset");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, NodeFlags) == 0x10, "_NAMEDNODE_SDC2.NodeFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, CacheCoherency) == 0x14, "_NAMEDNODE_SDC2.CacheCoherency");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, AllocationHints) == 0x18, "_NAMEDNODE_SDC2.AllocationHints");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, Reserved1) == 0x19, "_NAMEDNODE_SDC2.Reserved1");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, MemAccessFlags) == 0x1b, "_NAMEDNODE_SDC2.MemAccessFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, DeviceMemAddressSize) == 0x1c, "_NAMEDNODE_SDC2.DeviceMemAddressSize");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, DevObjectName) == 0x1d, "_NAMEDNODE_SDC2.DevObjectName");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC2, SIDMappings) == 0x3d, "_NAMEDNODE_SDC2.SIDMappings");

typedef struct _NAMEDNODE_SDC2 NAMEDNODE_SDC2;

struct _NAMEDNODE_SDC4 {
  uint8         Type;
  uint16        Length;
  uint8         Revision;
  uint32        Reserved;
  uint32        NumberofMappings;
  uint32        MappingsOffset;
  uint32        NodeFlags;
  uint32        CacheCoherency;
  uint8         AllocationHints;
  uint16        Reserved1;
  uint8         MemAccessFlags;
  uint8         DeviceMemAddressSize;
  uint8         DevObjectName[32];
  SIDMAPPING    SIDMappings[1];
} __attribute__ ((packed, aligned (1)));

_Static_assert (sizeof (struct _NAMEDNODE_SDC4) == 0x51, "_NAMEDNODE_SDC4");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, Type) == 0x0, "_NAMEDNODE_SDC4.Type");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, Length) == 0x1, "_NAMEDNODE_SDC4.Length");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, Revision) == 0x3, "_NAMEDNODE_SDC4.Revision");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, Reserved) == 0x4, "_NAMEDNODE_SDC4.Reserved");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, NumberofMappings) == 0x8, "_NAMEDNODE_SDC4.NumberofMappings");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, MappingsOffset) == 0xc, "_NAMEDNODE_SDC4.MappingsOffset");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, NodeFlags) == 0x10, "_NAMEDNODE_SDC4.NodeFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, CacheCoherency) == 0x14, "_NAMEDNODE_SDC4.CacheCoherency");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, AllocationHints) == 0x18, "_NAMEDNODE_SDC4.AllocationHints");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, Reserved1) == 0x19, "_NAMEDNODE_SDC4.Reserved1");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, MemAccessFlags) == 0x1b, "_NAMEDNODE_SDC4.MemAccessFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, DeviceMemAddressSize) == 0x1c, "_NAMEDNODE_SDC4.DeviceMemAddressSize");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, DevObjectName) == 0x1d, "_NAMEDNODE_SDC4.DevObjectName");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_SDC4, SIDMappings) == 0x3d, "_NAMEDNODE_SDC4.SIDMappings");

typedef struct _NAMEDNODE_SDC4 NAMEDNODE_SDC4;

struct _NAMEDNODE_UFS {
  uint8         Type;
  uint16        Length;
  uint8         Revision;
  uint32        Reserved;
  uint32        NumberofMappings;
  uint32        MappingsOffset;
  uint32        NodeFlags;
  uint32        CacheCoherency;
  uint8         AllocationHints;
  uint16        Reserved1;
  uint8         MemAccessFlags;
  uint8         DeviceMemAddressSize;
  uint8         DevObjectName[32];
  SIDMAPPING    SIDMappings[3];
} __attribute__ ((packed, aligned (1)));

_Static_assert (sizeof (struct _NAMEDNODE_UFS) == 0x79, "_NAMEDNODE_UFS");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, Type) == 0x0, "_NAMEDNODE_UFS.Type");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, Length) == 0x1, "_NAMEDNODE_UFS.Length");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, Revision) == 0x3, "_NAMEDNODE_UFS.Revision");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, Reserved) == 0x4, "_NAMEDNODE_UFS.Reserved");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, NumberofMappings) == 0x8, "_NAMEDNODE_UFS.NumberofMappings");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, MappingsOffset) == 0xc, "_NAMEDNODE_UFS.MappingsOffset");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, NodeFlags) == 0x10, "_NAMEDNODE_UFS.NodeFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, CacheCoherency) == 0x14, "_NAMEDNODE_UFS.CacheCoherency");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, AllocationHints) == 0x18, "_NAMEDNODE_UFS.AllocationHints");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, Reserved1) == 0x19, "_NAMEDNODE_UFS.Reserved1");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, MemAccessFlags) == 0x1b, "_NAMEDNODE_UFS.MemAccessFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, DeviceMemAddressSize) == 0x1c, "_NAMEDNODE_UFS.DeviceMemAddressSize");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, DevObjectName) == 0x1d, "_NAMEDNODE_UFS.DevObjectName");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_UFS, SIDMappings) == 0x3d, "_NAMEDNODE_UFS.SIDMappings");

typedef struct _NAMEDNODE_UFS NAMEDNODE_UFS;

struct _NAMEDNODE_PCI0 {
  uint8         Type;
  uint16        Length;
  uint8         Revision;
  uint32        Reserved;
  uint32        NumberofMappings;
  uint32        MappingsOffset;
  uint32        NodeFlags;
  uint32        CacheCoherency;
  uint8         AllocationHints;
  uint16        Reserved1;
  uint8         MemAccessFlags;
  uint8         DeviceMemAddressSize;
  uint8         DevObjectName[32];
  SIDMAPPING    SIDMappings[1];
} __attribute__ ((packed, aligned (1)));

_Static_assert (sizeof (struct _NAMEDNODE_PCI0) == 0x51, "_NAMEDNODE_PCI0");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, Type) == 0x0, "_NAMEDNODE_PCI0.Type");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, Length) == 0x1, "_NAMEDNODE_PCI0.Length");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, Revision) == 0x3, "_NAMEDNODE_PCI0.Revision");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, Reserved) == 0x4, "_NAMEDNODE_PCI0.Reserved");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, NumberofMappings) == 0x8, "_NAMEDNODE_PCI0.NumberofMappings");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, MappingsOffset) == 0xc, "_NAMEDNODE_PCI0.MappingsOffset");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, NodeFlags) == 0x10, "_NAMEDNODE_PCI0.NodeFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, CacheCoherency) == 0x14, "_NAMEDNODE_PCI0.CacheCoherency");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, AllocationHints) == 0x18, "_NAMEDNODE_PCI0.AllocationHints");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, Reserved1) == 0x19, "_NAMEDNODE_PCI0.Reserved1");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, MemAccessFlags) == 0x1b, "_NAMEDNODE_PCI0.MemAccessFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, DeviceMemAddressSize) == 0x1c, "_NAMEDNODE_PCI0.DeviceMemAddressSize");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, DevObjectName) == 0x1d, "_NAMEDNODE_PCI0.DevObjectName");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI0, SIDMappings) == 0x3d, "_NAMEDNODE_PCI0.SIDMappings");

typedef struct _NAMEDNODE_PCI0 NAMEDNODE_PCI0;

struct _NAMEDNODE_PCI1 {
  uint8         Type;
  uint16        Length;
  uint8         Revision;
  uint32        Reserved;
  uint32        NumberofMappings;
  uint32        MappingsOffset;
  uint32        NodeFlags;
  uint32        CacheCoherency;
  uint8         AllocationHints;
  uint16        Reserved1;
  uint8         MemAccessFlags;
  uint8         DeviceMemAddressSize;
  uint8         DevObjectName[32];
  SIDMAPPING    SIDMappings[1];
} __attribute__ ((packed, aligned (1)));

_Static_assert (sizeof (struct _NAMEDNODE_PCI1) == 0x51, "_NAMEDNODE_PCI1");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, Type) == 0x0, "_NAMEDNODE_PCI1.Type");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, Length) == 0x1, "_NAMEDNODE_PCI1.Length");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, Revision) == 0x3, "_NAMEDNODE_PCI1.Revision");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, Reserved) == 0x4, "_NAMEDNODE_PCI1.Reserved");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, NumberofMappings) == 0x8, "_NAMEDNODE_PCI1.NumberofMappings");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, MappingsOffset) == 0xc, "_NAMEDNODE_PCI1.MappingsOffset");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, NodeFlags) == 0x10, "_NAMEDNODE_PCI1.NodeFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, CacheCoherency) == 0x14, "_NAMEDNODE_PCI1.CacheCoherency");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, AllocationHints) == 0x18, "_NAMEDNODE_PCI1.AllocationHints");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, Reserved1) == 0x19, "_NAMEDNODE_PCI1.Reserved1");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, MemAccessFlags) == 0x1b, "_NAMEDNODE_PCI1.MemAccessFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, DeviceMemAddressSize) == 0x1c, "_NAMEDNODE_PCI1.DeviceMemAddressSize");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, DevObjectName) == 0x1d, "_NAMEDNODE_PCI1.DevObjectName");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_PCI1, SIDMappings) == 0x3d, "_NAMEDNODE_PCI1.SIDMappings");

typedef struct _NAMEDNODE_PCI1 NAMEDNODE_PCI1;

struct _NAMEDNODE_USB3_0 {
  uint8         Type;
  uint16        Length;
  uint8         Revision;
  uint32        Reserved;
  uint32        NumberofMappings;
  uint32        MappingsOffset;
  uint32        NodeFlags;
  uint32        CacheCoherency;
  uint8         AllocationHints;
  uint16        Reserved1;
  uint8         MemAccessFlags;
  uint8         DeviceMemAddressSize;
  uint8         DevObjectName[32];
  SIDMAPPING    SIDMappings[1];
} __attribute__ ((packed, aligned (1)));

_Static_assert (sizeof (struct _NAMEDNODE_USB3_0) == 0x51, "_NAMEDNODE_USB3_0");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, Type) == 0x0, "_NAMEDNODE_USB3_0.Type");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, Length) == 0x1, "_NAMEDNODE_USB3_0.Length");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, Revision) == 0x3, "_NAMEDNODE_USB3_0.Revision");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, Reserved) == 0x4, "_NAMEDNODE_USB3_0.Reserved");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, NumberofMappings) == 0x8, "_NAMEDNODE_USB3_0.NumberofMappings");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, MappingsOffset) == 0xc, "_NAMEDNODE_USB3_0.MappingsOffset");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, NodeFlags) == 0x10, "_NAMEDNODE_USB3_0.NodeFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, CacheCoherency) == 0x14, "_NAMEDNODE_USB3_0.CacheCoherency");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, AllocationHints) == 0x18, "_NAMEDNODE_USB3_0.AllocationHints");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, Reserved1) == 0x19, "_NAMEDNODE_USB3_0.Reserved1");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, MemAccessFlags) == 0x1b, "_NAMEDNODE_USB3_0.MemAccessFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, DeviceMemAddressSize) == 0x1c, "_NAMEDNODE_USB3_0.DeviceMemAddressSize");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, DevObjectName) == 0x1d, "_NAMEDNODE_USB3_0.DevObjectName");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_0, SIDMappings) == 0x3d, "_NAMEDNODE_USB3_0.SIDMappings");

typedef struct _NAMEDNODE_USB3_0 NAMEDNODE_USB3_0;

struct _NAMEDNODE_USB3_1 {
  uint8         Type;
  uint16        Length;
  uint8         Revision;
  uint32        Reserved;
  uint32        NumberofMappings;
  uint32        MappingsOffset;
  uint32        NodeFlags;
  uint32        CacheCoherency;
  uint8         AllocationHints;
  uint16        Reserved1;
  uint8         MemAccessFlags;
  uint8         DeviceMemAddressSize;
  uint8         DevObjectName[32];
  SIDMAPPING    SIDMappings[1];
} __attribute__ ((packed, aligned (1)));

_Static_assert (sizeof (struct _NAMEDNODE_USB3_1) == 0x51, "_NAMEDNODE_USB3_1");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, Type) == 0x0, "_NAMEDNODE_USB3_1.Type");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, Length) == 0x1, "_NAMEDNODE_USB3_1.Length");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, Revision) == 0x3, "_NAMEDNODE_USB3_1.Revision");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, Reserved) == 0x4, "_NAMEDNODE_USB3_1.Reserved");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, NumberofMappings) == 0x8, "_NAMEDNODE_USB3_1.NumberofMappings");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, MappingsOffset) == 0xc, "_NAMEDNODE_USB3_1.MappingsOffset");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, NodeFlags) == 0x10, "_NAMEDNODE_USB3_1.NodeFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, CacheCoherency) == 0x14, "_NAMEDNODE_USB3_1.CacheCoherency");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, AllocationHints) == 0x18, "_NAMEDNODE_USB3_1.AllocationHints");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, Reserved1) == 0x19, "_NAMEDNODE_USB3_1.Reserved1");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, MemAccessFlags) == 0x1b, "_NAMEDNODE_USB3_1.MemAccessFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, DeviceMemAddressSize) == 0x1c, "_NAMEDNODE_USB3_1.DeviceMemAddressSize");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, DevObjectName) == 0x1d, "_NAMEDNODE_USB3_1.DevObjectName");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_USB3_1, SIDMappings) == 0x3d, "_NAMEDNODE_USB3_1.SIDMappings");

typedef struct _NAMEDNODE_USB3_1 NAMEDNODE_USB3_1;

struct _NAMEDNODE_MDP {
  uint8         Type;
  uint16        Length;
  uint8         Revision;
  uint32        Reserved;
  uint32        NumberofMappings;
  uint32        MappingsOffset;
  uint32        NodeFlags;
  uint32        CacheCoherency;
  uint8         AllocationHints;
  uint16        Reserved1;
  uint8         MemAccessFlags;
  uint8         DeviceMemAddressSize;
  uint8         DevObjectName[32];
  SIDMAPPING    SIDMappings[8];
} __attribute__ ((packed, aligned (1)));

_Static_assert (sizeof (struct _NAMEDNODE_MDP) == 0xdd, "_NAMEDNODE_MDP");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, Type) == 0x0, "_NAMEDNODE_MDP.Type");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, Length) == 0x1, "_NAMEDNODE_MDP.Length");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, Revision) == 0x3, "_NAMEDNODE_MDP.Revision");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, Reserved) == 0x4, "_NAMEDNODE_MDP.Reserved");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, NumberofMappings) == 0x8, "_NAMEDNODE_MDP.NumberofMappings");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, MappingsOffset) == 0xc, "_NAMEDNODE_MDP.MappingsOffset");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, NodeFlags) == 0x10, "_NAMEDNODE_MDP.NodeFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, CacheCoherency) == 0x14, "_NAMEDNODE_MDP.CacheCoherency");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, AllocationHints) == 0x18, "_NAMEDNODE_MDP.AllocationHints");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, Reserved1) == 0x19, "_NAMEDNODE_MDP.Reserved1");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, MemAccessFlags) == 0x1b, "_NAMEDNODE_MDP.MemAccessFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, DeviceMemAddressSize) == 0x1c, "_NAMEDNODE_MDP.DeviceMemAddressSize");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, DevObjectName) == 0x1d, "_NAMEDNODE_MDP.DevObjectName");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_MDP, SIDMappings) == 0x3d, "_NAMEDNODE_MDP.SIDMappings");

typedef struct _NAMEDNODE_MDP NAMEDNODE_MDP;

struct _NAMEDNODE_QGP0 {
  uint8         Type;
  uint16        Length;
  uint8         Revision;
  uint32        Reserved;
  uint32        NumberofMappings;
  uint32        MappingsOffset;
  uint32        NodeFlags;
  uint32        CacheCoherency;
  uint8         AllocationHints;
  uint16        Reserved1;
  uint8         MemAccessFlags;
  uint8         DeviceMemAddressSize;
  uint8         DevObjectName[32];
  SIDMAPPING    SIDMappings[2];
} __attribute__ ((packed, aligned (1)));

_Static_assert (sizeof (struct _NAMEDNODE_QGP0) == 0x65, "_NAMEDNODE_QGP0");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, Type) == 0x0, "_NAMEDNODE_QGP0.Type");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, Length) == 0x1, "_NAMEDNODE_QGP0.Length");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, Revision) == 0x3, "_NAMEDNODE_QGP0.Revision");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, Reserved) == 0x4, "_NAMEDNODE_QGP0.Reserved");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, NumberofMappings) == 0x8, "_NAMEDNODE_QGP0.NumberofMappings");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, MappingsOffset) == 0xc, "_NAMEDNODE_QGP0.MappingsOffset");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, NodeFlags) == 0x10, "_NAMEDNODE_QGP0.NodeFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, CacheCoherency) == 0x14, "_NAMEDNODE_QGP0.CacheCoherency");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, AllocationHints) == 0x18, "_NAMEDNODE_QGP0.AllocationHints");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, Reserved1) == 0x19, "_NAMEDNODE_QGP0.Reserved1");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, MemAccessFlags) == 0x1b, "_NAMEDNODE_QGP0.MemAccessFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, DeviceMemAddressSize) == 0x1c, "_NAMEDNODE_QGP0.DeviceMemAddressSize");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, DevObjectName) == 0x1d, "_NAMEDNODE_QGP0.DevObjectName");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP0, SIDMappings) == 0x3d, "_NAMEDNODE_QGP0.SIDMappings");

typedef struct _NAMEDNODE_QGP0 NAMEDNODE_QGP0;

struct _NAMEDNODE_QGP1 {
  uint8         Type;
  uint16        Length;
  uint8         Revision;
  uint32        Reserved;
  uint32        NumberofMappings;
  uint32        MappingsOffset;
  uint32        NodeFlags;
  uint32        CacheCoherency;
  uint8         AllocationHints;
  uint16        Reserved1;
  uint8         MemAccessFlags;
  uint8         DeviceMemAddressSize;
  uint8         DevObjectName[32];
  SIDMAPPING    SIDMappings[2];
} __attribute__ ((packed, aligned (1)));

_Static_assert (sizeof (struct _NAMEDNODE_QGP1) == 0x65, "_NAMEDNODE_QGP1");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, Type) == 0x0, "_NAMEDNODE_QGP1.Type");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, Length) == 0x1, "_NAMEDNODE_QGP1.Length");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, Revision) == 0x3, "_NAMEDNODE_QGP1.Revision");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, Reserved) == 0x4, "_NAMEDNODE_QGP1.Reserved");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, NumberofMappings) == 0x8, "_NAMEDNODE_QGP1.NumberofMappings");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, MappingsOffset) == 0xc, "_NAMEDNODE_QGP1.MappingsOffset");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, NodeFlags) == 0x10, "_NAMEDNODE_QGP1.NodeFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, CacheCoherency) == 0x14, "_NAMEDNODE_QGP1.CacheCoherency");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, AllocationHints) == 0x18, "_NAMEDNODE_QGP1.AllocationHints");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, Reserved1) == 0x19, "_NAMEDNODE_QGP1.Reserved1");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, MemAccessFlags) == 0x1b, "_NAMEDNODE_QGP1.MemAccessFlags");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, DeviceMemAddressSize) == 0x1c, "_NAMEDNODE_QGP1.DeviceMemAddressSize");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, DevObjectName) == 0x1d, "_NAMEDNODE_QGP1.DevObjectName");

_Static_assert (__builtin_offsetof (struct _NAMEDNODE_QGP1, SIDMappings) == 0x3d, "_NAMEDNODE_QGP1.SIDMappings");

typedef struct _NAMEDNODE_QGP1 NAMEDNODE_QGP1;

struct _IORT {
  uint32                  Signature;
  uint32                  Length;
  uint8                   Revision;
  uint8                   Checksum;
  uint8                   OEMID[6];
  uint64                  OEMTableID;
  uint32                  OEMRevision;
  uint32                  CreatorID;
  uint32                  CreatorRevision;
  uint32                  NumberofIORTNodes;
  uint32                  IORTNodesOffset;
  uint32                  Reserved;
  SMMUV2NODE_SMMU_APPS    SMMUV2Nodes_smmu_apps;
  NAMEDNODE_SDC2          NamedNodes_sdc2;
  NAMEDNODE_SDC4          NamedNodes_sdc4;
  NAMEDNODE_UFS           NamedNodes_ufs;
  NAMEDNODE_PCI0          NamedNodes_pci0;
  NAMEDNODE_PCI1          NamedNodes_pci1;
  NAMEDNODE_USB3_0        NamedNodes_usb3_0;
  NAMEDNODE_USB3_1        NamedNodes_usb3_1;
  NAMEDNODE_MDP           NamedNodes_mdp;
  NAMEDNODE_QGP0          NamedNodes_qgp0;
  NAMEDNODE_QGP1          NamedNodes_qgp1;
} __attribute__ ((packed, aligned (1)));

_Static_assert (sizeof (struct _IORT) == 0x8de, "_IORT");

_Static_assert (__builtin_offsetof (struct _IORT, Signature) == 0x0, "_IORT.Signature");

_Static_assert (__builtin_offsetof (struct _IORT, Length) == 0x4, "_IORT.Length");

_Static_assert (__builtin_offsetof (struct _IORT, Revision) == 0x8, "_IORT.Revision");

_Static_assert (__builtin_offsetof (struct _IORT, Checksum) == 0x9, "_IORT.Checksum");

_Static_assert (__builtin_offsetof (struct _IORT, OEMID) == 0xa, "_IORT.OEMID");

_Static_assert (__builtin_offsetof (struct _IORT, OEMTableID) == 0x10, "_IORT.OEMTableID");

_Static_assert (__builtin_offsetof (struct _IORT, OEMRevision) == 0x18, "_IORT.OEMRevision");

_Static_assert (__builtin_offsetof (struct _IORT, CreatorID) == 0x1c, "_IORT.CreatorID");

_Static_assert (__builtin_offsetof (struct _IORT, CreatorRevision) == 0x20, "_IORT.CreatorRevision");

_Static_assert (__builtin_offsetof (struct _IORT, NumberofIORTNodes) == 0x24, "_IORT.NumberofIORTNodes");

_Static_assert (__builtin_offsetof (struct _IORT, IORTNodesOffset) == 0x28, "_IORT.IORTNodesOffset");

_Static_assert (__builtin_offsetof (struct _IORT, Reserved) == 0x2c, "_IORT.Reserved");

_Static_assert (__builtin_offsetof (struct _IORT, SMMUV2Nodes_smmu_apps) == 0x30, "_IORT.SMMUV2Nodes_smmu_apps");

_Static_assert (__builtin_offsetof (struct _IORT, NamedNodes_sdc2) == 0x4d8, "_IORT.NamedNodes_sdc2");

_Static_assert (__builtin_offsetof (struct _IORT, NamedNodes_sdc4) == 0x529, "_IORT.NamedNodes_sdc4");

_Static_assert (__builtin_offsetof (struct _IORT, NamedNodes_ufs) == 0x57a, "_IORT.NamedNodes_ufs");

_Static_assert (__builtin_offsetof (struct _IORT, NamedNodes_pci0) == 0x5f3, "_IORT.NamedNodes_pci0");

_Static_assert (__builtin_offsetof (struct _IORT, NamedNodes_pci1) == 0x644, "_IORT.NamedNodes_pci1");

_Static_assert (__builtin_offsetof (struct _IORT, NamedNodes_usb3_0) == 0x695, "_IORT.NamedNodes_usb3_0");

_Static_assert (__builtin_offsetof (struct _IORT, NamedNodes_usb3_1) == 0x6e6, "_IORT.NamedNodes_usb3_1");

_Static_assert (__builtin_offsetof (struct _IORT, NamedNodes_mdp) == 0x737, "_IORT.NamedNodes_mdp");

_Static_assert (__builtin_offsetof (struct _IORT, NamedNodes_qgp0) == 0x814, "_IORT.NamedNodes_qgp0");

_Static_assert (__builtin_offsetof (struct _IORT, NamedNodes_qgp1) == 0x879, "_IORT.NamedNodes_qgp1");

enum err_ret_s {
  hyp_smc_ac_success            = 0,
  hyp_smc_ac_marker             = 268435456,
  hyp_smc_ac_failure            = 268435457,
  hyp_smc_ac_IPAinfonull        = 268435458,
  hyp_smc_ac_IPASinfonull       = 268435459,
  hyp_smc_ac_IPAzerosz          = 268435460,
  hyp_smc_ac_IPAsz_na           = 268435461,
  hyp_smc_ac_IPAsz_ovf          = 268435462,
  hyp_smc_ac_IPAS_malloc        = 268435463,
  hyp_smc_ac_IPAvmm_fail        = 268435464,
  hyp_smc_ac_IPAvmu_fail        = 268435465,
  hyp_smc_ac_vmnull             = 268435466,
  hyp_smc_ac_vm_zerosz          = 268435467,
  hyp_smc_ac_vmSnull            = 268435468,
  hyp_smc_ac_vm_smlsz           = 268435469,
  hyp_smc_ac_vm_ovf             = 268435470,
  hyp_smc_ac_vmSmalloc          = 268435471,
  hyp_smc_ac_vm_vmm             = 268435472,
  hyp_smc_ac_vm_vmu             = 268435473,
  hyp_smc_ac_map_malfail        = 268435474,
  hyp_smc_ac_dstvm_malfail      = 268435475,
  hyp_smc_ac_validation_fail    = 268435476,
  hyp_smc_ac_dstvmSize_fail     = 268435477,
  hyp_smc_ac_srcvmSize_fail     = 268435478,
  hyp_smc_ac_tz_vm_not_allowed  = 268435479,
  hyp_smc_ac_prevalidation_fail = 268435480,
  hyp_smc_ac_max                = 268435481,
  hyp_smc_ac_invalid            = 2147483647,
};

enum __anon_262b1 {
  AC_COMPLETE    = 0,
  AC_ABSENT      = 1,
  AC_PARTIAL     = 2,
  AC_STATUS_LAST = 3,
  AC_STATUS_MAX  = 2147483647,
};

enum cpz_hyp_err_s {
  CPZ_HYP_SUCCESS                     = 0,
  CPZ_HYP_VMLIST_SIZE_ERR             = 1,
  CPZ_HYP_VMLIST_PTR_ERR              = 2,
  CPZ_HYP_VMLIST_ENUM_ERR1            = 3,
  CPZ_HYP_VMLIST_ENUM_ERR2            = 4,
  CPZ_HYP_VMLIST_ENUM_ERR3            = 5,
  CPZ_HYP_IPALIST_PTR_ERR             = 6,
  CPZ_HYP_IPA_ADDRLIST_PTR_ERR        = 7,
  CPZ_HYP_IPA_ADDRSIZELIST_PTR_ERR    = 8,
  CPZ_HYP_IPA_LISTSIZE_ERR            = 9,
  CPZ_HYP_IPA_LISTSIZEZERO_ERR        = 10,
  CPZ_HYP_IPA_ADDRUNALIGNED_ERR       = 11,
  CPZ_HYP_IPA_ADDRSIZEUNALIGNED_ERR   = 12,
  CPZ_HYP_IPA_ADDZEROSIZE_ERR         = 13,
  CPZ_HYP_AC_MAP_ERR                  = 14,
  CPZ_HYP_SMC_TZ1_FAIL                = 15,
  CPZ_HYP_SMC_RSP_TZ1_FAIL            = 16,
  CPZ_HYP_SMC_TZ2_FAIL                = 17,
  CPZ_HYP_SMC_RSP_TZ2_FAIL            = 18,
  CPZ_HYP_MAP_ATTR_DPTR_NULL          = 19,
  CPZ_HYP_VMLIST_PERM_ERR             = 20,
  CPZ_HYP_AC_DSTLIST_DPTR_NULL        = 21,
  CPZ_HYP_VMLIST_ENUM_ERR4            = 22,
  CPZ_HYP_VMLIST_ENUM_ERR5            = 23,
  CPZ_HYP_VMLIST_PERM_ENUM_ERR1       = 24,
  CPZ_HYP_VMLIST_PERM_ENUM_ERR2       = 25,
  CPZ_HYP_VMLIST_PERM_ENUM_ERR3       = 26,
  CPZ_HYP_SECDISP_ASSIGN_NOT_ALLOWED  = 40,
  CPZ_HYP_SECDISP_MULT_DST_VM_ERR     = 41,
  CPZ_HYP_SECDISP_NON_CONTIG_BUFF_ERR = 42,
  CPZ_HYP_SECDISP_UNEXPECTED_ERR      = 43,
  CPZ_HYP_SECDISP_SMMU_RECONFIG_ERR   = 44,
  CPZ_HYP_SECDISP_TZ_STOP_NOT_ALLOWED = 45,
  CPZ_HYP_SMC_TZ3_FAIL                = 46,
  CPZ_HYP_SMC_RSP_TZ3_FAIL            = 47,
  CPZ_HYP_SMC_TZ4_FAIL                = 48,
  CPZ_HYP_SMC_RSP_TZ4_FAIL            = 49,
  CPZ_HYP_ERROR                       = 50,
  CPZ_HYP_MAX_ERR                     = 2147483647,
};

typedef struct __anon_ACDestinationInfo ACDestinationInfo;

struct _ACRulesInfo {
  uint32               uRuleIndex;
  uint64               uSourceMask;
  bool32               bClear;
  bool32               bAllowExternalCalls;
  bool32               bClearOnlyOnSecureDevice;
  ACDestinationInfo    *pDestinationVmAndPerm;
  uint32               uNumDestinations;
};

_Static_assert (sizeof (struct _ACRulesInfo) == 0x30, "_ACRulesInfo");

_Static_assert (__builtin_offsetof (struct _ACRulesInfo, uRuleIndex) == 0x0, "_ACRulesInfo.uRuleIndex");

_Static_assert (__builtin_offsetof (struct _ACRulesInfo, uSourceMask) == 0x8, "_ACRulesInfo.uSourceMask");

_Static_assert (__builtin_offsetof (struct _ACRulesInfo, bClear) == 0x10, "_ACRulesInfo.bClear");

_Static_assert (__builtin_offsetof (struct _ACRulesInfo, bAllowExternalCalls) == 0x14, "_ACRulesInfo.bAllowExternalCalls");

_Static_assert (__builtin_offsetof (struct _ACRulesInfo, bClearOnlyOnSecureDevice) == 0x18, "_ACRulesInfo.bClearOnlyOnSecureDevice");

_Static_assert (__builtin_offsetof (struct _ACRulesInfo, pDestinationVmAndPerm) == 0x20, "_ACRulesInfo.pDestinationVmAndPerm");

_Static_assert (__builtin_offsetof (struct _ACRulesInfo, uNumDestinations) == 0x28, "_ACRulesInfo.uNumDestinations");

struct __anon_ACDestinationInfo {
  ACVirtualMachineId    eDestinationVm;
  uint8                 uPermission;
};

_Static_assert (sizeof (struct __anon_ACDestinationInfo) == 0x8, "__anon_ACDestinationInfo");

_Static_assert (__builtin_offsetof (struct __anon_ACDestinationInfo, eDestinationVm) == 0x0, "__anon_ACDestinationInfo.eDestinationVm");

_Static_assert (__builtin_offsetof (struct __anon_ACDestinationInfo, uPermission) == 0x4, "__anon_ACDestinationInfo.uPermission");

#if QHYP_SDM855
struct PILMemProtector_s {
  int          (*protect)(
    struct PILMemProtector_s *,
    uintptr_t,
    size_t
    );
  uintptr_t    start;
  uintptr_t    end;
};

_Static_assert (sizeof (struct PILMemProtector_s) == 0x18, "PILMemProtector_s");

_Static_assert (__builtin_offsetof (struct PILMemProtector_s, protect) == 0x0, "PILMemProtector_s.protect");

_Static_assert (__builtin_offsetof (struct PILMemProtector_s, start) == 0x8, "PILMemProtector_s.start");

_Static_assert (__builtin_offsetof (struct PILMemProtector_s, end) == 0x10, "PILMemProtector_s.end");
#else
struct PILMemProtector_s {
  int          (*protect)(
    struct PILMemProtector_s *,
    uintptr_t,
    size_t,
    uintptr_t *
    );
  uintptr_t    start_va;
  uintptr_t    start;
  uintptr_t    end;
};

_Static_assert (sizeof (struct PILMemProtector_s) == 0x20, "PILMemProtector_s");

_Static_assert (__builtin_offsetof (struct PILMemProtector_s, protect) == 0x0, "PILMemProtector_s.protect");

_Static_assert (__builtin_offsetof (struct PILMemProtector_s, start_va) == 0x8, "PILMemProtector_s.start_va");

_Static_assert (__builtin_offsetof (struct PILMemProtector_s, start) == 0x10, "PILMemProtector_s.start");

_Static_assert (__builtin_offsetof (struct PILMemProtector_s, end) == 0x18, "PILMemProtector_s.end");
#endif

typedef struct PILMemProtector_s PILMemProtector;

struct __anon_PILSourceNS {
  ElfSource          elfSource;
  const void         *ptr;
  PILMemProtector    mdt_protect;
};

#if QHYP_SDM855
_Static_assert (sizeof (struct __anon_PILSourceNS) == 0x30, "__anon_PILSourceNS");
#else
_Static_assert (sizeof (struct __anon_PILSourceNS) == 0x38, "__anon_PILSourceNS");
#endif

_Static_assert (__builtin_offsetof (struct __anon_PILSourceNS, elfSource) == 0x0, "__anon_PILSourceNS.elfSource");

_Static_assert (__builtin_offsetof (struct __anon_PILSourceNS, ptr) == 0x10, "__anon_PILSourceNS.ptr");

_Static_assert (__builtin_offsetof (struct __anon_PILSourceNS, mdt_protect) == 0x18, "__anon_PILSourceNS.mdt_protect");

struct __anon_spinlock_t {
  volatile uintptr_t    lock;
  uint8_t               filler[120];
};

_Static_assert (sizeof (struct __anon_spinlock_t) == 0x80, "__anon_spinlock_t");

_Static_assert (__builtin_offsetof (struct __anon_spinlock_t, lock) == 0x0, "__anon_spinlock_t.lock");

_Static_assert (__builtin_offsetof (struct __anon_spinlock_t, filler) == 0x8, "__anon_spinlock_t.filler");

enum cpu_exp_pend_state_s {
  CPU_EXP_PEND_FIQ_BIT = 64,
  CPU_EXP_PEND_IRQ_BIT = 128,
  CPU_EXP_PEND_EA_BIT  = 256,
};

enum int_type_bmsk_s {
  INT_SEC_IRQ       = 1,
  INT_MON_IRQ       = 2,
  INT_NSEC_IRQ      = 4,
  INT_EXT_ABORT_EXP = 8,
  INT_TYPE_MAX      = -1,
};

enum cpu_exp_bit_mask_s {
  CPU_EXP_FIQ_BIT = 64,
  CPU_EXP_IRQ_BIT = 128,
  CPU_EXP_EA_BIT  = 256,
  CPU_EXP_DBG_BIT = 512,
};

struct __anon_BBuf {
  char      *ptr;
  size_t    len;
  size_t    align;
};

_Static_assert (sizeof (struct __anon_BBuf) == 0x18, "__anon_BBuf");

_Static_assert (__builtin_offsetof (struct __anon_BBuf, ptr) == 0x0, "__anon_BBuf.ptr");

_Static_assert (__builtin_offsetof (struct __anon_BBuf, len) == 0x8, "__anon_BBuf.len");

_Static_assert (__builtin_offsetof (struct __anon_BBuf, align) == 0x10, "__anon_BBuf.align");

typedef struct DALClientCtxt DALClientCtxt;

struct DALInterface {
  uint32           dwDalHandleId;
  void             *pVtbl;
  DALClientCtxt    *pclientCtxt;
};

_Static_assert (sizeof (struct DALInterface) == 0x18, "DALInterface");

_Static_assert (__builtin_offsetof (struct DALInterface, dwDalHandleId) == 0x0, "DALInterface.dwDalHandleId");

_Static_assert (__builtin_offsetof (struct DALInterface, pVtbl) == 0x8, "DALInterface.pVtbl");

_Static_assert (__builtin_offsetof (struct DALInterface, pclientCtxt) == 0x10, "DALInterface.pclientCtxt");

typedef struct DALDevCtxt DALDevCtxt;

struct DALClientCtxt {
  uint32        dwRefs;
  uint32        dwAccessMode;
  void          *pPortCtxt;
  DALDevCtxt    *pDALDevCtxt;
};

_Static_assert (sizeof (struct DALClientCtxt) == 0x18, "DALClientCtxt");

_Static_assert (__builtin_offsetof (struct DALClientCtxt, dwRefs) == 0x0, "DALClientCtxt.dwRefs");

_Static_assert (__builtin_offsetof (struct DALClientCtxt, dwAccessMode) == 0x4, "DALClientCtxt.dwAccessMode");

_Static_assert (__builtin_offsetof (struct DALClientCtxt, pPortCtxt) == 0x8, "DALClientCtxt.pPortCtxt");

_Static_assert (__builtin_offsetof (struct DALClientCtxt, pDALDevCtxt) == 0x10, "DALClientCtxt.pDALDevCtxt");

typedef struct DALDrvCtxt DALDrvCtxt;

typedef unsigned long long DevCfgMemAddr;

typedef void *DALSYSWorkLoopHandle;

struct DALDevCtxt {
  uint32                  dwRefs;
  DALDEVICEID             DevId;
  uint32                  dwDevCtxtRefIdx;
  DALDrvCtxt              *pDALDrvCtxt;
  DevCfgMemAddr           hProp[2];
  DalDeviceHandle         *hDALSystem;
  DalDeviceHandle         *hDALTimer;
  DalDeviceHandle         *hDALInterrupt;
  uint32                  *pSystemTbl;
  DALSYSWorkLoopHandle    *pDefaultWorkLoop;
  const char              *strDeviceName;
  uint32                  reserve[10];
};

_Static_assert (sizeof (struct DALDevCtxt) == 0x80, "DALDevCtxt");

_Static_assert (__builtin_offsetof (struct DALDevCtxt, dwRefs) == 0x0, "DALDevCtxt.dwRefs");

_Static_assert (__builtin_offsetof (struct DALDevCtxt, DevId) == 0x4, "DALDevCtxt.DevId");

_Static_assert (__builtin_offsetof (struct DALDevCtxt, dwDevCtxtRefIdx) == 0x8, "DALDevCtxt.dwDevCtxtRefIdx");

_Static_assert (__builtin_offsetof (struct DALDevCtxt, pDALDrvCtxt) == 0x10, "DALDevCtxt.pDALDrvCtxt");

_Static_assert (__builtin_offsetof (struct DALDevCtxt, hProp) == 0x18, "DALDevCtxt.hProp");

_Static_assert (__builtin_offsetof (struct DALDevCtxt, hDALSystem) == 0x28, "DALDevCtxt.hDALSystem");

_Static_assert (__builtin_offsetof (struct DALDevCtxt, hDALTimer) == 0x30, "DALDevCtxt.hDALTimer");

_Static_assert (__builtin_offsetof (struct DALDevCtxt, hDALInterrupt) == 0x38, "DALDevCtxt.hDALInterrupt");

_Static_assert (__builtin_offsetof (struct DALDevCtxt, pSystemTbl) == 0x40, "DALDevCtxt.pSystemTbl");

_Static_assert (__builtin_offsetof (struct DALDevCtxt, pDefaultWorkLoop) == 0x48, "DALDevCtxt.pDefaultWorkLoop");

_Static_assert (__builtin_offsetof (struct DALDevCtxt, strDeviceName) == 0x50, "DALDevCtxt.strDeviceName");

_Static_assert (__builtin_offsetof (struct DALDevCtxt, reserve) == 0x58, "DALDevCtxt.reserve");

struct DALDrvVtbl {
  int    (*DAL_DriverInit)(
    DALDrvCtxt *
    );
  int    (*DAL_DriverDeInit)(
    DALDrvCtxt *
    );
};

_Static_assert (sizeof (struct DALDrvVtbl) == 0x10, "DALDrvVtbl");

_Static_assert (__builtin_offsetof (struct DALDrvVtbl, DAL_DriverInit) == 0x0, "DALDrvVtbl.DAL_DriverInit");

_Static_assert (__builtin_offsetof (struct DALDrvVtbl, DAL_DriverDeInit) == 0x8, "DALDrvVtbl.DAL_DriverDeInit");

typedef struct DALDrvVtbl DALDrvVtbl;

struct DALDrvCtxt {
  DALDrvVtbl    DALDrvVtbl;
  uint32        dwNumDev;
  uint32        dwSizeDevCtxt;
  uint32        bInit;
  uint32        dwRefs;
  DALDevCtxt    DALDevCtxt[1];
};

_Static_assert (sizeof (struct DALDrvCtxt) == 0xa0, "DALDrvCtxt");

_Static_assert (__builtin_offsetof (struct DALDrvCtxt, DALDrvVtbl) == 0x0, "DALDrvCtxt.DALDrvVtbl");

_Static_assert (__builtin_offsetof (struct DALDrvCtxt, dwNumDev) == 0x10, "DALDrvCtxt.dwNumDev");

_Static_assert (__builtin_offsetof (struct DALDrvCtxt, dwSizeDevCtxt) == 0x14, "DALDrvCtxt.dwSizeDevCtxt");

_Static_assert (__builtin_offsetof (struct DALDrvCtxt, bInit) == 0x18, "DALDrvCtxt.bInit");

_Static_assert (__builtin_offsetof (struct DALDrvCtxt, dwRefs) == 0x1c, "DALDrvCtxt.dwRefs");

_Static_assert (__builtin_offsetof (struct DALDrvCtxt, DALDevCtxt) == 0x20, "DALDrvCtxt.DALDevCtxt");

struct DALPropsDir {
  uint32    dwLen;
  uint32    dwPropsNameSectionOffset;
  uint32    dwPropsStringSectionOffset;
  uint32    dwPropsByteSectionOffset;
  uint32    dwPropsUint32SectionOffset;
  uint32    dwNumDevices;
  uint32    dwPropsDeviceOffset[1][2];
};

_Static_assert (sizeof (struct DALPropsDir) == 0x20, "DALPropsDir");

_Static_assert (__builtin_offsetof (struct DALPropsDir, dwLen) == 0x0, "DALPropsDir.dwLen");

_Static_assert (__builtin_offsetof (struct DALPropsDir, dwPropsNameSectionOffset) == 0x4, "DALPropsDir.dwPropsNameSectionOffset");

_Static_assert (__builtin_offsetof (struct DALPropsDir, dwPropsStringSectionOffset) == 0x8, "DALPropsDir.dwPropsStringSectionOffset");

_Static_assert (__builtin_offsetof (struct DALPropsDir, dwPropsByteSectionOffset) == 0xc, "DALPropsDir.dwPropsByteSectionOffset");

_Static_assert (__builtin_offsetof (struct DALPropsDir, dwPropsUint32SectionOffset) == 0x10, "DALPropsDir.dwPropsUint32SectionOffset");

_Static_assert (__builtin_offsetof (struct DALPropsDir, dwNumDevices) == 0x14, "DALPropsDir.dwNumDevices");

_Static_assert (__builtin_offsetof (struct DALPropsDir, dwPropsDeviceOffset) == 0x18, "DALPropsDir.dwPropsDeviceOffset");

union __anon_2e7a1 {
  byte          *pbVal;
  char          *pszVal;
  uint32        dwVal;
  uint32        *pdwVal;
  const void    *pStruct;
};

_Static_assert (sizeof (union __anon_2e7a1) == 0x8, "__anon_2e7a1");

struct __anon_DEVCFG_PLATFORM_INFO {
  uint16    hw_version;
  uint16    soc_number;
};

_Static_assert (sizeof (struct __anon_DEVCFG_PLATFORM_INFO) == 0x4, "__anon_DEVCFG_PLATFORM_INFO");

_Static_assert (__builtin_offsetof (struct __anon_DEVCFG_PLATFORM_INFO, hw_version) == 0x0, "__anon_DEVCFG_PLATFORM_INFO.hw_version");

_Static_assert (__builtin_offsetof (struct __anon_DEVCFG_PLATFORM_INFO, soc_number) == 0x2, "__anon_DEVCFG_PLATFORM_INFO.soc_number");

enum __anon_SMMUResult_t {
  SMMU_ERR_OK                              = 0,
  SMMU_ERR_HAL_SUCCESS                     = 0,
  SMMU_ERR_GENERIC_ERROR                   = 1,
  SMMU_ERR_INVALID_PARAM                   = 2,
  SMMU_ERR_NULL_POINTER                    = 3,
  SMMU_ERR_OUT_OF_RANGE                    = 4,
  SMMU_ERR_VMID_NOT_FOUND                  = 5,
  SMMU_ERR_VMID_NOT_INIT                   = 6,
  SMMU_ERR_INIT_PT_FAILED                  = 7,
  SMMU_ERR_REGISTER_MMU_FAILED             = 8,
  SMMU_ERR_GET_PT_ATTR_FAILED              = 9,
  SMMU_ERR_INVALID_CACHE_ATTR              = 10,
  SMMU_ERR_MAP_FAILED                      = 11,
  SMMU_ERR_UNMAP_FAILED                    = 12,
  SMMU_ERR_INIT_CLOCK_FAILED               = 13,
  SMMU_ERR_ENABLE_CLOCK_FAILED             = 14,
  SMMU_ERR_DISABLE_CLOCK_FAILED            = 15,
  SMMU_ERR_PAGETABLE_NOT_INIT              = 16,
  SMMU_ERR_MALLOC_FAILED                   = 17,
  SMMU_ERR_GET_DAL_PROP_HANDLE_FAILED      = 18,
  SMMU_ERR_UNSUPPORTED_INSTANCE_FOR_TARGET = 19,
  SMMU_ERR_RESULT_SIZE                     = 2147483647,
};

struct __anon_2fade {
  unsigned int    NUMCB       : 8;
  unsigned int    NUMSSDNDXB  : 4;
  unsigned int    SSDTP       : 2;
  unsigned int    reserved    : 1;
  unsigned int    SMCD        : 1;
  unsigned int    NUMS2CB     : 8;
  unsigned int    reserved2   : 4;
  unsigned int    NUMPAGENDXB : 3;
  unsigned int    PAGESIZE    : 1;
};

_Static_assert (sizeof (struct __anon_2fade) == 0x4, "__anon_2fade");

struct __anon_34de3 {
  unsigned int    M            : 1;
  unsigned int    TRE          : 1;
  unsigned int    AFE          : 1;
  unsigned int    AFFD         : 1;
  unsigned int    E            : 1;
  unsigned int    CFRE         : 1;
  unsigned int    CFIE         : 1;
  unsigned int    CFCFG        : 1;
  unsigned int    HUPCF        : 1;
  unsigned int    WXN          : 1;
  unsigned int    UWXN         : 1;
  unsigned int    reserved     : 1;
  unsigned int    ASIDPNE      : 1;
  unsigned int    reserved2    : 1;
  unsigned int    TRANSIENTCFG : 2;
  unsigned int    MEMATTR      : 4;
  unsigned int    MTCFG        : 1;
  unsigned int    reserved3    : 1;
  unsigned int    SHCFG        : 2;
  unsigned int    RACFG        : 2;
  unsigned int    WACFG        : 2;
  unsigned int    NSCFG        : 2;
  unsigned int    reserved4    : 2;
};

_Static_assert (sizeof (struct __anon_34de3) == 0x4, "__anon_34de3");

struct __anon_34f66 {
  unsigned int    M         : 1;
  unsigned int    TRE       : 1;
  unsigned int    AFE       : 1;
  unsigned int    AFFD      : 1;
  unsigned int    E         : 1;
  unsigned int    CFRE      : 1;
  unsigned int    CFIE      : 1;
  unsigned int    CFCFG     : 1;
  unsigned int    HUPCF     : 1;
  unsigned int    reserved1 : 4;
  unsigned int    PTW       : 1;
  unsigned int    BSU       : 2;
  unsigned int    MEMATTR   : 4;
  unsigned int    reserved2 : 1;
  unsigned int    FB        : 1;
  unsigned int    SHCFG     : 2;
  unsigned int    RACFG     : 2;
  unsigned int    WACFG     : 2;
  unsigned int    reserved3 : 4;
};

_Static_assert (sizeof (struct __anon_34f66) == 0x4, "__anon_34f66");

union __anon_34dd1 {
  struct __anon_34de3    s1;
  struct __anon_34f66    s2;
};

_Static_assert (sizeof (union __anon_34dd1) == 0x4, "__anon_34dd1");

struct __anon_34dbf {
  union __anon_34dd1    translation_stage;
};

_Static_assert (sizeof (struct __anon_34dbf) == 0x4, "__anon_34dbf");

_Static_assert (__builtin_offsetof (struct __anon_34dbf, translation_stage) == 0x0, "__anon_34dbf.translation_stage");

union SMMU_HAL_CBn_SCTLR_t {
  struct __anon_34dbf    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_CBn_SCTLR_t) == 0x4, "SMMU_HAL_CBn_SCTLR_t");

struct __anon_350f7 {
  unsigned int    VMID    : 8;
  unsigned int    BPSHCFG : 2;
  unsigned int    HYPC    : 1;
  unsigned int    FB      : 1;
  unsigned int    MEMATTR : 4;
  unsigned int    TYPE    : 2;
  unsigned int    BSU     : 2;
  unsigned int    RACFG   : 2;
  unsigned int    WACFG   : 2;
  unsigned int    IRPTNDX : 8;
};

_Static_assert (sizeof (struct __anon_350f7) == 0x4, "__anon_350f7");

struct __anon_351aa {
  unsigned int    VMID      : 8;
  unsigned int    reserved1 : 8;
  unsigned int    TYPE      : 2;
  unsigned int    SBZ       : 2;
  unsigned int    reserved2 : 4;
  unsigned int    IRPTNDX   : 8;
};

_Static_assert (sizeof (struct __anon_351aa) == 0x4, "__anon_351aa");

struct __anon_3521d {
  unsigned int    VMID      : 8;
  unsigned int    CBNDX     : 8;
  unsigned int    TYPE      : 2;
  unsigned int    SBZ       : 2;
  unsigned int    reserved2 : 4;
  unsigned int    IRPTNDX   : 8;
};

_Static_assert (sizeof (struct __anon_3521d) == 0x4, "__anon_3521d");

union __anon_350e5 {
  struct __anon_350f7    type_s1;
  struct __anon_351aa    type_s2;
  struct __anon_3521d    type_s2_nested;
};

_Static_assert (sizeof (union __anon_350e5) == 0x4, "__anon_350e5");

struct __anon_350d3 {
  union __anon_350e5    cbar_type;
};

_Static_assert (sizeof (struct __anon_350d3) == 0x4, "__anon_350d3");

_Static_assert (__builtin_offsetof (struct __anon_350d3, cbar_type) == 0x0, "__anon_350d3.cbar_type");

union SMMU_HAL_CBARn_t {
  struct __anon_350d3    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_CBARn_t) == 0x4, "SMMU_HAL_CBARn_t");

struct __anon_352ba {
  unsigned int    VA64     : 1;
  unsigned int    MONC     : 1;
  unsigned int    reserved : 30;
};

_Static_assert (sizeof (struct __anon_352ba) == 0x4, "__anon_352ba");

union SMMU_HAL_CBA2Rn_t {
  struct __anon_352ba    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_CBA2Rn_t) == 0x4, "SMMU_HAL_CBA2Rn_t");

struct __anon_35325 {
  unsigned int    FIELD        : 8;
  unsigned int    SHCFG        : 2;
  unsigned int    EXIDVALID    : 1;
  unsigned int    MTCFG        : 1;
  unsigned int    MEMATTR      : 4;
  unsigned int    TYPE         : 2;
  unsigned int    NSCFG        : 2;
  unsigned int    RACFG        : 2;
  unsigned int    WACFG        : 2;
  unsigned int    PRIVCFG      : 2;
  unsigned int    INSTCFG      : 2;
  unsigned int    TRANSIENTCFG : 2;
  unsigned int    reserved2    : 2;
};

_Static_assert (sizeof (struct __anon_35325) == 0x4, "__anon_35325");

struct __anon_35430 {
  unsigned int    REQPRIORITY    : 2;
  unsigned int    reserved       : 2;
  unsigned int    REQPRIORITYCFG : 1;
  unsigned int    reserved1      : 23;
  unsigned int    BPRCOSH        : 1;
  unsigned int    BPRCISH        : 1;
  unsigned int    BPRCNSH        : 1;
  unsigned int    reserved2      : 1;
};

_Static_assert (sizeof (struct __anon_35430) == 0x4, "__anon_35430");

union SMMU_HAL_AS2CRn_t {
  struct __anon_35430    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_AS2CRn_t) == 0x4, "SMMU_HAL_AS2CRn_t");

struct __anon_3550a {
  unsigned int    ID       : 15;
  unsigned int    reserved : 1;
  unsigned int    MASK     : 15;
  unsigned int    VALID    : 1;
};

_Static_assert (sizeof (struct __anon_3550a) == 0x4, "__anon_3550a");

struct __anon_3555d {
  unsigned int    ID   : 16;
  unsigned int    MASK : 16;
};

_Static_assert (sizeof (struct __anon_3555d) == 0x4, "__anon_3555d");

union __anon_354f8 {
  struct __anon_3550a    type_exid0;
  struct __anon_3555d    type_exid1;
};

_Static_assert (sizeof (union __anon_354f8) == 0x4, "__anon_354f8");

struct __anon_354e6 {
  union __anon_354f8    smr_type;
};

_Static_assert (sizeof (struct __anon_354e6) == 0x4, "__anon_354e6");

_Static_assert (__builtin_offsetof (struct __anon_354e6, smr_type) == 0x0, "__anon_354e6.smr_type");

struct __anon_355bc {
  unsigned int    NUMSMRG  : 8;
  unsigned int    EXIDS    : 1;
  unsigned int    NUMSIDB  : 4;
  unsigned int    BTM      : 1;
  unsigned int    CTTW     : 1;
  unsigned int    reserved : 1;
  unsigned int    NUMIRPT  : 8;
  unsigned int    PTFS     : 2;
  unsigned int    ATOSNS   : 1;
  unsigned int    SMS      : 1;
  unsigned int    NTS      : 1;
  unsigned int    S2TS     : 1;
  unsigned int    S1TS     : 1;
  unsigned int    SES      : 1;
};

_Static_assert (sizeof (struct __anon_355bc) == 0x4, "__anon_355bc");

struct __anon_356c4 {
  unsigned int    IAS         : 4;
  unsigned int    OAS         : 4;
  unsigned int    UBS         : 4;
  unsigned int    PTFSv8_4kB  : 1;
  unsigned int    PTFSv8_16kB : 1;
  unsigned int    PTFSv8_64kB : 1;
  unsigned int    VMID16S     : 1;
  unsigned int    EXNUMSMRG   : 11;
  unsigned int    E2HS        : 1;
  unsigned int    HADS        : 1;
  unsigned int    COMPINDEXS  : 1;
  unsigned int    DIPANS      : 1;
  unsigned int    reserved    : 1;
};

_Static_assert (sizeof (struct __anon_356c4) == 0x4, "__anon_356c4");

union SMMU_HAL_IDR2_t {
  struct __anon_356c4    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_IDR2_t) == 0x4, "SMMU_HAL_IDR2_t");

struct __anon_357bf {
  unsigned int    CLIENTPD     : 1;
  unsigned int    GFRE         : 1;
  unsigned int    GFIE         : 1;
  unsigned int    EXIDENABLE   : 1;
  unsigned int    GCFGFRE      : 1;
  unsigned int    GCFGFIE      : 1;
  unsigned int    TRANSIENTCFG : 2;
  unsigned int    STALLD       : 1;
  unsigned int    GSE          : 1;
  unsigned int    USFCFG       : 1;
  unsigned int    VMIDPNE      : 1;
  unsigned int    PTM          : 1;
  unsigned int    FB           : 1;
  unsigned int    BSU          : 2;
  unsigned int    MEMATTR      : 4;
  unsigned int    MTCFG        : 1;
  unsigned int    SMCFCFG      : 1;
  unsigned int    SHCFG        : 2;
  unsigned int    RACFG        : 2;
  unsigned int    WACFG        : 2;
  unsigned int    NSCFG        : 2;
  unsigned int    reserved2    : 2;
};

_Static_assert (sizeof (struct __anon_357bf) == 0x4, "__anon_357bf");

union SMMU_HAL_CR0_t {
  struct __anon_357bf    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_CR0_t) == 0x4, "SMMU_HAL_CR0_t");

struct __anon_3595a {
  unsigned int    REQPRIORITY    : 2;
  unsigned int    reserved1      : 2;
  unsigned int    REQPRIORITYCFG : 1;
  unsigned int    G0SCRATCHS     : 4;
  unsigned int    G0SCRATCHNS    : 19;
  unsigned int    BPRCOSH        : 1;
  unsigned int    BPRCISH        : 1;
  unsigned int    BPRCNSH        : 1;
  unsigned int    reserved2      : 1;
};

_Static_assert (sizeof (struct __anon_3595a) == 0x4, "__anon_3595a");

union SMMU_HAL_ACR_t {
  struct __anon_3595a    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_ACR_t) == 0x4, "SMMU_HAL_ACR_t");

struct __anon_35a25 {
  unsigned int    BPVMID   : 8;
  unsigned int    reserved : 24;
};

_Static_assert (sizeof (struct __anon_35a25) == 0x4, "__anon_35a25");

union SMMU_HAL_CR2_t {
  struct __anon_35a25    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_CR2_t) == 0x4, "SMMU_HAL_CR2_t");

struct __anon_35a80 {
  unsigned int    NSNUMCBO   : 8;
  unsigned int    NSNUMSMRGO : 8;
  unsigned int    NSNUMIRPTO : 8;
  unsigned int    GASRAE     : 1;
  unsigned int    GEFRO      : 1;
  unsigned int    SIF        : 1;
  unsigned int    SPMEN      : 1;
  unsigned int    reserved   : 4;
};

_Static_assert (sizeof (struct __anon_35a80) == 0x4, "__anon_35a80");

union SMMU_HAL_SCR1_t {
  struct __anon_35a80    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_SCR1_t) == 0x4, "SMMU_HAL_SCR1_t");

struct SMMU_HAL_GFSR_t {
  unsigned int    raw;
};

_Static_assert (sizeof (struct SMMU_HAL_GFSR_t) == 0x4, "SMMU_HAL_GFSR_t");

_Static_assert (__builtin_offsetof (struct SMMU_HAL_GFSR_t, raw) == 0x0, "SMMU_HAL_GFSR_t.raw");

struct __anon_35b63 {
  unsigned int    reserved  : 1;
  unsigned int    TF        : 1;
  unsigned int    AFF       : 1;
  unsigned int    PF        : 1;
  unsigned int    EF        : 1;
  unsigned int    TLBMCF    : 1;
  unsigned int    TLBLKF    : 1;
  unsigned int    reserved2 : 23;
  unsigned int    SS        : 1;
  unsigned int    MULTI     : 1;
};

_Static_assert (sizeof (struct __anon_35b63) == 0x4, "__anon_35b63");

union SMMU_HAL_CBn_FSR_t {
  struct __anon_35b63    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_CBn_FSR_t) == 0x4, "SMMU_HAL_CBn_FSR_t");

struct __anon_35ca3 {
  unsigned int    T0SZ      : 3;
  unsigned int    SBZ       : 1;
  unsigned int    PD0       : 1;
  unsigned int    PD1       : 1;
  unsigned int    reserved  : 8;
  unsigned int    NSCFG0    : 1;
  unsigned int    reserved2 : 15;
  unsigned int    NSCFG1    : 1;
  unsigned int    EAE       : 1;
};

_Static_assert (sizeof (struct __anon_35ca3) == 0x4, "__anon_35ca3");

struct __anon_35d6a {
  unsigned int    T0SZ      : 3;
  unsigned int    reserved1 : 4;
  unsigned int    EPD0      : 1;
  unsigned int    IRGN0     : 2;
  unsigned int    ORGN0     : 2;
  unsigned int    SH0       : 2;
  unsigned int    NSCFG0    : 1;
  unsigned int    reserved2 : 1;
  unsigned int    T1SZ      : 3;
  unsigned int    reserved3 : 3;
  unsigned int    A1        : 1;
  unsigned int    EPD1      : 1;
  unsigned int    IRGN1     : 2;
  unsigned int    ORGN1     : 2;
  unsigned int    SH1       : 2;
  unsigned int    NSCFG1    : 1;
  unsigned int    EAE       : 1;
};

_Static_assert (sizeof (struct __anon_35d6a) == 0x4, "__anon_35d6a");

struct __anon_35e8d {
  unsigned int    T0SZ      : 4;
  unsigned int    reserved1 : 2;
  unsigned int    SL0       : 2;
  unsigned int    IRGN0     : 2;
  unsigned int    ORGN0     : 2;
  unsigned int    SH0       : 2;
  unsigned int    reserved2 : 17;
  unsigned int    EAE       : 1;
};

_Static_assert (sizeof (struct __anon_35e8d) == 0x4, "__anon_35e8d");

union __anon_35d58 {
  struct __anon_35d6a    s1;
  struct __anon_35e8d    s2;
};

_Static_assert (sizeof (union __anon_35d58) == 0x4, "__anon_35d58");

struct __anon_35d46 {
  union __anon_35d58    translation_stage;
};

_Static_assert (sizeof (struct __anon_35d46) == 0x4, "__anon_35d46");

_Static_assert (__builtin_offsetof (struct __anon_35d46, translation_stage) == 0x0, "__anon_35d46.translation_stage");

union __anon_35c91 {
  struct __anon_35ca3    eae_0;
  struct __anon_35d46    eae_1;
};

_Static_assert (sizeof (union __anon_35c91) == 0x4, "__anon_35c91");

struct __anon_35c7f {
  union __anon_35c91    eae_state;
};

_Static_assert (sizeof (struct __anon_35c7f) == 0x4, "__anon_35c7f");

_Static_assert (__builtin_offsetof (struct __anon_35c7f, eae_state) == 0x0, "__anon_35c7f.eae_state");

struct __anon_35f48 {
  unsigned int    T0SZ     : 6;
  unsigned int    reserved : 1;
  unsigned int    EPD0     : 1;
  unsigned int    IRGN0    : 2;
  unsigned int    ORGN0    : 2;
  unsigned int    SH0      : 2;
  unsigned int    TG0      : 2;
  unsigned int    T1SZ     : 6;
  unsigned int    A1       : 1;
  unsigned int    EPD1     : 1;
  unsigned int    IRGN1    : 2;
  unsigned int    ORGN1    : 2;
  unsigned int    SH1      : 2;
  unsigned int    TG1      : 2;
};

_Static_assert (sizeof (struct __anon_35f48) == 0x4, "__anon_35f48");

struct __anon_3603b {
  unsigned int    T0SZ     : 6;
  unsigned int    SL0      : 2;
  unsigned int    IRGN0    : 2;
  unsigned int    ORGN0    : 2;
  unsigned int    SH0      : 2;
  unsigned int    TG0      : 2;
  unsigned int    PASIZE   : 3;
  unsigned int    reserved : 13;
};

_Static_assert (sizeof (struct __anon_3603b) == 0x4, "__anon_3603b");

union __anon_35f36 {
  struct __anon_35f48    s1;
  struct __anon_3603b    s2;
};

_Static_assert (sizeof (union __anon_35f36) == 0x4, "__anon_35f36");

struct __anon_35f24 {
  union __anon_35f36    translation_stage;
};

_Static_assert (sizeof (struct __anon_35f24) == 0x4, "__anon_35f24");

_Static_assert (__builtin_offsetof (struct __anon_35f24, translation_stage) == 0x0, "__anon_35f24.translation_stage");

union __anon_35c6d {
  struct __anon_35c7f    va64_0;
  struct __anon_35f24    va64_1;
};

_Static_assert (sizeof (union __anon_35c6d) == 0x4, "__anon_35c6d");

struct __anon_35c5b {
  union __anon_35c6d    va64_type;
};

_Static_assert (sizeof (struct __anon_35c5b) == 0x4, "__anon_35c5b");

_Static_assert (__builtin_offsetof (struct __anon_35c5b, va64_type) == 0x0, "__anon_35c5b.va64_type");

union SMMU_HAL_CBn_TTBCR_t {
  struct __anon_35c5b    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_CBn_TTBCR_t) == 0x4, "SMMU_HAL_CBn_TTBCR_t");

struct __anon_360fa {
  unsigned int    PASIZE    : 3;
  unsigned int    reserved1 : 1;
  unsigned int    AS        : 1;
  unsigned int    TBI0      : 1;
  unsigned int    TBI1      : 1;
  unsigned int    reserved2 : 7;
  unsigned int    NSCFG0    : 1;
  unsigned int    SEP       : 3;
  unsigned int    reserved3 : 12;
  unsigned int    NSCFG1    : 1;
  unsigned int    reserved4 : 1;
};

_Static_assert (sizeof (struct __anon_360fa) == 0x4, "__anon_360fa");

union SMMU_HAL_CBn_TCR2_t {
  struct __anon_360fa    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_CBn_TCR2_t) == 0x4, "SMMU_HAL_CBn_TCR2_t");

struct __anon_361e5 {
  unsigned int    REQPRIORITY    : 2;
  unsigned int    reserved1      : 2;
  unsigned int    REQPRIORITYCFG : 1;
  unsigned int    PRR_ENABLE     : 1;
  unsigned int    reserved2      : 2;
  unsigned int    PRIVCFG        : 2;
  unsigned int    reserved3      : 18;
  unsigned int    BPRCOSH        : 1;
  unsigned int    BPRCISH        : 1;
  unsigned int    BPRCNSH        : 1;
  unsigned int    reserved4      : 1;
};

_Static_assert (sizeof (struct __anon_361e5) == 0x4, "__anon_361e5");

union SMMU_HAL_CBn_ACTLR_t {
  struct __anon_361e5    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_CBn_ACTLR_t) == 0x4, "SMMU_HAL_CBn_ACTLR_t");

struct __anon_362cb {
  unsigned int    FORCE_CLK_ON : 1;
  unsigned int    reserved1    : 3;
  unsigned int    HYST_CNT     : 7;
  unsigned int    reserved2    : 21;
};

_Static_assert (sizeof (struct __anon_362cb) == 0x4, "__anon_362cb");

union SMMU_HAL_REG_DYNCLK_CTRL_t {
  struct __anon_362cb    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_REG_DYNCLK_CTRL_t) == 0x4, "SMMU_HAL_REG_DYNCLK_CTRL_t");

struct __anon_36346 {
  unsigned int    INDEX                   : 3;
  unsigned int    IDLE                    : 1;
  unsigned int    GSE_FORCE               : 1;
  unsigned int    TC1_BFB_AFF_TF_ISCACHED : 1;
  unsigned int    TC2_BFB_AFF_TF_ISCACHED : 1;
  unsigned int    MSCH_REQ_FIX_PRY_ENABLE : 1;
  unsigned int    reserved                : 24;
};

_Static_assert (sizeof (struct __anon_36346) == 0x4, "__anon_36346");

union SMMU_HAL_MICRO_MMU_CTRL_t {
  struct __anon_36346    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_MICRO_MMU_CTRL_t) == 0x4, "SMMU_HAL_MICRO_MMU_CTRL_t");

struct smmu_tlb_info_s {
  uint32    num_flows;
  uint32    max_tc1_tlb;
  uint32    max_tc1_bfb;
  uint32    max_tc2_bfb;
};

_Static_assert (sizeof (struct smmu_tlb_info_s) == 0x10, "smmu_tlb_info_s");

_Static_assert (__builtin_offsetof (struct smmu_tlb_info_s, num_flows) == 0x0, "smmu_tlb_info_s.num_flows");

_Static_assert (__builtin_offsetof (struct smmu_tlb_info_s, max_tc1_tlb) == 0x4, "smmu_tlb_info_s.max_tc1_tlb");

_Static_assert (__builtin_offsetof (struct smmu_tlb_info_s, max_tc1_bfb) == 0x8, "smmu_tlb_info_s.max_tc1_bfb");

_Static_assert (__builtin_offsetof (struct smmu_tlb_info_s, max_tc2_bfb) == 0xc, "smmu_tlb_info_s.max_tc2_bfb");

struct SMMU_CBIntrInfo_t {
 #if QHYP_SDM855
  uint32    aCBIntrInfo[25];
 #else
  uint32    aCBIntrInfo[24];
 #endif
};

#if QHYP_SDM855
_Static_assert (sizeof (struct SMMU_CBIntrInfo_t) == 0x64, "SMMU_CBIntrInfo_t");
#else
_Static_assert (sizeof (struct SMMU_CBIntrInfo_t) == 0x60, "SMMU_CBIntrInfo_t");
#endif

_Static_assert (__builtin_offsetof (struct SMMU_CBIntrInfo_t, aCBIntrInfo) == 0x0, "SMMU_CBIntrInfo_t.aCBIntrInfo");

struct SMMU_GlbFaultMap_t {
  uint32            bitPos;
  SMMUDeviceId_t    devID;
};

_Static_assert (sizeof (struct SMMU_GlbFaultMap_t) == 0x8, "SMMU_GlbFaultMap_t");

_Static_assert (__builtin_offsetof (struct SMMU_GlbFaultMap_t, bitPos) == 0x0, "SMMU_GlbFaultMap_t.bitPos");

_Static_assert (__builtin_offsetof (struct SMMU_GlbFaultMap_t, devID) == 0x4, "SMMU_GlbFaultMap_t.devID");

typedef void *ClockId;

struct SMMU_Clock_t {
  const char    *szClkName;
  ClockId       clkID;
};

_Static_assert (sizeof (struct SMMU_Clock_t) == 0x10, "SMMU_Clock_t");

_Static_assert (__builtin_offsetof (struct SMMU_Clock_t, szClkName) == 0x0, "SMMU_Clock_t.szClkName");

_Static_assert (__builtin_offsetof (struct SMMU_Clock_t, clkID) == 0x8, "SMMU_Clock_t.clkID");

struct tbu_tlb_info {
  uint32    tbu_id;
  uint32    tlb_depth;
};

_Static_assert (sizeof (struct tbu_tlb_info) == 0x8, "tbu_tlb_info");

_Static_assert (__builtin_offsetof (struct tbu_tlb_info, tbu_id) == 0x0, "tbu_tlb_info.tbu_id");

_Static_assert (__builtin_offsetof (struct tbu_tlb_info, tlb_depth) == 0x4, "tbu_tlb_info.tlb_depth");

enum __anon_smmu_tcu_tlb_src_type_t {
  SMMU_MACRO_TLB   = 0,
  SMMU_PREFETCH    = 1,
  SMMU_TRANSLATION = 2,
  SMMU_PTW         = 3,
};

typedef enum __anon_smmu_tcu_tlb_src_type_t smmu_tcu_tlb_src_type_t;

struct tcu_tlb_info {
  smmu_tcu_tlb_src_type_t    tcu_tlb_type;
  uint32                     tlb_depth;
};

_Static_assert (sizeof (struct tcu_tlb_info) == 0x8, "tcu_tlb_info");

_Static_assert (__builtin_offsetof (struct tcu_tlb_info, tcu_tlb_type) == 0x0, "tcu_tlb_info.tcu_tlb_type");

_Static_assert (__builtin_offsetof (struct tcu_tlb_info, tlb_depth) == 0x4, "tcu_tlb_info.tlb_depth");

struct aperture_reg_map_element {
  uint64_t    reg_addr;
  uint32_t    cb_idx;
};

_Static_assert (sizeof (struct aperture_reg_map_element) == 0x10, "aperture_reg_map_element");

_Static_assert (__builtin_offsetof (struct aperture_reg_map_element, reg_addr) == 0x0, "aperture_reg_map_element.reg_addr");

_Static_assert (__builtin_offsetof (struct aperture_reg_map_element, cb_idx) == 0x8, "aperture_reg_map_element.cb_idx");

struct __anon_3708c {
  unsigned int    NUMCB       : 8;
  unsigned int    NUMSSDNDXB  : 4;
  unsigned int    SSDTP       : 2;
  unsigned int    reserved    : 1;
  unsigned int    SMCD        : 1;
  unsigned int    NUMS2CB     : 8;
  unsigned int    reserved2   : 4;
  unsigned int    NUMPAGENDXB : 3;
  unsigned int    PAGESIZE    : 1;
};

_Static_assert (sizeof (struct __anon_3708c) == 0x4, "__anon_3708c");

union __anon_37399 {
  byte          *pbVal;
  char          *pszVal;
  uint32        dwVal;
  uint32        *pdwVal;
  const void    *pStruct;
};

_Static_assert (sizeof (union __anon_37399) == 0x8, "__anon_37399");

struct __anon_3741d {
  unsigned int    REQPRIORITY    : 2;
  unsigned int    reserved1      : 2;
  unsigned int    REQPRIORITYCFG : 1;
  unsigned int    PRR_ENABLE     : 1;
  unsigned int    reserved2      : 2;
  unsigned int    PRIVCFG        : 2;
  unsigned int    reserved3      : 18;
  unsigned int    BPRCOSH        : 1;
  unsigned int    BPRCISH        : 1;
  unsigned int    BPRCNSH        : 1;
  unsigned int    reserved4      : 1;
};

_Static_assert (sizeof (struct __anon_3741d) == 0x4, "__anon_3741d");

struct SMMU_MMUContext_t {
  uint32     uNumCtxt;
  boolean    bInit;
 #if QHYP_SDM855
  uint32     aCtxtList[80];
 #else
  uint32     aCtxtList[128];
 #endif
};

#if QHYP_SDM855
_Static_assert (sizeof (struct SMMU_MMUContext_t) == 0x148, "SMMU_MMUContext_t");
#else
_Static_assert (sizeof (struct SMMU_MMUContext_t) == 0x208, "SMMU_MMUContext_t");
#endif

_Static_assert (__builtin_offsetof (struct SMMU_MMUContext_t, uNumCtxt) == 0x0, "SMMU_MMUContext_t.uNumCtxt");

_Static_assert (__builtin_offsetof (struct SMMU_MMUContext_t, bInit) == 0x4, "SMMU_MMUContext_t.bInit");

_Static_assert (__builtin_offsetof (struct SMMU_MMUContext_t, aCtxtList) == 0x8, "SMMU_MMUContext_t.aCtxtList");

enum master_id_e {
  SMMU_MASTER_INVALID          = 0,
  SMMU_MASTER_QUP0_HLOS_GSI    = 1,
  SMMU_MASTER_QUP0_HLOS_SE     = 2,
  SMMU_MASTER_QUP1_HLOS_GSI    = 3,
  SMMU_MASTER_QUP1_HLOS_SE     = 4,
  SMMU_MASTER_QUP2_HLOS_GSI    = 5,
  SMMU_MASTER_QUP2_HLOS_SE     = 6,
  SMMU_MASTER_QUP_SSC_HLOS_GSI = 7,
  SMMU_MASTER_QUP_SSC_HLOS_SE  = 8,
  SMMU_MASTER_MAX              = 2147483647,
};

enum GranuleSize {
  GS_4K   = 0,
  GS_64K  = 1,
  GS_16K  = 2,
  GS_SIZE = 2147483647,
};

struct __anon_37dcd {
  uint32    uMinorVersion : 8;
  uint32    uMajorVersion : 8;
  uint32    uChipId       : 12;
  uint32    uPlatformId   : 4;
};

_Static_assert (sizeof (struct __anon_37dcd) == 0x4, "__anon_37dcd");

union __anon_soc_hw_version_type {
  struct __anon_37dcd    formatted;
  uint32                 raw;
};

_Static_assert (sizeof (union __anon_soc_hw_version_type) == 0x4, "__anon_soc_hw_version_type");

struct smmu_cb_info_s {
  uint8_t     available;
  uint32_t    cb_idx;
};

_Static_assert (sizeof (struct smmu_cb_info_s) == 0x8, "smmu_cb_info_s");

_Static_assert (__builtin_offsetof (struct smmu_cb_info_s, available) == 0x0, "smmu_cb_info_s.available");

_Static_assert (__builtin_offsetof (struct smmu_cb_info_s, cb_idx) == 0x4, "smmu_cb_info_s.cb_idx");

typedef struct smmu_cb_info_s smmu_cb_info_t;

struct smmu_dev_cb_info_s {
  smmu_cb_info_t    cb_info[10];
};

_Static_assert (sizeof (struct smmu_dev_cb_info_s) == 0x50, "smmu_dev_cb_info_s");

_Static_assert (__builtin_offsetof (struct smmu_dev_cb_info_s, cb_info) == 0x0, "smmu_dev_cb_info_s.cb_info");

struct smmu_cfg_s {
  uint32_t            version;
  uint32_t            va_size;
  uint32_t            pa_size;
  uint32_t            start_level;
  uint64_t            pt_base_addr;
  enum GranuleSize    granule_size;
  uint32_t            vmid;
  uint32_t            reserved1;
  uint32_t            reserved2;
  uint32_t            reserved3;
  uint32_t            reserved4;
};

_Static_assert (sizeof (struct smmu_cfg_s) == 0x30, "smmu_cfg_s");

_Static_assert (__builtin_offsetof (struct smmu_cfg_s, version) == 0x0, "smmu_cfg_s.version");

_Static_assert (__builtin_offsetof (struct smmu_cfg_s, va_size) == 0x4, "smmu_cfg_s.va_size");

_Static_assert (__builtin_offsetof (struct smmu_cfg_s, pa_size) == 0x8, "smmu_cfg_s.pa_size");

_Static_assert (__builtin_offsetof (struct smmu_cfg_s, start_level) == 0xc, "smmu_cfg_s.start_level");

_Static_assert (__builtin_offsetof (struct smmu_cfg_s, pt_base_addr) == 0x10, "smmu_cfg_s.pt_base_addr");

_Static_assert (__builtin_offsetof (struct smmu_cfg_s, granule_size) == 0x18, "smmu_cfg_s.granule_size");

_Static_assert (__builtin_offsetof (struct smmu_cfg_s, vmid) == 0x1c, "smmu_cfg_s.vmid");

_Static_assert (__builtin_offsetof (struct smmu_cfg_s, reserved1) == 0x20, "smmu_cfg_s.reserved1");

_Static_assert (__builtin_offsetof (struct smmu_cfg_s, reserved2) == 0x24, "smmu_cfg_s.reserved2");

_Static_assert (__builtin_offsetof (struct smmu_cfg_s, reserved3) == 0x28, "smmu_cfg_s.reserved3");

_Static_assert (__builtin_offsetof (struct smmu_cfg_s, reserved4) == 0x2c, "smmu_cfg_s.reserved4");

typedef enum master_id_e master_id_t;

struct smmu_master_sid_info_e {
  master_id_t       masterId;
  SMMUDeviceId_t    devid;
  uint32_t          uMaskedSID;
  uint32_t          current_owner_cb_idx;
};

_Static_assert (sizeof (struct smmu_master_sid_info_e) == 0x10, "smmu_master_sid_info_e");

_Static_assert (__builtin_offsetof (struct smmu_master_sid_info_e, masterId) == 0x0, "smmu_master_sid_info_e.masterId");

_Static_assert (__builtin_offsetof (struct smmu_master_sid_info_e, devid) == 0x4, "smmu_master_sid_info_e.devid");

_Static_assert (__builtin_offsetof (struct smmu_master_sid_info_e, uMaskedSID) == 0x8, "smmu_master_sid_info_e.uMaskedSID");

_Static_assert (__builtin_offsetof (struct smmu_master_sid_info_e, current_owner_cb_idx) == 0xc, "smmu_master_sid_info_e.current_owner_cb_idx");

struct __anon_3876a {
  unsigned int    PASIZE    : 3;
  unsigned int    reserved1 : 1;
  unsigned int    AS        : 1;
  unsigned int    TBI0      : 1;
  unsigned int    TBI1      : 1;
  unsigned int    reserved2 : 7;
  unsigned int    NSCFG0    : 1;
  unsigned int    SEP       : 3;
  unsigned int    reserved3 : 12;
  unsigned int    NSCFG1    : 1;
  unsigned int    reserved4 : 1;
};

_Static_assert (sizeof (struct __anon_3876a) == 0x4, "__anon_3876a");

struct __anon_38898 {
  unsigned int    T0SZ      : 3;
  unsigned int    SBZ       : 1;
  unsigned int    PD0       : 1;
  unsigned int    PD1       : 1;
  unsigned int    reserved  : 8;
  unsigned int    NSCFG0    : 1;
  unsigned int    reserved2 : 15;
  unsigned int    NSCFG1    : 1;
  unsigned int    EAE       : 1;
};

_Static_assert (sizeof (struct __anon_38898) == 0x4, "__anon_38898");

struct __anon_3895f {
  unsigned int    T0SZ      : 3;
  unsigned int    reserved1 : 4;
  unsigned int    EPD0      : 1;
  unsigned int    IRGN0     : 2;
  unsigned int    ORGN0     : 2;
  unsigned int    SH0       : 2;
  unsigned int    NSCFG0    : 1;
  unsigned int    reserved2 : 1;
  unsigned int    T1SZ      : 3;
  unsigned int    reserved3 : 3;
  unsigned int    A1        : 1;
  unsigned int    EPD1      : 1;
  unsigned int    IRGN1     : 2;
  unsigned int    ORGN1     : 2;
  unsigned int    SH1       : 2;
  unsigned int    NSCFG1    : 1;
  unsigned int    EAE       : 1;
};

_Static_assert (sizeof (struct __anon_3895f) == 0x4, "__anon_3895f");

struct __anon_38a82 {
  unsigned int    T0SZ      : 4;
  unsigned int    reserved1 : 2;
  unsigned int    SL0       : 2;
  unsigned int    IRGN0     : 2;
  unsigned int    ORGN0     : 2;
  unsigned int    SH0       : 2;
  unsigned int    reserved2 : 17;
  unsigned int    EAE       : 1;
};

_Static_assert (sizeof (struct __anon_38a82) == 0x4, "__anon_38a82");

union __anon_3894d {
  struct __anon_3895f    s1;
  struct __anon_38a82    s2;
};

_Static_assert (sizeof (union __anon_3894d) == 0x4, "__anon_3894d");

struct __anon_3893b {
  union __anon_3894d    translation_stage;
};

_Static_assert (sizeof (struct __anon_3893b) == 0x4, "__anon_3893b");

_Static_assert (__builtin_offsetof (struct __anon_3893b, translation_stage) == 0x0, "__anon_3893b.translation_stage");

union __anon_38886 {
  struct __anon_38898    eae_0;
  struct __anon_3893b    eae_1;
};

_Static_assert (sizeof (union __anon_38886) == 0x4, "__anon_38886");

struct __anon_38874 {
  union __anon_38886    eae_state;
};

_Static_assert (sizeof (struct __anon_38874) == 0x4, "__anon_38874");

_Static_assert (__builtin_offsetof (struct __anon_38874, eae_state) == 0x0, "__anon_38874.eae_state");

struct __anon_38b3d {
  unsigned int    T0SZ     : 6;
  unsigned int    reserved : 1;
  unsigned int    EPD0     : 1;
  unsigned int    IRGN0    : 2;
  unsigned int    ORGN0    : 2;
  unsigned int    SH0      : 2;
  unsigned int    TG0      : 2;
  unsigned int    T1SZ     : 6;
  unsigned int    A1       : 1;
  unsigned int    EPD1     : 1;
  unsigned int    IRGN1    : 2;
  unsigned int    ORGN1    : 2;
  unsigned int    SH1      : 2;
  unsigned int    TG1      : 2;
};

_Static_assert (sizeof (struct __anon_38b3d) == 0x4, "__anon_38b3d");

struct __anon_38c30 {
  unsigned int    T0SZ     : 6;
  unsigned int    SL0      : 2;
  unsigned int    IRGN0    : 2;
  unsigned int    ORGN0    : 2;
  unsigned int    SH0      : 2;
  unsigned int    TG0      : 2;
  unsigned int    PASIZE   : 3;
  unsigned int    reserved : 13;
};

_Static_assert (sizeof (struct __anon_38c30) == 0x4, "__anon_38c30");

union __anon_38b2b {
  struct __anon_38b3d    s1;
  struct __anon_38c30    s2;
};

_Static_assert (sizeof (union __anon_38b2b) == 0x4, "__anon_38b2b");

struct __anon_38b19 {
  union __anon_38b2b    translation_stage;
};

_Static_assert (sizeof (struct __anon_38b19) == 0x4, "__anon_38b19");

_Static_assert (__builtin_offsetof (struct __anon_38b19, translation_stage) == 0x0, "__anon_38b19.translation_stage");

union __anon_38862 {
  struct __anon_38874    va64_0;
  struct __anon_38b19    va64_1;
};

_Static_assert (sizeof (union __anon_38862) == 0x4, "__anon_38862");

struct __anon_38850 {
  union __anon_38862    va64_type;
};

_Static_assert (sizeof (struct __anon_38850) == 0x4, "__anon_38850");

_Static_assert (__builtin_offsetof (struct __anon_38850, va64_type) == 0x0, "__anon_38850.va64_type");

struct __anon_38cea {
  unsigned int    reserved  : 1;
  unsigned int    TF        : 1;
  unsigned int    AFF       : 1;
  unsigned int    PF        : 1;
  unsigned int    EF        : 1;
  unsigned int    TLBMCF    : 1;
  unsigned int    TLBLKF    : 1;
  unsigned int    reserved2 : 23;
  unsigned int    SS        : 1;
  unsigned int    MULTI     : 1;
};

_Static_assert (sizeof (struct __anon_38cea) == 0x4, "__anon_38cea");

struct __anon_38dc0 {
  unsigned int    REQPRIORITY    : 2;
  unsigned int    reserved1      : 2;
  unsigned int    REQPRIORITYCFG : 1;
  unsigned int    PRR_ENABLE     : 1;
  unsigned int    reserved2      : 2;
  unsigned int    PRIVCFG        : 2;
  unsigned int    reserved3      : 18;
  unsigned int    BPRCOSH        : 1;
  unsigned int    BPRCISH        : 1;
  unsigned int    BPRCNSH        : 1;
  unsigned int    reserved4      : 1;
};

_Static_assert (sizeof (struct __anon_38dc0) == 0x4, "__anon_38dc0");

struct __anon_38eca {
  unsigned int    M            : 1;
  unsigned int    TRE          : 1;
  unsigned int    AFE          : 1;
  unsigned int    AFFD         : 1;
  unsigned int    E            : 1;
  unsigned int    CFRE         : 1;
  unsigned int    CFIE         : 1;
  unsigned int    CFCFG        : 1;
  unsigned int    HUPCF        : 1;
  unsigned int    WXN          : 1;
  unsigned int    UWXN         : 1;
  unsigned int    reserved     : 1;
  unsigned int    ASIDPNE      : 1;
  unsigned int    reserved2    : 1;
  unsigned int    TRANSIENTCFG : 2;
  unsigned int    MEMATTR      : 4;
  unsigned int    MTCFG        : 1;
  unsigned int    reserved3    : 1;
  unsigned int    SHCFG        : 2;
  unsigned int    RACFG        : 2;
  unsigned int    WACFG        : 2;
  unsigned int    NSCFG        : 2;
  unsigned int    reserved4    : 2;
};

_Static_assert (sizeof (struct __anon_38eca) == 0x4, "__anon_38eca");

struct __anon_3904d {
  unsigned int    M         : 1;
  unsigned int    TRE       : 1;
  unsigned int    AFE       : 1;
  unsigned int    AFFD      : 1;
  unsigned int    E         : 1;
  unsigned int    CFRE      : 1;
  unsigned int    CFIE      : 1;
  unsigned int    CFCFG     : 1;
  unsigned int    HUPCF     : 1;
  unsigned int    reserved1 : 4;
  unsigned int    PTW       : 1;
  unsigned int    BSU       : 2;
  unsigned int    MEMATTR   : 4;
  unsigned int    reserved2 : 1;
  unsigned int    FB        : 1;
  unsigned int    SHCFG     : 2;
  unsigned int    RACFG     : 2;
  unsigned int    WACFG     : 2;
  unsigned int    reserved3 : 4;
};

_Static_assert (sizeof (struct __anon_3904d) == 0x4, "__anon_3904d");

union __anon_38eb8 {
  struct __anon_38eca    s1;
  struct __anon_3904d    s2;
};

_Static_assert (sizeof (union __anon_38eb8) == 0x4, "__anon_38eb8");

struct __anon_38ea6 {
  union __anon_38eb8    translation_stage;
};

_Static_assert (sizeof (struct __anon_38ea6) == 0x4, "__anon_38ea6");

_Static_assert (__builtin_offsetof (struct __anon_38ea6, translation_stage) == 0x0, "__anon_38ea6.translation_stage");

struct __anon_391b5 {
  unsigned int    VA64     : 1;
  unsigned int    MONC     : 1;
  unsigned int    reserved : 30;
};

_Static_assert (sizeof (struct __anon_391b5) == 0x4, "__anon_391b5");

struct __anon_39865 {
  uint32    uMinorVersion : 8;
  uint32    uMajorVersion : 8;
  uint32    uChipId       : 12;
  uint32    uPlatformId   : 4;
};

_Static_assert (sizeof (struct __anon_39865) == 0x4, "__anon_39865");

struct __anon_39e52 {
  unsigned int    M            : 1;
  unsigned int    TRE          : 1;
  unsigned int    AFE          : 1;
  unsigned int    AFFD         : 1;
  unsigned int    E            : 1;
  unsigned int    CFRE         : 1;
  unsigned int    CFIE         : 1;
  unsigned int    CFCFG        : 1;
  unsigned int    HUPCF        : 1;
  unsigned int    WXN          : 1;
  unsigned int    UWXN         : 1;
  unsigned int    reserved     : 1;
  unsigned int    ASIDPNE      : 1;
  unsigned int    reserved2    : 1;
  unsigned int    TRANSIENTCFG : 2;
  unsigned int    MEMATTR      : 4;
  unsigned int    MTCFG        : 1;
  unsigned int    reserved3    : 1;
  unsigned int    SHCFG        : 2;
  unsigned int    RACFG        : 2;
  unsigned int    WACFG        : 2;
  unsigned int    NSCFG        : 2;
  unsigned int    reserved4    : 2;
};

_Static_assert (sizeof (struct __anon_39e52) == 0x4, "__anon_39e52");

struct __anon_39fd5 {
  unsigned int    M         : 1;
  unsigned int    TRE       : 1;
  unsigned int    AFE       : 1;
  unsigned int    AFFD      : 1;
  unsigned int    E         : 1;
  unsigned int    CFRE      : 1;
  unsigned int    CFIE      : 1;
  unsigned int    CFCFG     : 1;
  unsigned int    HUPCF     : 1;
  unsigned int    reserved1 : 4;
  unsigned int    PTW       : 1;
  unsigned int    BSU       : 2;
  unsigned int    MEMATTR   : 4;
  unsigned int    reserved2 : 1;
  unsigned int    FB        : 1;
  unsigned int    SHCFG     : 2;
  unsigned int    RACFG     : 2;
  unsigned int    WACFG     : 2;
  unsigned int    reserved3 : 4;
};

_Static_assert (sizeof (struct __anon_39fd5) == 0x4, "__anon_39fd5");

union __anon_39e40 {
  struct __anon_39e52    s1;
  struct __anon_39fd5    s2;
};

_Static_assert (sizeof (union __anon_39e40) == 0x4, "__anon_39e40");

struct __anon_39e2e {
  union __anon_39e40    translation_stage;
};

_Static_assert (sizeof (struct __anon_39e2e) == 0x4, "__anon_39e2e");

_Static_assert (__builtin_offsetof (struct __anon_39e2e, translation_stage) == 0x0, "__anon_39e2e.translation_stage");

enum __anon_SMMU_HYP_OperWithSize_t {
  SMMU_HYP_READ32            = 0,
  SMMU_HYP_WRITE32           = 1,
  SMMU_HYP_READ64            = 2,
  SMMU_HYP_WRITE64           = 3,
  SMMU_HYP_OPERWITHSIZE_SIZE = 2147483647,
};

typedef enum __anon_SMMU_HYP_OperWithSize_t SMMU_HYP_OperWithSize_t;

typedef enum __anon_SMMUResult_t SMMUResult_t;

struct SMMU_HYP_Virt_Op_t {
  uint64                     uCpuId;
  uint64                     uRegVal;
  SMMUAddr_t                 regAddr;
  SMMU_HYP_OperWithSize_t    eOpWSize;
  SMMUResult_t               eResult;
};

_Static_assert (sizeof (struct SMMU_HYP_Virt_Op_t) == 0x20, "SMMU_HYP_Virt_Op_t");

_Static_assert (__builtin_offsetof (struct SMMU_HYP_Virt_Op_t, uCpuId) == 0x0, "SMMU_HYP_Virt_Op_t.uCpuId");

_Static_assert (__builtin_offsetof (struct SMMU_HYP_Virt_Op_t, uRegVal) == 0x8, "SMMU_HYP_Virt_Op_t.uRegVal");

_Static_assert (__builtin_offsetof (struct SMMU_HYP_Virt_Op_t, regAddr) == 0x10, "SMMU_HYP_Virt_Op_t.regAddr");

_Static_assert (__builtin_offsetof (struct SMMU_HYP_Virt_Op_t, eOpWSize) == 0x14, "SMMU_HYP_Virt_Op_t.eOpWSize");

_Static_assert (__builtin_offsetof (struct SMMU_HYP_Virt_Op_t, eResult) == 0x18, "SMMU_HYP_Virt_Op_t.eResult");

enum __anon_SMMU_HYP_Oper_t {
  SMMU_HYP_READ  = 0,
  SMMU_HYP_WRITE = 1,
};

enum __anon_3a4ab {
  SMMU_VBUFFER_CBAR      = 0,
  SMMU_VBUFFER_TYPE_SIZE = 2147483647,
};

struct __anon_3a6eb {
  unsigned int    VMID    : 8;
  unsigned int    BPSHCFG : 2;
  unsigned int    HYPC    : 1;
  unsigned int    FB      : 1;
  unsigned int    MEMATTR : 4;
  unsigned int    TYPE    : 2;
  unsigned int    BSU     : 2;
  unsigned int    RACFG   : 2;
  unsigned int    WACFG   : 2;
  unsigned int    IRPTNDX : 8;
};

_Static_assert (sizeof (struct __anon_3a6eb) == 0x4, "__anon_3a6eb");

struct __anon_3a79e {
  unsigned int    VMID      : 8;
  unsigned int    reserved1 : 8;
  unsigned int    TYPE      : 2;
  unsigned int    SBZ       : 2;
  unsigned int    reserved2 : 4;
  unsigned int    IRPTNDX   : 8;
};

_Static_assert (sizeof (struct __anon_3a79e) == 0x4, "__anon_3a79e");

struct __anon_3a811 {
  unsigned int    VMID      : 8;
  unsigned int    CBNDX     : 8;
  unsigned int    TYPE      : 2;
  unsigned int    SBZ       : 2;
  unsigned int    reserved2 : 4;
  unsigned int    IRPTNDX   : 8;
};

_Static_assert (sizeof (struct __anon_3a811) == 0x4, "__anon_3a811");

union __anon_3a6d9 {
  struct __anon_3a6eb    type_s1;
  struct __anon_3a79e    type_s2;
  struct __anon_3a811    type_s2_nested;
};

_Static_assert (sizeof (union __anon_3a6d9) == 0x4, "__anon_3a6d9");

struct __anon_3a6c7 {
  union __anon_3a6d9    cbar_type;
};

_Static_assert (sizeof (struct __anon_3a6c7) == 0x4, "__anon_3a6c7");

_Static_assert (__builtin_offsetof (struct __anon_3a6c7, cbar_type) == 0x0, "__anon_3a6c7.cbar_type");

struct __anon_3a8b4 {
  unsigned int    FIELD        : 8;
  unsigned int    SHCFG        : 2;
  unsigned int    EXIDVALID    : 1;
  unsigned int    MTCFG        : 1;
  unsigned int    MEMATTR      : 4;
  unsigned int    TYPE         : 2;
  unsigned int    NSCFG        : 2;
  unsigned int    RACFG        : 2;
  unsigned int    WACFG        : 2;
  unsigned int    PRIVCFG      : 2;
  unsigned int    INSTCFG      : 2;
  unsigned int    TRANSIENTCFG : 2;
  unsigned int    reserved2    : 2;
};

_Static_assert (sizeof (struct __anon_3a8b4) == 0x4, "__anon_3a8b4");

struct __anon_3a9de {
  unsigned int    ID       : 15;
  unsigned int    reserved : 1;
  unsigned int    MASK     : 15;
  unsigned int    VALID    : 1;
};

_Static_assert (sizeof (struct __anon_3a9de) == 0x4, "__anon_3a9de");

struct __anon_3aa31 {
  unsigned int    ID   : 16;
  unsigned int    MASK : 16;
};

_Static_assert (sizeof (struct __anon_3aa31) == 0x4, "__anon_3aa31");

union __anon_3a9cc {
  struct __anon_3a9de    type_exid0;
  struct __anon_3aa31    type_exid1;
};

_Static_assert (sizeof (union __anon_3a9cc) == 0x4, "__anon_3a9cc");

struct __anon_3a9ba {
  union __anon_3a9cc    smr_type;
};

_Static_assert (sizeof (struct __anon_3a9ba) == 0x4, "__anon_3a9ba");

_Static_assert (__builtin_offsetof (struct __anon_3a9ba, smr_type) == 0x0, "__anon_3a9ba.smr_type");

struct __anon_3aa86 {
  unsigned int    NUMSMRG  : 8;
  unsigned int    EXIDS    : 1;
  unsigned int    NUMSIDB  : 4;
  unsigned int    BTM      : 1;
  unsigned int    CTTW     : 1;
  unsigned int    reserved : 1;
  unsigned int    NUMIRPT  : 8;
  unsigned int    PTFS     : 2;
  unsigned int    ATOSNS   : 1;
  unsigned int    SMS      : 1;
  unsigned int    NTS      : 1;
  unsigned int    S2TS     : 1;
  unsigned int    S1TS     : 1;
  unsigned int    SES      : 1;
};

_Static_assert (sizeof (struct __anon_3aa86) == 0x4, "__anon_3aa86");

struct __anon_3ac44 {
  unsigned int    NUMCB       : 8;
  unsigned int    NUMSSDNDXB  : 4;
  unsigned int    SSDTP       : 2;
  unsigned int    reserved    : 1;
  unsigned int    SMCD        : 1;
  unsigned int    NUMS2CB     : 8;
  unsigned int    reserved2   : 4;
  unsigned int    NUMPAGENDXB : 3;
  unsigned int    PAGESIZE    : 1;
};

_Static_assert (sizeof (struct __anon_3ac44) == 0x4, "__anon_3ac44");

struct __anon_3ae3a {
  uint32    uMinorVersion : 8;
  uint32    uMajorVersion : 8;
  uint32    uChipId       : 12;
  uint32    uPlatformId   : 4;
};

_Static_assert (sizeof (struct __anon_3ae3a) == 0x4, "__anon_3ae3a");

struct __anon_3afa7 {
  unsigned int    CLIENTPD     : 1;
  unsigned int    GFRE         : 1;
  unsigned int    GFIE         : 1;
  unsigned int    EXIDENABLE   : 1;
  unsigned int    GCFGFRE      : 1;
  unsigned int    GCFGFIE      : 1;
  unsigned int    TRANSIENTCFG : 2;
  unsigned int    STALLD       : 1;
  unsigned int    GSE          : 1;
  unsigned int    USFCFG       : 1;
  unsigned int    VMIDPNE      : 1;
  unsigned int    PTM          : 1;
  unsigned int    FB           : 1;
  unsigned int    BSU          : 2;
  unsigned int    MEMATTR      : 4;
  unsigned int    MTCFG        : 1;
  unsigned int    SMCFCFG      : 1;
  unsigned int    SHCFG        : 2;
  unsigned int    RACFG        : 2;
  unsigned int    WACFG        : 2;
  unsigned int    NSCFG        : 2;
  unsigned int    reserved2    : 2;
};

_Static_assert (sizeof (struct __anon_3afa7) == 0x4, "__anon_3afa7");

struct __anon_3bfe2 {
  unsigned int    INDEX                   : 3;
  unsigned int    IDLE                    : 1;
  unsigned int    GSE_FORCE               : 1;
  unsigned int    TC1_BFB_AFF_TF_ISCACHED : 1;
  unsigned int    TC2_BFB_AFF_TF_ISCACHED : 1;
  unsigned int    MSCH_REQ_FIX_PRY_ENABLE : 1;
  unsigned int    reserved                : 24;
};

_Static_assert (sizeof (struct __anon_3bfe2) == 0x4, "__anon_3bfe2");

struct __anon_3c107 {
  unsigned int    VMID    : 8;
  unsigned int    BPSHCFG : 2;
  unsigned int    HYPC    : 1;
  unsigned int    FB      : 1;
  unsigned int    MEMATTR : 4;
  unsigned int    TYPE    : 2;
  unsigned int    BSU     : 2;
  unsigned int    RACFG   : 2;
  unsigned int    WACFG   : 2;
  unsigned int    IRPTNDX : 8;
};

_Static_assert (sizeof (struct __anon_3c107) == 0x4, "__anon_3c107");

struct __anon_3c1ba {
  unsigned int    VMID      : 8;
  unsigned int    reserved1 : 8;
  unsigned int    TYPE      : 2;
  unsigned int    SBZ       : 2;
  unsigned int    reserved2 : 4;
  unsigned int    IRPTNDX   : 8;
};

_Static_assert (sizeof (struct __anon_3c1ba) == 0x4, "__anon_3c1ba");

struct __anon_3c22d {
  unsigned int    VMID      : 8;
  unsigned int    CBNDX     : 8;
  unsigned int    TYPE      : 2;
  unsigned int    SBZ       : 2;
  unsigned int    reserved2 : 4;
  unsigned int    IRPTNDX   : 8;
};

_Static_assert (sizeof (struct __anon_3c22d) == 0x4, "__anon_3c22d");

union __anon_3c0f5 {
  struct __anon_3c107    type_s1;
  struct __anon_3c1ba    type_s2;
  struct __anon_3c22d    type_s2_nested;
};

_Static_assert (sizeof (union __anon_3c0f5) == 0x4, "__anon_3c0f5");

struct __anon_3c0e3 {
  union __anon_3c0f5    cbar_type;
};

_Static_assert (sizeof (struct __anon_3c0e3) == 0x4, "__anon_3c0e3");

_Static_assert (__builtin_offsetof (struct __anon_3c0e3, cbar_type) == 0x0, "__anon_3c0e3.cbar_type");

struct __anon_3c8a9 {
  unsigned int    NUMCB       : 8;
  unsigned int    NUMSSDNDXB  : 4;
  unsigned int    SSDTP       : 2;
  unsigned int    reserved    : 1;
  unsigned int    SMCD        : 1;
  unsigned int    NUMS2CB     : 8;
  unsigned int    reserved2   : 4;
  unsigned int    NUMPAGENDXB : 3;
  unsigned int    PAGESIZE    : 1;
};

_Static_assert (sizeof (struct __anon_3c8a9) == 0x4, "__anon_3c8a9");

struct __anon_3d547 {
  unsigned int    ID       : 15;
  unsigned int    reserved : 1;
  unsigned int    MASK     : 15;
  unsigned int    VALID    : 1;
};

_Static_assert (sizeof (struct __anon_3d547) == 0x4, "__anon_3d547");

struct __anon_3d59a {
  unsigned int    ID   : 16;
  unsigned int    MASK : 16;
};

_Static_assert (sizeof (struct __anon_3d59a) == 0x4, "__anon_3d59a");

union __anon_3d535 {
  struct __anon_3d547    type_exid0;
  struct __anon_3d59a    type_exid1;
};

_Static_assert (sizeof (union __anon_3d535) == 0x4, "__anon_3d535");

struct __anon_3d523 {
  union __anon_3d535    smr_type;
};

_Static_assert (sizeof (struct __anon_3d523) == 0x4, "__anon_3d523");

_Static_assert (__builtin_offsetof (struct __anon_3d523, smr_type) == 0x0, "__anon_3d523.smr_type");

struct __anon_3d5f2 {
  unsigned int    FIELD        : 8;
  unsigned int    SHCFG        : 2;
  unsigned int    EXIDVALID    : 1;
  unsigned int    MTCFG        : 1;
  unsigned int    MEMATTR      : 4;
  unsigned int    TYPE         : 2;
  unsigned int    NSCFG        : 2;
  unsigned int    RACFG        : 2;
  unsigned int    WACFG        : 2;
  unsigned int    PRIVCFG      : 2;
  unsigned int    INSTCFG      : 2;
  unsigned int    TRANSIENTCFG : 2;
  unsigned int    reserved2    : 2;
};

_Static_assert (sizeof (struct __anon_3d5f2) == 0x4, "__anon_3d5f2");

union __anon_3d91d {
  byte          *pbVal;
  char          *pszVal;
  uint32        dwVal;
  uint32        *pdwVal;
  const void    *pStruct;
};

_Static_assert (sizeof (union __anon_3d91d) == 0x8, "__anon_3d91d");

struct __anon_3d9b3 {
  unsigned int    INDEX                   : 3;
  unsigned int    IDLE                    : 1;
  unsigned int    GSE_FORCE               : 1;
  unsigned int    TC1_BFB_AFF_TF_ISCACHED : 1;
  unsigned int    TC2_BFB_AFF_TF_ISCACHED : 1;
  unsigned int    MSCH_REQ_FIX_PRY_ENABLE : 1;
  unsigned int    reserved                : 24;
};

_Static_assert (sizeof (struct __anon_3d9b3) == 0x4, "__anon_3d9b3");

struct __anon_3de1c {
  unsigned int    M            : 1;
  unsigned int    TRE          : 1;
  unsigned int    AFE          : 1;
  unsigned int    AFFD         : 1;
  unsigned int    E            : 1;
  unsigned int    CFRE         : 1;
  unsigned int    CFIE         : 1;
  unsigned int    CFCFG        : 1;
  unsigned int    HUPCF        : 1;
  unsigned int    WXN          : 1;
  unsigned int    UWXN         : 1;
  unsigned int    reserved     : 1;
  unsigned int    ASIDPNE      : 1;
  unsigned int    reserved2    : 1;
  unsigned int    TRANSIENTCFG : 2;
  unsigned int    MEMATTR      : 4;
  unsigned int    MTCFG        : 1;
  unsigned int    reserved3    : 1;
  unsigned int    SHCFG        : 2;
  unsigned int    RACFG        : 2;
  unsigned int    WACFG        : 2;
  unsigned int    NSCFG        : 2;
  unsigned int    reserved4    : 2;
};

_Static_assert (sizeof (struct __anon_3de1c) == 0x4, "__anon_3de1c");

struct __anon_3df9f {
  unsigned int    M         : 1;
  unsigned int    TRE       : 1;
  unsigned int    AFE       : 1;
  unsigned int    AFFD      : 1;
  unsigned int    E         : 1;
  unsigned int    CFRE      : 1;
  unsigned int    CFIE      : 1;
  unsigned int    CFCFG     : 1;
  unsigned int    HUPCF     : 1;
  unsigned int    reserved1 : 4;
  unsigned int    PTW       : 1;
  unsigned int    BSU       : 2;
  unsigned int    MEMATTR   : 4;
  unsigned int    reserved2 : 1;
  unsigned int    FB        : 1;
  unsigned int    SHCFG     : 2;
  unsigned int    RACFG     : 2;
  unsigned int    WACFG     : 2;
  unsigned int    reserved3 : 4;
};

_Static_assert (sizeof (struct __anon_3df9f) == 0x4, "__anon_3df9f");

union __anon_3de0a {
  struct __anon_3de1c    s1;
  struct __anon_3df9f    s2;
};

_Static_assert (sizeof (union __anon_3de0a) == 0x4, "__anon_3de0a");

struct __anon_3ddf8 {
  union __anon_3de0a    translation_stage;
};

_Static_assert (sizeof (struct __anon_3ddf8) == 0x4, "__anon_3ddf8");

_Static_assert (__builtin_offsetof (struct __anon_3ddf8, translation_stage) == 0x0, "__anon_3ddf8.translation_stage");

struct __anon_3e107 {
  unsigned int    REQPRIORITY    : 2;
  unsigned int    reserved1      : 2;
  unsigned int    REQPRIORITYCFG : 1;
  unsigned int    PRR_ENABLE     : 1;
  unsigned int    reserved2      : 2;
  unsigned int    PRIVCFG        : 2;
  unsigned int    reserved3      : 18;
  unsigned int    BPRCOSH        : 1;
  unsigned int    BPRCISH        : 1;
  unsigned int    BPRCNSH        : 1;
  unsigned int    reserved4      : 1;
};

_Static_assert (sizeof (struct __anon_3e107) == 0x4, "__anon_3e107");

struct __anon_3e1ed {
  unsigned int    VA64     : 1;
  unsigned int    MONC     : 1;
  unsigned int    reserved : 30;
};

_Static_assert (sizeof (struct __anon_3e1ed) == 0x4, "__anon_3e1ed");

struct __anon_3e277 {
  unsigned int    VMID    : 8;
  unsigned int    BPSHCFG : 2;
  unsigned int    HYPC    : 1;
  unsigned int    FB      : 1;
  unsigned int    MEMATTR : 4;
  unsigned int    TYPE    : 2;
  unsigned int    BSU     : 2;
  unsigned int    RACFG   : 2;
  unsigned int    WACFG   : 2;
  unsigned int    IRPTNDX : 8;
};

_Static_assert (sizeof (struct __anon_3e277) == 0x4, "__anon_3e277");

struct __anon_3e32a {
  unsigned int    VMID      : 8;
  unsigned int    reserved1 : 8;
  unsigned int    TYPE      : 2;
  unsigned int    SBZ       : 2;
  unsigned int    reserved2 : 4;
  unsigned int    IRPTNDX   : 8;
};

_Static_assert (sizeof (struct __anon_3e32a) == 0x4, "__anon_3e32a");

struct __anon_3e39d {
  unsigned int    VMID      : 8;
  unsigned int    CBNDX     : 8;
  unsigned int    TYPE      : 2;
  unsigned int    SBZ       : 2;
  unsigned int    reserved2 : 4;
  unsigned int    IRPTNDX   : 8;
};

_Static_assert (sizeof (struct __anon_3e39d) == 0x4, "__anon_3e39d");

union __anon_3e265 {
  struct __anon_3e277    type_s1;
  struct __anon_3e32a    type_s2;
  struct __anon_3e39d    type_s2_nested;
};

_Static_assert (sizeof (union __anon_3e265) == 0x4, "__anon_3e265");

struct __anon_3e253 {
  union __anon_3e265    cbar_type;
};

_Static_assert (sizeof (struct __anon_3e253) == 0x4, "__anon_3e253");

_Static_assert (__builtin_offsetof (struct __anon_3e253, cbar_type) == 0x0, "__anon_3e253.cbar_type");

struct __anon_3e439 {
  unsigned int    CLIENTPD     : 1;
  unsigned int    GFRE         : 1;
  unsigned int    GFIE         : 1;
  unsigned int    EXIDENABLE   : 1;
  unsigned int    GCFGFRE      : 1;
  unsigned int    GCFGFIE      : 1;
  unsigned int    TRANSIENTCFG : 2;
  unsigned int    STALLD       : 1;
  unsigned int    GSE          : 1;
  unsigned int    USFCFG       : 1;
  unsigned int    VMIDPNE      : 1;
  unsigned int    PTM          : 1;
  unsigned int    FB           : 1;
  unsigned int    BSU          : 2;
  unsigned int    MEMATTR      : 4;
  unsigned int    MTCFG        : 1;
  unsigned int    SMCFCFG      : 1;
  unsigned int    SHCFG        : 2;
  unsigned int    RACFG        : 2;
  unsigned int    WACFG        : 2;
  unsigned int    NSCFG        : 2;
  unsigned int    reserved2    : 2;
};

_Static_assert (sizeof (struct __anon_3e439) == 0x4, "__anon_3e439");

struct __anon_3e5cc {
  unsigned int    NUMSMRG  : 8;
  unsigned int    EXIDS    : 1;
  unsigned int    NUMSIDB  : 4;
  unsigned int    BTM      : 1;
  unsigned int    CTTW     : 1;
  unsigned int    reserved : 1;
  unsigned int    NUMIRPT  : 8;
  unsigned int    PTFS     : 2;
  unsigned int    ATOSNS   : 1;
  unsigned int    SMS      : 1;
  unsigned int    NTS      : 1;
  unsigned int    S2TS     : 1;
  unsigned int    S1TS     : 1;
  unsigned int    SES      : 1;
};

_Static_assert (sizeof (struct __anon_3e5cc) == 0x4, "__anon_3e5cc");

struct __anon_3e6cf {
  unsigned int    NUMCB       : 8;
  unsigned int    NUMSSDNDXB  : 4;
  unsigned int    SSDTP       : 2;
  unsigned int    reserved    : 1;
  unsigned int    SMCD        : 1;
  unsigned int    NUMS2CB     : 8;
  unsigned int    reserved2   : 4;
  unsigned int    NUMPAGENDXB : 3;
  unsigned int    PAGESIZE    : 1;
};

_Static_assert (sizeof (struct __anon_3e6cf) == 0x4, "__anon_3e6cf");

struct __anon_3e78a {
  unsigned int    REQPRIORITY    : 2;
  unsigned int    reserved1      : 2;
  unsigned int    REQPRIORITYCFG : 1;
  unsigned int    G0SCRATCHS     : 4;
  unsigned int    G0SCRATCHNS    : 19;
  unsigned int    BPRCOSH        : 1;
  unsigned int    BPRCISH        : 1;
  unsigned int    BPRCNSH        : 1;
  unsigned int    reserved2      : 1;
};

_Static_assert (sizeof (struct __anon_3e78a) == 0x4, "__anon_3e78a");

struct __anon_3e850 {
  unsigned int    BPVMID   : 8;
  unsigned int    reserved : 24;
};

_Static_assert (sizeof (struct __anon_3e850) == 0x4, "__anon_3e850");

struct __anon_3e8c9 {
  unsigned int    REQPRIORITY    : 2;
  unsigned int    reserved       : 2;
  unsigned int    REQPRIORITYCFG : 1;
  unsigned int    reserved1      : 23;
  unsigned int    BPRCOSH        : 1;
  unsigned int    BPRCISH        : 1;
  unsigned int    BPRCNSH        : 1;
  unsigned int    reserved2      : 1;
};

_Static_assert (sizeof (struct __anon_3e8c9) == 0x4, "__anon_3e8c9");

struct __anon_3f65f {
  unsigned int    FIELD        : 8;
  unsigned int    SHCFG        : 2;
  unsigned int    EXIDVALID    : 1;
  unsigned int    MTCFG        : 1;
  unsigned int    MEMATTR      : 4;
  unsigned int    TYPE         : 2;
  unsigned int    NSCFG        : 2;
  unsigned int    RACFG        : 2;
  unsigned int    WACFG        : 2;
  unsigned int    PRIVCFG      : 2;
  unsigned int    INSTCFG      : 2;
  unsigned int    TRANSIENTCFG : 2;
  unsigned int    reserved2    : 2;
};

_Static_assert (sizeof (struct __anon_3f65f) == 0x4, "__anon_3f65f");

struct __anon_3f875 {
  unsigned int    NUMCB       : 8;
  unsigned int    NUMSSDNDXB  : 4;
  unsigned int    SSDTP       : 2;
  unsigned int    reserved    : 1;
  unsigned int    SMCD        : 1;
  unsigned int    NUMS2CB     : 8;
  unsigned int    reserved2   : 4;
  unsigned int    NUMPAGENDXB : 3;
  unsigned int    PAGESIZE    : 1;
};

_Static_assert (sizeof (struct __anon_3f875) == 0x4, "__anon_3f875");

struct __anon_3fc41 {
  unsigned int    SMMU_LOCAL_HALT_REQ : 1;
  unsigned int    SMMU_LOCAL_HALT_ACK : 1;
  unsigned int    reserved            : 30;
};

_Static_assert (sizeof (struct __anon_3fc41) == 0x4, "__anon_3fc41");

union SMMU_HAL_LOCAL_HALT_CTRL_t {
  struct __anon_3fc41    formatted;
  unsigned int           raw;
};

_Static_assert (sizeof (union SMMU_HAL_LOCAL_HALT_CTRL_t) == 0x4, "SMMU_HAL_LOCAL_HALT_CTRL_t");

typedef struct SMMUDeviceConfigEntry_t SMMUDeviceConfigEntry_t;

struct SMMUConfig_t {
  uint32                     numDevices;
  SMMUDeviceConfigEntry_t    *SMMUDeviceConfig;
};

_Static_assert (sizeof (struct SMMUConfig_t) == 0x10, "SMMUConfig_t");

_Static_assert (__builtin_offsetof (struct SMMUConfig_t, numDevices) == 0x0, "SMMUConfig_t.numDevices");

_Static_assert (__builtin_offsetof (struct SMMUConfig_t, SMMUDeviceConfig) == 0x8, "SMMUConfig_t.SMMUDeviceConfig");

typedef struct __anon_smem_funcs_type smem_funcs_type;

enum __anon_smem_state_type {
  SMEM_STATE_UNINITIALIZED    = 0,
  SMEM_STATE_PRE_BOOT_INIT    = 1,
  SMEM_STATE_BOOT_INITIALIZED = 2,
  SMEM_STATE_INITIALIZED      = 3,
};

typedef enum __anon_smem_state_type smem_state_type;

struct __anon_smem_info_type {
  uint8                    *smem_base_addr;
  uint8                    *smem_phys_base_addr;
  uint32                   smem_size;
  uint32                   version;
  uint16                   max_items;
  const smem_funcs_type    *funcs;
  smem_state_type          state;
};

_Static_assert (sizeof (struct __anon_smem_info_type) == 0x30, "__anon_smem_info_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_info_type, smem_base_addr) == 0x0, "__anon_smem_info_type.smem_base_addr");

_Static_assert (__builtin_offsetof (struct __anon_smem_info_type, smem_phys_base_addr) == 0x8, "__anon_smem_info_type.smem_phys_base_addr");

_Static_assert (__builtin_offsetof (struct __anon_smem_info_type, smem_size) == 0x10, "__anon_smem_info_type.smem_size");

_Static_assert (__builtin_offsetof (struct __anon_smem_info_type, version) == 0x14, "__anon_smem_info_type.version");

_Static_assert (__builtin_offsetof (struct __anon_smem_info_type, max_items) == 0x18, "__anon_smem_info_type.max_items");

_Static_assert (__builtin_offsetof (struct __anon_smem_info_type, funcs) == 0x20, "__anon_smem_info_type.funcs");

_Static_assert (__builtin_offsetof (struct __anon_smem_info_type, state) == 0x28, "__anon_smem_info_type.state");

typedef enum __anon_283b smem_mem_type;

typedef int32_t int32;

typedef struct __anon_smem_alloc_params_type smem_alloc_params_type;

struct __anon_smem_funcs_type {
  void     *(*alloc)(
    smem_mem_type,
    uint32
    );
  void     *(*get_addr)(
    smem_mem_type,
    uint32 *
    );
  int32    (*alloc_ex)(
    smem_alloc_params_type *
    );
  int32    (*get_addr_ex)(
    smem_alloc_params_type *
    );
};

_Static_assert (sizeof (struct __anon_smem_funcs_type) == 0x20, "__anon_smem_funcs_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_funcs_type, alloc) == 0x0, "__anon_smem_funcs_type.alloc");

_Static_assert (__builtin_offsetof (struct __anon_smem_funcs_type, get_addr) == 0x8, "__anon_smem_funcs_type.get_addr");

_Static_assert (__builtin_offsetof (struct __anon_smem_funcs_type, alloc_ex) == 0x10, "__anon_smem_funcs_type.alloc_ex");

_Static_assert (__builtin_offsetof (struct __anon_smem_funcs_type, get_addr_ex) == 0x18, "__anon_smem_funcs_type.get_addr_ex");

enum __anon_smem_host_type {
 #if QHYP_SDM855
  SMEM_APPS         = 0,
  SMEM_MODEM        = 1,
  SMEM_ADSP         = 2,
  SMEM_SSC          = 3,
  SMEM_WCN          = 4,
  SMEM_CDSP         = 5,
  SMEM_RPM          = 6,
  SMEM_TZ           = 7,
  SMEM_SPSS         = 8,
  SMEM_HYP          = 9,
  SMEM_NUM_HOSTS    = 10,
  SMEM_Q6           = 2,
  SMEM_RIVA         = 4,
  SMEM_RSVD5        = 5,
  SMEM_COMMON_HOST  = 65534,
  SMEM_INVALID_HOST = 65535,
 #else
  SMEM_APPS         = 0,
  SMEM_MODEM        = 1,
  SMEM_ADSP         = 2,
  SMEM_SSC          = 3,
  SMEM_WCN          = 4,
  SMEM_CDSP         = 5,
  SMEM_RPM          = 6,
  SMEM_TZ           = 7,
  SMEM_SPSS         = 8,
  SMEM_HYP          = 9,
  SMEM_NPU          = 10,
  SMEM_NUM_HOSTS    = 11,
  SMEM_Q6           = 2,
  SMEM_RIVA         = 4,
  SMEM_RSVD5        = 5,
  SMEM_COMMON_HOST  = 65534,
  SMEM_INVALID_HOST = 65535,
 #endif
};

typedef enum __anon_smem_host_type smem_host_type;

struct __anon_smem_alloc_params_type {
  smem_host_type    remote_host;
  smem_mem_type     smem_type;
  uint32            size;
  void              *buffer;
  uint32            flags;
};

_Static_assert (sizeof (struct __anon_smem_alloc_params_type) == 0x20, "__anon_smem_alloc_params_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_alloc_params_type, remote_host) == 0x0, "__anon_smem_alloc_params_type.remote_host");

_Static_assert (__builtin_offsetof (struct __anon_smem_alloc_params_type, smem_type) == 0x4, "__anon_smem_alloc_params_type.smem_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_alloc_params_type, size) == 0x8, "__anon_smem_alloc_params_type.size");

_Static_assert (__builtin_offsetof (struct __anon_smem_alloc_params_type, buffer) == 0x10, "__anon_smem_alloc_params_type.buffer");

_Static_assert (__builtin_offsetof (struct __anon_smem_alloc_params_type, flags) == 0x18, "__anon_smem_alloc_params_type.flags");

struct __anon_smem_heap_info_type {
  uint32    initialized;
  uint32    free_offset;
  uint32    heap_remaining;
  uint32    reserved;
};

_Static_assert (sizeof (struct __anon_smem_heap_info_type) == 0x10, "__anon_smem_heap_info_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_heap_info_type, initialized) == 0x0, "__anon_smem_heap_info_type.initialized");

_Static_assert (__builtin_offsetof (struct __anon_smem_heap_info_type, free_offset) == 0x4, "__anon_smem_heap_info_type.free_offset");

_Static_assert (__builtin_offsetof (struct __anon_smem_heap_info_type, heap_remaining) == 0x8, "__anon_smem_heap_info_type.heap_remaining");

_Static_assert (__builtin_offsetof (struct __anon_smem_heap_info_type, reserved) == 0xc, "__anon_smem_heap_info_type.reserved");

typedef struct __anon_smem_heap_info_type smem_heap_info_type;

struct __anon_smem_static_allocs_type {
  uint32                 proc_comm[16];
  uint32                 version[32];
  smem_heap_info_type    heap_info;
};

_Static_assert (sizeof (struct __anon_smem_static_allocs_type) == 0xd0, "__anon_smem_static_allocs_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_static_allocs_type, proc_comm) == 0x0, "__anon_smem_static_allocs_type.proc_comm");

_Static_assert (__builtin_offsetof (struct __anon_smem_static_allocs_type, version) == 0x40, "__anon_smem_static_allocs_type.version");

_Static_assert (__builtin_offsetof (struct __anon_smem_static_allocs_type, heap_info) == 0xc0, "__anon_smem_static_allocs_type.heap_info");

typedef struct __anon_smem_partition_header_type smem_partition_header_type;

struct __anon_smem_partition_debug_info_type {
  uint32    num_alloc_uncached;
  uint32    num_alloc_cached;
  uint32    num_scan_uncached;
  uint32    num_scan_cached;
};

_Static_assert (sizeof (struct __anon_smem_partition_debug_info_type) == 0x10, "__anon_smem_partition_debug_info_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_debug_info_type, num_alloc_uncached) == 0x0, "__anon_smem_partition_debug_info_type.num_alloc_uncached");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_debug_info_type, num_alloc_cached) == 0x4, "__anon_smem_partition_debug_info_type.num_alloc_cached");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_debug_info_type, num_scan_uncached) == 0x8, "__anon_smem_partition_debug_info_type.num_scan_uncached");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_debug_info_type, num_scan_cached) == 0xc, "__anon_smem_partition_debug_info_type.num_scan_cached");

typedef struct __anon_smem_partition_debug_info_type smem_partition_debug_info_type;

struct __anon_smem_partition_info_type {
  smem_partition_header_type        *header;
  uint32                            size;
  uint32                            size_cacheline;
  uint32                            offset_free_uncached;
  uint32                            offset_free_cached;
  uint32                            offset_mapped_uncached;
  uint32                            offset_mapped_cached;
  smem_partition_debug_info_type    debug_info;
};

_Static_assert (sizeof (struct __anon_smem_partition_info_type) == 0x30, "__anon_smem_partition_info_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_info_type, header) == 0x0, "__anon_smem_partition_info_type.header");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_info_type, size) == 0x8, "__anon_smem_partition_info_type.size");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_info_type, size_cacheline) == 0xc, "__anon_smem_partition_info_type.size_cacheline");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_info_type, offset_free_uncached) == 0x10, "__anon_smem_partition_info_type.offset_free_uncached");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_info_type, offset_free_cached) == 0x14, "__anon_smem_partition_info_type.offset_free_cached");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_info_type, offset_mapped_uncached) == 0x18, "__anon_smem_partition_info_type.offset_mapped_uncached");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_info_type, offset_mapped_cached) == 0x1c, "__anon_smem_partition_info_type.offset_mapped_cached");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_info_type, debug_info) == 0x20, "__anon_smem_partition_info_type.debug_info");

struct __anon_smem_partition_header_type {
  uint32    identifier;
  uint16    host0;
  uint16    host1;
  uint32    size;
  uint32    offset_free_uncached;
  uint32    offset_free_cached;
  uint32    reserved[3];
};

_Static_assert (sizeof (struct __anon_smem_partition_header_type) == 0x20, "__anon_smem_partition_header_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_header_type, identifier) == 0x0, "__anon_smem_partition_header_type.identifier");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_header_type, host0) == 0x4, "__anon_smem_partition_header_type.host0");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_header_type, host1) == 0x6, "__anon_smem_partition_header_type.host1");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_header_type, size) == 0x8, "__anon_smem_partition_header_type.size");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_header_type, offset_free_uncached) == 0xc, "__anon_smem_partition_header_type.offset_free_uncached");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_header_type, offset_free_cached) == 0x10, "__anon_smem_partition_header_type.offset_free_cached");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_header_type, reserved) == 0x14, "__anon_smem_partition_header_type.reserved");

struct __anon_smem_partition_allocation_header_type {
  uint16    canary;
  uint16    smem_type;
  uint32    size;
  uint16    padding_data;
  uint16    padding_header;
  uint32    reserved[1];
};

_Static_assert (sizeof (struct __anon_smem_partition_allocation_header_type) == 0x10, "__anon_smem_partition_allocation_header_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_allocation_header_type, canary) == 0x0, "__anon_smem_partition_allocation_header_type.canary");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_allocation_header_type, smem_type) == 0x2, "__anon_smem_partition_allocation_header_type.smem_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_allocation_header_type, size) == 0x4, "__anon_smem_partition_allocation_header_type.size");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_allocation_header_type, padding_data) == 0x8, "__anon_smem_partition_allocation_header_type.padding_data");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_allocation_header_type, padding_header) == 0xa, "__anon_smem_partition_allocation_header_type.padding_header");

_Static_assert (__builtin_offsetof (struct __anon_smem_partition_allocation_header_type, reserved) == 0xc, "__anon_smem_partition_allocation_header_type.reserved");

struct __anon_smem_toc_entry_type {
  uint32    offset;
  uint32    size;
  uint32    flags;
  uint16    host0;
  uint16    host1;
  uint32    size_cacheline;
  uint32    reserved[3];
  uint32    exclusion_sizes[4];
};

_Static_assert (sizeof (struct __anon_smem_toc_entry_type) == 0x30, "__anon_smem_toc_entry_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_toc_entry_type, offset) == 0x0, "__anon_smem_toc_entry_type.offset");

_Static_assert (__builtin_offsetof (struct __anon_smem_toc_entry_type, size) == 0x4, "__anon_smem_toc_entry_type.size");

_Static_assert (__builtin_offsetof (struct __anon_smem_toc_entry_type, flags) == 0x8, "__anon_smem_toc_entry_type.flags");

_Static_assert (__builtin_offsetof (struct __anon_smem_toc_entry_type, host0) == 0xc, "__anon_smem_toc_entry_type.host0");

_Static_assert (__builtin_offsetof (struct __anon_smem_toc_entry_type, host1) == 0xe, "__anon_smem_toc_entry_type.host1");

_Static_assert (__builtin_offsetof (struct __anon_smem_toc_entry_type, size_cacheline) == 0x10, "__anon_smem_toc_entry_type.size_cacheline");

_Static_assert (__builtin_offsetof (struct __anon_smem_toc_entry_type, reserved) == 0x14, "__anon_smem_toc_entry_type.reserved");

_Static_assert (__builtin_offsetof (struct __anon_smem_toc_entry_type, exclusion_sizes) == 0x20, "__anon_smem_toc_entry_type.exclusion_sizes");

typedef struct __anon_smem_toc_entry_type smem_toc_entry_type;

struct __anon_smem_toc_type {
  uint32                 identifier;
  uint32                 version;
  uint32                 num_entries;
  uint32                 reserved[5];
  smem_toc_entry_type    entry[];
};

_Static_assert (sizeof (struct __anon_smem_toc_type) == 0x20, "__anon_smem_toc_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_toc_type, identifier) == 0x0, "__anon_smem_toc_type.identifier");

_Static_assert (__builtin_offsetof (struct __anon_smem_toc_type, version) == 0x4, "__anon_smem_toc_type.version");

_Static_assert (__builtin_offsetof (struct __anon_smem_toc_type, num_entries) == 0x8, "__anon_smem_toc_type.num_entries");

_Static_assert (__builtin_offsetof (struct __anon_smem_toc_type, reserved) == 0xc, "__anon_smem_toc_type.reserved");

_Static_assert (__builtin_offsetof (struct __anon_smem_toc_type, entry) == 0x20, "__anon_smem_toc_type.entry");

struct __anon_smem_legacy_buf_data_type {
  smem_mem_type    tag;
  uint32           size;
};

_Static_assert (sizeof (struct __anon_smem_legacy_buf_data_type) == 0x8, "__anon_smem_legacy_buf_data_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_legacy_buf_data_type, tag) == 0x0, "__anon_smem_legacy_buf_data_type.tag");

_Static_assert (__builtin_offsetof (struct __anon_smem_legacy_buf_data_type, size) == 0x4, "__anon_smem_legacy_buf_data_type.size");

typedef struct __anon_smem_legacy_allocation_table_type smem_legacy_allocation_table_type;

typedef struct __anon_smem_legacy_buf_data_type smem_legacy_buf_data_type;

struct __anon_smem_legacy_info_type {
  volatile smem_heap_info_type                  *smem_heap_info;
  volatile smem_legacy_allocation_table_type    *smem_allocation_table;
  const smem_legacy_buf_data_type               *smem_buf_data_tbl;
};

_Static_assert (sizeof (struct __anon_smem_legacy_info_type) == 0x18, "__anon_smem_legacy_info_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_legacy_info_type, smem_heap_info) == 0x0, "__anon_smem_legacy_info_type.smem_heap_info");

_Static_assert (__builtin_offsetof (struct __anon_smem_legacy_info_type, smem_allocation_table) == 0x8, "__anon_smem_legacy_info_type.smem_allocation_table");

_Static_assert (__builtin_offsetof (struct __anon_smem_legacy_info_type, smem_buf_data_tbl) == 0x10, "__anon_smem_legacy_info_type.smem_buf_data_tbl");

struct __anon_smem_legacy_allocation_table_type {
  uint32    allocated;
  uint32    offset;
  uint32    size;
  uint32    base_ext;
};

_Static_assert (sizeof (struct __anon_smem_legacy_allocation_table_type) == 0x10, "__anon_smem_legacy_allocation_table_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_legacy_allocation_table_type, allocated) == 0x0, "__anon_smem_legacy_allocation_table_type.allocated");

_Static_assert (__builtin_offsetof (struct __anon_smem_legacy_allocation_table_type, offset) == 0x4, "__anon_smem_legacy_allocation_table_type.offset");

_Static_assert (__builtin_offsetof (struct __anon_smem_legacy_allocation_table_type, size) == 0x8, "__anon_smem_legacy_allocation_table_type.size");

_Static_assert (__builtin_offsetof (struct __anon_smem_legacy_allocation_table_type, base_ext) == 0xc, "__anon_smem_legacy_allocation_table_type.base_ext");

struct __anon_smem_targ_info_type {
  uint32    identifier;
  uint32    smem_size;
  uint64    smem_base_phys_addr;
  uint16    smem_max_items;
  uint16    smem_reserved;
};

_Static_assert (sizeof (struct __anon_smem_targ_info_type) == 0x18, "__anon_smem_targ_info_type");

_Static_assert (__builtin_offsetof (struct __anon_smem_targ_info_type, identifier) == 0x0, "__anon_smem_targ_info_type.identifier");

_Static_assert (__builtin_offsetof (struct __anon_smem_targ_info_type, smem_size) == 0x4, "__anon_smem_targ_info_type.smem_size");

_Static_assert (__builtin_offsetof (struct __anon_smem_targ_info_type, smem_base_phys_addr) == 0x8, "__anon_smem_targ_info_type.smem_base_phys_addr");

_Static_assert (__builtin_offsetof (struct __anon_smem_targ_info_type, smem_max_items) == 0x10, "__anon_smem_targ_info_type.smem_max_items");

_Static_assert (__builtin_offsetof (struct __anon_smem_targ_info_type, smem_reserved) == 0x12, "__anon_smem_targ_info_type.smem_reserved");

enum __anon_Spmi_Result {
  SPMI_SUCCESS                             = 0,
  SPMI_FAILURE_BUS_BUSY                    = 1,
  SPMI_FAILURE_BUS_DISABLED                = 2,
  SPMI_FAILURE_COMMAND_NOT_SUPPORTED       = 3,
  SPMI_FAILURE_COMMAND_NOT_ALLOWED         = 4,
  SPMI_FAILURE_TRANSACTION_FAILED          = 5,
  SPMI_FAILURE_TRANSACTION_DENIED          = 6,
  SPMI_FAILURE_TRANSACTION_DROPPED         = 7,
  SPMI_FAILURE_TRANSACTION_TIMEOUT         = 8,
  SPMI_FAILURE_SERIAL_CLK_IS_OFF           = 9,
  SPMI_FAILURE_AHB_CLK_IS_OFF              = 10,
  SPMI_FAILURE_FUNCTIONALITY_NOT_SUPPORTED = 11,
  SPMI_FAILURE_INVALID_PARAMETER           = 12,
  SPMI_FAILURE_INIT_FAILED                 = 13,
  SPMI_FAILURE_NOT_INITIALIZED             = 14,
  SPMI_FAILURE_INVALID_BUFFER              = 15,
  SPMI_FAILURE_TOO_MANY_ENTRIES            = 16,
  SPMI_FAILURE_NOT_ENOUGH_RGS              = 17,
  SPMI_FAILURE_INVALID_BUS_ID              = 18,
  SPMI_FAILURE_INVALID_MASTER_ID           = 19,
  SPMI_FAILURE_INVALID_SLAVE_ID            = 20,
  SPMI_FAILURE_INVALID_ADDRESS             = 21,
  SPMI_FAILURE_INVALID_PERIPH_ID           = 22,
  SPMI_FAILURE_INVALID_PORT_ID             = 23,
  SPMI_FAILURE_INVALID_OWNER               = 24,
  SPMI_FAILURE_INVALID_CHAN_NUM            = 25,
  SPMI_FAILURE_CHANNEL_RESERVED            = 26,
  SPMI_FAILURE_CHANNEL_NOT_FOUND           = 27,
  SPMI_FAILURE_MEMORY_NOT_AVAILABLE        = 28,
  SPMI_FAILURE_INVALID_TOKEN               = 29,
  SPMI_RESULT_MAX                          = 30,
};

enum __anon_Spmi_AccessPriority {
  SPMI_ACCESS_PRIORITY_LOW   = 0,
  SPMI_ACCESS_PRIORITY_HIGH  = 1,
  SPMI_ACCESS_PRIORITY_COUNT = 2,
};

struct __anon_pm_reg_data_type {
  uint8     sid;
  uint8     val;
  uint32    addr;
};

_Static_assert (sizeof (struct __anon_pm_reg_data_type) == 0x8, "__anon_pm_reg_data_type");

_Static_assert (__builtin_offsetof (struct __anon_pm_reg_data_type, sid) == 0x0, "__anon_pm_reg_data_type.sid");

_Static_assert (__builtin_offsetof (struct __anon_pm_reg_data_type, val) == 0x1, "__anon_pm_reg_data_type.val");

_Static_assert (__builtin_offsetof (struct __anon_pm_reg_data_type, addr) == 0x4, "__anon_pm_reg_data_type.addr");

enum __anon_439a2 {
  PM_OFF     = 0,
  PM_ON      = 1,
  PM_INVALID = 2,
};

enum __anon_SpmiBusCfg_OwnerMask {
  SPMI_OWNER_NONE    = 0,
  SPMI_OWNER_APPS    = 1,
  SPMI_OWNER_TZ      = 2,
  SPMI_OWNER_MSS     = 4,
  SPMI_OWNER_LPASS   = 8,
  SPMI_OWNER_AOP     = 16,
  SPMI_OWNER_SSC     = 32,
  SPMI_OWNER_SECPROC = 64,
  SPMI_OWNER_FETCHER = 128,
  SPMI_OWNER_INVALID = 32768,
};

struct __anon_pm_spmi_rpu_type {
  uint16    pm_ppid;
  uint16    pm_apid;
  uint16    pm_flag;
  uint16    pm_read_write_vmid;
};

_Static_assert (sizeof (struct __anon_pm_spmi_rpu_type) == 0x8, "__anon_pm_spmi_rpu_type");

_Static_assert (__builtin_offsetof (struct __anon_pm_spmi_rpu_type, pm_ppid) == 0x0, "__anon_pm_spmi_rpu_type.pm_ppid");

_Static_assert (__builtin_offsetof (struct __anon_pm_spmi_rpu_type, pm_apid) == 0x2, "__anon_pm_spmi_rpu_type.pm_apid");

_Static_assert (__builtin_offsetof (struct __anon_pm_spmi_rpu_type, pm_flag) == 0x4, "__anon_pm_spmi_rpu_type.pm_flag");

_Static_assert (__builtin_offsetof (struct __anon_pm_spmi_rpu_type, pm_read_write_vmid) == 0x6, "__anon_pm_spmi_rpu_type.pm_read_write_vmid");

struct __anon_SpmiBusCfg_ChannelCfg {
  uint8     slaveId;
  uint8     periphId;
  uint16    irqOwnerMask;
  uint16    periphOwnerMask;
};

_Static_assert (sizeof (struct __anon_SpmiBusCfg_ChannelCfg) == 0x6, "__anon_SpmiBusCfg_ChannelCfg");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_ChannelCfg, slaveId) == 0x0, "__anon_SpmiBusCfg_ChannelCfg.slaveId");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_ChannelCfg, periphId) == 0x1, "__anon_SpmiBusCfg_ChannelCfg.periphId");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_ChannelCfg, irqOwnerMask) == 0x2, "__anon_SpmiBusCfg_ChannelCfg.irqOwnerMask");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_ChannelCfg, periphOwnerMask) == 0x4, "__anon_SpmiBusCfg_ChannelCfg.periphOwnerMask");

typedef enum __anon_SpmiBusCfg_OwnerMask SpmiBusCfg_OwnerMask;

struct __anon_SpmiBusCfg_RGConfig {
  SpmiBusCfg_OwnerMask    ownerMask;
  uint32                  startAddr;
  uint32                  size;
  uint16                  startIdx;
  uint16                  endIdx;
};

_Static_assert (sizeof (struct __anon_SpmiBusCfg_RGConfig) == 0x10, "__anon_SpmiBusCfg_RGConfig");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_RGConfig, ownerMask) == 0x0, "__anon_SpmiBusCfg_RGConfig.ownerMask");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_RGConfig, startAddr) == 0x4, "__anon_SpmiBusCfg_RGConfig.startAddr");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_RGConfig, size) == 0x8, "__anon_SpmiBusCfg_RGConfig.size");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_RGConfig, startIdx) == 0xc, "__anon_SpmiBusCfg_RGConfig.startIdx");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_RGConfig, endIdx) == 0xe, "__anon_SpmiBusCfg_RGConfig.endIdx");

union __anon_44651 {
  byte          *pbVal;
  char          *pszVal;
  uint32        dwVal;
  uint32        *pdwVal;
  const void    *pStruct;
};

_Static_assert (sizeof (union __anon_44651) == 0x8, "__anon_44651");

typedef struct __anon_ACMapAttributesType ACMapAttributesType;

struct __anon_pm_hyp_map_type {
  ACVirtualMachineId     vm_id;
  ACMapAttributesType    ac_attr;
};

_Static_assert (sizeof (struct __anon_pm_hyp_map_type) == 0x30, "__anon_pm_hyp_map_type");

_Static_assert (__builtin_offsetof (struct __anon_pm_hyp_map_type, vm_id) == 0x0, "__anon_pm_hyp_map_type.vm_id");

_Static_assert (__builtin_offsetof (struct __anon_pm_hyp_map_type, ac_attr) == 0x8, "__anon_pm_hyp_map_type.ac_attr");

typedef struct _SpmiBusIsrConfig SpmiBusIsrConfig;

typedef enum __anon_Spmi_Result Spmi_Result;

enum __anon_PmicArbCmd {
  PMIC_ARB_CMD_EXTENDED_REG_WRITE_LONG  = 0,
  PMIC_ARB_CMD_EXTENDED_REG_READ_LONG   = 1,
  PMIC_ARB_CMD_EXTENDED_REG_WRITE       = 2,
  PMIC_ARB_CMD_RESET                    = 3,
  PMIC_ARB_CMD_SLEEP                    = 4,
  PMIC_ARB_CMD_SHUTDOWN                 = 5,
  PMIC_ARB_CMD_WAKEUP                   = 6,
  PMIC_ARB_CMD_AUTHENTICATE             = 7,
  PMIC_ARB_CMD_MASTER_READ              = 8,
  PMIC_ARB_CMD_MASTER_WRITE             = 9,
  PMIC_ARB_CMD_TRANSFER_BUS_OWNERSHIP   = 10,
  PMIC_ARB_CMD_DEVICE_DESC_BLOCK_MASTER = 11,
  PMIC_ARB_CMD_DEVICE_DESC_BLOCK_SLAVE  = 12,
  PMIC_ARB_CMD_EXTENDED_REGISTER_READ   = 13,
  PMIC_ARB_CMD_REGISTER_WRITE           = 14,
  PMIC_ARB_CMD_REGISTER_READ            = 15,
  PMIC_ARB_CMD_REGISTER_0_WRITE         = 16,
  PMIC_ARB_CMD_MAX                      = 17,
};

typedef enum __anon_PmicArbCmd PmicArbCmd;

enum __anon_BusDbgState {
  NOT_SET  = 0,
  STARTED  = 1,
  FINISHED = 2,
};

typedef enum __anon_BusDbgState BusDbgState;

struct __anon_BusDbgInfo {
  uint8          vsid;
  uint16         pid;
  uint8          data0;
  Spmi_Result    result;
  PmicArbCmd     cmd;
  uint8          dataLen;
  uint64         startTime;
  uint32         duration;
  uint8          tries;
  BusDbgState    state;
};

_Static_assert (sizeof (struct __anon_BusDbgInfo) == 0x30, "__anon_BusDbgInfo");

_Static_assert (__builtin_offsetof (struct __anon_BusDbgInfo, vsid) == 0x0, "__anon_BusDbgInfo.vsid");

_Static_assert (__builtin_offsetof (struct __anon_BusDbgInfo, pid) == 0x2, "__anon_BusDbgInfo.pid");

_Static_assert (__builtin_offsetof (struct __anon_BusDbgInfo, data0) == 0x4, "__anon_BusDbgInfo.data0");

_Static_assert (__builtin_offsetof (struct __anon_BusDbgInfo, result) == 0x8, "__anon_BusDbgInfo.result");

_Static_assert (__builtin_offsetof (struct __anon_BusDbgInfo, cmd) == 0xc, "__anon_BusDbgInfo.cmd");

_Static_assert (__builtin_offsetof (struct __anon_BusDbgInfo, dataLen) == 0x10, "__anon_BusDbgInfo.dataLen");

_Static_assert (__builtin_offsetof (struct __anon_BusDbgInfo, startTime) == 0x18, "__anon_BusDbgInfo.startTime");

_Static_assert (__builtin_offsetof (struct __anon_BusDbgInfo, duration) == 0x20, "__anon_BusDbgInfo.duration");

_Static_assert (__builtin_offsetof (struct __anon_BusDbgInfo, tries) == 0x24, "__anon_BusDbgInfo.tries");

_Static_assert (__builtin_offsetof (struct __anon_BusDbgInfo, state) == 0x28, "__anon_BusDbgInfo.state");

typedef struct __anon_BusDbgInfo BusDbgInfo;

struct __anon_PmicArbHwStatus {
  uint32    irqStatus;
  uint32    geniStatus;
  uint32    geniCtrl;
};

_Static_assert (sizeof (struct __anon_PmicArbHwStatus) == 0xc, "__anon_PmicArbHwStatus");

_Static_assert (__builtin_offsetof (struct __anon_PmicArbHwStatus, irqStatus) == 0x0, "__anon_PmicArbHwStatus.irqStatus");

_Static_assert (__builtin_offsetof (struct __anon_PmicArbHwStatus, geniStatus) == 0x4, "__anon_PmicArbHwStatus.geniStatus");

_Static_assert (__builtin_offsetof (struct __anon_PmicArbHwStatus, geniCtrl) == 0x8, "__anon_PmicArbHwStatus.geniCtrl");

typedef struct __anon_PmicArbHwStatus PmicArbHwStatus;

struct __anon_BusErrDbgInfo {
  BusDbgInfo         info;
  PmicArbHwStatus    hwStatus;
};

_Static_assert (sizeof (struct __anon_BusErrDbgInfo) == 0x40, "__anon_BusErrDbgInfo");

_Static_assert (__builtin_offsetof (struct __anon_BusErrDbgInfo, info) == 0x0, "__anon_BusErrDbgInfo.info");

_Static_assert (__builtin_offsetof (struct __anon_BusErrDbgInfo, hwStatus) == 0x30, "__anon_BusErrDbgInfo.hwStatus");

typedef struct __anon_BusErrDbgInfo BusErrDbgInfo;

struct __anon_IsrDbgInfo {
  uint8     busId;
  uint16    channel;
  uint8     mask;
  uint64    startTime;
  uint32    duration;
};

_Static_assert (sizeof (struct __anon_IsrDbgInfo) == 0x18, "__anon_IsrDbgInfo");

_Static_assert (__builtin_offsetof (struct __anon_IsrDbgInfo, busId) == 0x0, "__anon_IsrDbgInfo.busId");

_Static_assert (__builtin_offsetof (struct __anon_IsrDbgInfo, channel) == 0x2, "__anon_IsrDbgInfo.channel");

_Static_assert (__builtin_offsetof (struct __anon_IsrDbgInfo, mask) == 0x4, "__anon_IsrDbgInfo.mask");

_Static_assert (__builtin_offsetof (struct __anon_IsrDbgInfo, startTime) == 0x8, "__anon_IsrDbgInfo.startTime");

_Static_assert (__builtin_offsetof (struct __anon_IsrDbgInfo, duration) == 0x10, "__anon_IsrDbgInfo.duration");

typedef struct __anon_IsrDbgInfo IsrDbgInfo;

struct __anon_SpmiBusDebugInfo {
  uint8            busIdx;
  uint8            errorIdx;
  uint8            isrIdx;
  BusDbgInfo       busTrans[10];
  BusErrDbgInfo    errorTrans[5];
  IsrDbgInfo       isrTrans[10];
  uint16           rsltCnt[30];
  boolean          syncFlag;
};

_Static_assert (sizeof (struct __anon_SpmiBusDebugInfo) == 0x458, "__anon_SpmiBusDebugInfo");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusDebugInfo, busIdx) == 0x0, "__anon_SpmiBusDebugInfo.busIdx");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusDebugInfo, errorIdx) == 0x1, "__anon_SpmiBusDebugInfo.errorIdx");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusDebugInfo, isrIdx) == 0x2, "__anon_SpmiBusDebugInfo.isrIdx");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusDebugInfo, busTrans) == 0x8, "__anon_SpmiBusDebugInfo.busTrans");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusDebugInfo, errorTrans) == 0x1e8, "__anon_SpmiBusDebugInfo.errorTrans");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusDebugInfo, isrTrans) == 0x328, "__anon_SpmiBusDebugInfo.isrTrans");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusDebugInfo, rsltCnt) == 0x418, "__anon_SpmiBusDebugInfo.rsltCnt");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusDebugInfo, syncFlag) == 0x454, "__anon_SpmiBusDebugInfo.syncFlag");

typedef struct __anon_SpmiBusDebugInfo SpmiBusDebugInfo;

typedef struct SpmiInfo SpmiInfo;

struct __anon_SpmiDrv {
  boolean             initialized;
  uint16              uid;
  SpmiBusIsrConfig    ***isrTable;
  SpmiBusDebugInfo    debug;
  SpmiInfo            *pSpmiInfo;
};

_Static_assert (sizeof (struct __anon_SpmiDrv) == 0x470, "__anon_SpmiDrv");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDrv, initialized) == 0x0, "__anon_SpmiDrv.initialized");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDrv, uid) == 0x2, "__anon_SpmiDrv.uid");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDrv, isrTable) == 0x8, "__anon_SpmiDrv.isrTable");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDrv, debug) == 0x10, "__anon_SpmiDrv.debug");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDrv, pSpmiInfo) == 0x468, "__anon_SpmiDrv.pSpmiInfo");

typedef void *(*SpmiIsr)(
  void *,
  uint32
  );

struct _SpmiBusIsrConfig {
  SpmiIsr                     isr;
  const void                  *ctx;
  uint8                       bid;
  uint16                      chan;
  uint8                       mask;
  uint16                      id;
  struct _SpmiBusIsrConfig    *next;
};

_Static_assert (sizeof (struct _SpmiBusIsrConfig) == 0x20, "_SpmiBusIsrConfig");

_Static_assert (__builtin_offsetof (struct _SpmiBusIsrConfig, isr) == 0x0, "_SpmiBusIsrConfig.isr");

_Static_assert (__builtin_offsetof (struct _SpmiBusIsrConfig, ctx) == 0x8, "_SpmiBusIsrConfig.ctx");

_Static_assert (__builtin_offsetof (struct _SpmiBusIsrConfig, bid) == 0x10, "_SpmiBusIsrConfig.bid");

_Static_assert (__builtin_offsetof (struct _SpmiBusIsrConfig, chan) == 0x12, "_SpmiBusIsrConfig.chan");

_Static_assert (__builtin_offsetof (struct _SpmiBusIsrConfig, mask) == 0x14, "_SpmiBusIsrConfig.mask");

_Static_assert (__builtin_offsetof (struct _SpmiBusIsrConfig, id) == 0x16, "_SpmiBusIsrConfig.id");

_Static_assert (__builtin_offsetof (struct _SpmiBusIsrConfig, next) == 0x18, "_SpmiBusIsrConfig.next");

typedef void (*PmicArbIsrCallback)(
  uint8,
  uint16,
  uint8
  );

typedef struct __anon_SpmiDevInfo SpmiDevInfo;

struct SpmiInfo {
  uint8                 owner;
  boolean               hasInterruptSupport;
  PmicArbIsrCallback    isrCallback;
  uint16                rgOwnerMask;
  uint8                 uNumDevices;
  SpmiDevInfo           *devices;
};

_Static_assert (sizeof (struct SpmiInfo) == 0x20, "SpmiInfo");

_Static_assert (__builtin_offsetof (struct SpmiInfo, owner) == 0x0, "SpmiInfo.owner");

_Static_assert (__builtin_offsetof (struct SpmiInfo, hasInterruptSupport) == 0x1, "SpmiInfo.hasInterruptSupport");

_Static_assert (__builtin_offsetof (struct SpmiInfo, isrCallback) == 0x8, "SpmiInfo.isrCallback");

_Static_assert (__builtin_offsetof (struct SpmiInfo, rgOwnerMask) == 0x10, "SpmiInfo.rgOwnerMask");

_Static_assert (__builtin_offsetof (struct SpmiInfo, uNumDevices) == 0x12, "SpmiInfo.uNumDevices");

_Static_assert (__builtin_offsetof (struct SpmiInfo, devices) == 0x18, "SpmiInfo.devices");

typedef struct __anon_ChannelMapEntry ChannelMapEntry;

typedef struct SpmiDeviceGenerics SpmiDeviceGenerics;

struct __anon_SpmiDevInfo {
  uint8                 *baseAddrs;
  uint8                 uDevIdx;
  uint16                reservedChan;
  uint16                nextChanIdx;
  boolean               reservedChanEn;
  boolean               dynamicChannelMode;
  uint16                *periphMap;
  ChannelMapEntry       *channelMap;
  uint16                *ownerMaskMap;
  SpmiDeviceGenerics    *pGenerics;
  void                  *target;
};

_Static_assert (sizeof (struct __anon_SpmiDevInfo) == 0x38, "__anon_SpmiDevInfo");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDevInfo, baseAddrs) == 0x0, "__anon_SpmiDevInfo.baseAddrs");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDevInfo, uDevIdx) == 0x8, "__anon_SpmiDevInfo.uDevIdx");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDevInfo, reservedChan) == 0xa, "__anon_SpmiDevInfo.reservedChan");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDevInfo, nextChanIdx) == 0xc, "__anon_SpmiDevInfo.nextChanIdx");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDevInfo, reservedChanEn) == 0xe, "__anon_SpmiDevInfo.reservedChanEn");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDevInfo, dynamicChannelMode) == 0xf, "__anon_SpmiDevInfo.dynamicChannelMode");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDevInfo, periphMap) == 0x10, "__anon_SpmiDevInfo.periphMap");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDevInfo, channelMap) == 0x18, "__anon_SpmiDevInfo.channelMap");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDevInfo, ownerMaskMap) == 0x20, "__anon_SpmiDevInfo.ownerMaskMap");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDevInfo, pGenerics) == 0x28, "__anon_SpmiDevInfo.pGenerics");

_Static_assert (__builtin_offsetof (struct __anon_SpmiDevInfo, target) == 0x30, "__anon_SpmiDevInfo.target");

struct __anon_ChannelMapEntry {
  uint8     sid          : 5;
  uint8     owner        : 5;
  uint8     irqOwnerFlag : 1;
  uint16    vrmId        : 10;
  uint16    nextIdx      : 11;
};

_Static_assert (sizeof (struct __anon_ChannelMapEntry) == 0x6, "__anon_ChannelMapEntry");

struct SpmiDeviceGenerics {
  uint16    mNumChannels;
  uint16    mNumPortPriorities;
  uint16    mNumPvcPorts;
  uint16    mNumPvcPortPPIDs;
  uint16    mNumMasters;
  uint16    mNumProgRamRegs;
  uint16    mNumPicAccStatusRegs;
  uint16    mNumVrmIds;
  uint16    mNumMgpiPorts;
};

_Static_assert (sizeof (struct SpmiDeviceGenerics) == 0x12, "SpmiDeviceGenerics");

_Static_assert (__builtin_offsetof (struct SpmiDeviceGenerics, mNumChannels) == 0x0, "SpmiDeviceGenerics.mNumChannels");

_Static_assert (__builtin_offsetof (struct SpmiDeviceGenerics, mNumPortPriorities) == 0x2, "SpmiDeviceGenerics.mNumPortPriorities");

_Static_assert (__builtin_offsetof (struct SpmiDeviceGenerics, mNumPvcPorts) == 0x4, "SpmiDeviceGenerics.mNumPvcPorts");

_Static_assert (__builtin_offsetof (struct SpmiDeviceGenerics, mNumPvcPortPPIDs) == 0x6, "SpmiDeviceGenerics.mNumPvcPortPPIDs");

_Static_assert (__builtin_offsetof (struct SpmiDeviceGenerics, mNumMasters) == 0x8, "SpmiDeviceGenerics.mNumMasters");

_Static_assert (__builtin_offsetof (struct SpmiDeviceGenerics, mNumProgRamRegs) == 0xa, "SpmiDeviceGenerics.mNumProgRamRegs");

_Static_assert (__builtin_offsetof (struct SpmiDeviceGenerics, mNumPicAccStatusRegs) == 0xc, "SpmiDeviceGenerics.mNumPicAccStatusRegs");

_Static_assert (__builtin_offsetof (struct SpmiDeviceGenerics, mNumVrmIds) == 0xe, "SpmiDeviceGenerics.mNumVrmIds");

_Static_assert (__builtin_offsetof (struct SpmiDeviceGenerics, mNumMgpiPorts) == 0x10, "SpmiDeviceGenerics.mNumMgpiPorts");

enum __anon_Spmi_Command {
  SPMI_COMMAND_RESET    = 0,
  SPMI_COMMAND_SLEEP    = 1,
  SPMI_COMMAND_SHUTDOWN = 2,
  SPMI_COMMAND_WAKEUP   = 3,
  SPMI_COMMAND_COUNT    = 4,
};

enum __anon_44f7e {
  SPMI_CLK_OFF                  = 0,
  SPMI_CLK_ON                   = 1,
  SPMI_CLK_STATUS_NOT_SUPPORTED = 2,
};

struct __anon_SpmiToken {
  uint8     bid;
  uint16    chan;
  uint32    id;
};

_Static_assert (sizeof (struct __anon_SpmiToken) == 0x8, "__anon_SpmiToken");

_Static_assert (__builtin_offsetof (struct __anon_SpmiToken, bid) == 0x0, "__anon_SpmiToken.bid");

_Static_assert (__builtin_offsetof (struct __anon_SpmiToken, chan) == 0x2, "__anon_SpmiToken.chan");

_Static_assert (__builtin_offsetof (struct __anon_SpmiToken, id) == 0x4, "__anon_SpmiToken.id");

enum __anon_46bbe {
  SPMI_CFG_NONE    = 0,
  SPMI_CFG_FULL    = 1,
  SPMI_CFG_MINIMAL = 2,
};

struct __anon_SpmiBusCfg_InternalChnlCfg {
  uint8      slaveId;
  uint8      periphId;
  uint16     channel;
  boolean    irqOwnerFlag;
  uint8      periphOwner;
};

_Static_assert (sizeof (struct __anon_SpmiBusCfg_InternalChnlCfg) == 0x6, "__anon_SpmiBusCfg_InternalChnlCfg");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_InternalChnlCfg, slaveId) == 0x0, "__anon_SpmiBusCfg_InternalChnlCfg.slaveId");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_InternalChnlCfg, periphId) == 0x1, "__anon_SpmiBusCfg_InternalChnlCfg.periphId");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_InternalChnlCfg, channel) == 0x2, "__anon_SpmiBusCfg_InternalChnlCfg.channel");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_InternalChnlCfg, irqOwnerFlag) == 0x4, "__anon_SpmiBusCfg_InternalChnlCfg.irqOwnerFlag");

_Static_assert (__builtin_offsetof (struct __anon_SpmiBusCfg_InternalChnlCfg, periphOwner) == 0x5, "__anon_SpmiBusCfg_InternalChnlCfg.periphOwner");

enum __anon_ChipInfoIdType {
 #if QHYP_SDM855
  CHIPINFO_ID_UNKNOWN            = 0,
  CHIPINFO_ID_MDM1000            = 1,
  CHIPINFO_ID_ESM6235            = 2,
  CHIPINFO_ID_QSC6240            = 3,
  CHIPINFO_ID_MSM6245            = 4,
  CHIPINFO_ID_MSM6255            = 5,
  CHIPINFO_ID_MSM6255A           = 6,
  CHIPINFO_ID_MSM6260            = 7,
  CHIPINFO_ID_MSM6246            = 8,
  CHIPINFO_ID_QSC6270            = 9,
  CHIPINFO_ID_MSM6280            = 10,
  CHIPINFO_ID_MSM6290            = 11,
  CHIPINFO_ID_MSM7200            = 12,
  CHIPINFO_ID_MSM7201            = 13,
  CHIPINFO_ID_ESM7205            = 14,
  CHIPINFO_ID_ESM7206            = 15,
  CHIPINFO_ID_MSM7200A           = 16,
  CHIPINFO_ID_MSM7201A           = 17,
  CHIPINFO_ID_ESM7205A           = 18,
  CHIPINFO_ID_ESM7206A           = 19,
  CHIPINFO_ID_ESM7225            = 20,
  CHIPINFO_ID_MSM7225            = 21,
  CHIPINFO_ID_MSM7500            = 22,
  CHIPINFO_ID_MSM7500A           = 23,
  CHIPINFO_ID_MSM7525            = 24,
  CHIPINFO_ID_MSM7600            = 25,
  CHIPINFO_ID_MSM7601            = 26,
  CHIPINFO_ID_MSM7625            = 27,
  CHIPINFO_ID_MSM7800            = 28,
  CHIPINFO_ID_MDM8200            = 29,
  CHIPINFO_ID_QSD8650            = 30,
  CHIPINFO_ID_MDM8900            = 31,
  CHIPINFO_ID_QST1000            = 32,
  CHIPINFO_ID_QST1005            = 33,
  CHIPINFO_ID_QST1100            = 34,
  CHIPINFO_ID_QST1105            = 35,
  CHIPINFO_ID_QST1500            = 40,
  CHIPINFO_ID_QST1600            = 41,
  CHIPINFO_ID_QST1700            = 42,
  CHIPINFO_ID_QSD8250            = 36,
  CHIPINFO_ID_QSD8550            = 37,
  CHIPINFO_ID_QSD8850            = 38,
  CHIPINFO_ID_MDM2000            = 39,
  CHIPINFO_ID_MSM7227            = 43,
  CHIPINFO_ID_MSM7627            = 44,
  CHIPINFO_ID_QSC6165            = 45,
  CHIPINFO_ID_QSC6175            = 46,
  CHIPINFO_ID_QSC6185            = 47,
  CHIPINFO_ID_QSC6195            = 48,
  CHIPINFO_ID_QSC6285            = 49,
  CHIPINFO_ID_QSC6295            = 50,
  CHIPINFO_ID_QSC6695            = 51,
  CHIPINFO_ID_ESM6246            = 52,
  CHIPINFO_ID_ESM6290            = 53,
  CHIPINFO_ID_ESC6270            = 54,
  CHIPINFO_ID_ESC6240            = 55,
  CHIPINFO_ID_MDM8220            = 56,
  CHIPINFO_ID_MDM9200            = 57,
  CHIPINFO_ID_MDM9600            = 58,
  CHIPINFO_ID_MSM7630            = 59,
  CHIPINFO_ID_MSM7230            = 60,
  CHIPINFO_ID_ESM7227            = 61,
  CHIPINFO_ID_MSM7625D1          = 62,
  CHIPINFO_ID_MSM7225D1          = 63,
  CHIPINFO_ID_QSD8250A           = 64,
  CHIPINFO_ID_QSD8650A           = 65,
  CHIPINFO_ID_MSM7625D2          = 66,
  CHIPINFO_ID_MSM7227D1          = 67,
  CHIPINFO_ID_MSM7627D1          = 68,
  CHIPINFO_ID_MSM7627D2          = 69,
  CHIPINFO_ID_MSM8260            = 70,
  CHIPINFO_ID_MSM8660            = 71,
  CHIPINFO_ID_MDM8200A           = 72,
  CHIPINFO_ID_QSC6155            = 73,
  CHIPINFO_ID_MSM8255            = 74,
  CHIPINFO_ID_MSM8655            = 75,
  CHIPINFO_ID_ESC6295            = 76,
  CHIPINFO_ID_MDM3000            = 77,
  CHIPINFO_ID_MDM6200            = 78,
  CHIPINFO_ID_MDM6600            = 79,
  CHIPINFO_ID_MDM6210            = 80,
  CHIPINFO_ID_MDM6610            = 81,
  CHIPINFO_ID_QSD8672            = 82,
  CHIPINFO_ID_MDM6215            = 83,
  CHIPINFO_ID_MDM6615            = 84,
  CHIPINFO_ID_APQ8055            = 85,
  CHIPINFO_ID_APQ8060            = 86,
  CHIPINFO_ID_MSM8960            = 87,
  CHIPINFO_ID_MSM7225A           = 88,
  CHIPINFO_ID_MSM7625A           = 89,
  CHIPINFO_ID_MSM7227A           = 90,
  CHIPINFO_ID_MSM7627A           = 91,
  CHIPINFO_ID_ESM7227A           = 92,
  CHIPINFO_ID_QSC6195D2          = 93,
  CHIPINFO_ID_FSM9200            = 94,
  CHIPINFO_ID_FSM9800            = 95,
  CHIPINFO_ID_MSM7225AD1         = 96,
  CHIPINFO_ID_MSM7227AD1         = 97,
  CHIPINFO_ID_MSM7225AA          = 98,
  CHIPINFO_ID_MSM7225AAD1        = 99,
  CHIPINFO_ID_MSM7625AA          = 100,
  CHIPINFO_ID_MSM7227AA          = 101,
  CHIPINFO_ID_MSM7227AAD1        = 102,
  CHIPINFO_ID_MSM7627AA          = 103,
  CHIPINFO_ID_MDM9615            = 104,
  CHIPINFO_ID_MDM9615M           = 104,
  CHIPINFO_ID_MDM8215            = 106,
  CHIPINFO_ID_MDM9215            = 107,
  CHIPINFO_ID_MDM9215M           = 107,
  CHIPINFO_ID_APQ8064            = 109,
  CHIPINFO_ID_QSC6270D1          = 110,
  CHIPINFO_ID_QSC6240D1          = 111,
  CHIPINFO_ID_ESC6270D1          = 112,
  CHIPINFO_ID_ESC6240D1          = 113,
  CHIPINFO_ID_MDM6270            = 114,
  CHIPINFO_ID_MDM6270D1          = 115,
  CHIPINFO_ID_MSM8930            = 116,
  CHIPINFO_ID_MSM8630            = 117,
  CHIPINFO_ID_MSM8230            = 118,
  CHIPINFO_ID_APQ8030            = 119,
  CHIPINFO_ID_MSM8627            = 120,
  CHIPINFO_ID_MSM8227            = 121,
  CHIPINFO_ID_MSM8660A           = 122,
  CHIPINFO_ID_MSM8260A           = 123,
  CHIPINFO_ID_APQ8060A           = 124,
  CHIPINFO_ID_MPQ8062            = 125,
  CHIPINFO_ID_MSM8974            = 126,
  CHIPINFO_ID_MSM8225            = 127,
  CHIPINFO_ID_MSM8225D1          = 128,
  CHIPINFO_ID_MSM8625            = 129,
  CHIPINFO_ID_MPQ8064            = 130,
  CHIPINFO_ID_MSM7225AB          = 131,
  CHIPINFO_ID_MSM7225ABD1        = 132,
  CHIPINFO_ID_MSM7625AB          = 133,
  CHIPINFO_ID_MDM9625            = 134,
  CHIPINFO_ID_MSM7125A           = 135,
  CHIPINFO_ID_MSM7127A           = 136,
  CHIPINFO_ID_MSM8125AB          = 137,
  CHIPINFO_ID_MSM8960AB          = 138,
  CHIPINFO_ID_APQ8060AB          = 139,
  CHIPINFO_ID_MSM8260AB          = 140,
  CHIPINFO_ID_MSM8660AB          = 141,
  CHIPINFO_ID_MSM8930AA          = 142,
  CHIPINFO_ID_MSM8630AA          = 143,
  CHIPINFO_ID_MSM8230AA          = 144,
  CHIPINFO_ID_MSM8626            = 145,
  CHIPINFO_ID_MPQ8092            = 146,
  CHIPINFO_ID_MSM8610            = 147,
  CHIPINFO_ID_MDM8225            = 148,
  CHIPINFO_ID_MDM9225            = 149,
  CHIPINFO_ID_MDM9225M           = 150,
  CHIPINFO_ID_MDM8225M           = 151,
  CHIPINFO_ID_MDM9625M           = 152,
  CHIPINFO_ID_APQ8064_V2PRIME    = 153,
  CHIPINFO_ID_MSM8930AB          = 154,
  CHIPINFO_ID_MSM8630AB          = 155,
  CHIPINFO_ID_MSM8230AB          = 156,
  CHIPINFO_ID_APQ8030AB          = 157,
  CHIPINFO_ID_MSM8226            = 158,
  CHIPINFO_ID_MSM8526            = 159,
  CHIPINFO_ID_APQ8030AA          = 160,
  CHIPINFO_ID_MSM8110            = 161,
  CHIPINFO_ID_MSM8210            = 162,
  CHIPINFO_ID_MSM8810            = 163,
  CHIPINFO_ID_MSM8212            = 164,
  CHIPINFO_ID_MSM8612            = 165,
  CHIPINFO_ID_MSM8112            = 166,
  CHIPINFO_ID_MSM8125            = 167,
  CHIPINFO_ID_MSM8225Q           = 168,
  CHIPINFO_ID_MSM8625Q           = 169,
  CHIPINFO_ID_MSM8125Q           = 170,
  CHIPINFO_ID_MDM9310            = 171,
  CHIPINFO_ID_APQ8064_SLOW_PRIME = 172,
  CHIPINFO_ID_MDM8110M           = 173,
  CHIPINFO_ID_MDM8615M           = 174,
  CHIPINFO_ID_MDM9320            = 175,
  CHIPINFO_ID_MDM9225_1          = 176,
  CHIPINFO_ID_MDM9225M_1         = 177,
  CHIPINFO_ID_APQ8084            = 178,
  CHIPINFO_ID_MSM8130            = 179,
  CHIPINFO_ID_MSM8130AA          = 180,
  CHIPINFO_ID_MSM8130AB          = 181,
  CHIPINFO_ID_MSM8627AA          = 182,
  CHIPINFO_ID_MSM8227AA          = 183,
  CHIPINFO_ID_APQ8074            = 184,
  CHIPINFO_ID_MSM8274            = 185,
  CHIPINFO_ID_MSM8674            = 186,
  CHIPINFO_ID_MDM9635            = 187,
  CHIPINFO_ID_FSM9900            = 188,
  CHIPINFO_ID_FSM9965            = 189,
  CHIPINFO_ID_FSM9955            = 190,
  CHIPINFO_ID_FSM9950            = 191,
  CHIPINFO_ID_FSM9915            = 192,
  CHIPINFO_ID_FSM9910            = 193,
  CHIPINFO_ID_MSM8974_PRO        = 194,
  CHIPINFO_ID_MSM8962            = 195,
  CHIPINFO_ID_MSM8262            = 196,
  CHIPINFO_ID_APQ8062            = 197,
  CHIPINFO_ID_MSM8126            = 198,
  CHIPINFO_ID_APQ8026            = 199,
  CHIPINFO_ID_MSM8926            = 200,
  CHIPINFO_ID_MSM8326            = 205,
  CHIPINFO_ID_MSM8916            = 206,
  CHIPINFO_ID_MSM8994            = 207,
  CHIPINFO_ID_APQ8074_AA         = 208,
  CHIPINFO_ID_APQ8074_AB         = 209,
  CHIPINFO_ID_APQ8074_PRO        = 210,
  CHIPINFO_ID_MSM8274_AA         = 211,
  CHIPINFO_ID_MSM8274_AB         = 212,
  CHIPINFO_ID_MSM8274_PRO        = 213,
  CHIPINFO_ID_MSM8674_AA         = 214,
  CHIPINFO_ID_MSM8674_AB         = 215,
  CHIPINFO_ID_MSM8674_PRO        = 216,
  CHIPINFO_ID_MSM8974_AA         = 217,
  CHIPINFO_ID_MSM8974_AB         = 218,
  CHIPINFO_ID_APQ8028            = 219,
  CHIPINFO_ID_MSM8128            = 220,
  CHIPINFO_ID_MSM8228            = 221,
  CHIPINFO_ID_MSM8528            = 222,
  CHIPINFO_ID_MSM8628            = 223,
  CHIPINFO_ID_MSM8928            = 224,
  CHIPINFO_ID_MSM8510            = 225,
  CHIPINFO_ID_MSM8512            = 226,
  CHIPINFO_ID_MDM9630            = 227,
  CHIPINFO_ID_MDM9635M           = 187,
  CHIPINFO_ID_MDM9230            = 228,
  CHIPINFO_ID_MDM9235M           = 229,
  CHIPINFO_ID_MDM8630            = 230,
  CHIPINFO_ID_MDM9330            = 231,
  CHIPINFO_ID_MPQ8091            = 232,
  CHIPINFO_ID_MSM8936            = 233,
  CHIPINFO_ID_MDM9240            = 234,
  CHIPINFO_ID_MDM9340            = 235,
  CHIPINFO_ID_MDM9640            = 236,
  CHIPINFO_ID_MDM9245            = 237,
  CHIPINFO_ID_MDM9645            = 238,
  CHIPINFO_ID_MDM9245M           = 237,
  CHIPINFO_ID_MDM9645M           = 238,
  CHIPINFO_ID_MSM8939            = 239,
  CHIPINFO_ID_APQ8036            = 240,
  CHIPINFO_ID_APQ8039            = 241,
  CHIPINFO_ID_MSM8236            = 242,
  CHIPINFO_ID_MSM8636            = 243,
  CHIPINFO_ID_APQ8064_AU         = 244,
  CHIPINFO_ID_MSM8909            = 245,
  CHIPINFO_ID_MSM8996            = 246,
  CHIPINFO_ID_APQ8016            = 247,
  CHIPINFO_ID_MSM8216            = 248,
  CHIPINFO_ID_MSM8116            = 249,
  CHIPINFO_ID_MSM8616            = 250,
  CHIPINFO_ID_MSM8992            = 251,
  CHIPINFO_ID_APQ8092            = 252,
  CHIPINFO_ID_APQ8094            = 253,
  CHIPINFO_ID_FSM9008            = 254,
  CHIPINFO_ID_FSM9010            = 255,
  CHIPINFO_ID_FSM9016            = 256,
  CHIPINFO_ID_FSM9055            = 257,
  CHIPINFO_ID_MSM8209            = 258,
  CHIPINFO_ID_MSM8208            = 259,
  CHIPINFO_ID_MDM9209            = 260,
  CHIPINFO_ID_MDM9309            = 261,
  CHIPINFO_ID_MDM9609            = 262,
  CHIPINFO_ID_MSM8239            = 263,
  CHIPINFO_ID_MSM8952            = 264,
  CHIPINFO_ID_APQ8009            = 265,
  CHIPINFO_ID_MSM8956            = 266,
  CHIPINFO_ID_QDF2432            = 267,
  CHIPINFO_ID_MSM8929            = 268,
  CHIPINFO_ID_MSM8629            = 269,
  CHIPINFO_ID_MSM8229            = 270,
  CHIPINFO_ID_APQ8029            = 271,
  CHIPINFO_ID_QCA9618            = 272,
  CHIPINFO_ID_IPQ4018            = 272,
  CHIPINFO_ID_QCA9619            = 273,
  CHIPINFO_ID_IPQ4019            = 273,
  CHIPINFO_ID_APQ8056            = 274,
  CHIPINFO_ID_MSM8609            = 275,
  CHIPINFO_ID_FSM9916            = 276,
  CHIPINFO_ID_APQ8076            = 277,
  CHIPINFO_ID_MSM8976            = 278,
  CHIPINFO_ID_MDM9650            = 279,
  CHIPINFO_ID_IPQ8065            = 280,
  CHIPINFO_ID_IPQ8069            = 281,
  CHIPINFO_ID_MSM8939_BC         = 282,
  CHIPINFO_ID_MDM9250            = 283,
  CHIPINFO_ID_MDM9255            = 284,
  CHIPINFO_ID_MDM9350            = 285,
  CHIPINFO_ID_MDM9655            = 286,
  CHIPINFO_ID_IPQ4028            = 287,
  CHIPINFO_ID_IPQ4029            = 288,
  CHIPINFO_ID_APQ8052            = 289,
  CHIPINFO_ID_MDM9607            = 290,
  CHIPINFO_ID_APQ8096            = 291,
  CHIPINFO_ID_MSM8998            = 292,
  CHIPINFO_ID_MSM8953            = 293,
  CHIPINFO_ID_MSM8937            = 294,
  CHIPINFO_ID_APQ8037            = 295,
  CHIPINFO_ID_MDM8207            = 296,
  CHIPINFO_ID_MDM9207            = 297,
  CHIPINFO_ID_MDM9307            = 298,
  CHIPINFO_ID_MDM9628            = 299,
  CHIPINFO_ID_MSM8909W           = 300,
  CHIPINFO_ID_APQ8009W           = 301,
  CHIPINFO_ID_MSM8996L           = 302,
  CHIPINFO_ID_MSM8917            = 303,
  CHIPINFO_ID_APQ8053            = 304,
  CHIPINFO_ID_MSM8996SG          = 305,
  CHIPINFO_ID_MSM8997            = 306,
  CHIPINFO_ID_APQ8017            = 307,
  CHIPINFO_ID_MSM8217            = 308,
  CHIPINFO_ID_MSM8617            = 309,
  CHIPINFO_ID_MSM8996AU          = 310,
  CHIPINFO_ID_APQ8096AU          = 311,
  CHIPINFO_ID_APQ8096SG          = 312,
  CHIPINFO_ID_MSM8940            = 313,
  CHIPINFO_ID_MDM9665            = 314,
  CHIPINFO_ID_MSM8996SGAU        = 315,
  CHIPINFO_ID_APQ8096SGAU        = 316,
  CHIPINFO_ID_SDM660             = 317,
  CHIPINFO_ID_SDM630             = 318,
  CHIPINFO_ID_APQ8098            = 319,
  CHIPINFO_ID_MSM8920            = 320,
  CHIPINFO_ID_SDM845             = 321,
  CHIPINFO_ID_MDM9206            = 322,
  CHIPINFO_ID_IPQ8074            = 323,
  CHIPINFO_ID_SDA660             = 324,
  CHIPINFO_ID_SDM658             = 325,
  CHIPINFO_ID_SDA658             = 326,
  CHIPINFO_ID_SDA630             = 327,
  CHIPINFO_ID_SDM830             = 328,
  CHIPINFO_ID_SDX50M             = 329,
  CHIPINFO_ID_QCA6290            = 330,
  CHIPINFO_ID_MSM8905            = 331,
  CHIPINFO_ID_SDC830             = 332,
  CHIPINFO_ID_MDM9660            = 333,
  CHIPINFO_ID_SDX24              = 334,
  CHIPINFO_ID_SDX24M             = 335,
  CHIPINFO_ID_SDM670             = 336,
  CHIPINFO_ID_SDA670             = 337,
  CHIPINFO_ID_SDM450             = 338,
  CHIPINFO_ID_SDM855             = 339,
  CHIPINFO_ID_SDM1000            = 340,
  CHIPINFO_ID_SDC845             = 341,
  CHIPINFO_ID_IPQ8072            = 342,
  CHIPINFO_ID_IPQ8076            = 343,
  CHIPINFO_ID_IPQ8078            = 344,
  CHIPINFO_ID_SDA845             = 341,
  CHIPINFO_ID_SDX20M             = 314,
  CHIPINFO_ID_SDM636             = 345,
  CHIPINFO_ID_SDA636             = 346,
  CHIPINFO_ID_QCS605             = 347,
  CHIPINFO_ID_SDM850             = 348,
  CHIPINFO_ID_SDM632             = 349,
  CHIPINFO_ID_SDA632             = 350,
  CHIPINFO_ID_SDA450             = 351,
  CHIPINFO_ID_QCS6200            = 352,
  CHIPINFO_ID_SDM439             = 353,
  CHIPINFO_ID_SDM429             = 354,
  CHIPINFO_ID_SDM640             = 355,
  CHIPINFO_ID_QCS405             = 352,
  CHIPINFO_ID_SDA865             = 356,
  CHIPINFO_ID_SDX55              = 357,
  CHIPINFO_ID_QCA6390            = 358,
  CHIPINFO_ID_MDM9150            = 359,
  CHIPINFO_ID_SDM710             = 360,
  CHIPINFO_ID_SDA855             = 361,
  CHIPINFO_ID_SDM855A            = 362,
  CHIPINFO_ID_SM8150             = 339,
  CHIPINFO_ID_SM8150P            = 361,
  CHIPINFO_ID_SM8250             = 356,
  CHIPINFO_ID_SCX8180            = 340,
  CHIPINFO_ID_SDA439             = 363,
  CHIPINFO_ID_SDA429             = 364,
  CHIPINFO_ID_SM7150             = 365,
  CHIPINFO_ID_SM7150P            = 366,
  CHIPINFO_ID_SDA855A            = 367,
  CHIPINFO_ID_SA8150             = 362,
  CHIPINFO_ID_SA8150P            = 367,
  CHIPINFO_ID_SDX55M             = 368,
  CHIPINFO_ID_SM6150             = 355,
  CHIPINFO_ID_SM6150P            = 369,
  CHIPINFO_ID_SXR1120            = 370,
  CHIPINFO_ID_SXR1130            = 371,
  CHIPINFO_ID_QCS401             = 372,
  CHIPINFO_ID_QCS403             = 373,
  CHIPINFO_ID_SA8155             = 374,
  CHIPINFO_ID_IPQ8070            = 375,
  CHIPINFO_ID_IPQ8071            = 376,
  CHIPINFO_ID_SA6155P            = 377,
  CHIPINFO_ID_SA6150P            = 377,
  CHIPINFO_ID_SA6145P            = 377,
  CHIPINFO_ID_SA4155P            = 380,
  CHIPINFO_ID_QCA6595            = 381,
  CHIPINFO_ID_QCN7605            = 382,
  CHIPINFO_ID_QCN7606            = 383,
  CHIPINFO_ID_SC8180X            = 340,
  CHIPINFO_ID_SA6155             = 384,
  CHIPINFO_ID_SDM455             = 385,
  CHIPINFO_NUM_IDS               = 386,
  CHIPINFO_ID_32BITS             = 134217727,
 #else
  CHIPINFO_ID_UNKNOWN            = 0,
  CHIPINFO_ID_MDM1000            = 1,
  CHIPINFO_ID_ESM6235            = 2,
  CHIPINFO_ID_QSC6240            = 3,
  CHIPINFO_ID_MSM6245            = 4,
  CHIPINFO_ID_MSM6255            = 5,
  CHIPINFO_ID_MSM6255A           = 6,
  CHIPINFO_ID_MSM6260            = 7,
  CHIPINFO_ID_MSM6246            = 8,
  CHIPINFO_ID_QSC6270            = 9,
  CHIPINFO_ID_MSM6280            = 10,
  CHIPINFO_ID_MSM6290            = 11,
  CHIPINFO_ID_MSM7200            = 12,
  CHIPINFO_ID_MSM7201            = 13,
  CHIPINFO_ID_ESM7205            = 14,
  CHIPINFO_ID_ESM7206            = 15,
  CHIPINFO_ID_MSM7200A           = 16,
  CHIPINFO_ID_MSM7201A           = 17,
  CHIPINFO_ID_ESM7205A           = 18,
  CHIPINFO_ID_ESM7206A           = 19,
  CHIPINFO_ID_ESM7225            = 20,
  CHIPINFO_ID_MSM7225            = 21,
  CHIPINFO_ID_MSM7500            = 22,
  CHIPINFO_ID_MSM7500A           = 23,
  CHIPINFO_ID_MSM7525            = 24,
  CHIPINFO_ID_MSM7600            = 25,
  CHIPINFO_ID_MSM7601            = 26,
  CHIPINFO_ID_MSM7625            = 27,
  CHIPINFO_ID_MSM7800            = 28,
  CHIPINFO_ID_MDM8200            = 29,
  CHIPINFO_ID_QSD8650            = 30,
  CHIPINFO_ID_MDM8900            = 31,
  CHIPINFO_ID_QST1000            = 32,
  CHIPINFO_ID_QST1005            = 33,
  CHIPINFO_ID_QST1100            = 34,
  CHIPINFO_ID_QST1105            = 35,
  CHIPINFO_ID_QST1500            = 40,
  CHIPINFO_ID_QST1600            = 41,
  CHIPINFO_ID_QST1700            = 42,
  CHIPINFO_ID_QSD8250            = 36,
  CHIPINFO_ID_QSD8550            = 37,
  CHIPINFO_ID_QSD8850            = 38,
  CHIPINFO_ID_MDM2000            = 39,
  CHIPINFO_ID_MSM7227            = 43,
  CHIPINFO_ID_MSM7627            = 44,
  CHIPINFO_ID_QSC6165            = 45,
  CHIPINFO_ID_QSC6175            = 46,
  CHIPINFO_ID_QSC6185            = 47,
  CHIPINFO_ID_QSC6195            = 48,
  CHIPINFO_ID_QSC6285            = 49,
  CHIPINFO_ID_QSC6295            = 50,
  CHIPINFO_ID_QSC6695            = 51,
  CHIPINFO_ID_ESM6246            = 52,
  CHIPINFO_ID_ESM6290            = 53,
  CHIPINFO_ID_ESC6270            = 54,
  CHIPINFO_ID_ESC6240            = 55,
  CHIPINFO_ID_MDM8220            = 56,
  CHIPINFO_ID_MDM9200            = 57,
  CHIPINFO_ID_MDM9600            = 58,
  CHIPINFO_ID_MSM7630            = 59,
  CHIPINFO_ID_MSM7230            = 60,
  CHIPINFO_ID_ESM7227            = 61,
  CHIPINFO_ID_MSM7625D1          = 62,
  CHIPINFO_ID_MSM7225D1          = 63,
  CHIPINFO_ID_QSD8250A           = 64,
  CHIPINFO_ID_QSD8650A           = 65,
  CHIPINFO_ID_MSM7625D2          = 66,
  CHIPINFO_ID_MSM7227D1          = 67,
  CHIPINFO_ID_MSM7627D1          = 68,
  CHIPINFO_ID_MSM7627D2          = 69,
  CHIPINFO_ID_MSM8260            = 70,
  CHIPINFO_ID_MSM8660            = 71,
  CHIPINFO_ID_MDM8200A           = 72,
  CHIPINFO_ID_QSC6155            = 73,
  CHIPINFO_ID_MSM8255            = 74,
  CHIPINFO_ID_MSM8655            = 75,
  CHIPINFO_ID_ESC6295            = 76,
  CHIPINFO_ID_MDM3000            = 77,
  CHIPINFO_ID_MDM6200            = 78,
  CHIPINFO_ID_MDM6600            = 79,
  CHIPINFO_ID_MDM6210            = 80,
  CHIPINFO_ID_MDM6610            = 81,
  CHIPINFO_ID_QSD8672            = 82,
  CHIPINFO_ID_MDM6215            = 83,
  CHIPINFO_ID_MDM6615            = 84,
  CHIPINFO_ID_APQ8055            = 85,
  CHIPINFO_ID_APQ8060            = 86,
  CHIPINFO_ID_MSM8960            = 87,
  CHIPINFO_ID_MSM7225A           = 88,
  CHIPINFO_ID_MSM7625A           = 89,
  CHIPINFO_ID_MSM7227A           = 90,
  CHIPINFO_ID_MSM7627A           = 91,
  CHIPINFO_ID_ESM7227A           = 92,
  CHIPINFO_ID_QSC6195D2          = 93,
  CHIPINFO_ID_FSM9200            = 94,
  CHIPINFO_ID_FSM9800            = 95,
  CHIPINFO_ID_MSM7225AD1         = 96,
  CHIPINFO_ID_MSM7227AD1         = 97,
  CHIPINFO_ID_MSM7225AA          = 98,
  CHIPINFO_ID_MSM7225AAD1        = 99,
  CHIPINFO_ID_MSM7625AA          = 100,
  CHIPINFO_ID_MSM7227AA          = 101,
  CHIPINFO_ID_MSM7227AAD1        = 102,
  CHIPINFO_ID_MSM7627AA          = 103,
  CHIPINFO_ID_MDM9615            = 104,
  CHIPINFO_ID_MDM9615M           = 104,
  CHIPINFO_ID_MDM8215            = 106,
  CHIPINFO_ID_MDM9215            = 107,
  CHIPINFO_ID_MDM9215M           = 107,
  CHIPINFO_ID_APQ8064            = 109,
  CHIPINFO_ID_QSC6270D1          = 110,
  CHIPINFO_ID_QSC6240D1          = 111,
  CHIPINFO_ID_ESC6270D1          = 112,
  CHIPINFO_ID_ESC6240D1          = 113,
  CHIPINFO_ID_MDM6270            = 114,
  CHIPINFO_ID_MDM6270D1          = 115,
  CHIPINFO_ID_MSM8930            = 116,
  CHIPINFO_ID_MSM8630            = 117,
  CHIPINFO_ID_MSM8230            = 118,
  CHIPINFO_ID_APQ8030            = 119,
  CHIPINFO_ID_MSM8627            = 120,
  CHIPINFO_ID_MSM8227            = 121,
  CHIPINFO_ID_MSM8660A           = 122,
  CHIPINFO_ID_MSM8260A           = 123,
  CHIPINFO_ID_APQ8060A           = 124,
  CHIPINFO_ID_MPQ8062            = 125,
  CHIPINFO_ID_MSM8974            = 126,
  CHIPINFO_ID_MSM8225            = 127,
  CHIPINFO_ID_MSM8225D1          = 128,
  CHIPINFO_ID_MSM8625            = 129,
  CHIPINFO_ID_MPQ8064            = 130,
  CHIPINFO_ID_MSM7225AB          = 131,
  CHIPINFO_ID_MSM7225ABD1        = 132,
  CHIPINFO_ID_MSM7625AB          = 133,
  CHIPINFO_ID_MDM9625            = 134,
  CHIPINFO_ID_MSM7125A           = 135,
  CHIPINFO_ID_MSM7127A           = 136,
  CHIPINFO_ID_MSM8125AB          = 137,
  CHIPINFO_ID_MSM8960AB          = 138,
  CHIPINFO_ID_APQ8060AB          = 139,
  CHIPINFO_ID_MSM8260AB          = 140,
  CHIPINFO_ID_MSM8660AB          = 141,
  CHIPINFO_ID_MSM8930AA          = 142,
  CHIPINFO_ID_MSM8630AA          = 143,
  CHIPINFO_ID_MSM8230AA          = 144,
  CHIPINFO_ID_MSM8626            = 145,
  CHIPINFO_ID_MPQ8092            = 146,
  CHIPINFO_ID_MSM8610            = 147,
  CHIPINFO_ID_MDM8225            = 148,
  CHIPINFO_ID_MDM9225            = 149,
  CHIPINFO_ID_MDM9225M           = 150,
  CHIPINFO_ID_MDM8225M           = 151,
  CHIPINFO_ID_MDM9625M           = 152,
  CHIPINFO_ID_APQ8064_V2PRIME    = 153,
  CHIPINFO_ID_MSM8930AB          = 154,
  CHIPINFO_ID_MSM8630AB          = 155,
  CHIPINFO_ID_MSM8230AB          = 156,
  CHIPINFO_ID_APQ8030AB          = 157,
  CHIPINFO_ID_MSM8226            = 158,
  CHIPINFO_ID_MSM8526            = 159,
  CHIPINFO_ID_APQ8030AA          = 160,
  CHIPINFO_ID_MSM8110            = 161,
  CHIPINFO_ID_MSM8210            = 162,
  CHIPINFO_ID_MSM8810            = 163,
  CHIPINFO_ID_MSM8212            = 164,
  CHIPINFO_ID_MSM8612            = 165,
  CHIPINFO_ID_MSM8112            = 166,
  CHIPINFO_ID_MSM8125            = 167,
  CHIPINFO_ID_MSM8225Q           = 168,
  CHIPINFO_ID_MSM8625Q           = 169,
  CHIPINFO_ID_MSM8125Q           = 170,
  CHIPINFO_ID_MDM9310            = 171,
  CHIPINFO_ID_APQ8064_SLOW_PRIME = 172,
  CHIPINFO_ID_MDM8110M           = 173,
  CHIPINFO_ID_MDM8615M           = 174,
  CHIPINFO_ID_MDM9320            = 175,
  CHIPINFO_ID_MDM9225_1          = 176,
  CHIPINFO_ID_MDM9225M_1         = 177,
  CHIPINFO_ID_APQ8084            = 178,
  CHIPINFO_ID_MSM8130            = 179,
  CHIPINFO_ID_MSM8130AA          = 180,
  CHIPINFO_ID_MSM8130AB          = 181,
  CHIPINFO_ID_MSM8627AA          = 182,
  CHIPINFO_ID_MSM8227AA          = 183,
  CHIPINFO_ID_APQ8074            = 184,
  CHIPINFO_ID_MSM8274            = 185,
  CHIPINFO_ID_MSM8674            = 186,
  CHIPINFO_ID_MDM9635            = 187,
  CHIPINFO_ID_FSM9900            = 188,
  CHIPINFO_ID_FSM9965            = 189,
  CHIPINFO_ID_FSM9955            = 190,
  CHIPINFO_ID_FSM9950            = 191,
  CHIPINFO_ID_FSM9915            = 192,
  CHIPINFO_ID_FSM9910            = 193,
  CHIPINFO_ID_MSM8974_PRO        = 194,
  CHIPINFO_ID_MSM8962            = 195,
  CHIPINFO_ID_MSM8262            = 196,
  CHIPINFO_ID_APQ8062            = 197,
  CHIPINFO_ID_MSM8126            = 198,
  CHIPINFO_ID_APQ8026            = 199,
  CHIPINFO_ID_MSM8926            = 200,
  CHIPINFO_ID_MSM8326            = 205,
  CHIPINFO_ID_MSM8916            = 206,
  CHIPINFO_ID_MSM8994            = 207,
  CHIPINFO_ID_APQ8074_AA         = 208,
  CHIPINFO_ID_APQ8074_AB         = 209,
  CHIPINFO_ID_APQ8074_PRO        = 210,
  CHIPINFO_ID_MSM8274_AA         = 211,
  CHIPINFO_ID_MSM8274_AB         = 212,
  CHIPINFO_ID_MSM8274_PRO        = 213,
  CHIPINFO_ID_MSM8674_AA         = 214,
  CHIPINFO_ID_MSM8674_AB         = 215,
  CHIPINFO_ID_MSM8674_PRO        = 216,
  CHIPINFO_ID_MSM8974_AA         = 217,
  CHIPINFO_ID_MSM8974_AB         = 218,
  CHIPINFO_ID_APQ8028            = 219,
  CHIPINFO_ID_MSM8128            = 220,
  CHIPINFO_ID_MSM8228            = 221,
  CHIPINFO_ID_MSM8528            = 222,
  CHIPINFO_ID_MSM8628            = 223,
  CHIPINFO_ID_MSM8928            = 224,
  CHIPINFO_ID_MSM8510            = 225,
  CHIPINFO_ID_MSM8512            = 226,
  CHIPINFO_ID_MDM9630            = 227,
  CHIPINFO_ID_MDM9635M           = 187,
  CHIPINFO_ID_MDM9230            = 228,
  CHIPINFO_ID_MDM9235M           = 229,
  CHIPINFO_ID_MDM8630            = 230,
  CHIPINFO_ID_MDM9330            = 231,
  CHIPINFO_ID_MPQ8091            = 232,
  CHIPINFO_ID_MSM8936            = 233,
  CHIPINFO_ID_MDM9240            = 234,
  CHIPINFO_ID_MDM9340            = 235,
  CHIPINFO_ID_MDM9640            = 236,
  CHIPINFO_ID_MDM9245            = 237,
  CHIPINFO_ID_MDM9645            = 238,
  CHIPINFO_ID_MDM9245M           = 237,
  CHIPINFO_ID_MDM9645M           = 238,
  CHIPINFO_ID_MSM8939            = 239,
  CHIPINFO_ID_APQ8036            = 240,
  CHIPINFO_ID_APQ8039            = 241,
  CHIPINFO_ID_MSM8236            = 242,
  CHIPINFO_ID_MSM8636            = 243,
  CHIPINFO_ID_APQ8064_AU         = 244,
  CHIPINFO_ID_MSM8909            = 245,
  CHIPINFO_ID_MSM8996            = 246,
  CHIPINFO_ID_APQ8016            = 247,
  CHIPINFO_ID_MSM8216            = 248,
  CHIPINFO_ID_MSM8116            = 249,
  CHIPINFO_ID_MSM8616            = 250,
  CHIPINFO_ID_MSM8992            = 251,
  CHIPINFO_ID_APQ8092            = 252,
  CHIPINFO_ID_APQ8094            = 253,
  CHIPINFO_ID_FSM9008            = 254,
  CHIPINFO_ID_FSM9010            = 255,
  CHIPINFO_ID_FSM9016            = 256,
  CHIPINFO_ID_FSM9055            = 257,
  CHIPINFO_ID_MSM8209            = 258,
  CHIPINFO_ID_MSM8208            = 259,
  CHIPINFO_ID_MDM9209            = 260,
  CHIPINFO_ID_MDM9309            = 261,
  CHIPINFO_ID_MDM9609            = 262,
  CHIPINFO_ID_MSM8239            = 263,
  CHIPINFO_ID_MSM8952            = 264,
  CHIPINFO_ID_APQ8009            = 265,
  CHIPINFO_ID_MSM8956            = 266,
  CHIPINFO_ID_QDF2432            = 267,
  CHIPINFO_ID_MSM8929            = 268,
  CHIPINFO_ID_MSM8629            = 269,
  CHIPINFO_ID_MSM8229            = 270,
  CHIPINFO_ID_APQ8029            = 271,
  CHIPINFO_ID_QCA9618            = 272,
  CHIPINFO_ID_IPQ4018            = 272,
  CHIPINFO_ID_QCA9619            = 273,
  CHIPINFO_ID_IPQ4019            = 273,
  CHIPINFO_ID_APQ8056            = 274,
  CHIPINFO_ID_MSM8609            = 275,
  CHIPINFO_ID_FSM9916            = 276,
  CHIPINFO_ID_APQ8076            = 277,
  CHIPINFO_ID_MSM8976            = 278,
  CHIPINFO_ID_MDM9650            = 279,
  CHIPINFO_ID_IPQ8065            = 280,
  CHIPINFO_ID_IPQ8069            = 281,
  CHIPINFO_ID_MSM8939_BC         = 282,
  CHIPINFO_ID_MDM9250            = 283,
  CHIPINFO_ID_MDM9255            = 284,
  CHIPINFO_ID_MDM9350            = 285,
  CHIPINFO_ID_MDM9655            = 286,
  CHIPINFO_ID_IPQ4028            = 287,
  CHIPINFO_ID_IPQ4029            = 288,
  CHIPINFO_ID_APQ8052            = 289,
  CHIPINFO_ID_MDM9607            = 290,
  CHIPINFO_ID_APQ8096            = 291,
  CHIPINFO_ID_MSM8998            = 292,
  CHIPINFO_ID_MSM8953            = 293,
  CHIPINFO_ID_MSM8937            = 294,
  CHIPINFO_ID_APQ8037            = 295,
  CHIPINFO_ID_MDM8207            = 296,
  CHIPINFO_ID_MDM9207            = 297,
  CHIPINFO_ID_MDM9307            = 298,
  CHIPINFO_ID_MDM9628            = 299,
  CHIPINFO_ID_MSM8909W           = 300,
  CHIPINFO_ID_APQ8009W           = 301,
  CHIPINFO_ID_MSM8996L           = 302,
  CHIPINFO_ID_MSM8917            = 303,
  CHIPINFO_ID_APQ8053            = 304,
  CHIPINFO_ID_MSM8996SG          = 305,
  CHIPINFO_ID_MSM8997            = 306,
  CHIPINFO_ID_APQ8017            = 307,
  CHIPINFO_ID_MSM8217            = 308,
  CHIPINFO_ID_MSM8617            = 309,
  CHIPINFO_ID_MSM8996AU          = 310,
  CHIPINFO_ID_APQ8096AU          = 311,
  CHIPINFO_ID_APQ8096SG          = 312,
  CHIPINFO_ID_MSM8940            = 313,
  CHIPINFO_ID_MDM9665            = 314,
  CHIPINFO_ID_MSM8996SGAU        = 315,
  CHIPINFO_ID_APQ8096SGAU        = 316,
  CHIPINFO_ID_SDM660             = 317,
  CHIPINFO_ID_SDM630             = 318,
  CHIPINFO_ID_APQ8098            = 319,
  CHIPINFO_ID_MSM8920            = 320,
  CHIPINFO_ID_SDM845             = 321,
  CHIPINFO_ID_MDM9206            = 322,
  CHIPINFO_ID_IPQ8074            = 323,
  CHIPINFO_ID_SDA660             = 324,
  CHIPINFO_ID_SDM658             = 325,
  CHIPINFO_ID_SDA658             = 326,
  CHIPINFO_ID_SDA630             = 327,
  CHIPINFO_ID_SDM830             = 328,
  CHIPINFO_ID_SDX50M             = 329,
  CHIPINFO_ID_QCA6290            = 330,
  CHIPINFO_ID_MSM8905            = 331,
  CHIPINFO_ID_SDC830             = 332,
  CHIPINFO_ID_MDM9660            = 333,
  CHIPINFO_ID_SDX24              = 334,
  CHIPINFO_ID_SDX24M             = 335,
  CHIPINFO_ID_SDM670             = 336,
  CHIPINFO_ID_SDA670             = 337,
  CHIPINFO_ID_SDM450             = 338,
  CHIPINFO_ID_SDM855             = 339,
  CHIPINFO_ID_SDM1000            = 340,
  CHIPINFO_ID_SDC845             = 341,
  CHIPINFO_ID_IPQ8072            = 342,
  CHIPINFO_ID_IPQ8076            = 343,
  CHIPINFO_ID_IPQ8078            = 344,
  CHIPINFO_ID_SDA845             = 341,
  CHIPINFO_ID_SDX20M             = 314,
  CHIPINFO_ID_SDM636             = 345,
  CHIPINFO_ID_SDA636             = 346,
  CHIPINFO_ID_QCS605             = 347,
  CHIPINFO_ID_SDM850             = 348,
  CHIPINFO_ID_SDM632             = 349,
  CHIPINFO_ID_SDA632             = 350,
  CHIPINFO_ID_SDA450             = 351,
  CHIPINFO_ID_QCS6200            = 352,
  CHIPINFO_ID_SDM439             = 353,
  CHIPINFO_ID_SDM429             = 354,
  CHIPINFO_ID_SDM640             = 355,
  CHIPINFO_ID_QCS405             = 352,
  CHIPINFO_ID_SDA865             = 356,
  CHIPINFO_ID_SDX55              = 357,
  CHIPINFO_ID_QCA6390            = 358,
  CHIPINFO_ID_MDM9150            = 359,
  CHIPINFO_ID_SDM710             = 360,
  CHIPINFO_ID_SDA855             = 361,
  CHIPINFO_ID_SDM855A            = 362,
  CHIPINFO_ID_SM8150             = 339,
  CHIPINFO_ID_SM8150P            = 361,
  CHIPINFO_ID_SM8250             = 356,
  CHIPINFO_ID_SCX8180            = 340,
  CHIPINFO_ID_SDA439             = 363,
  CHIPINFO_ID_SDA429             = 364,
  CHIPINFO_ID_SM7150             = 365,
  CHIPINFO_ID_SM7150P            = 366,
  CHIPINFO_ID_SDA855A            = 367,
  CHIPINFO_ID_SA8150             = 362,
  CHIPINFO_ID_SA8150P            = 367,
  CHIPINFO_ID_SDX55M             = 368,
  CHIPINFO_ID_SM6150             = 355,
  CHIPINFO_ID_SM6150P            = 369,
  CHIPINFO_ID_SXR1120            = 370,
  CHIPINFO_ID_SXR1130            = 371,
  CHIPINFO_ID_QCS401             = 372,
  CHIPINFO_ID_QCS403             = 373,
  CHIPINFO_ID_SA8155             = 374,
  CHIPINFO_ID_IPQ8070            = 375,
  CHIPINFO_ID_IPQ8071            = 376,
  CHIPINFO_ID_SA6155P            = 377,
  CHIPINFO_ID_SA6150P            = 377,
  CHIPINFO_ID_SA6145P            = 377,
  CHIPINFO_ID_SA4155P            = 380,
  CHIPINFO_ID_QCA6595            = 381,
  CHIPINFO_ID_QCN7605            = 382,
  CHIPINFO_ID_QCN7606            = 383,
  CHIPINFO_ID_SC8180X            = 340,
  CHIPINFO_ID_SA6155             = 384,
  CHIPINFO_ID_SDM455             = 385,
  CHIPINFO_ID_QM215              = 386,
  CHIPINFO_ID_APQ8096A           = 387,
  CHIPINFO_ID_MDM9205            = 388,
  CHIPINFO_ID_IPQ8072A           = 389,
  CHIPINFO_ID_IPQ8074A           = 390,
  CHIPINFO_ID_IPQ8076A           = 391,
  CHIPINFO_ID_IPQ8078A           = 392,
  CHIPINFO_ID_SDM712             = 393,
  CHIPINFO_ID_SM_NICOBAR         = 394,
  CHIPINFO_ID_IPQ8070A           = 395,
  CHIPINFO_ID_IPQ8071A           = 396,
  CHIPINFO_ID_IPQ8172            = 397,
  CHIPINFO_ID_IPQ8173            = 398,
  CHIPINFO_ID_IPQ8174            = 399,
  CHIPINFO_ID_SM_SAIPAN          = 400,
  CHIPINFO_ID_QCS610             = 401,
  CHIPINFO_ID_IPQ6018            = 402,
  CHIPINFO_ID_IPQ6028            = 403,
  CHIPINFO_ID_SC8180XP           = 404,
  CHIPINFO_ID_SA8195P            = 405,
  CHIPINFO_ID_QCS410             = 406,
  CHIPINFO_ID_SM_RENNELL         = 407,
  CHIPINFO_ID_SA415M             = 408,
  CHIPINFO_NUM_IDS               = 409,
  CHIPINFO_ID_32BITS             = 134217727,
 #endif
};

typedef enum __anon_ChipInfoIdType ChipInfoIdType;

typedef uint32 ChipInfoVersionType;

enum __anon_ChipInfoFamilyType {
 #if QHYP_SDM855
  CHIPINFO_FAMILY_UNKNOWN     = 0,
  CHIPINFO_FAMILY_MSM6246     = 1,
  CHIPINFO_FAMILY_MSM6260     = 2,
  CHIPINFO_FAMILY_QSC6270     = 3,
  CHIPINFO_FAMILY_MSM6280     = 4,
  CHIPINFO_FAMILY_MSM6290     = 5,
  CHIPINFO_FAMILY_MSM7200     = 6,
  CHIPINFO_FAMILY_MSM7500     = 7,
  CHIPINFO_FAMILY_MSM7600     = 8,
  CHIPINFO_FAMILY_MSM7625     = 9,
  CHIPINFO_FAMILY_MSM7X30     = 10,
  CHIPINFO_FAMILY_MSM7800     = 11,
  CHIPINFO_FAMILY_MDM8200     = 12,
  CHIPINFO_FAMILY_QSD8650     = 13,
  CHIPINFO_FAMILY_MSM7627     = 14,
  CHIPINFO_FAMILY_QSC6695     = 15,
  CHIPINFO_FAMILY_MDM9X00     = 16,
  CHIPINFO_FAMILY_QSD8650A    = 17,
  CHIPINFO_FAMILY_MSM8X60     = 18,
  CHIPINFO_FAMILY_MDM8200A    = 19,
  CHIPINFO_FAMILY_QSD8672     = 20,
  CHIPINFO_FAMILY_MDM6615     = 21,
  CHIPINFO_FAMILY_MSM8660     = 18,
  CHIPINFO_FAMILY_MSM8960     = 22,
  CHIPINFO_FAMILY_MSM7625A    = 23,
  CHIPINFO_FAMILY_MSM7627A    = 24,
  CHIPINFO_FAMILY_MDM9X15     = 25,
  CHIPINFO_FAMILY_MSM8930     = 26,
  CHIPINFO_FAMILY_MSM8630     = 26,
  CHIPINFO_FAMILY_MSM8230     = 26,
  CHIPINFO_FAMILY_APQ8030     = 26,
  CHIPINFO_FAMILY_MSM8627     = 30,
  CHIPINFO_FAMILY_MSM8227     = 30,
  CHIPINFO_FAMILY_MSM8974     = 32,
  CHIPINFO_FAMILY_MSM8625     = 33,
  CHIPINFO_FAMILY_MSM8225     = 33,
  CHIPINFO_FAMILY_APQ8064     = 34,
  CHIPINFO_FAMILY_MDM9x25     = 35,
  CHIPINFO_FAMILY_MSM8960AB   = 36,
  CHIPINFO_FAMILY_MSM8930AB   = 37,
  CHIPINFO_FAMILY_MSM8x10     = 38,
  CHIPINFO_FAMILY_MPQ8092     = 39,
  CHIPINFO_FAMILY_MSM8x26     = 40,
  CHIPINFO_FAMILY_MSM8225Q    = 41,
  CHIPINFO_FAMILY_MSM8625Q    = 42,
  CHIPINFO_FAMILY_APQ8x94     = 43,
  CHIPINFO_FAMILY_APQ8084     = 43,
  CHIPINFO_FAMILY_MSM8x32     = 44,
  CHIPINFO_FAMILY_MDM9x35     = 45,
  CHIPINFO_FAMILY_MSM8974_PRO = 46,
  CHIPINFO_FAMILY_FSM9900     = 47,
  CHIPINFO_FAMILY_MSM8x62     = 48,
  CHIPINFO_FAMILY_MSM8926     = 49,
  CHIPINFO_FAMILY_MSM8994     = 50,
  CHIPINFO_FAMILY_IPQ8064     = 51,
  CHIPINFO_FAMILY_MSM8916     = 52,
  CHIPINFO_FAMILY_MSM8936     = 53,
  CHIPINFO_FAMILY_MDM9x45     = 54,
  CHIPINFO_FAMILY_MSM8996     = 56,
  CHIPINFO_FAMILY_APQ8096     = 56,
  CHIPINFO_FAMILY_MSM8992     = 57,
  CHIPINFO_FAMILY_MSM8909     = 58,
  CHIPINFO_FAMILY_FSM90xx     = 59,
  CHIPINFO_FAMILY_MSM8952     = 60,
  CHIPINFO_FAMILY_QDF2432     = 61,
  CHIPINFO_FAMILY_MSM8929     = 62,
  CHIPINFO_FAMILY_MSM8956     = 63,
  CHIPINFO_FAMILY_MSM8976     = 63,
  CHIPINFO_FAMILY_QCA961x     = 64,
  CHIPINFO_FAMILY_IPQ40xx     = 64,
  CHIPINFO_FAMILY_MDM9x55     = 65,
  CHIPINFO_FAMILY_MDM9x07     = 66,
  CHIPINFO_FAMILY_MSM8998     = 67,
  CHIPINFO_FAMILY_MSM8953     = 68,
  CHIPINFO_FAMILY_MSM8993     = 69,
  CHIPINFO_FAMILY_MSM8937     = 70,
  CHIPINFO_FAMILY_MSM8917     = 71,
  CHIPINFO_FAMILY_MSM8996SG   = 72,
  CHIPINFO_FAMILY_MSM8997     = 73,
  CHIPINFO_FAMILY_MSM8940     = 74,
  CHIPINFO_FAMILY_MDM9x65     = 75,
  CHIPINFO_FAMILY_SDM660      = 76,
  CHIPINFO_FAMILY_SDM630      = 77,
  CHIPINFO_FAMILY_MSM8920     = 78,
  CHIPINFO_FAMILY_SDM845      = 79,
  CHIPINFO_FAMILY_IPQ807x     = 80,
  CHIPINFO_FAMILY_SDM830      = 81,
  CHIPINFO_FAMILY_SDX50M      = 82,
  CHIPINFO_FAMILY_QCA6290     = 83,
  CHIPINFO_FAMILY_SDX24       = 84,
  CHIPINFO_FAMILY_SDM670      = 85,
  CHIPINFO_FAMILY_SDM855      = 86,
  CHIPINFO_FAMILY_SDM1000     = 87,
  CHIPINFO_FAMILY_SDX20M      = 75,
  CHIPINFO_FAMILY_QCS605      = 88,
  CHIPINFO_FAMILY_SDM632      = 89,
  CHIPINFO_FAMILY_QCS6200     = 90,
  CHIPINFO_FAMILY_SDM439      = 91,
  CHIPINFO_FAMILY_SDM640      = 92,
  CHIPINFO_FAMILY_QCS405      = 90,
  CHIPINFO_FAMILY_SDA865      = 93,
  CHIPINFO_FAMILY_SDX55       = 94,
  CHIPINFO_FAMILY_QCA639x     = 95,
  CHIPINFO_FAMILY_SM8150      = 86,
  CHIPINFO_FAMILY_SM8250      = 93,
  CHIPINFO_FAMILY_SCX8180     = 87,
  CHIPINFO_FAMILY_SM7150      = 96,
  CHIPINFO_FAMILY_SM6150      = 92,
  CHIPINFO_FAMILY_SXR1130     = 97,
  CHIPINFO_FAMILY_QCN7605     = 98,
  CHIPINFO_FAMILY_SC8180X     = 87,
  CHIPINFO_NUM_FAMILIES       = 88,
  CHIPINFO_FAMILY_32BITS      = 134217727,
 #else
  CHIPINFO_FAMILY_UNKNOWN     = 0,
  CHIPINFO_FAMILY_MSM6246     = 1,
  CHIPINFO_FAMILY_MSM6260     = 2,
  CHIPINFO_FAMILY_QSC6270     = 3,
  CHIPINFO_FAMILY_MSM6280     = 4,
  CHIPINFO_FAMILY_MSM6290     = 5,
  CHIPINFO_FAMILY_MSM7200     = 6,
  CHIPINFO_FAMILY_MSM7500     = 7,
  CHIPINFO_FAMILY_MSM7600     = 8,
  CHIPINFO_FAMILY_MSM7625     = 9,
  CHIPINFO_FAMILY_MSM7X30     = 10,
  CHIPINFO_FAMILY_MSM7800     = 11,
  CHIPINFO_FAMILY_MDM8200     = 12,
  CHIPINFO_FAMILY_QSD8650     = 13,
  CHIPINFO_FAMILY_MSM7627     = 14,
  CHIPINFO_FAMILY_QSC6695     = 15,
  CHIPINFO_FAMILY_MDM9X00     = 16,
  CHIPINFO_FAMILY_QSD8650A    = 17,
  CHIPINFO_FAMILY_MSM8X60     = 18,
  CHIPINFO_FAMILY_MDM8200A    = 19,
  CHIPINFO_FAMILY_QSD8672     = 20,
  CHIPINFO_FAMILY_MDM6615     = 21,
  CHIPINFO_FAMILY_MSM8660     = 18,
  CHIPINFO_FAMILY_MSM8960     = 22,
  CHIPINFO_FAMILY_MSM7625A    = 23,
  CHIPINFO_FAMILY_MSM7627A    = 24,
  CHIPINFO_FAMILY_MDM9X15     = 25,
  CHIPINFO_FAMILY_MSM8930     = 26,
  CHIPINFO_FAMILY_MSM8630     = 26,
  CHIPINFO_FAMILY_MSM8230     = 26,
  CHIPINFO_FAMILY_APQ8030     = 26,
  CHIPINFO_FAMILY_MSM8627     = 30,
  CHIPINFO_FAMILY_MSM8227     = 30,
  CHIPINFO_FAMILY_MSM8974     = 32,
  CHIPINFO_FAMILY_MSM8625     = 33,
  CHIPINFO_FAMILY_MSM8225     = 33,
  CHIPINFO_FAMILY_APQ8064     = 34,
  CHIPINFO_FAMILY_MDM9x25     = 35,
  CHIPINFO_FAMILY_MSM8960AB   = 36,
  CHIPINFO_FAMILY_MSM8930AB   = 37,
  CHIPINFO_FAMILY_MSM8x10     = 38,
  CHIPINFO_FAMILY_MPQ8092     = 39,
  CHIPINFO_FAMILY_MSM8x26     = 40,
  CHIPINFO_FAMILY_MSM8225Q    = 41,
  CHIPINFO_FAMILY_MSM8625Q    = 42,
  CHIPINFO_FAMILY_APQ8x94     = 43,
  CHIPINFO_FAMILY_APQ8084     = 43,
  CHIPINFO_FAMILY_MSM8x32     = 44,
  CHIPINFO_FAMILY_MDM9x35     = 45,
  CHIPINFO_FAMILY_MSM8974_PRO = 46,
  CHIPINFO_FAMILY_FSM9900     = 47,
  CHIPINFO_FAMILY_MSM8x62     = 48,
  CHIPINFO_FAMILY_MSM8926     = 49,
  CHIPINFO_FAMILY_MSM8994     = 50,
  CHIPINFO_FAMILY_IPQ8064     = 51,
  CHIPINFO_FAMILY_MSM8916     = 52,
  CHIPINFO_FAMILY_MSM8936     = 53,
  CHIPINFO_FAMILY_MDM9x45     = 54,
  CHIPINFO_FAMILY_MSM8996     = 56,
  CHIPINFO_FAMILY_APQ8096     = 56,
  CHIPINFO_FAMILY_MSM8992     = 57,
  CHIPINFO_FAMILY_MSM8909     = 58,
  CHIPINFO_FAMILY_FSM90xx     = 59,
  CHIPINFO_FAMILY_MSM8952     = 60,
  CHIPINFO_FAMILY_QDF2432     = 61,
  CHIPINFO_FAMILY_MSM8929     = 62,
  CHIPINFO_FAMILY_MSM8956     = 63,
  CHIPINFO_FAMILY_MSM8976     = 63,
  CHIPINFO_FAMILY_QCA961x     = 64,
  CHIPINFO_FAMILY_IPQ40xx     = 64,
  CHIPINFO_FAMILY_MDM9x55     = 65,
  CHIPINFO_FAMILY_MDM9x07     = 66,
  CHIPINFO_FAMILY_MSM8998     = 67,
  CHIPINFO_FAMILY_MSM8953     = 68,
  CHIPINFO_FAMILY_MSM8993     = 69,
  CHIPINFO_FAMILY_MSM8937     = 70,
  CHIPINFO_FAMILY_MSM8917     = 71,
  CHIPINFO_FAMILY_MSM8996SG   = 72,
  CHIPINFO_FAMILY_MSM8997     = 73,
  CHIPINFO_FAMILY_MSM8940     = 74,
  CHIPINFO_FAMILY_MDM9x65     = 75,
  CHIPINFO_FAMILY_SDM660      = 76,
  CHIPINFO_FAMILY_SDM630      = 77,
  CHIPINFO_FAMILY_MSM8920     = 78,
  CHIPINFO_FAMILY_SDM845      = 79,
  CHIPINFO_FAMILY_IPQ807x     = 80,
  CHIPINFO_FAMILY_SDM830      = 81,
  CHIPINFO_FAMILY_SDX50M      = 82,
  CHIPINFO_FAMILY_QCA6290     = 83,
  CHIPINFO_FAMILY_SDX24       = 84,
  CHIPINFO_FAMILY_SDM670      = 85,
  CHIPINFO_FAMILY_SDM855      = 86,
  CHIPINFO_FAMILY_SDM1000     = 87,
  CHIPINFO_FAMILY_SDX20M      = 75,
  CHIPINFO_FAMILY_QCS605      = 88,
  CHIPINFO_FAMILY_SDM632      = 89,
  CHIPINFO_FAMILY_QCS6200     = 90,
  CHIPINFO_FAMILY_SDM439      = 91,
  CHIPINFO_FAMILY_SDM640      = 92,
  CHIPINFO_FAMILY_QCS405      = 90,
  CHIPINFO_FAMILY_SDA865      = 93,
  CHIPINFO_FAMILY_SDX55       = 94,
  CHIPINFO_FAMILY_QCA639x     = 95,
  CHIPINFO_FAMILY_SM8150      = 86,
  CHIPINFO_FAMILY_SM8250      = 93,
  CHIPINFO_FAMILY_SCX8180     = 87,
  CHIPINFO_FAMILY_SM7150      = 96,
  CHIPINFO_FAMILY_SM6150      = 92,
  CHIPINFO_FAMILY_SXR1130     = 97,
  CHIPINFO_FAMILY_QCN7605     = 98,
  CHIPINFO_FAMILY_SC8180X     = 87,
  CHIPINFO_FAMILY_MDM9205     = 99,
  CHIPINFO_FAMILY_NICOBAR     = 100,
  CHIPINFO_FAMILY_SAIPAN      = 101,
  CHIPINFO_FAMILY_IPQ60xx     = 102,
  CHIPINFO_FAMILY_RENNELL     = 103,
  CHIPINFO_NUM_FAMILIES       = 104,
  CHIPINFO_FAMILY_32BITS      = 134217727,
 #endif
};

typedef enum __anon_ChipInfoFamilyType ChipInfoFamilyType;

enum __anon_ChipInfoFoundryIdType {
  CHIPINFO_FOUNDRYID_UNKNOWN = 0,
  CHIPINFO_FOUNDRYID_TSMC    = 1,
  CHIPINFO_FOUNDRYID_GF      = 2,
  CHIPINFO_FOUNDRYID_SS      = 3,
  CHIPINFO_FOUNDRYID_IBM     = 4,
  CHIPINFO_FOUNDRYID_UMC     = 5,
  CHIPINFO_FOUNDRYID_SMIC    = 6,
  CHIPINFO_NUM_FOUNDRYIDS    = 7,
  CHIPINFO_FOUNDRYID_32BITS  = 134217727,
};

typedef enum __anon_ChipInfoFoundryIdType ChipInfoFoundryIdType;

typedef uint32 ChipInfoSerialNumType;

typedef uint32 ChipInfoQFPROMChipIdType;

typedef uint32 ChipInfoModemType;

struct __anon_ChipInfoCtxtType {
  boolean                     bInitComplete;
  uint32                      nRawPartNum;
  ChipInfoIdType              eChipInfoId;
  ChipInfoVersionType         nVersion;
  uint32                      nRevNumber;
  ChipInfoFamilyType          eFamilyId;
  uint32                      nFamilyDeviceId;
  uint32                      nRawFamilyId;
  ChipInfoFoundryIdType       eFoundryId;
  ChipInfoSerialNumType       nSerialNum;
  ChipInfoQFPROMChipIdType    nQFPROMChipId;
  ChipInfoModemType           nModemSupported;
  char                        szChipIdString[32];
  uint32                      nNumClusters;
  uint32                      *aCPUClusters;
  uint32                      aDefectiveParts[12];
};

_Static_assert (sizeof (struct __anon_ChipInfoCtxtType) == 0x90, "__anon_ChipInfoCtxtType");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, bInitComplete) == 0x0, "__anon_ChipInfoCtxtType.bInitComplete");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, nRawPartNum) == 0x4, "__anon_ChipInfoCtxtType.nRawPartNum");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, eChipInfoId) == 0x8, "__anon_ChipInfoCtxtType.eChipInfoId");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, nVersion) == 0xc, "__anon_ChipInfoCtxtType.nVersion");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, nRevNumber) == 0x10, "__anon_ChipInfoCtxtType.nRevNumber");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, eFamilyId) == 0x14, "__anon_ChipInfoCtxtType.eFamilyId");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, nFamilyDeviceId) == 0x18, "__anon_ChipInfoCtxtType.nFamilyDeviceId");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, nRawFamilyId) == 0x1c, "__anon_ChipInfoCtxtType.nRawFamilyId");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, eFoundryId) == 0x20, "__anon_ChipInfoCtxtType.eFoundryId");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, nSerialNum) == 0x24, "__anon_ChipInfoCtxtType.nSerialNum");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, nQFPROMChipId) == 0x28, "__anon_ChipInfoCtxtType.nQFPROMChipId");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, nModemSupported) == 0x2c, "__anon_ChipInfoCtxtType.nModemSupported");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, szChipIdString) == 0x30, "__anon_ChipInfoCtxtType.szChipIdString");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, nNumClusters) == 0x50, "__anon_ChipInfoCtxtType.nNumClusters");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, aCPUClusters) == 0x58, "__anon_ChipInfoCtxtType.aCPUClusters");

_Static_assert (__builtin_offsetof (struct __anon_ChipInfoCtxtType, aDefectiveParts) == 0x60, "__anon_ChipInfoCtxtType.aDefectiveParts");

enum __anon_49ffd {
  CHIPINFO_PART_UNKNOWN = 0,
  CHIPINFO_PART_GPU     = 1,
  CHIPINFO_PART_VIDEO   = 2,
  CHIPINFO_PART_CAMERA  = 3,
  CHIPINFO_PART_DISPLAY = 4,
  CHIPINFO_PART_AUDIO   = 5,
  CHIPINFO_PART_MODEM   = 6,
  CHIPINFO_PART_WLAN    = 7,
  CHIPINFO_PART_COMP    = 8,
  CHIPINFO_PART_SENSORS = 9,
  CHIPINFO_PART_NPU     = 10,
  CHIPINFO_PART_SPSS    = 11,
  CHIPINFO_NUM_PARTS    = 12,
  CHIPINFO_PART_32BITS  = 2147483647,
};

struct DalPlatformInfoSMemPMICType {
  uint32    nPMICModel;
  uint32    nPMICVersion;
};

_Static_assert (sizeof (struct DalPlatformInfoSMemPMICType) == 0x8, "DalPlatformInfoSMemPMICType");

_Static_assert (__builtin_offsetof (struct DalPlatformInfoSMemPMICType, nPMICModel) == 0x0, "DalPlatformInfoSMemPMICType.nPMICModel");

_Static_assert (__builtin_offsetof (struct DalPlatformInfoSMemPMICType, nPMICVersion) == 0x4, "DalPlatformInfoSMemPMICType.nPMICVersion");

typedef struct DalPlatformInfoSMemPMICType DalPlatformInfoSMemPMICType;

struct __anon_DalPlatformInfoSMemType {
  uint32                         nFormat;
  uint32                         eChipId;
  uint32                         nChipVersion;
  char                           aBuildId[32];
  uint32                         nRawChipId;
  uint32                         nRawChipVersion;
  DalPlatformInfoPlatformType    ePlatformType;
  uint32                         nPlatformVersion;
  uint32                         bFusion;
  uint32                         nPlatformSubtype;
  DalPlatformInfoSMemPMICType    aPMICInfo[3];
  uint32                         nFoundryId;
  uint32                         nChipSerial;
  uint32                         nNumPMICs;
  uint32                         nPMICArrayOffset;
  uint32                         nChipFamily;
  uint32                         nRawDeviceFamily;
  uint32                         nRawDeviceNumber;
  uint32                         nQFPROMChipId;
  char                           szChipIdStr[32];
  uint32                         nNumClusters;
  uint32                         nClusterArrayOffset;
  uint32                         nNumDefectiveParts;
  uint32                         nDefectivePartsArrayOffset;
  uint32                         nModemSupported;
};

_Static_assert (sizeof (struct __anon_DalPlatformInfoSMemType) == 0xb0, "__anon_DalPlatformInfoSMemType");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nFormat) == 0x0, "__anon_DalPlatformInfoSMemType.nFormat");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, eChipId) == 0x4, "__anon_DalPlatformInfoSMemType.eChipId");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nChipVersion) == 0x8, "__anon_DalPlatformInfoSMemType.nChipVersion");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, aBuildId) == 0xc, "__anon_DalPlatformInfoSMemType.aBuildId");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nRawChipId) == 0x2c, "__anon_DalPlatformInfoSMemType.nRawChipId");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nRawChipVersion) == 0x30, "__anon_DalPlatformInfoSMemType.nRawChipVersion");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, ePlatformType) == 0x34, "__anon_DalPlatformInfoSMemType.ePlatformType");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nPlatformVersion) == 0x38, "__anon_DalPlatformInfoSMemType.nPlatformVersion");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, bFusion) == 0x3c, "__anon_DalPlatformInfoSMemType.bFusion");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nPlatformSubtype) == 0x40, "__anon_DalPlatformInfoSMemType.nPlatformSubtype");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, aPMICInfo) == 0x44, "__anon_DalPlatformInfoSMemType.aPMICInfo");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nFoundryId) == 0x5c, "__anon_DalPlatformInfoSMemType.nFoundryId");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nChipSerial) == 0x60, "__anon_DalPlatformInfoSMemType.nChipSerial");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nNumPMICs) == 0x64, "__anon_DalPlatformInfoSMemType.nNumPMICs");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nPMICArrayOffset) == 0x68, "__anon_DalPlatformInfoSMemType.nPMICArrayOffset");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nChipFamily) == 0x6c, "__anon_DalPlatformInfoSMemType.nChipFamily");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nRawDeviceFamily) == 0x70, "__anon_DalPlatformInfoSMemType.nRawDeviceFamily");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nRawDeviceNumber) == 0x74, "__anon_DalPlatformInfoSMemType.nRawDeviceNumber");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nQFPROMChipId) == 0x78, "__anon_DalPlatformInfoSMemType.nQFPROMChipId");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, szChipIdStr) == 0x7c, "__anon_DalPlatformInfoSMemType.szChipIdStr");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nNumClusters) == 0x9c, "__anon_DalPlatformInfoSMemType.nNumClusters");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nClusterArrayOffset) == 0xa0, "__anon_DalPlatformInfoSMemType.nClusterArrayOffset");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nNumDefectiveParts) == 0xa4, "__anon_DalPlatformInfoSMemType.nNumDefectiveParts");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nDefectivePartsArrayOffset) == 0xa8, "__anon_DalPlatformInfoSMemType.nDefectivePartsArrayOffset");

_Static_assert (__builtin_offsetof (struct __anon_DalPlatformInfoSMemType, nModemSupported) == 0xac, "__anon_DalPlatformInfoSMemType.nModemSupported");

typedef struct ClockTZBSP ClockTZBSP;

enum __anon_ClockVRegLevelType {
  CLOCK_VREG_LEVEL_OFF          = 0,
  CLOCK_VREG_LEVEL_MIN          = 1,
  CLOCK_VREG_LEVEL_LOW_MINUS    = 2,
  CLOCK_VREG_LEVEL_LOW          = 3,
  CLOCK_VREG_LEVEL_LOW_PLUS     = 4,
  CLOCK_VREG_LEVEL_NOMINAL      = 5,
  CLOCK_VREG_LEVEL_NOMINAL_PLUS = 6,
  CLOCK_VREG_LEVEL_HIGH         = 7,
  CLOCK_VREG_NUM_LEVELS         = 8,
};

typedef enum __anon_ClockVRegLevelType ClockVRegLevelType;

typedef struct rpmh_client_t *rpmh_client_handle;

enum __anon_rpmh_set_enum {
  RPMH_SET_ACTIVE = 0,
  RPMH_SET_SLEEP  = 1,
  RPMH_SET_WAKE   = 2,
  RPMH_NUM_SETS   = 3,
};

typedef enum __anon_rpmh_set_enum rpmh_set_enum;

struct __anon_rpmh_command_t {
  uint32     address;
  uint32     data;
  boolean    completion;
};

_Static_assert (sizeof (struct __anon_rpmh_command_t) == 0xc, "__anon_rpmh_command_t");

_Static_assert (__builtin_offsetof (struct __anon_rpmh_command_t, address) == 0x0, "__anon_rpmh_command_t.address");

_Static_assert (__builtin_offsetof (struct __anon_rpmh_command_t, data) == 0x4, "__anon_rpmh_command_t.data");

_Static_assert (__builtin_offsetof (struct __anon_rpmh_command_t, completion) == 0x8, "__anon_rpmh_command_t.completion");

typedef struct __anon_rpmh_command_t rpmh_command_t;

struct __anon_rpmh_command_set_t {
  rpmh_set_enum     set;
  uint32            num_commands;
  uint32            reserved;
  rpmh_command_t    commands[16];
};

_Static_assert (sizeof (struct __anon_rpmh_command_set_t) == 0xcc, "__anon_rpmh_command_set_t");

_Static_assert (__builtin_offsetof (struct __anon_rpmh_command_set_t, set) == 0x0, "__anon_rpmh_command_set_t.set");

_Static_assert (__builtin_offsetof (struct __anon_rpmh_command_set_t, num_commands) == 0x4, "__anon_rpmh_command_set_t.num_commands");

_Static_assert (__builtin_offsetof (struct __anon_rpmh_command_set_t, reserved) == 0x8, "__anon_rpmh_command_set_t.reserved");

_Static_assert (__builtin_offsetof (struct __anon_rpmh_command_set_t, commands) == 0xc, "__anon_rpmh_command_set_t.commands");

typedef struct __anon_rpmh_command_set_t rpmh_command_set_t;

struct ClockDrvCtxt {
  DevCfgMemAddr         hProp[2];
  ClockTZBSP            *pBSP;
  boolean               bInitialized;
  boolean               bTZInitDone;
  ClockVRegLevelType    aVoltageVotes[8];
  ClockVRegLevelType    eMinLevel;
  rpmh_client_handle    hRPMh;
  int                   nCXLVLIdx;
  int                   nMXLVLIdx;
  rpmh_command_set_t    CXCmdSet;
};

_Static_assert (sizeof (struct ClockDrvCtxt) == 0x120, "ClockDrvCtxt");

_Static_assert (__builtin_offsetof (struct ClockDrvCtxt, hProp) == 0x0, "ClockDrvCtxt.hProp");

_Static_assert (__builtin_offsetof (struct ClockDrvCtxt, pBSP) == 0x10, "ClockDrvCtxt.pBSP");

_Static_assert (__builtin_offsetof (struct ClockDrvCtxt, bInitialized) == 0x18, "ClockDrvCtxt.bInitialized");

_Static_assert (__builtin_offsetof (struct ClockDrvCtxt, bTZInitDone) == 0x19, "ClockDrvCtxt.bTZInitDone");

_Static_assert (__builtin_offsetof (struct ClockDrvCtxt, aVoltageVotes) == 0x1c, "ClockDrvCtxt.aVoltageVotes");

_Static_assert (__builtin_offsetof (struct ClockDrvCtxt, eMinLevel) == 0x3c, "ClockDrvCtxt.eMinLevel");

_Static_assert (__builtin_offsetof (struct ClockDrvCtxt, hRPMh) == 0x40, "ClockDrvCtxt.hRPMh");

_Static_assert (__builtin_offsetof (struct ClockDrvCtxt, nCXLVLIdx) == 0x48, "ClockDrvCtxt.nCXLVLIdx");

_Static_assert (__builtin_offsetof (struct ClockDrvCtxt, nMXLVLIdx) == 0x4c, "ClockDrvCtxt.nMXLVLIdx");

_Static_assert (__builtin_offsetof (struct ClockDrvCtxt, CXCmdSet) == 0x50, "ClockDrvCtxt.CXCmdSet");

typedef struct ClockRPMResource ClockRPMResource;

typedef struct ClockGroup ClockGroup;

typedef struct Clock Clock;

typedef struct ClockSource ClockSource;

struct ClockTZBSP {
  ClockRPMResource    *aRPMResources;
  ClockGroup          *aClockGroups;
  Clock               *aClocks;
  ClockSource         *aSources;
  ClockRPMResource    *pRPMCXResource;
};

_Static_assert (sizeof (struct ClockTZBSP) == 0x28, "ClockTZBSP");

_Static_assert (__builtin_offsetof (struct ClockTZBSP, aRPMResources) == 0x0, "ClockTZBSP.aRPMResources");

_Static_assert (__builtin_offsetof (struct ClockTZBSP, aClockGroups) == 0x8, "ClockTZBSP.aClockGroups");

_Static_assert (__builtin_offsetof (struct ClockTZBSP, aClocks) == 0x10, "ClockTZBSP.aClocks");

_Static_assert (__builtin_offsetof (struct ClockTZBSP, aSources) == 0x18, "ClockTZBSP.aSources");

_Static_assert (__builtin_offsetof (struct ClockTZBSP, pRPMCXResource) == 0x20, "ClockTZBSP.pRPMCXResource");

struct ClockRPMResource {
  const char    *szName;
  uint32        nKey;
  uint32        nResource;
  uint32        nId;
};

_Static_assert (sizeof (struct ClockRPMResource) == 0x18, "ClockRPMResource");

_Static_assert (__builtin_offsetof (struct ClockRPMResource, szName) == 0x0, "ClockRPMResource.szName");

_Static_assert (__builtin_offsetof (struct ClockRPMResource, nKey) == 0x8, "ClockRPMResource.nKey");

_Static_assert (__builtin_offsetof (struct ClockRPMResource, nResource) == 0xc, "ClockRPMResource.nResource");

_Static_assert (__builtin_offsetof (struct ClockRPMResource, nId) == 0x10, "ClockRPMResource.nId");

typedef struct HAL_clk_ClockDescType HAL_clk_ClockDescType;

typedef struct HAL_clk_PowerDomainDesc HAL_clk_PowerDomainDescType;

typedef struct ClockVersionedGroup ClockVersionedGroup;

typedef struct ClockICBRequest ClockICBRequestType;

typedef struct ClockVoltageRequest ClockVoltageRequestType;

struct ClockGroup {
  HAL_clk_ClockDescType          *aClocks;
  HAL_clk_PowerDomainDescType    *aPowerDomains;
  HAL_clk_ClockDescType          *aAccessClocks;
  ClockVersionedGroup            *aVersionedGroups;
  ClockICBRequestType            *aICBRequests;
  ClockVoltageRequestType        *aVoltageRequests;
  void                           (*fEnablePorts)(
    boolean
    );
  uint32                         nReferenceCount;
  uint32                         nClocks;
  uint32                         nPowerDomains;
  uint32                         nAccessClocks;
  uint32                         nICBRequests;
  uint32                         nVoltageRequests;
};

_Static_assert (sizeof (struct ClockGroup) == 0x50, "ClockGroup");

_Static_assert (__builtin_offsetof (struct ClockGroup, aClocks) == 0x0, "ClockGroup.aClocks");

_Static_assert (__builtin_offsetof (struct ClockGroup, aPowerDomains) == 0x8, "ClockGroup.aPowerDomains");

_Static_assert (__builtin_offsetof (struct ClockGroup, aAccessClocks) == 0x10, "ClockGroup.aAccessClocks");

_Static_assert (__builtin_offsetof (struct ClockGroup, aVersionedGroups) == 0x18, "ClockGroup.aVersionedGroups");

_Static_assert (__builtin_offsetof (struct ClockGroup, aICBRequests) == 0x20, "ClockGroup.aICBRequests");

_Static_assert (__builtin_offsetof (struct ClockGroup, aVoltageRequests) == 0x28, "ClockGroup.aVoltageRequests");

_Static_assert (__builtin_offsetof (struct ClockGroup, fEnablePorts) == 0x30, "ClockGroup.fEnablePorts");

_Static_assert (__builtin_offsetof (struct ClockGroup, nReferenceCount) == 0x38, "ClockGroup.nReferenceCount");

_Static_assert (__builtin_offsetof (struct ClockGroup, nClocks) == 0x3c, "ClockGroup.nClocks");

_Static_assert (__builtin_offsetof (struct ClockGroup, nPowerDomains) == 0x40, "ClockGroup.nPowerDomains");

_Static_assert (__builtin_offsetof (struct ClockGroup, nAccessClocks) == 0x44, "ClockGroup.nAccessClocks");

_Static_assert (__builtin_offsetof (struct ClockGroup, nICBRequests) == 0x48, "ClockGroup.nICBRequests");

_Static_assert (__builtin_offsetof (struct ClockGroup, nVoltageRequests) == 0x4c, "ClockGroup.nVoltageRequests");

struct __anon_HAL_clk_RegisterMaskType {
  uint32    nAddr;
  uint32    nMask;
};

_Static_assert (sizeof (struct __anon_HAL_clk_RegisterMaskType) == 0x8, "__anon_HAL_clk_RegisterMaskType");

_Static_assert (__builtin_offsetof (struct __anon_HAL_clk_RegisterMaskType, nAddr) == 0x0, "__anon_HAL_clk_RegisterMaskType.nAddr");

_Static_assert (__builtin_offsetof (struct __anon_HAL_clk_RegisterMaskType, nMask) == 0x4, "__anon_HAL_clk_RegisterMaskType.nMask");

typedef struct __anon_HAL_clk_RegisterMaskType HAL_clk_RegisterMaskType;

struct HAL_clk_ClockDescType {
  uintnt                      nCBCRAddr;
  HAL_clk_RegisterMaskType    VoteReg;
  uint32                      bPrevEnabled;
};

_Static_assert (sizeof (struct HAL_clk_ClockDescType) == 0x18, "HAL_clk_ClockDescType");

_Static_assert (__builtin_offsetof (struct HAL_clk_ClockDescType, nCBCRAddr) == 0x0, "HAL_clk_ClockDescType.nCBCRAddr");

_Static_assert (__builtin_offsetof (struct HAL_clk_ClockDescType, VoteReg) == 0x8, "HAL_clk_ClockDescType.VoteReg");

_Static_assert (__builtin_offsetof (struct HAL_clk_ClockDescType, bPrevEnabled) == 0x10, "HAL_clk_ClockDescType.bPrevEnabled");

struct HAL_clk_PowerDomainDesc {
  uintnt    nGDSCRAddr;
  uint32    bPrevEnabled;
};

_Static_assert (sizeof (struct HAL_clk_PowerDomainDesc) == 0x10, "HAL_clk_PowerDomainDesc");

_Static_assert (__builtin_offsetof (struct HAL_clk_PowerDomainDesc, nGDSCRAddr) == 0x0, "HAL_clk_PowerDomainDesc.nGDSCRAddr");

_Static_assert (__builtin_offsetof (struct HAL_clk_PowerDomainDesc, bPrevEnabled) == 0x8, "HAL_clk_PowerDomainDesc.bPrevEnabled");

struct ClockVersionedGroup {
  ChipInfoFamilyType    eChipFamily;
  ClockGroup            aClockGroup;
};

_Static_assert (sizeof (struct ClockVersionedGroup) == 0x58, "ClockVersionedGroup");

_Static_assert (__builtin_offsetof (struct ClockVersionedGroup, eChipFamily) == 0x0, "ClockVersionedGroup.eChipFamily");

_Static_assert (__builtin_offsetof (struct ClockVersionedGroup, aClockGroup) == 0x8, "ClockVersionedGroup.aClockGroup");

enum __anon_ICBId_MasterType {
 #if QHYP_SDM855
  ICBID_MASTER_APPSS_PROC         = 0,
  ICBID_MASTER_MSS_PROC           = 1,
  ICBID_MASTER_MNOC_BIMC          = 2,
  ICBID_MASTER_MNOC_HF_MEM_NOC    = 2,
  ICBID_MASTER_SNOC_BIMC          = 3,
  ICBID_MASTER_SNOC_BIMC_0        = 3,
  ICBID_MASTER_SNOC_GC_MEM_NOC    = 3,
  ICBID_MASTER_CNOC_MNOC_MMSS_CFG = 4,
  ICBID_MASTER_CNOC_MNOC_CFG      = 5,
  ICBID_MASTER_GFX3D              = 6,
  ICBID_MASTER_JPEG               = 7,
  ICBID_MASTER_MDP                = 8,
  ICBID_MASTER_MDP0               = 8,
  ICBID_MASTER_MDPS               = 8,
  ICBID_MASTER_VIDEO              = 9,
  ICBID_MASTER_VIDEO_P0           = 9,
  ICBID_MASTER_VIDEO_P1           = 10,
  ICBID_MASTER_VFE                = 11,
  ICBID_MASTER_VFE0               = 11,
  ICBID_MASTER_CNOC_ONOC_CFG      = 12,
  ICBID_MASTER_JPEG_OCMEM         = 13,
  ICBID_MASTER_MDP_OCMEM          = 14,
  ICBID_MASTER_VIDEO_P0_OCMEM     = 15,
  ICBID_MASTER_VIDEO_P1_OCMEM     = 16,
  ICBID_MASTER_VFE_OCMEM          = 17,
  ICBID_MASTER_LPASS_AHB          = 18,
  ICBID_MASTER_QDSS_BAM           = 19,
  ICBID_MASTER_SNOC_CFG           = 20,
  ICBID_MASTER_BIMC_SNOC          = 21,
  ICBID_MASTER_BIMC_SNOC_0        = 21,
  ICBID_MASTER_MEM_NOC_SNOC       = 21,
  ICBID_MASTER_GEM_NOC_SNOC       = 21,
  ICBID_MASTER_CNOC_SNOC          = 22,
  ICBID_MASTER_CRYPTO             = 23,
  ICBID_MASTER_CRYPTO_CORE0       = 23,
  ICBID_MASTER_CRYPTO_CORE1       = 24,
  ICBID_MASTER_LPASS_PROC         = 25,
  ICBID_MASTER_MSS                = 26,
  ICBID_MASTER_MSS_NAV            = 27,
  ICBID_MASTER_OCMEM_DMA          = 28,
  ICBID_MASTER_PNOC_SNOC          = 29,
  ICBID_MASTER_WCSS               = 30,
  ICBID_MASTER_QDSS_ETR           = 31,
  ICBID_MASTER_USB3               = 32,
  ICBID_MASTER_USB3_0             = 32,
  ICBID_MASTER_SDCC_1             = 33,
  ICBID_MASTER_SDCC_3             = 34,
  ICBID_MASTER_SDCC_2             = 35,
  ICBID_MASTER_SDCC_4             = 36,
  ICBID_MASTER_TSIF               = 37,
  ICBID_MASTER_BAM_DMA            = 38,
  ICBID_MASTER_BLSP_2             = 39,
  ICBID_MASTER_QUP_2              = 39,
  ICBID_MASTER_USB_HSIC           = 40,
  ICBID_MASTER_BLSP_1             = 41,
  ICBID_MASTER_QUP_1              = 41,
  ICBID_MASTER_USB_HS             = 42,
  ICBID_MASTER_USB_HS1            = 42,
  ICBID_MASTER_PNOC_CFG           = 43,
  ICBID_MASTER_SNOC_PNOC          = 44,
  ICBID_MASTER_RPM_INST           = 45,
  ICBID_MASTER_RPM_DATA           = 46,
  ICBID_MASTER_RPM_SYS            = 47,
  ICBID_MASTER_DEHR               = 48,
  ICBID_MASTER_QDSS_DAP           = 49,
  ICBID_MASTER_SPDM               = 50,
  ICBID_MASTER_TIC                = 51,
  ICBID_MASTER_SNOC_CNOC          = 52,
  ICBID_MASTER_GFX3D_OCMEM        = 53,
  ICBID_MASTER_GFX3D_GMEM         = 53,
  ICBID_MASTER_OVIRT_SNOC         = 54,
  ICBID_MASTER_SNOC_OVIRT         = 55,
  ICBID_MASTER_SNOC_GVIRT         = 55,
  ICBID_MASTER_ONOC_OVIRT         = 56,
  ICBID_MASTER_USB_HS2            = 57,
  ICBID_MASTER_QPIC               = 58,
  ICBID_MASTER_IPA                = 59,
  ICBID_MASTER_DSI                = 60,
  ICBID_MASTER_MDP1               = 61,
  ICBID_MASTER_MDPE               = 61,
  ICBID_MASTER_VPU_PROC           = 62,
  ICBID_MASTER_VPU                = 63,
  ICBID_MASTER_VPU0               = 63,
  ICBID_MASTER_CRYPTO_CORE2       = 64,
  ICBID_MASTER_PCIE_0             = 65,
  ICBID_MASTER_PCIE_1             = 66,
  ICBID_MASTER_SATA               = 67,
  ICBID_MASTER_UFS                = 68,
  ICBID_MASTER_UFS_CARD           = 68,
  ICBID_MASTER_USB3_1             = 69,
  ICBID_MASTER_VIDEO_OCMEM        = 70,
  ICBID_MASTER_VPU1               = 71,
  ICBID_MASTER_VCAP               = 72,
  ICBID_MASTER_EMAC               = 73,
  ICBID_MASTER_BCAST              = 74,
  ICBID_MASTER_MMSS_PROC          = 75,
  ICBID_MASTER_SNOC_BIMC_1        = 76,
  ICBID_MASTER_SNOC_SF_MEM_NOC    = 76,
  ICBID_MASTER_SNOC_PCNOC         = 77,
  ICBID_MASTER_AUDIO              = 78,
  ICBID_MASTER_MM_INT_0           = 79,
  ICBID_MASTER_MM_INT_1           = 80,
  ICBID_MASTER_MM_INT_2           = 81,
  ICBID_MASTER_MM_INT_BIMC        = 82,
  ICBID_MASTER_MSS_INT            = 83,
  ICBID_MASTER_PCNOC_CFG          = 84,
  ICBID_MASTER_PCNOC_INT_0        = 85,
  ICBID_MASTER_PCNOC_INT_1        = 86,
  ICBID_MASTER_PCNOC_M_0          = 87,
  ICBID_MASTER_PCNOC_M_1          = 88,
  ICBID_MASTER_PCNOC_S_0          = 89,
  ICBID_MASTER_PCNOC_S_1          = 90,
  ICBID_MASTER_PCNOC_S_2          = 91,
  ICBID_MASTER_PCNOC_S_3          = 92,
  ICBID_MASTER_PCNOC_S_4          = 93,
  ICBID_MASTER_PCNOC_S_6          = 94,
  ICBID_MASTER_PCNOC_S_7          = 95,
  ICBID_MASTER_PCNOC_S_8          = 96,
  ICBID_MASTER_PCNOC_S_9          = 97,
  ICBID_MASTER_QDSS_INT           = 98,
  ICBID_MASTER_SNOC_INT_0         = 99,
  ICBID_MASTER_SNOC_INT_1         = 100,
  ICBID_MASTER_SNOC_INT_BIMC      = 101,
  ICBID_MASTER_TCU_0              = 102,
  ICBID_MASTER_TCU_1              = 103,
  ICBID_MASTER_BIMC_INT_0         = 104,
  ICBID_MASTER_BIMC_INT_1         = 105,
  ICBID_MASTER_CAMERA             = 106,
  ICBID_MASTER_RICA               = 107,
  ICBID_MASTER_SNOC_BIMC_2        = 108,
  ICBID_MASTER_BIMC_SNOC_1        = 109,
  ICBID_MASTER_A0NOC_SNOC         = 110,
  ICBID_MASTER_ANOC_SNOC          = 110,
  ICBID_MASTER_A1NOC_SNOC         = 111,
  ICBID_MASTER_A2NOC_SNOC         = 112,
  ICBID_MASTER_PIMEM              = 113,
  ICBID_MASTER_SNOC_VMEM          = 114,
  ICBID_MASTER_CPP                = 115,
  ICBID_MASTER_CNOC_A1NOC         = 116,
  ICBID_MASTER_PNOC_A1NOC         = 117,
  ICBID_MASTER_HMSS               = 118,
  ICBID_MASTER_PCIE_2             = 119,
  ICBID_MASTER_ROTATOR            = 120,
  ICBID_MASTER_VENUS_VMEM         = 121,
  ICBID_MASTER_DCC                = 122,
  ICBID_MASTER_MCDMA              = 123,
  ICBID_MASTER_PCNOC_INT_2        = 124,
  ICBID_MASTER_PCNOC_INT_3        = 125,
  ICBID_MASTER_PCNOC_INT_4        = 126,
  ICBID_MASTER_PCNOC_INT_5        = 127,
  ICBID_MASTER_PCNOC_INT_6        = 128,
  ICBID_MASTER_PCNOC_S_5          = 129,
  ICBID_MASTER_SENSORS_AHB        = 130,
  ICBID_MASTER_SENSORS_PROC       = 131,
  ICBID_MASTER_QSPI               = 132,
  ICBID_MASTER_QSPI_0             = 132,
  ICBID_MASTER_VFE1               = 133,
  ICBID_MASTER_SNOC_INT_2         = 134,
  ICBID_MASTER_SMMNOC_BIMC        = 135,
  ICBID_MASTER_CRVIRT_A1NOC       = 136,
  ICBID_MASTER_XM_USB_HS1         = 137,
  ICBID_MASTER_XI_USB_HS1         = 138,
  ICBID_MASTER_PCNOC_BIMC_1       = 139,
  ICBID_MASTER_BIMC_PCNOC         = 140,
  ICBID_MASTER_XI_HSIC            = 141,
  ICBID_MASTER_SGMII              = 142,
  ICBID_MASTER_SPMI_FETCHER       = 143,
  ICBID_MASTER_GNOC_BIMC          = 144,
  ICBID_MASTER_GNOC_MEM_NOC       = 144,
  ICBID_MASTER_CRVIRT_A2NOC       = 145,
  ICBID_MASTER_CNOC_A2NOC         = 146,
  ICBID_MASTER_WLAN               = 147,
  ICBID_MASTER_MSS_CE             = 148,
  ICBID_MASTER_A1NOC_CFG          = 149,
  ICBID_MASTER_A2NOC_CFG          = 150,
  ICBID_MASTER_GNOC_CFG           = 151,
  ICBID_MASTER_GNOC_SNOC          = 152,
  ICBID_MASTER_CDSP_HCP_TCM       = 153,
  ICBID_MASTER_CDSP_HCP           = 154,
  ICBID_MASTER_CDSP_DMA_TCM       = 155,
  ICBID_MASTER_CDSP_DMA           = 156,
  ICBID_MASTER_AOSS               = 157,
  ICBID_MASTER_CDSP_NOC_CFG       = 158,
  ICBID_MASTER_MEM_NOC_CFG        = 159,
  ICBID_MASTER_GEM_NOC_CFG        = 159,
  ICBID_MASTER_VAPSS_NOC_CFG      = 160,
  ICBID_MASTER_SHRM               = 161,
  ICBID_MASTER_CNOC_DC_NOC        = 162,
  ICBID_MASTER_CDC_SNOC_GC        = 163,
  ICBID_MASTER_CDC_SNOC_SF        = 164,
  ICBID_MASTER_CDSP               = 165,
  ICBID_MASTER_LPASS_ANOC         = 166,
  ICBID_MASTER_MEM_NOC_GNOC       = 167,
  ICBID_MASTER_MEM_NOC_PCIE_SNOC  = 168,
  ICBID_MASTER_GEM_NOC_PCIE_SNOC  = 168,
  ICBID_MASTER_MNOC_SF_MEM_NOC    = 169,
  ICBID_MASTER_ANOC_PCIE_SNOC     = 170,
  ICBID_MASTER_ANOC_PCIE_GEM_NOC  = 170,
  ICBID_MASTER_CAMNOC_HF          = 171,
  ICBID_MASTER_CAMNOC_HF0         = 171,
  ICBID_MASTER_CAMNOC_SF          = 172,
  ICBID_MASTER_CDSP_PROC          = 173,
  ICBID_MASTER_SP                 = 174,
  ICBID_MASTER_VAPSS_CDSP_0       = 175,
  ICBID_MASTER_VAPSS_CDSP_1       = 176,
  ICBID_MASTER_VIDEO_PROC         = 177,
  ICBID_MASTER_UFS_MEM            = 178,
  ICBID_MASTER_GIC                = 179,
  ICBID_MASTER_LLCC               = 180,
  ICBID_MASTER_ANOC_IPA           = 181,
  ICBID_MASTER_IPA_PCIE           = 182,
  ICBID_MASTER_IPA_CORE           = 183,
  ICBID_MASTER_CAMNOC_HF1         = 184,
  ICBID_MASTER_CAMNOC_HF0_UNCOMP  = 185,
  ICBID_MASTER_CAMNOC_HF1_UNCOMP  = 186,
  ICBID_MASTER_CAMNOC_SF_UNCOMP   = 187,
  ICBID_MASTER_LPASS_CORE         = 188,
  ICBID_MASTER_Q6                 = 189,
  ICBID_MASTER_SENSORSS_PROC      = 189,
  ICBID_MASTER_QUPV3              = 190,
  ICBID_MASTER_SENSORSS_QUPV3     = 190,
  ICBID_MASTER_SDC                = 191,
  ICBID_MASTER_SNOC_LPASS         = 192,
  ICBID_MASTER_EMMC               = 193,
  ICBID_MASTER_QUP_0              = 194,
  ICBID_MASTER_NPU                = 195,
  ICBID_MASTER_GPU_TCU            = 196,
  ICBID_MASTER_SYS_TCU            = 197,
  ICBID_MASTER_COMPUTE_NOC        = 198,
  ICBID_MASTER_ECC                = 199,
  ICBID_MASTER_CNOC_SSC_NOC       = 200,
  ICBID_MASTER_LPASS_LEC          = 201,
  ICBID_MASTER_QSPI_1             = 202,
  ICBID_MASTER_UFS_GEN4           = 203,
  ICBID_MASTER_USB3_2             = 204,
  ICBID_MASTER_PCIE_3             = 205,
  ICBID_MASTER_QMIP_3_CFG         = 206,
  ICBID_MASTER_LPASS_SDR          = 207,
  ICBID_MASTER_EMAC_EVB           = 208,
  ICBID_MASTER_PCIE               = 209,
  ICBID_MASTER_USB2               = 210,
  ICBID_MASTER_QUP_CORE_1         = 211,
  ICBID_MASTER_QUP_CORE_2         = 212,
  ICBID_MASTER_NPU_PROC           = 213,
  ICBID_MASTER_CNOC_LPASS_AG_NOC  = 214,
  ICBID_MASTER_CAMNOC_ICP         = 215,
  ICBID_MASTER_NPU_CDP            = 216,
  ICBID_MASTER_NPU_NOC_CFG        = 217,
  ICBID_MASTER_NPU_SYS            = 218,
  ICBID_MASTER_COUNT              = 219,
  ICBID_MASTER_NONE               = 219,
  ICBID_MASTER_SIZE               = 2147483647,
 #else
  ICBID_MASTER_APPSS_PROC              = 0,
  ICBID_MASTER_MSS_PROC                = 1,
  ICBID_MASTER_MNOC_BIMC               = 2,
  ICBID_MASTER_MNOC_HF_MEM_NOC         = 2,
  ICBID_MASTER_SNOC_BIMC               = 3,
  ICBID_MASTER_SNOC_BIMC_0             = 3,
  ICBID_MASTER_SNOC_GC_MEM_NOC         = 3,
  ICBID_MASTER_CNOC_MNOC_MMSS_CFG      = 4,
  ICBID_MASTER_CNOC_MNOC_CFG           = 5,
  ICBID_MASTER_GFX3D                   = 6,
  ICBID_MASTER_JPEG                    = 7,
  ICBID_MASTER_MDP                     = 8,
  ICBID_MASTER_MDP0                    = 8,
  ICBID_MASTER_MDPS                    = 8,
  ICBID_MASTER_VIDEO                   = 9,
  ICBID_MASTER_VIDEO_P0                = 9,
  ICBID_MASTER_VIDEO_P1                = 10,
  ICBID_MASTER_VFE                     = 11,
  ICBID_MASTER_VFE0                    = 11,
  ICBID_MASTER_CNOC_ONOC_CFG           = 12,
  ICBID_MASTER_JPEG_OCMEM              = 13,
  ICBID_MASTER_MDP_OCMEM               = 14,
  ICBID_MASTER_VIDEO_P0_OCMEM          = 15,
  ICBID_MASTER_VIDEO_P1_OCMEM          = 16,
  ICBID_MASTER_VFE_OCMEM               = 17,
  ICBID_MASTER_LPASS_AHB               = 18,
  ICBID_MASTER_QDSS_BAM                = 19,
  ICBID_MASTER_SNOC_CFG                = 20,
  ICBID_MASTER_BIMC_SNOC               = 21,
  ICBID_MASTER_BIMC_SNOC_0             = 21,
  ICBID_MASTER_MEM_NOC_SNOC            = 21,
  ICBID_MASTER_GEM_NOC_SNOC            = 21,
  ICBID_MASTER_CNOC_SNOC               = 22,
  ICBID_MASTER_CRYPTO                  = 23,
  ICBID_MASTER_CRYPTO_CORE0            = 23,
  ICBID_MASTER_CRYPTO_CORE1            = 24,
  ICBID_MASTER_LPASS_PROC              = 25,
  ICBID_MASTER_MSS                     = 26,
  ICBID_MASTER_MSS_NAV                 = 27,
  ICBID_MASTER_OCMEM_DMA               = 28,
  ICBID_MASTER_PNOC_SNOC               = 29,
  ICBID_MASTER_WCSS                    = 30,
  ICBID_MASTER_QDSS_ETR                = 31,
  ICBID_MASTER_USB3                    = 32,
  ICBID_MASTER_USB3_0                  = 32,
  ICBID_MASTER_SDCC_1                  = 33,
  ICBID_MASTER_SDCC_3                  = 34,
  ICBID_MASTER_SDCC_2                  = 35,
  ICBID_MASTER_SDCC_4                  = 36,
  ICBID_MASTER_TSIF                    = 37,
  ICBID_MASTER_BAM_DMA                 = 38,
  ICBID_MASTER_BLSP_2                  = 39,
  ICBID_MASTER_QUP_2                   = 39,
  ICBID_MASTER_USB_HSIC                = 40,
  ICBID_MASTER_BLSP_1                  = 41,
  ICBID_MASTER_QUP_1                   = 41,
  ICBID_MASTER_USB_HS                  = 42,
  ICBID_MASTER_USB_HS1                 = 42,
  ICBID_MASTER_PNOC_CFG                = 43,
  ICBID_MASTER_SNOC_PNOC               = 44,
  ICBID_MASTER_RPM_INST                = 45,
  ICBID_MASTER_RPM_DATA                = 46,
  ICBID_MASTER_RPM_SYS                 = 47,
  ICBID_MASTER_DEHR                    = 48,
  ICBID_MASTER_QDSS_DAP                = 49,
  ICBID_MASTER_SPDM                    = 50,
  ICBID_MASTER_TIC                     = 51,
  ICBID_MASTER_SNOC_CNOC               = 52,
  ICBID_MASTER_GFX3D_OCMEM             = 53,
  ICBID_MASTER_GFX3D_GMEM              = 53,
  ICBID_MASTER_OVIRT_SNOC              = 54,
  ICBID_MASTER_SNOC_OVIRT              = 55,
  ICBID_MASTER_SNOC_GVIRT              = 55,
  ICBID_MASTER_ONOC_OVIRT              = 56,
  ICBID_MASTER_USB_HS2                 = 57,
  ICBID_MASTER_QPIC                    = 58,
  ICBID_MASTER_IPA                     = 59,
  ICBID_MASTER_DSI                     = 60,
  ICBID_MASTER_MDP1                    = 61,
  ICBID_MASTER_MDPE                    = 61,
  ICBID_MASTER_VPU_PROC                = 62,
  ICBID_MASTER_VPU                     = 63,
  ICBID_MASTER_VPU0                    = 63,
  ICBID_MASTER_CRYPTO_CORE2            = 64,
  ICBID_MASTER_PCIE_0                  = 65,
  ICBID_MASTER_PCIE_1                  = 66,
  ICBID_MASTER_SATA                    = 67,
  ICBID_MASTER_UFS                     = 68,
  ICBID_MASTER_UFS_CARD                = 68,
  ICBID_MASTER_USB3_1                  = 69,
  ICBID_MASTER_VIDEO_OCMEM             = 70,
  ICBID_MASTER_VPU1                    = 71,
  ICBID_MASTER_VCAP                    = 72,
  ICBID_MASTER_EMAC                    = 73,
  ICBID_MASTER_BCAST                   = 74,
  ICBID_MASTER_MMSS_PROC               = 75,
  ICBID_MASTER_SNOC_BIMC_1             = 76,
  ICBID_MASTER_SNOC_SF_MEM_NOC         = 76,
  ICBID_MASTER_SNOC_PCNOC              = 77,
  ICBID_MASTER_AUDIO                   = 78,
  ICBID_MASTER_MM_INT_0                = 79,
  ICBID_MASTER_MM_INT_1                = 80,
  ICBID_MASTER_MM_INT_2                = 81,
  ICBID_MASTER_MM_INT_BIMC             = 82,
  ICBID_MASTER_MSS_INT                 = 83,
  ICBID_MASTER_PCNOC_CFG               = 84,
  ICBID_MASTER_PCNOC_INT_0             = 85,
  ICBID_MASTER_PCNOC_INT_1             = 86,
  ICBID_MASTER_PCNOC_M_0               = 87,
  ICBID_MASTER_PCNOC_M_1               = 88,
  ICBID_MASTER_PCNOC_S_0               = 89,
  ICBID_MASTER_PCNOC_S_1               = 90,
  ICBID_MASTER_PCNOC_S_2               = 91,
  ICBID_MASTER_PCNOC_S_3               = 92,
  ICBID_MASTER_PCNOC_S_4               = 93,
  ICBID_MASTER_PCNOC_S_6               = 94,
  ICBID_MASTER_PCNOC_S_7               = 95,
  ICBID_MASTER_PCNOC_S_8               = 96,
  ICBID_MASTER_PCNOC_S_9               = 97,
  ICBID_MASTER_QDSS_INT                = 98,
  ICBID_MASTER_SNOC_INT_0              = 99,
  ICBID_MASTER_SNOC_INT_1              = 100,
  ICBID_MASTER_SNOC_INT_BIMC           = 101,
  ICBID_MASTER_TCU_0                   = 102,
  ICBID_MASTER_TCU_1                   = 103,
  ICBID_MASTER_BIMC_INT_0              = 104,
  ICBID_MASTER_BIMC_INT_1              = 105,
  ICBID_MASTER_CAMERA                  = 106,
  ICBID_MASTER_RICA                    = 107,
  ICBID_MASTER_SNOC_BIMC_2             = 108,
  ICBID_MASTER_BIMC_SNOC_1             = 109,
  ICBID_MASTER_A0NOC_SNOC              = 110,
  ICBID_MASTER_ANOC_SNOC               = 110,
  ICBID_MASTER_A1NOC_SNOC              = 111,
  ICBID_MASTER_A2NOC_SNOC              = 112,
  ICBID_MASTER_PIMEM                   = 113,
  ICBID_MASTER_SNOC_VMEM               = 114,
  ICBID_MASTER_CPP                     = 115,
  ICBID_MASTER_CNOC_A1NOC              = 116,
  ICBID_MASTER_PNOC_A1NOC              = 117,
  ICBID_MASTER_HMSS                    = 118,
  ICBID_MASTER_PCIE_2                  = 119,
  ICBID_MASTER_ROTATOR                 = 120,
  ICBID_MASTER_VENUS_VMEM              = 121,
  ICBID_MASTER_DCC                     = 122,
  ICBID_MASTER_MCDMA                   = 123,
  ICBID_MASTER_PCNOC_INT_2             = 124,
  ICBID_MASTER_PCNOC_INT_3             = 125,
  ICBID_MASTER_PCNOC_INT_4             = 126,
  ICBID_MASTER_PCNOC_INT_5             = 127,
  ICBID_MASTER_PCNOC_INT_6             = 128,
  ICBID_MASTER_PCNOC_S_5               = 129,
  ICBID_MASTER_SENSORS_AHB             = 130,
  ICBID_MASTER_SENSORS_PROC            = 131,
  ICBID_MASTER_QSPI                    = 132,
  ICBID_MASTER_QSPI_0                  = 132,
  ICBID_MASTER_VFE1                    = 133,
  ICBID_MASTER_SNOC_INT_2              = 134,
  ICBID_MASTER_SMMNOC_BIMC             = 135,
  ICBID_MASTER_CRVIRT_A1NOC            = 136,
  ICBID_MASTER_XM_USB_HS1              = 137,
  ICBID_MASTER_XI_USB_HS1              = 138,
  ICBID_MASTER_PCNOC_BIMC_1            = 139,
  ICBID_MASTER_BIMC_PCNOC              = 140,
  ICBID_MASTER_XI_HSIC                 = 141,
  ICBID_MASTER_SGMII                   = 142,
  ICBID_MASTER_SPMI_FETCHER            = 143,
  ICBID_MASTER_GNOC_BIMC               = 144,
  ICBID_MASTER_GNOC_MEM_NOC            = 144,
  ICBID_MASTER_CRVIRT_A2NOC            = 145,
  ICBID_MASTER_CNOC_A2NOC              = 146,
  ICBID_MASTER_WLAN                    = 147,
  ICBID_MASTER_MSS_CE                  = 148,
  ICBID_MASTER_A1NOC_CFG               = 149,
  ICBID_MASTER_A2NOC_CFG               = 150,
  ICBID_MASTER_GNOC_CFG                = 151,
  ICBID_MASTER_GNOC_SNOC               = 152,
  ICBID_MASTER_CDSP_HCP_TCM            = 153,
  ICBID_MASTER_CDSP_HCP                = 154,
  ICBID_MASTER_CDSP_DMA_TCM            = 155,
  ICBID_MASTER_CDSP_DMA                = 156,
  ICBID_MASTER_AOSS                    = 157,
  ICBID_MASTER_CDSP_NOC_CFG            = 158,
  ICBID_MASTER_MEM_NOC_CFG             = 159,
  ICBID_MASTER_GEM_NOC_CFG             = 159,
  ICBID_MASTER_VAPSS_NOC_CFG           = 160,
  ICBID_MASTER_SHRM                    = 161,
  ICBID_MASTER_CNOC_DC_NOC             = 162,
  ICBID_MASTER_CDC_SNOC_GC             = 163,
  ICBID_MASTER_CDC_SNOC_SF             = 164,
  ICBID_MASTER_CDSP                    = 165,
  ICBID_MASTER_LPASS_ANOC              = 166,
  ICBID_MASTER_MEM_NOC_GNOC            = 167,
  ICBID_MASTER_MEM_NOC_PCIE_SNOC       = 168,
  ICBID_MASTER_GEM_NOC_PCIE_SNOC       = 168,
  ICBID_MASTER_MNOC_SF_MEM_NOC         = 169,
  ICBID_MASTER_ANOC_PCIE_SNOC          = 170,
  ICBID_MASTER_ANOC_PCIE_GEM_NOC       = 170,
  ICBID_MASTER_CAMNOC_HF               = 171,
  ICBID_MASTER_CAMNOC_HF0              = 171,
  ICBID_MASTER_CAMNOC_SF               = 172,
  ICBID_MASTER_CDSP_PROC               = 173,
  ICBID_MASTER_SP                      = 174,
  ICBID_MASTER_VAPSS_CDSP_0            = 175,
  ICBID_MASTER_VAPSS_CDSP_1            = 176,
  ICBID_MASTER_VIDEO_PROC              = 177,
  ICBID_MASTER_UFS_MEM                 = 178,
  ICBID_MASTER_GIC                     = 179,
  ICBID_MASTER_LLCC                    = 180,
  ICBID_MASTER_ANOC_IPA                = 181,
  ICBID_MASTER_IPA_PCIE                = 182,
  ICBID_MASTER_IPA_CORE                = 183,
  ICBID_MASTER_CAMNOC_HF1              = 184,
  ICBID_MASTER_CAMNOC_HF0_UNCOMP       = 185,
  ICBID_MASTER_CAMNOC_HF1_UNCOMP       = 186,
  ICBID_MASTER_CAMNOC_SF_UNCOMP        = 187,
  ICBID_MASTER_LPASS_CORE              = 188,
  ICBID_MASTER_Q6                      = 189,
  ICBID_MASTER_SENSORSS_PROC           = 189,
  ICBID_MASTER_QUPV3                   = 190,
  ICBID_MASTER_SENSORSS_QUPV3          = 190,
  ICBID_MASTER_SDC                     = 191,
  ICBID_MASTER_SNOC_LPASS              = 192,
  ICBID_MASTER_EMMC                    = 193,
  ICBID_MASTER_QUP_0                   = 194,
  ICBID_MASTER_NPU                     = 195,
  ICBID_MASTER_GPU_TCU                 = 196,
  ICBID_MASTER_SYS_TCU                 = 197,
  ICBID_MASTER_COMPUTE_NOC             = 198,
  ICBID_MASTER_ECC                     = 199,
  ICBID_MASTER_CNOC_SSC_NOC            = 200,
  ICBID_MASTER_LPASS_LEC               = 201,
  ICBID_MASTER_QSPI_1                  = 202,
  ICBID_MASTER_UFS_GEN4                = 203,
  ICBID_MASTER_USB3_2                  = 204,
  ICBID_MASTER_PCIE_3                  = 205,
  ICBID_MASTER_QMIP_3_CFG              = 206,
  ICBID_MASTER_LPASS_SDR               = 207,
  ICBID_MASTER_EMAC_EVB                = 208,
  ICBID_MASTER_PCIE                    = 209,
  ICBID_MASTER_USB2                    = 210,
  ICBID_MASTER_QUP_CORE_1              = 211,
  ICBID_MASTER_QUP_CORE_2              = 212,
  ICBID_MASTER_NPU_PROC                = 213,
  ICBID_MASTER_CNOC_LPASS_AG_NOC       = 214,
  ICBID_MASTER_CAMNOC_ICP              = 215,
  ICBID_MASTER_NPU_CDP                 = 216,
  ICBID_MASTER_NPU_NOC_CFG             = 217,
  ICBID_MASTER_NPU_SYS                 = 218,
  ICBID_MASTER_CDSP_NOC_A2NOC_COMP_NOC = 219,
  ICBID_MASTER_CAMNOC_NRT              = 220,
  ICBID_MASTER_CAMNOC_RT               = 221,
  ICBID_MASTER_QUP_CORE_0              = 222,
  ICBID_MASTER_COUNT                   = 223,
  ICBID_MASTER_NONE                    = 223,
  ICBID_MASTER_SIZE                    = 2147483647,
 #endif
};

typedef enum __anon_ICBId_MasterType ICBId_MasterType;

enum __anon_ICBId_SlaveType {
 #if QHYP_SDM855
  ICBID_SLAVE_EBI1                       = 0,
  ICBID_SLAVE_APPSS_L2                   = 1,
  ICBID_SLAVE_BIMC_SNOC                  = 2,
  ICBID_SLAVE_BIMC_SNOC_0                = 2,
  ICBID_SLAVE_MEM_NOC_SNOC               = 2,
  ICBID_SLAVE_GEM_NOC_SNOC               = 2,
  ICBID_SLAVE_CAMERA_CFG                 = 3,
  ICBID_SLAVE_DISPLAY_CFG                = 4,
  ICBID_SLAVE_OCMEM_CFG                  = 5,
  ICBID_SLAVE_CPR_CFG                    = 6,
  ICBID_SLAVE_CPR_XPU_CFG                = 7,
  ICBID_SLAVE_MISC_CFG                   = 8,
  ICBID_SLAVE_MISC_XPU_CFG               = 9,
  ICBID_SLAVE_VENUS_CFG                  = 10,
  ICBID_SLAVE_GFX3D_CFG                  = 11,
  ICBID_SLAVE_MMSS_CLK_CFG               = 12,
  ICBID_SLAVE_MMSS_CLK_XPU_CFG           = 13,
  ICBID_SLAVE_MNOC_MPU_CFG               = 14,
  ICBID_SLAVE_ONOC_MPU_CFG               = 15,
  ICBID_SLAVE_MNOC_BIMC                  = 16,
  ICBID_SLAVE_MNOC_HF_MEM_NOC            = 16,
  ICBID_SLAVE_SERVICE_MNOC               = 17,
  ICBID_SLAVE_OCMEM                      = 18,
  ICBID_SLAVE_GMEM                       = 18,
  ICBID_SLAVE_SERVICE_ONOC               = 19,
  ICBID_SLAVE_APPSS                      = 20,
  ICBID_SLAVE_LPASS                      = 21,
  ICBID_SLAVE_USB3                       = 22,
  ICBID_SLAVE_USB3_0                     = 22,
  ICBID_SLAVE_WCSS                       = 23,
  ICBID_SLAVE_SNOC_BIMC                  = 24,
  ICBID_SLAVE_SNOC_BIMC_0                = 24,
  ICBID_SLAVE_SNOC_MEM_NOC_GC            = 24,
  ICBID_SLAVE_SNOC_GEM_NOC_GC            = 24,
  ICBID_SLAVE_SNOC_CNOC                  = 25,
  ICBID_SLAVE_IMEM                       = 26,
  ICBID_SLAVE_OCIMEM                     = 26,
  ICBID_SLAVE_SNOC_OVIRT                 = 27,
  ICBID_SLAVE_SNOC_GVIRT                 = 27,
  ICBID_SLAVE_SNOC_PNOC                  = 28,
  ICBID_SLAVE_SNOC_PCNOC                 = 28,
  ICBID_SLAVE_SERVICE_SNOC               = 29,
  ICBID_SLAVE_QDSS_STM                   = 30,
  ICBID_SLAVE_SDCC_1                     = 31,
  ICBID_SLAVE_SDCC_3                     = 32,
  ICBID_SLAVE_SDCC_2                     = 33,
  ICBID_SLAVE_SDCC_4                     = 34,
  ICBID_SLAVE_TSIF                       = 35,
  ICBID_SLAVE_BAM_DMA                    = 36,
  ICBID_SLAVE_BLSP_2                     = 37,
  ICBID_SLAVE_QUP_2                      = 37,
  ICBID_SLAVE_USB_HSIC                   = 38,
  ICBID_SLAVE_BLSP_1                     = 39,
  ICBID_SLAVE_QUP_1                      = 39,
  ICBID_SLAVE_USB_HS                     = 40,
  ICBID_SLAVE_USB_HS1                    = 40,
  ICBID_SLAVE_PDM                        = 41,
  ICBID_SLAVE_PERIPH_APU_CFG             = 42,
  ICBID_SLAVE_PNOC_MPU_CFG               = 43,
  ICBID_SLAVE_PRNG                       = 44,
  ICBID_SLAVE_PNOC_SNOC                  = 45,
  ICBID_SLAVE_PCNOC_SNOC                 = 45,
  ICBID_SLAVE_SERVICE_PNOC               = 46,
  ICBID_SLAVE_CLK_CTL                    = 47,
  ICBID_SLAVE_CNOC_MSS                   = 48,
  ICBID_SLAVE_PCNOC_MSS                  = 48,
  ICBID_SLAVE_SECURITY                   = 49,
  ICBID_SLAVE_TCSR                       = 50,
  ICBID_SLAVE_TLMM                       = 51,
  ICBID_SLAVE_CRYPTO_0_CFG               = 52,
  ICBID_SLAVE_CRYPTO_1_CFG               = 53,
  ICBID_SLAVE_IMEM_CFG                   = 54,
  ICBID_SLAVE_MESSAGE_RAM                = 55,
  ICBID_SLAVE_BIMC_CFG                   = 56,
  ICBID_SLAVE_BOOT_ROM                   = 57,
  ICBID_SLAVE_CNOC_MNOC_MMSS_CFG         = 58,
  ICBID_SLAVE_PMIC_ARB                   = 59,
  ICBID_SLAVE_SPDM_WRAPPER               = 60,
  ICBID_SLAVE_DEHR_CFG                   = 61,
  ICBID_SLAVE_MPM                        = 62,
  ICBID_SLAVE_QDSS_CFG                   = 63,
  ICBID_SLAVE_RBCPR_CFG                  = 64,
  ICBID_SLAVE_RBCPR_CX_CFG               = 64,
  ICBID_SLAVE_RBCPR_QDSS_APU_CFG         = 65,
  ICBID_SLAVE_CNOC_MNOC_CFG              = 66,
  ICBID_SLAVE_SNOC_MPU_CFG               = 67,
  ICBID_SLAVE_CNOC_ONOC_CFG              = 68,
  ICBID_SLAVE_PNOC_CFG                   = 69,
  ICBID_SLAVE_SNOC_CFG                   = 70,
  ICBID_SLAVE_EBI1_DLL_CFG               = 71,
  ICBID_SLAVE_PHY_APU_CFG                = 72,
  ICBID_SLAVE_EBI1_PHY_CFG               = 73,
  ICBID_SLAVE_RPM                        = 74,
  ICBID_SLAVE_CNOC_SNOC                  = 75,
  ICBID_SLAVE_SERVICE_CNOC               = 76,
  ICBID_SLAVE_OVIRT_SNOC                 = 77,
  ICBID_SLAVE_OVIRT_OCMEM                = 78,
  ICBID_SLAVE_USB_HS2                    = 79,
  ICBID_SLAVE_QPIC                       = 80,
  ICBID_SLAVE_IPS_CFG                    = 81,
  ICBID_SLAVE_DSI_CFG                    = 82,
  ICBID_SLAVE_USB3_1                     = 83,
  ICBID_SLAVE_PCIE_0                     = 84,
  ICBID_SLAVE_PCIE_1                     = 85,
  ICBID_SLAVE_PSS_SMMU_CFG               = 86,
  ICBID_SLAVE_CRYPTO_2_CFG               = 87,
  ICBID_SLAVE_PCIE_0_CFG                 = 88,
  ICBID_SLAVE_PCIE_1_CFG                 = 89,
  ICBID_SLAVE_SATA_CFG                   = 90,
  ICBID_SLAVE_SPSS_GENI_IR               = 91,
  ICBID_SLAVE_UFS_CFG                    = 92,
  ICBID_SLAVE_UFS_CARD_CFG               = 92,
  ICBID_SLAVE_AVSYNC_CFG                 = 93,
  ICBID_SLAVE_VPU_CFG                    = 94,
  ICBID_SLAVE_USB_PHY_CFG                = 95,
  ICBID_SLAVE_RBCPR_MX_CFG               = 96,
  ICBID_SLAVE_PCIE_PARF                  = 97,
  ICBID_SLAVE_VCAP_CFG                   = 98,
  ICBID_SLAVE_EMAC_CFG                   = 99,
  ICBID_SLAVE_BCAST_CFG                  = 100,
  ICBID_SLAVE_KLM_CFG                    = 101,
  ICBID_SLAVE_DISPLAY_PWM                = 102,
  ICBID_SLAVE_GENI                       = 103,
  ICBID_SLAVE_SNOC_BIMC_1                = 104,
  ICBID_SLAVE_SNOC_MEM_NOC_SF            = 104,
  ICBID_SLAVE_SNOC_GEM_NOC_SF            = 104,
  ICBID_SLAVE_AUDIO                      = 105,
  ICBID_SLAVE_CATS_0                     = 106,
  ICBID_SLAVE_CATS_1                     = 107,
  ICBID_SLAVE_MM_INT_0                   = 108,
  ICBID_SLAVE_MM_INT_1                   = 109,
  ICBID_SLAVE_MM_INT_2                   = 110,
  ICBID_SLAVE_MM_INT_BIMC                = 111,
  ICBID_SLAVE_MMU_MODEM_XPU_CFG          = 112,
  ICBID_SLAVE_MSS_INT                    = 113,
  ICBID_SLAVE_PCNOC_INT_0                = 114,
  ICBID_SLAVE_PCNOC_INT_1                = 115,
  ICBID_SLAVE_PCNOC_M_0                  = 116,
  ICBID_SLAVE_PCNOC_M_1                  = 117,
  ICBID_SLAVE_PCNOC_S_0                  = 118,
  ICBID_SLAVE_PCNOC_S_1                  = 119,
  ICBID_SLAVE_PCNOC_S_2                  = 120,
  ICBID_SLAVE_PCNOC_S_3                  = 121,
  ICBID_SLAVE_PCNOC_S_4                  = 122,
  ICBID_SLAVE_PCNOC_S_6                  = 123,
  ICBID_SLAVE_PCNOC_S_7                  = 124,
  ICBID_SLAVE_PCNOC_S_8                  = 125,
  ICBID_SLAVE_PCNOC_S_9                  = 126,
  ICBID_SLAVE_PRNG_XPU_CFG               = 127,
  ICBID_SLAVE_QDSS_INT                   = 128,
  ICBID_SLAVE_RPM_XPU_CFG                = 129,
  ICBID_SLAVE_SNOC_INT_0                 = 130,
  ICBID_SLAVE_SNOC_INT_1                 = 131,
  ICBID_SLAVE_SNOC_INT_BIMC              = 132,
  ICBID_SLAVE_TCU                        = 133,
  ICBID_SLAVE_BIMC_INT_0                 = 134,
  ICBID_SLAVE_BIMC_INT_1                 = 135,
  ICBID_SLAVE_RICA_CFG                   = 136,
  ICBID_SLAVE_SNOC_BIMC_2                = 137,
  ICBID_SLAVE_BIMC_SNOC_1                = 138,
  ICBID_SLAVE_PNOC_A1NOC                 = 139,
  ICBID_SLAVE_SNOC_VMEM                  = 140,
  ICBID_SLAVE_A0NOC_SNOC                 = 141,
  ICBID_SLAVE_ANOC_SNOC                  = 141,
  ICBID_SLAVE_A1NOC_SNOC                 = 142,
  ICBID_SLAVE_A2NOC_SNOC                 = 143,
  ICBID_SLAVE_A0NOC_CFG                  = 144,
  ICBID_SLAVE_ANOC_MPU_CFG               = 144,
  ICBID_SLAVE_A0NOC_MPU_CFG              = 145,
  ICBID_SLAVE_A0NOC_SMMU_CFG             = 146,
  ICBID_SLAVE_A1NOC_CFG                  = 147,
  ICBID_SLAVE_A1NOC_MPU_CFG              = 148,
  ICBID_SLAVE_A1NOC_SMMU_CFG             = 149,
  ICBID_SLAVE_A2NOC_CFG                  = 150,
  ICBID_SLAVE_A2NOC_MPU_CFG              = 151,
  ICBID_SLAVE_A2NOC_SMMU_CFG             = 152,
  ICBID_SLAVE_AHB2PHY                    = 153,
  ICBID_SLAVE_CAMERA_THROTTLE_CFG        = 154,
  ICBID_SLAVE_CAMERA_RT_THROTTLE_CFG     = 154,
  ICBID_SLAVE_DCC_CFG                    = 155,
  ICBID_SLAVE_DISPLAY_THROTTLE_CFG       = 156,
  ICBID_SLAVE_DSA_CFG                    = 157,
  ICBID_SLAVE_DSA_MPU_CFG                = 158,
  ICBID_SLAVE_SSC_MPU_CFG                = 159,
  ICBID_SLAVE_HMSS_L3                    = 160,
  ICBID_SLAVE_LPASS_SMMU_CFG             = 161,
  ICBID_SLAVE_MMAGIC_CFG                 = 162,
  ICBID_SLAVE_PCIE20_AHB2PHY             = 163,
  ICBID_SLAVE_PCIE_2                     = 164,
  ICBID_SLAVE_PCIE_2_CFG                 = 165,
  ICBID_SLAVE_PIMEM                      = 166,
  ICBID_SLAVE_PIMEM_CFG                  = 167,
  ICBID_SLAVE_QDSS_RBCPR_APU_CFG         = 168,
  ICBID_SLAVE_RBCPR_CX                   = 169,
  ICBID_SLAVE_RBCPR_MX                   = 170,
  ICBID_SLAVE_SMMU_CPP_CFG               = 171,
  ICBID_SLAVE_SMMU_JPEG_CFG              = 172,
  ICBID_SLAVE_SMMU_MDP_CFG               = 173,
  ICBID_SLAVE_SMMU_ROTATOR_CFG           = 174,
  ICBID_SLAVE_SMMU_VENUS_CFG             = 175,
  ICBID_SLAVE_SMMU_VFE_CFG               = 176,
  ICBID_SLAVE_SSC_CFG                    = 177,
  ICBID_SLAVE_VENUS_THROTTLE_CFG         = 178,
  ICBID_SLAVE_VENUS_CVP_THROTTLE_CFG     = 178,
  ICBID_SLAVE_VMEM                       = 179,
  ICBID_SLAVE_VMEM_CFG                   = 180,
  ICBID_SLAVE_QDSS_MPU_CFG               = 181,
  ICBID_SLAVE_USB3_PHY_CFG               = 182,
  ICBID_SLAVE_IPA_CFG                    = 183,
  ICBID_SLAVE_PCNOC_INT_2                = 184,
  ICBID_SLAVE_PCNOC_INT_3                = 185,
  ICBID_SLAVE_PCNOC_INT_4                = 186,
  ICBID_SLAVE_PCNOC_INT_5                = 187,
  ICBID_SLAVE_PCNOC_INT_6                = 188,
  ICBID_SLAVE_PCNOC_S_5                  = 189,
  ICBID_SLAVE_QSPI                       = 190,
  ICBID_SLAVE_QSPI_0                     = 190,
  ICBID_SLAVE_A1NOC_MS_MPU_CFG           = 191,
  ICBID_SLAVE_A2NOC_MS_MPU_CFG           = 192,
  ICBID_SLAVE_MODEM_Q6_SMMU_CFG          = 193,
  ICBID_SLAVE_MSS_MPU_CFG                = 194,
  ICBID_SLAVE_MSS_PROC_MS_MPU_CFG        = 195,
  ICBID_SLAVE_SKL                        = 196,
  ICBID_SLAVE_SNOC_INT_2                 = 197,
  ICBID_SLAVE_SMMNOC_BIMC                = 198,
  ICBID_SLAVE_CRVIRT_A1NOC               = 199,
  ICBID_SLAVE_SGMII                      = 200,
  ICBID_SLAVE_QHS4_APPS                  = 201,
  ICBID_SLAVE_BIMC_PCNOC                 = 202,
  ICBID_SLAVE_PCNOC_BIMC_1               = 203,
  ICBID_SLAVE_SPMI_FETCHER               = 204,
  ICBID_SLAVE_MMSS_SMMU_CFG              = 205,
  ICBID_SLAVE_WLAN                       = 206,
  ICBID_SLAVE_CRVIRT_A2NOC               = 207,
  ICBID_SLAVE_CNOC_A2NOC                 = 208,
  ICBID_SLAVE_GLM                        = 209,
  ICBID_SLAVE_GNOC_BIMC                  = 210,
  ICBID_SLAVE_GNOC_MEM_NOC               = 210,
  ICBID_SLAVE_GNOC_SNOC                  = 211,
  ICBID_SLAVE_QM_CFG                     = 212,
  ICBID_SLAVE_TLMM_EAST                  = 213,
  ICBID_SLAVE_TLMM_NORTH                 = 214,
  ICBID_SLAVE_TLMM_WEST                  = 215,
  ICBID_SLAVE_TLMM_SOUTH                 = 216,
  ICBID_SLAVE_SPSS_CFG                   = 217,
  ICBID_SLAVE_AOP                        = 218,
  ICBID_SLAVE_AOSS                       = 219,
  ICBID_SLAVE_CDSP_CFG                   = 220,
  ICBID_SLAVE_CNOC_DDRSS                 = 221,
  ICBID_SLAVE_DDRSS_CFG                  = 222,
  ICBID_SLAVE_DDRSS_XPU_CFG              = 223,
  ICBID_SLAVE_LLCC_CFG                   = 224,
  ICBID_SLAVE_MC_CFG                     = 225,
  ICBID_SLAVE_MCCC                       = 226,
  ICBID_SLAVE_MCCC_MASTER                = 227,
  ICBID_SLAVE_MEM_NOC_CFG                = 228,
  ICBID_SLAVE_GEM_NOC_CFG                = 228,
  ICBID_SLAVE_SOUTH_PHY_CFG              = 229,
  ICBID_SLAVE_QM_MPU_CFG                 = 230,
  ICBID_SLAVE_QMIP_0_CFG                 = 231,
  ICBID_SLAVE_QMIP_1_CFG                 = 232,
  ICBID_SLAVE_QMIP_2_CFG                 = 233,
  ICBID_SLAVE_SHRM_CFG                   = 234,
  ICBID_SLAVE_SHRM_MEM                   = 235,
  ICBID_SLAVE_UFS_MEM_CFG                = 236,
  ICBID_SLAVE_UFS_MEM_0_CFG              = 236,
  ICBID_SLAVE_VSENSE_CTRL_CFG            = 237,
  ICBID_SLAVE_MNOC_SF_MEM_NOC            = 238,
  ICBID_SLAVE_MEM_NOC_GNOC               = 239,
  ICBID_SLAVE_CDC_SNOC_GC                = 240,
  ICBID_SLAVE_CDC_SNOC_SF                = 241,
  ICBID_SLAVE_CDC_TCU                    = 242,
  ICBID_SLAVE_LLCC                       = 243,
  ICBID_SLAVE_LPASS_SNOC                 = 244,
  ICBID_SLAVE_MEM_NOC_PCIE_SNOC          = 245,
  ICBID_SLAVE_ANOC_PCIE_SNOC             = 246,
  ICBID_SLAVE_ANOC_PCIE_GEM_NOC          = 246,
  ICBID_SLAVE_CDSP_MEM_NOC               = 247,
  ICBID_SLAVE_BOOT_IMEM                  = 248,
  ICBID_SLAVE_CDSP_TCM                   = 249,
  ICBID_SLAVE_CDSP_HCP_VAPSS             = 250,
  ICBID_SLAVE_CDSP_DMA_VAPSS             = 251,
  ICBID_SLAVE_SERVICE_A1NOC              = 252,
  ICBID_SLAVE_SERVICE_A2NOC              = 253,
  ICBID_SLAVE_SERVICE_CDSP_NOC           = 254,
  ICBID_SLAVE_SERVICE_VAPSS_NOC          = 255,
  ICBID_SLAVE_SERVICE_DC_NOC             = 256,
  ICBID_SLAVE_SERVICE_GNOC               = 257,
  ICBID_SLAVE_SERVICE_MEM_NOC            = 258,
  ICBID_SLAVE_SERVICE_GEM_NOC            = 258,
  ICBID_SLAVE_ANOC_IPA                   = 259,
  ICBID_SLAVE_ECC_CFG                    = 260,
  ICBID_SLAVE_MCDMA_MS_MPU_CFG           = 261,
  ICBID_SLAVE_PCNOC_QHS6                 = 262,
  ICBID_SLAVE_SNOC_QHS0                  = 263,
  ICBID_SLAVE_IPA_CORE                   = 264,
  ICBID_SLAVE_CAMNOC_UNCOMP              = 265,
  ICBID_SLAVE_ANOC_PCIE_A1NOC_SNOC       = 266,
  ICBID_SLAVE_CCD                        = 267,
  ICBID_SLAVE_SENSORSS_CCD               = 267,
  ICBID_SLAVE_LPASS_CORE                 = 268,
  ICBID_SLAVE_MCC                        = 269,
  ICBID_SLAVE_SENSORSS_MCC               = 269,
  ICBID_SLAVE_PRAM                       = 270,
  ICBID_SLAVE_SENSORSS_PRAM              = 270,
  ICBID_SLAVE_Q6                         = 271,
  ICBID_SLAVE_SENSORSS_PROC              = 271,
  ICBID_SLAVE_Q6_MPU_CFG                 = 272,
  ICBID_SLAVE_SENSORSS_Q6_MPU_CFG        = 272,
  ICBID_SLAVE_QTIMER                     = 273,
  ICBID_SLAVE_SENSORSS_QTIMER            = 273,
  ICBID_SLAVE_QUPV3                      = 274,
  ICBID_SLAVE_SENSORSS_QUPV3             = 274,
  ICBID_SLAVE_RSCC                       = 275,
  ICBID_SLAVE_SENSORSS_RSCC              = 275,
  ICBID_SLAVE_SDC                        = 276,
  ICBID_SLAVE_SDC_MPU_CFG                = 277,
  ICBID_SLAVE_VOLTAGE_SENSOR_CX          = 278,
  ICBID_SLAVE_SENSORSS_VOLTAGE_SENSOR_CX = 278,
  ICBID_SLAVE_VOLTAGE_SENSOR_MX          = 279,
  ICBID_SLAVE_SENSORSS_VOLTAGE_SENSOR_MX = 279,
  ICBID_SLAVE_LPASS_ANOC                 = 280,
  ICBID_SLAVE_SERVIC_SSC_NOC             = 281,
  ICBID_SLAVE_SERVICE_SSC_NOC            = 281,
  ICBID_SLAVE_SERVIC_SSC_LPASS_CORE      = 282,
  ICBID_SLAVE_SERVICE_SSC_LPASS_CORE     = 282,
  ICBID_SLAVE_DEBUG                      = 283,
  ICBID_SLAVE_SENSORSS_DEBUG             = 283,
  ICBID_SLAVE_AHB2PHY_SOUTH              = 284,
  ICBID_SLAVE_CAMERA_NRT_THROTTLE_CFG    = 285,
  ICBID_SLAVE_RBCPR_MMCX_CFG             = 286,
  ICBID_SLAVE_NPU_CFG                    = 287,
  ICBID_SLAVE_NORTH_PHY_CFG              = 288,
  ICBID_SLAVE_VENUS_VCODEC_THROTTLE_CFG  = 289,
  ICBID_SLAVE_SHRM_MPU_CFG               = 290,
  ICBID_SLAVE_ECC                        = 291,
  ICBID_SLAVE_SSC_NOC_ANOC               = 292,
  ICBID_SLAVE_QUP_0                      = 293,
  ICBID_SLAVE_EMMC_CFG                   = 294,
  ICBID_SLAVE_SERVICE_GEM_NOC_1          = 295,
  ICBID_SLAVE_PCIE_3                     = 296,
  ICBID_SLAVE_PCIE_3_CFG                 = 297,
  ICBID_SLAVE_AHB2PHY_CENTER             = 298,
  ICBID_SLAVE_AHB2PHY_EAST               = 299,
  ICBID_SLAVE_AHB2PHY_WEST               = 300,
  ICBID_SLAVE_QSPI_1                     = 301,
  ICBID_SLAVE_UFS_MEM_1_CFG              = 302,
  ICBID_SLAVE_USB3_2                     = 303,
  ICBID_SLAVE_DC_NOC_GEMNOC              = 304,
  ICBID_SLAVE_ANOC_IPA_MS_MPU_CFG        = 305,
  ICBID_SLAVE_ANOC_MS_MPU_CFG            = 306,
  ICBID_SLAVE_SPMI_VGI_COEX              = 307,
  ICBID_SLAVE_PCNOC_QHS4                 = 308,
  ICBID_SLAVE_EMAC_AVB_CFG               = 309,
  ICBID_SLAVE_PCIE_CFG                   = 310,
  ICBID_SLAVE_USB2                       = 311,
  ICBID_SLAVE_QUP_CORE_1                 = 312,
  ICBID_SLAVE_QUP_CORE_2                 = 313,
  ICBID_SLAVE_SERVICE_GEM_NOC_2          = 314,
  ICBID_SLAVE_LPASS_MPU_CFG              = 315,
  ICBID_SLAVE_LPASS_CORE_CFG             = 316,
  ICBID_SLAVE_LPASS_LPI_CFG              = 317,
  ICBID_SLAVE_LPASS_TOP_CFG              = 318,
  ICBID_SLAVE_SERVICE_LPASS_AG_NOC       = 319,
  ICBID_SLAVE_AHB2PHY_NORTH              = 320,
  ICBID_SLAVE_ANOC_PCIE_GEM_NOC_1        = 321,
  ICBID_SLAVE_CX_RDPM                    = 322,
  ICBID_SLAVE_IPC_ROUTER_CFG             = 323,
  ICBID_SLAVE_ISENSE_CFG                 = 324,
  ICBID_SLAVE_NPU_CAL_DP0                = 325,
  ICBID_SLAVE_NPU_CAL_DP1                = 326,
  ICBID_SLAVE_NPU_COMPUTE_NOC            = 327,
  ICBID_SLAVE_NPU_CP                     = 328,
  ICBID_SLAVE_NPU_DPM                    = 329,
  ICBID_SLAVE_NPU_INT_DMA_BWMON_CFG      = 330,
  ICBID_SLAVE_NPU_LLM_CFG                = 331,
  ICBID_SLAVE_NPU_TCM                    = 332,
  ICBID_SLAVE_SERVICE_NPU_NOC            = 333,
  ICBID_SLAVE_COUNT                      = 334,
  ICBID_SLAVE_NONE                       = 334,
  ICBID_SLAVE_SIZE                       = 2147483647,
 #else
  ICBID_SLAVE_EBI1                       = 0,
  ICBID_SLAVE_APPSS_L2                   = 1,
  ICBID_SLAVE_BIMC_SNOC                  = 2,
  ICBID_SLAVE_BIMC_SNOC_0                = 2,
  ICBID_SLAVE_MEM_NOC_SNOC               = 2,
  ICBID_SLAVE_GEM_NOC_SNOC               = 2,
  ICBID_SLAVE_CAMERA_CFG                 = 3,
  ICBID_SLAVE_DISPLAY_CFG                = 4,
  ICBID_SLAVE_OCMEM_CFG                  = 5,
  ICBID_SLAVE_CPR_CFG                    = 6,
  ICBID_SLAVE_CPR_XPU_CFG                = 7,
  ICBID_SLAVE_MISC_CFG                   = 8,
  ICBID_SLAVE_MISC_XPU_CFG               = 9,
  ICBID_SLAVE_VENUS_CFG                  = 10,
  ICBID_SLAVE_GFX3D_CFG                  = 11,
  ICBID_SLAVE_MMSS_CLK_CFG               = 12,
  ICBID_SLAVE_MMSS_CLK_XPU_CFG           = 13,
  ICBID_SLAVE_MNOC_MPU_CFG               = 14,
  ICBID_SLAVE_ONOC_MPU_CFG               = 15,
  ICBID_SLAVE_MNOC_BIMC                  = 16,
  ICBID_SLAVE_MNOC_HF_MEM_NOC            = 16,
  ICBID_SLAVE_SERVICE_MNOC               = 17,
  ICBID_SLAVE_OCMEM                      = 18,
  ICBID_SLAVE_GMEM                       = 18,
  ICBID_SLAVE_SERVICE_ONOC               = 19,
  ICBID_SLAVE_APPSS                      = 20,
  ICBID_SLAVE_LPASS                      = 21,
  ICBID_SLAVE_USB3                       = 22,
  ICBID_SLAVE_USB3_0                     = 22,
  ICBID_SLAVE_WCSS                       = 23,
  ICBID_SLAVE_SNOC_BIMC                  = 24,
  ICBID_SLAVE_SNOC_BIMC_0                = 24,
  ICBID_SLAVE_SNOC_MEM_NOC_GC            = 24,
  ICBID_SLAVE_SNOC_GEM_NOC_GC            = 24,
  ICBID_SLAVE_SNOC_CNOC                  = 25,
  ICBID_SLAVE_IMEM                       = 26,
  ICBID_SLAVE_OCIMEM                     = 26,
  ICBID_SLAVE_SNOC_OVIRT                 = 27,
  ICBID_SLAVE_SNOC_GVIRT                 = 27,
  ICBID_SLAVE_SNOC_PNOC                  = 28,
  ICBID_SLAVE_SNOC_PCNOC                 = 28,
  ICBID_SLAVE_SERVICE_SNOC               = 29,
  ICBID_SLAVE_QDSS_STM                   = 30,
  ICBID_SLAVE_SDCC_1                     = 31,
  ICBID_SLAVE_SDCC_3                     = 32,
  ICBID_SLAVE_SDCC_2                     = 33,
  ICBID_SLAVE_SDCC_4                     = 34,
  ICBID_SLAVE_TSIF                       = 35,
  ICBID_SLAVE_BAM_DMA                    = 36,
  ICBID_SLAVE_BLSP_2                     = 37,
  ICBID_SLAVE_QUP_2                      = 37,
  ICBID_SLAVE_USB_HSIC                   = 38,
  ICBID_SLAVE_BLSP_1                     = 39,
  ICBID_SLAVE_QUP_1                      = 39,
  ICBID_SLAVE_USB_HS                     = 40,
  ICBID_SLAVE_USB_HS1                    = 40,
  ICBID_SLAVE_PDM                        = 41,
  ICBID_SLAVE_PERIPH_APU_CFG             = 42,
  ICBID_SLAVE_PNOC_MPU_CFG               = 43,
  ICBID_SLAVE_PRNG                       = 44,
  ICBID_SLAVE_PNOC_SNOC                  = 45,
  ICBID_SLAVE_PCNOC_SNOC                 = 45,
  ICBID_SLAVE_SERVICE_PNOC               = 46,
  ICBID_SLAVE_CLK_CTL                    = 47,
  ICBID_SLAVE_CNOC_MSS                   = 48,
  ICBID_SLAVE_PCNOC_MSS                  = 48,
  ICBID_SLAVE_SECURITY                   = 49,
  ICBID_SLAVE_TCSR                       = 50,
  ICBID_SLAVE_TLMM                       = 51,
  ICBID_SLAVE_CRYPTO_0_CFG               = 52,
  ICBID_SLAVE_CRYPTO_1_CFG               = 53,
  ICBID_SLAVE_IMEM_CFG                   = 54,
  ICBID_SLAVE_MESSAGE_RAM                = 55,
  ICBID_SLAVE_BIMC_CFG                   = 56,
  ICBID_SLAVE_BOOT_ROM                   = 57,
  ICBID_SLAVE_CNOC_MNOC_MMSS_CFG         = 58,
  ICBID_SLAVE_PMIC_ARB                   = 59,
  ICBID_SLAVE_SPDM_WRAPPER               = 60,
  ICBID_SLAVE_DEHR_CFG                   = 61,
  ICBID_SLAVE_MPM                        = 62,
  ICBID_SLAVE_QDSS_CFG                   = 63,
  ICBID_SLAVE_RBCPR_CFG                  = 64,
  ICBID_SLAVE_RBCPR_CX_CFG               = 64,
  ICBID_SLAVE_RBCPR_QDSS_APU_CFG         = 65,
  ICBID_SLAVE_CNOC_MNOC_CFG              = 66,
  ICBID_SLAVE_SNOC_MPU_CFG               = 67,
  ICBID_SLAVE_CNOC_ONOC_CFG              = 68,
  ICBID_SLAVE_PNOC_CFG                   = 69,
  ICBID_SLAVE_SNOC_CFG                   = 70,
  ICBID_SLAVE_EBI1_DLL_CFG               = 71,
  ICBID_SLAVE_PHY_APU_CFG                = 72,
  ICBID_SLAVE_EBI1_PHY_CFG               = 73,
  ICBID_SLAVE_RPM                        = 74,
  ICBID_SLAVE_CNOC_SNOC                  = 75,
  ICBID_SLAVE_SERVICE_CNOC               = 76,
  ICBID_SLAVE_OVIRT_SNOC                 = 77,
  ICBID_SLAVE_OVIRT_OCMEM                = 78,
  ICBID_SLAVE_USB_HS2                    = 79,
  ICBID_SLAVE_QPIC                       = 80,
  ICBID_SLAVE_IPS_CFG                    = 81,
  ICBID_SLAVE_DSI_CFG                    = 82,
  ICBID_SLAVE_USB3_1                     = 83,
  ICBID_SLAVE_PCIE_0                     = 84,
  ICBID_SLAVE_PCIE_1                     = 85,
  ICBID_SLAVE_PSS_SMMU_CFG               = 86,
  ICBID_SLAVE_CRYPTO_2_CFG               = 87,
  ICBID_SLAVE_PCIE_0_CFG                 = 88,
  ICBID_SLAVE_PCIE_1_CFG                 = 89,
  ICBID_SLAVE_SATA_CFG                   = 90,
  ICBID_SLAVE_SPSS_GENI_IR               = 91,
  ICBID_SLAVE_UFS_CFG                    = 92,
  ICBID_SLAVE_UFS_CARD_CFG               = 92,
  ICBID_SLAVE_AVSYNC_CFG                 = 93,
  ICBID_SLAVE_VPU_CFG                    = 94,
  ICBID_SLAVE_USB_PHY_CFG                = 95,
  ICBID_SLAVE_RBCPR_MX_CFG               = 96,
  ICBID_SLAVE_PCIE_PARF                  = 97,
  ICBID_SLAVE_VCAP_CFG                   = 98,
  ICBID_SLAVE_EMAC_CFG                   = 99,
  ICBID_SLAVE_BCAST_CFG                  = 100,
  ICBID_SLAVE_KLM_CFG                    = 101,
  ICBID_SLAVE_DISPLAY_PWM                = 102,
  ICBID_SLAVE_GENI                       = 103,
  ICBID_SLAVE_SNOC_BIMC_1                = 104,
  ICBID_SLAVE_SNOC_MEM_NOC_SF            = 104,
  ICBID_SLAVE_SNOC_GEM_NOC_SF            = 104,
  ICBID_SLAVE_AUDIO                      = 105,
  ICBID_SLAVE_CATS_0                     = 106,
  ICBID_SLAVE_CATS_1                     = 107,
  ICBID_SLAVE_MM_INT_0                   = 108,
  ICBID_SLAVE_MM_INT_1                   = 109,
  ICBID_SLAVE_MM_INT_2                   = 110,
  ICBID_SLAVE_MM_INT_BIMC                = 111,
  ICBID_SLAVE_MMU_MODEM_XPU_CFG          = 112,
  ICBID_SLAVE_MSS_INT                    = 113,
  ICBID_SLAVE_PCNOC_INT_0                = 114,
  ICBID_SLAVE_PCNOC_INT_1                = 115,
  ICBID_SLAVE_PCNOC_M_0                  = 116,
  ICBID_SLAVE_PCNOC_M_1                  = 117,
  ICBID_SLAVE_PCNOC_S_0                  = 118,
  ICBID_SLAVE_PCNOC_S_1                  = 119,
  ICBID_SLAVE_PCNOC_S_2                  = 120,
  ICBID_SLAVE_PCNOC_S_3                  = 121,
  ICBID_SLAVE_PCNOC_S_4                  = 122,
  ICBID_SLAVE_PCNOC_S_6                  = 123,
  ICBID_SLAVE_PCNOC_S_7                  = 124,
  ICBID_SLAVE_PCNOC_S_8                  = 125,
  ICBID_SLAVE_PCNOC_S_9                  = 126,
  ICBID_SLAVE_PRNG_XPU_CFG               = 127,
  ICBID_SLAVE_QDSS_INT                   = 128,
  ICBID_SLAVE_RPM_XPU_CFG                = 129,
  ICBID_SLAVE_SNOC_INT_0                 = 130,
  ICBID_SLAVE_SNOC_INT_1                 = 131,
  ICBID_SLAVE_SNOC_INT_BIMC              = 132,
  ICBID_SLAVE_TCU                        = 133,
  ICBID_SLAVE_BIMC_INT_0                 = 134,
  ICBID_SLAVE_BIMC_INT_1                 = 135,
  ICBID_SLAVE_RICA_CFG                   = 136,
  ICBID_SLAVE_SNOC_BIMC_2                = 137,
  ICBID_SLAVE_BIMC_SNOC_1                = 138,
  ICBID_SLAVE_PNOC_A1NOC                 = 139,
  ICBID_SLAVE_SNOC_VMEM                  = 140,
  ICBID_SLAVE_A0NOC_SNOC                 = 141,
  ICBID_SLAVE_ANOC_SNOC                  = 141,
  ICBID_SLAVE_A1NOC_SNOC                 = 142,
  ICBID_SLAVE_A2NOC_SNOC                 = 143,
  ICBID_SLAVE_A0NOC_CFG                  = 144,
  ICBID_SLAVE_ANOC_MPU_CFG               = 144,
  ICBID_SLAVE_A0NOC_MPU_CFG              = 145,
  ICBID_SLAVE_A0NOC_SMMU_CFG             = 146,
  ICBID_SLAVE_A1NOC_CFG                  = 147,
  ICBID_SLAVE_A1NOC_MPU_CFG              = 148,
  ICBID_SLAVE_A1NOC_SMMU_CFG             = 149,
  ICBID_SLAVE_A2NOC_CFG                  = 150,
  ICBID_SLAVE_A2NOC_MPU_CFG              = 151,
  ICBID_SLAVE_A2NOC_SMMU_CFG             = 152,
  ICBID_SLAVE_AHB2PHY                    = 153,
  ICBID_SLAVE_CAMERA_THROTTLE_CFG        = 154,
  ICBID_SLAVE_CAMERA_RT_THROTTLE_CFG     = 154,
  ICBID_SLAVE_DCC_CFG                    = 155,
  ICBID_SLAVE_DISPLAY_THROTTLE_CFG       = 156,
  ICBID_SLAVE_DSA_CFG                    = 157,
  ICBID_SLAVE_DSA_MPU_CFG                = 158,
  ICBID_SLAVE_SSC_MPU_CFG                = 159,
  ICBID_SLAVE_HMSS_L3                    = 160,
  ICBID_SLAVE_LPASS_SMMU_CFG             = 161,
  ICBID_SLAVE_MMAGIC_CFG                 = 162,
  ICBID_SLAVE_PCIE20_AHB2PHY             = 163,
  ICBID_SLAVE_PCIE_2                     = 164,
  ICBID_SLAVE_PCIE_2_CFG                 = 165,
  ICBID_SLAVE_PIMEM                      = 166,
  ICBID_SLAVE_PIMEM_CFG                  = 167,
  ICBID_SLAVE_QDSS_RBCPR_APU_CFG         = 168,
  ICBID_SLAVE_RBCPR_CX                   = 169,
  ICBID_SLAVE_RBCPR_MX                   = 170,
  ICBID_SLAVE_SMMU_CPP_CFG               = 171,
  ICBID_SLAVE_SMMU_JPEG_CFG              = 172,
  ICBID_SLAVE_SMMU_MDP_CFG               = 173,
  ICBID_SLAVE_SMMU_ROTATOR_CFG           = 174,
  ICBID_SLAVE_SMMU_VENUS_CFG             = 175,
  ICBID_SLAVE_SMMU_VFE_CFG               = 176,
  ICBID_SLAVE_SSC_CFG                    = 177,
  ICBID_SLAVE_VENUS_THROTTLE_CFG         = 178,
  ICBID_SLAVE_VENUS_CVP_THROTTLE_CFG     = 178,
  ICBID_SLAVE_VMEM                       = 179,
  ICBID_SLAVE_VMEM_CFG                   = 180,
  ICBID_SLAVE_QDSS_MPU_CFG               = 181,
  ICBID_SLAVE_USB3_PHY_CFG               = 182,
  ICBID_SLAVE_IPA_CFG                    = 183,
  ICBID_SLAVE_PCNOC_INT_2                = 184,
  ICBID_SLAVE_PCNOC_INT_3                = 185,
  ICBID_SLAVE_PCNOC_INT_4                = 186,
  ICBID_SLAVE_PCNOC_INT_5                = 187,
  ICBID_SLAVE_PCNOC_INT_6                = 188,
  ICBID_SLAVE_PCNOC_S_5                  = 189,
  ICBID_SLAVE_QSPI                       = 190,
  ICBID_SLAVE_QSPI_0                     = 190,
  ICBID_SLAVE_A1NOC_MS_MPU_CFG           = 191,
  ICBID_SLAVE_A2NOC_MS_MPU_CFG           = 192,
  ICBID_SLAVE_MODEM_Q6_SMMU_CFG          = 193,
  ICBID_SLAVE_MSS_MPU_CFG                = 194,
  ICBID_SLAVE_MSS_PROC_MS_MPU_CFG        = 195,
  ICBID_SLAVE_SKL                        = 196,
  ICBID_SLAVE_SNOC_INT_2                 = 197,
  ICBID_SLAVE_SMMNOC_BIMC                = 198,
  ICBID_SLAVE_CRVIRT_A1NOC               = 199,
  ICBID_SLAVE_SGMII                      = 200,
  ICBID_SLAVE_QHS4_APPS                  = 201,
  ICBID_SLAVE_BIMC_PCNOC                 = 202,
  ICBID_SLAVE_PCNOC_BIMC_1               = 203,
  ICBID_SLAVE_SPMI_FETCHER               = 204,
  ICBID_SLAVE_MMSS_SMMU_CFG              = 205,
  ICBID_SLAVE_WLAN                       = 206,
  ICBID_SLAVE_CRVIRT_A2NOC               = 207,
  ICBID_SLAVE_CNOC_A2NOC                 = 208,
  ICBID_SLAVE_GLM                        = 209,
  ICBID_SLAVE_GNOC_BIMC                  = 210,
  ICBID_SLAVE_GNOC_MEM_NOC               = 210,
  ICBID_SLAVE_GNOC_SNOC                  = 211,
  ICBID_SLAVE_QM_CFG                     = 212,
  ICBID_SLAVE_TLMM_EAST                  = 213,
  ICBID_SLAVE_TLMM_NORTH                 = 214,
  ICBID_SLAVE_TLMM_WEST                  = 215,
  ICBID_SLAVE_TLMM_SOUTH                 = 216,
  ICBID_SLAVE_SPSS_CFG                   = 217,
  ICBID_SLAVE_AOP                        = 218,
  ICBID_SLAVE_AOSS                       = 219,
  ICBID_SLAVE_CDSP_CFG                   = 220,
  ICBID_SLAVE_CNOC_DDRSS                 = 221,
  ICBID_SLAVE_DDRSS_CFG                  = 222,
  ICBID_SLAVE_DDRSS_XPU_CFG              = 223,
  ICBID_SLAVE_LLCC_CFG                   = 224,
  ICBID_SLAVE_MC_CFG                     = 225,
  ICBID_SLAVE_MCCC                       = 226,
  ICBID_SLAVE_MCCC_MASTER                = 227,
  ICBID_SLAVE_MEM_NOC_CFG                = 228,
  ICBID_SLAVE_GEM_NOC_CFG                = 228,
  ICBID_SLAVE_SOUTH_PHY_CFG              = 229,
  ICBID_SLAVE_QM_MPU_CFG                 = 230,
  ICBID_SLAVE_QMIP_0_CFG                 = 231,
  ICBID_SLAVE_QMIP_1_CFG                 = 232,
  ICBID_SLAVE_QMIP_2_CFG                 = 233,
  ICBID_SLAVE_SHRM_CFG                   = 234,
  ICBID_SLAVE_SHRM_MEM                   = 235,
  ICBID_SLAVE_UFS_MEM_CFG                = 236,
  ICBID_SLAVE_UFS_MEM_0_CFG              = 236,
  ICBID_SLAVE_VSENSE_CTRL_CFG            = 237,
  ICBID_SLAVE_MNOC_SF_MEM_NOC            = 238,
  ICBID_SLAVE_MEM_NOC_GNOC               = 239,
  ICBID_SLAVE_CDC_SNOC_GC                = 240,
  ICBID_SLAVE_CDC_SNOC_SF                = 241,
  ICBID_SLAVE_CDC_TCU                    = 242,
  ICBID_SLAVE_LLCC                       = 243,
  ICBID_SLAVE_LPASS_SNOC                 = 244,
  ICBID_SLAVE_MEM_NOC_PCIE_SNOC          = 245,
  ICBID_SLAVE_ANOC_PCIE_SNOC             = 246,
  ICBID_SLAVE_ANOC_PCIE_GEM_NOC          = 246,
  ICBID_SLAVE_CDSP_MEM_NOC               = 247,
  ICBID_SLAVE_CDSP_GEM_NOC               = 247,
  ICBID_SLAVE_BOOT_IMEM                  = 248,
  ICBID_SLAVE_CDSP_TCM                   = 249,
  ICBID_SLAVE_CDSP_HCP_VAPSS             = 250,
  ICBID_SLAVE_CDSP_DMA_VAPSS             = 251,
  ICBID_SLAVE_SERVICE_A1NOC              = 252,
  ICBID_SLAVE_SERVICE_A2NOC              = 253,
  ICBID_SLAVE_SERVICE_CDSP_NOC           = 254,
  ICBID_SLAVE_SERVICE_VAPSS_NOC          = 255,
  ICBID_SLAVE_SERVICE_DC_NOC             = 256,
  ICBID_SLAVE_SERVICE_GNOC               = 257,
  ICBID_SLAVE_SERVICE_MEM_NOC            = 258,
  ICBID_SLAVE_SERVICE_GEM_NOC            = 258,
  ICBID_SLAVE_ANOC_IPA                   = 259,
  ICBID_SLAVE_ECC_CFG                    = 260,
  ICBID_SLAVE_MCDMA_MS_MPU_CFG           = 261,
  ICBID_SLAVE_PCNOC_QHS6                 = 262,
  ICBID_SLAVE_SNOC_QHS0                  = 263,
  ICBID_SLAVE_IPA_CORE                   = 264,
  ICBID_SLAVE_CAMNOC_UNCOMP              = 265,
  ICBID_SLAVE_ANOC_PCIE_A1NOC_SNOC       = 266,
  ICBID_SLAVE_CCD                        = 267,
  ICBID_SLAVE_SENSORSS_CCD               = 267,
  ICBID_SLAVE_LPASS_CORE                 = 268,
  ICBID_SLAVE_MCC                        = 269,
  ICBID_SLAVE_SENSORSS_MCC               = 269,
  ICBID_SLAVE_PRAM                       = 270,
  ICBID_SLAVE_SENSORSS_PRAM              = 270,
  ICBID_SLAVE_Q6                         = 271,
  ICBID_SLAVE_SENSORSS_PROC              = 271,
  ICBID_SLAVE_Q6_MPU_CFG                 = 272,
  ICBID_SLAVE_SENSORSS_Q6_MPU_CFG        = 272,
  ICBID_SLAVE_QTIMER                     = 273,
  ICBID_SLAVE_SENSORSS_QTIMER            = 273,
  ICBID_SLAVE_QUPV3                      = 274,
  ICBID_SLAVE_SENSORSS_QUPV3             = 274,
  ICBID_SLAVE_RSCC                       = 275,
  ICBID_SLAVE_SENSORSS_RSCC              = 275,
  ICBID_SLAVE_SDC                        = 276,
  ICBID_SLAVE_SDC_MPU_CFG                = 277,
  ICBID_SLAVE_VOLTAGE_SENSOR_CX          = 278,
  ICBID_SLAVE_SENSORSS_VOLTAGE_SENSOR_CX = 278,
  ICBID_SLAVE_VOLTAGE_SENSOR_MX          = 279,
  ICBID_SLAVE_SENSORSS_VOLTAGE_SENSOR_MX = 279,
  ICBID_SLAVE_LPASS_ANOC                 = 280,
  ICBID_SLAVE_SERVIC_SSC_NOC             = 281,
  ICBID_SLAVE_SERVICE_SSC_NOC            = 281,
  ICBID_SLAVE_SERVIC_SSC_LPASS_CORE      = 282,
  ICBID_SLAVE_SERVICE_SSC_LPASS_CORE     = 282,
  ICBID_SLAVE_DEBUG                      = 283,
  ICBID_SLAVE_SENSORSS_DEBUG             = 283,
  ICBID_SLAVE_AHB2PHY_SOUTH              = 284,
  ICBID_SLAVE_CAMERA_NRT_THROTTLE_CFG    = 285,
  ICBID_SLAVE_RBCPR_MMCX_CFG             = 286,
  ICBID_SLAVE_NPU_CFG                    = 287,
  ICBID_SLAVE_NORTH_PHY_CFG              = 288,
  ICBID_SLAVE_VENUS_VCODEC_THROTTLE_CFG  = 289,
  ICBID_SLAVE_SHRM_MPU_CFG               = 290,
  ICBID_SLAVE_ECC                        = 291,
  ICBID_SLAVE_SSC_NOC_ANOC               = 292,
  ICBID_SLAVE_QUP_0                      = 293,
  ICBID_SLAVE_EMMC_CFG                   = 294,
  ICBID_SLAVE_SERVICE_GEM_NOC_1          = 295,
  ICBID_SLAVE_PCIE_3                     = 296,
  ICBID_SLAVE_PCIE_3_CFG                 = 297,
  ICBID_SLAVE_AHB2PHY_CENTER             = 298,
  ICBID_SLAVE_AHB2PHY_EAST               = 299,
  ICBID_SLAVE_AHB2PHY_WEST               = 300,
  ICBID_SLAVE_QSPI_1                     = 301,
  ICBID_SLAVE_UFS_MEM_1_CFG              = 302,
  ICBID_SLAVE_USB3_2                     = 303,
  ICBID_SLAVE_DC_NOC_GEMNOC              = 304,
  ICBID_SLAVE_ANOC_IPA_MS_MPU_CFG        = 305,
  ICBID_SLAVE_ANOC_MS_MPU_CFG            = 306,
  ICBID_SLAVE_SPMI_VGI_COEX              = 307,
  ICBID_SLAVE_PCNOC_QHS4                 = 308,
  ICBID_SLAVE_EMAC_AVB_CFG               = 309,
  ICBID_SLAVE_PCIE_CFG                   = 310,
  ICBID_SLAVE_USB2                       = 311,
  ICBID_SLAVE_QUP_CORE_1                 = 312,
  ICBID_SLAVE_QUP_CORE_2                 = 313,
  ICBID_SLAVE_SERVICE_GEM_NOC_2          = 314,
  ICBID_SLAVE_LPASS_MPU_CFG              = 315,
  ICBID_SLAVE_LPASS_CORE_CFG             = 316,
  ICBID_SLAVE_LPASS_LPI_CFG              = 317,
  ICBID_SLAVE_LPASS_TOP_CFG              = 318,
  ICBID_SLAVE_SERVICE_LPASS_AG_NOC       = 319,
  ICBID_SLAVE_AHB2PHY_NORTH              = 320,
  ICBID_SLAVE_ANOC_PCIE_GEM_NOC_1        = 321,
  ICBID_SLAVE_CX_RDPM                    = 322,
  ICBID_SLAVE_IPC_ROUTER_CFG             = 323,
  ICBID_SLAVE_ISENSE_CFG                 = 324,
  ICBID_SLAVE_NPU_CAL_DP0                = 325,
  ICBID_SLAVE_NPU_CAL_DP1                = 326,
  ICBID_SLAVE_NPU_COMPUTE_NOC            = 327,
  ICBID_SLAVE_NPU_CP                     = 328,
  ICBID_SLAVE_NPU_DPM                    = 329,
  ICBID_SLAVE_NPU_INT_DMA_BWMON_CFG      = 330,
  ICBID_SLAVE_NPU_LLM_CFG                = 331,
  ICBID_SLAVE_NPU_TCM                    = 332,
  ICBID_SLAVE_SERVICE_NPU_NOC            = 333,
  ICBID_SLAVE_CDSP_NOC_A2NOC_COMP_NOC    = 334,
  ICBID_SLAVE_DISPLAY_RT_THROTTLE_CFG    = 335,
  ICBID_SLAVE_QUP_CORE_0                 = 336,
  ICBID_SLAVE_COUNT                      = 337,
  ICBID_SLAVE_NONE                       = 337,
  ICBID_SLAVE_SIZE                       = 2147483647,
 #endif
};

typedef enum __anon_ICBId_SlaveType ICBId_SlaveType;

typedef struct icb_client *icb_client_handle;

struct ClockICBRequest {
  ICBId_MasterType     eMaster;
  ICBId_SlaveType      eSlave;
  uint32               nRequest;
  icb_client_handle    hICB;
};

_Static_assert (sizeof (struct ClockICBRequest) == 0x18, "ClockICBRequest");

_Static_assert (__builtin_offsetof (struct ClockICBRequest, eMaster) == 0x0, "ClockICBRequest.eMaster");

_Static_assert (__builtin_offsetof (struct ClockICBRequest, eSlave) == 0x4, "ClockICBRequest.eSlave");

_Static_assert (__builtin_offsetof (struct ClockICBRequest, nRequest) == 0x8, "ClockICBRequest.nRequest");

_Static_assert (__builtin_offsetof (struct ClockICBRequest, hICB) == 0x10, "ClockICBRequest.hICB");

enum __anon_rail_voltage_level {
  RAIL_VOLTAGE_LEVEL_OFF        = 0,
  RAIL_VOLTAGE_LEVEL_RET        = 16,
  RAIL_VOLTAGE_LEVEL_MIN_SVS    = 48,
  RAIL_VOLTAGE_LEVEL_LOW_SVS    = 64,
  RAIL_VOLTAGE_LEVEL_SVS        = 128,
  RAIL_VOLTAGE_LEVEL_SVS_L1     = 192,
  RAIL_VOLTAGE_LEVEL_NOM        = 256,
  RAIL_VOLTAGE_LEVEL_NOM_L1     = 320,
  RAIL_VOLTAGE_LEVEL_NOM_L2     = 336,
  RAIL_VOLTAGE_LEVEL_TUR        = 384,
  RAIL_VOLTAGE_LEVEL_TUR_L1     = 416,
  RAIL_VOLTAGE_LEVEL_MAX        = 416,
  RAIL_VOLTAGE_LEVEL_NUM_LEVELS = 11,
  RAIL_VOLTAGE_LEVEL_INVALID    = -1,
  RAIL_VOLTAGE_LEVEL_OVERLIMIT  = -2,
};

typedef enum __anon_rail_voltage_level rail_voltage_level;

struct ClockVoltageRequest {
  const char            *szRail;
  rail_voltage_level    eVLVL;
  int                   nRailAddr;
  int                   nHLVL;
};

_Static_assert (sizeof (struct ClockVoltageRequest) == 0x18, "ClockVoltageRequest");

_Static_assert (__builtin_offsetof (struct ClockVoltageRequest, szRail) == 0x0, "ClockVoltageRequest.szRail");

_Static_assert (__builtin_offsetof (struct ClockVoltageRequest, eVLVL) == 0x8, "ClockVoltageRequest.eVLVL");

_Static_assert (__builtin_offsetof (struct ClockVoltageRequest, nRailAddr) == 0xc, "ClockVoltageRequest.nRailAddr");

_Static_assert (__builtin_offsetof (struct ClockVoltageRequest, nHLVL) == 0x10, "ClockVoltageRequest.nHLVL");

typedef struct ClockDomain ClockDomain;

typedef struct ClockPowerDomain ClockPowerDomain;

struct Clock {
  char                     *szName;
  HAL_clk_ClockDescType    HALClock;
  ClockDomain              *pDomain;
  ClockPowerDomain         *pPowerDomain;
  uint32                   nReferenceCount;
};

_Static_assert (sizeof (struct Clock) == 0x38, "Clock");

_Static_assert (__builtin_offsetof (struct Clock, szName) == 0x0, "Clock.szName");

_Static_assert (__builtin_offsetof (struct Clock, HALClock) == 0x8, "Clock.HALClock");

_Static_assert (__builtin_offsetof (struct Clock, pDomain) == 0x20, "Clock.pDomain");

_Static_assert (__builtin_offsetof (struct Clock, pPowerDomain) == 0x28, "Clock.pPowerDomain");

_Static_assert (__builtin_offsetof (struct Clock, nReferenceCount) == 0x30, "Clock.nReferenceCount");

struct HAL_clk_ClockDomainDescType {
  uintnt    nCGRAddr;
  uint32    *aSourceMap;
  uint32    nDFSStates;
};

_Static_assert (sizeof (struct HAL_clk_ClockDomainDescType) == 0x18, "HAL_clk_ClockDomainDescType");

_Static_assert (__builtin_offsetof (struct HAL_clk_ClockDomainDescType, nCGRAddr) == 0x0, "HAL_clk_ClockDomainDescType.nCGRAddr");

_Static_assert (__builtin_offsetof (struct HAL_clk_ClockDomainDescType, aSourceMap) == 0x8, "HAL_clk_ClockDomainDescType.aSourceMap");

_Static_assert (__builtin_offsetof (struct HAL_clk_ClockDomainDescType, nDFSStates) == 0x10, "HAL_clk_ClockDomainDescType.nDFSStates");

typedef struct HAL_clk_ClockDomainDescType HAL_clk_ClockDomainDescType;

typedef struct __anon_ClockMuxConfigType ClockMuxConfigType;

struct ClockDomain {
  HAL_clk_ClockDomainDescType    HALClockDomain;
  ClockMuxConfigType             *aBSPConfig;
  ClockMuxConfigType             *pActiveConfig;
  ClockSource                    *pSource;
  uint32                         nReferenceCount;
  ClockVRegLevelType             eVRegLevel;
  uint32                         nFlags;
};

_Static_assert (sizeof (struct ClockDomain) == 0x40, "ClockDomain");

_Static_assert (__builtin_offsetof (struct ClockDomain, HALClockDomain) == 0x0, "ClockDomain.HALClockDomain");

_Static_assert (__builtin_offsetof (struct ClockDomain, aBSPConfig) == 0x18, "ClockDomain.aBSPConfig");

_Static_assert (__builtin_offsetof (struct ClockDomain, pActiveConfig) == 0x20, "ClockDomain.pActiveConfig");

_Static_assert (__builtin_offsetof (struct ClockDomain, pSource) == 0x28, "ClockDomain.pSource");

_Static_assert (__builtin_offsetof (struct ClockDomain, nReferenceCount) == 0x30, "ClockDomain.nReferenceCount");

_Static_assert (__builtin_offsetof (struct ClockDomain, eVRegLevel) == 0x34, "ClockDomain.eVRegLevel");

_Static_assert (__builtin_offsetof (struct ClockDomain, nFlags) == 0x38, "ClockDomain.nFlags");

enum __anon_HAL_clk_SourceType {
  HAL_CLK_SOURCE_XO          = 0,
  HAL_CLK_SOURCE_GPLL0       = 1,
  HAL_CLK_SOURCE_GPLL0_DIV2  = 2,
  HAL_CLK_SOURCE_SCCPLL      = 3,
  HAL_CLK_SOURCE_SCCPLL_EVEN = 4,
  HAL_CLK_SOURCE_TOTAL       = 5,
};

typedef enum __anon_HAL_clk_SourceType HAL_clk_SourceType;

struct __anon_HAL_clk_ClockMuxConfigType {
  HAL_clk_SourceType    eSource;
  uint8                 nDiv2x;
  uint16                nM;
  uint16                nN;
  uint8                 nDFSIdx;
};

_Static_assert (sizeof (struct __anon_HAL_clk_ClockMuxConfigType) == 0xc, "__anon_HAL_clk_ClockMuxConfigType");

_Static_assert (__builtin_offsetof (struct __anon_HAL_clk_ClockMuxConfigType, eSource) == 0x0, "__anon_HAL_clk_ClockMuxConfigType.eSource");

_Static_assert (__builtin_offsetof (struct __anon_HAL_clk_ClockMuxConfigType, nDiv2x) == 0x4, "__anon_HAL_clk_ClockMuxConfigType.nDiv2x");

_Static_assert (__builtin_offsetof (struct __anon_HAL_clk_ClockMuxConfigType, nM) == 0x6, "__anon_HAL_clk_ClockMuxConfigType.nM");

_Static_assert (__builtin_offsetof (struct __anon_HAL_clk_ClockMuxConfigType, nN) == 0x8, "__anon_HAL_clk_ClockMuxConfigType.nN");

_Static_assert (__builtin_offsetof (struct __anon_HAL_clk_ClockMuxConfigType, nDFSIdx) == 0xa, "__anon_HAL_clk_ClockMuxConfigType.nDFSIdx");

typedef struct __anon_HAL_clk_ClockMuxConfigType HAL_clk_ClockMuxConfigType;

struct __anon_4c533 {
  uint8    nMajor;
  uint8    nMinor;
};

_Static_assert (sizeof (struct __anon_4c533) == 0x2, "__anon_4c533");

_Static_assert (__builtin_offsetof (struct __anon_4c533, nMajor) == 0x0, "__anon_4c533.nMajor");

_Static_assert (__builtin_offsetof (struct __anon_4c533, nMinor) == 0x1, "__anon_4c533.nMinor");

struct __anon_4c55c {
  uint8    nMajor;
  uint8    nMinor;
};

_Static_assert (sizeof (struct __anon_4c55c) == 0x2, "__anon_4c55c");

_Static_assert (__builtin_offsetof (struct __anon_4c55c, nMajor) == 0x0, "__anon_4c55c.nMajor");

_Static_assert (__builtin_offsetof (struct __anon_4c55c, nMinor) == 0x1, "__anon_4c55c.nMinor");

struct __anon_ClockHWVersionType {
  struct __anon_4c533    Min;
  struct __anon_4c55c    Max;
};

_Static_assert (sizeof (struct __anon_ClockHWVersionType) == 0x4, "__anon_ClockHWVersionType");

_Static_assert (__builtin_offsetof (struct __anon_ClockHWVersionType, Min) == 0x0, "__anon_ClockHWVersionType.Min");

_Static_assert (__builtin_offsetof (struct __anon_ClockHWVersionType, Max) == 0x2, "__anon_ClockHWVersionType.Max");

typedef struct __anon_ClockHWVersionType ClockHWVersionType;

struct __anon_ClockMuxConfigType {
  uint32                        nFreqHz;
  HAL_clk_ClockMuxConfigType    HALConfig;
  ClockVRegLevelType            eVRegLevel;
  ClockHWVersionType            HWVersion;
};

_Static_assert (sizeof (struct __anon_ClockMuxConfigType) == 0x18, "__anon_ClockMuxConfigType");

_Static_assert (__builtin_offsetof (struct __anon_ClockMuxConfigType, nFreqHz) == 0x0, "__anon_ClockMuxConfigType.nFreqHz");

_Static_assert (__builtin_offsetof (struct __anon_ClockMuxConfigType, HALConfig) == 0x4, "__anon_ClockMuxConfigType.HALConfig");

_Static_assert (__builtin_offsetof (struct __anon_ClockMuxConfigType, eVRegLevel) == 0x10, "__anon_ClockMuxConfigType.eVRegLevel");

_Static_assert (__builtin_offsetof (struct __anon_ClockMuxConfigType, HWVersion) == 0x14, "__anon_ClockMuxConfigType.HWVersion");

struct __anon_HAL_clk_SourceDescType {
  uintnt    nModeAddr;
  uint32    nVoteMask;
};

_Static_assert (sizeof (struct __anon_HAL_clk_SourceDescType) == 0x10, "__anon_HAL_clk_SourceDescType");

_Static_assert (__builtin_offsetof (struct __anon_HAL_clk_SourceDescType, nModeAddr) == 0x0, "__anon_HAL_clk_SourceDescType.nModeAddr");

_Static_assert (__builtin_offsetof (struct __anon_HAL_clk_SourceDescType, nVoteMask) == 0x8, "__anon_HAL_clk_SourceDescType.nVoteMask");

typedef struct __anon_HAL_clk_SourceDescType HAL_clk_SourceDescType;

struct ClockSource {
  HAL_clk_SourceDescType    HALSource;
  uint32                    nReferenceCount;
  ClockRPMResource          *pRPM;
  ClockSource               *pSource;
};

_Static_assert (sizeof (struct ClockSource) == 0x28, "ClockSource");

_Static_assert (__builtin_offsetof (struct ClockSource, HALSource) == 0x0, "ClockSource.HALSource");

_Static_assert (__builtin_offsetof (struct ClockSource, nReferenceCount) == 0x10, "ClockSource.nReferenceCount");

_Static_assert (__builtin_offsetof (struct ClockSource, pRPM) == 0x18, "ClockSource.pRPM");

_Static_assert (__builtin_offsetof (struct ClockSource, pSource) == 0x20, "ClockSource.pSource");

struct ClockPowerDomain {
  HAL_clk_PowerDomainDescType    HALPowerDomain;
  uint32                         nReferenceCount;
};

_Static_assert (sizeof (struct ClockPowerDomain) == 0x18, "ClockPowerDomain");

_Static_assert (__builtin_offsetof (struct ClockPowerDomain, HALPowerDomain) == 0x0, "ClockPowerDomain.HALPowerDomain");

_Static_assert (__builtin_offsetof (struct ClockPowerDomain, nReferenceCount) == 0x10, "ClockPowerDomain.nReferenceCount");

enum __anon_ClockGroupType {
  CLOCK_GROUP_ABT      = 0,
  CLOCK_GROUP_BUS      = 1,
  CLOCK_GROUP_INIT     = 2,
  CLOCK_GROUP_QDSS     = 3,
  CLOCK_GROUP_INIT_SSC = 4,
  CLOCK_GROUP_TOTAL    = 5,
};

struct ClockRegRegion {
  const uint32    *aValues;
  uint32          nValues;
  uintnt          nBaseAddr;
};

_Static_assert (sizeof (struct ClockRegRegion) == 0x18, "ClockRegRegion");

_Static_assert (__builtin_offsetof (struct ClockRegRegion, aValues) == 0x0, "ClockRegRegion.aValues");

_Static_assert (__builtin_offsetof (struct ClockRegRegion, nValues) == 0x8, "ClockRegRegion.nValues");

_Static_assert (__builtin_offsetof (struct ClockRegRegion, nBaseAddr) == 0x10, "ClockRegRegion.nBaseAddr");

struct __anon_4e929 {
  uint8    nMajor;
  uint8    nMinor;
};

_Static_assert (sizeof (struct __anon_4e929) == 0x2, "__anon_4e929");

_Static_assert (__builtin_offsetof (struct __anon_4e929, nMajor) == 0x0, "__anon_4e929.nMajor");

_Static_assert (__builtin_offsetof (struct __anon_4e929, nMinor) == 0x1, "__anon_4e929.nMinor");

struct __anon_4e952 {
  uint8    nMajor;
  uint8    nMinor;
};

_Static_assert (sizeof (struct __anon_4e952) == 0x2, "__anon_4e952");

_Static_assert (__builtin_offsetof (struct __anon_4e952, nMajor) == 0x0, "__anon_4e952.nMajor");

_Static_assert (__builtin_offsetof (struct __anon_4e952, nMinor) == 0x1, "__anon_4e952.nMinor");

struct __anon_50d47 {
  uint8    nMajor;
  uint8    nMinor;
};

_Static_assert (sizeof (struct __anon_50d47) == 0x2, "__anon_50d47");

_Static_assert (__builtin_offsetof (struct __anon_50d47, nMajor) == 0x0, "__anon_50d47.nMajor");

_Static_assert (__builtin_offsetof (struct __anon_50d47, nMinor) == 0x1, "__anon_50d47.nMinor");

struct __anon_50d70 {
  uint8    nMajor;
  uint8    nMinor;
};

_Static_assert (sizeof (struct __anon_50d70) == 0x2, "__anon_50d70");

_Static_assert (__builtin_offsetof (struct __anon_50d70, nMajor) == 0x0, "__anon_50d70.nMajor");

_Static_assert (__builtin_offsetof (struct __anon_50d70, nMinor) == 0x1, "__anon_50d70.nMinor");

typedef struct __anon_DalPlatformInfoPlatformInfoType DalPlatformInfoPlatformInfoType;

typedef struct __anon_PlatformInfoKVPSType PlatformInfoKVPSType;

struct PlatformInfoDrvCtxt {
  DalPlatformInfoPlatformInfoType    PlatformInfo;
  uint32                             nNumKVPS;
  PlatformInfoKVPSType               *aKVPS;
};

_Static_assert (sizeof (struct PlatformInfoDrvCtxt) == 0x20, "PlatformInfoDrvCtxt");

_Static_assert (__builtin_offsetof (struct PlatformInfoDrvCtxt, PlatformInfo) == 0x0, "PlatformInfoDrvCtxt.PlatformInfo");

_Static_assert (__builtin_offsetof (struct PlatformInfoDrvCtxt, nNumKVPS) == 0x10, "PlatformInfoDrvCtxt.nNumKVPS");

_Static_assert (__builtin_offsetof (struct PlatformInfoDrvCtxt, aKVPS) == 0x18, "PlatformInfoDrvCtxt.aKVPS");

struct __anon_PlatformInfoKVPSType {
  uint32    nKey;
  uint32    nValue;
};

_Static_assert (sizeof (struct __anon_PlatformInfoKVPSType) == 0x8, "__anon_PlatformInfoKVPSType");

_Static_assert (__builtin_offsetof (struct __anon_PlatformInfoKVPSType, nKey) == 0x0, "__anon_PlatformInfoKVPSType.nKey");

_Static_assert (__builtin_offsetof (struct __anon_PlatformInfoKVPSType, nValue) == 0x4, "__anon_PlatformInfoKVPSType.nValue");

enum __anon_DalPlatformInfoKeyType {
 #if QHYP_SDM855
  DALPLATFORMINFO_KEY_UNKNOWN     = 0,
  DALPLATFORMINFO_KEY_DDR_FREQ    = 1,
  DALPLATFORMINFO_KEY_GFX_FREQ    = 2,
  DALPLATFORMINFO_KEY_CAMERA_FREQ = 3,
  DALPLATFORMINFO_KEY_FUSION      = 4,
  DALPLATFORMINFO_KEY_CUST        = 5,
  DALPLATFORMINFO_KEY_NAND_SCRUB  = 6,
  DALPLATFORMINFO_NUM_KEYS        = 7,
  DALPLATFORMINFO_KEY_32BITS      = 2147483647,
 #else
  DALPLATFORMINFO_KEY_UNKNOWN     = 0,
  DALPLATFORMINFO_KEY_DDR_FREQ    = 1,
  DALPLATFORMINFO_KEY_GFX_FREQ    = 2,
  DALPLATFORMINFO_KEY_CAMERA_FREQ = 3,
  DALPLATFORMINFO_KEY_FUSION      = 4,
  DALPLATFORMINFO_KEY_CUST        = 5,
  DALPLATFORMINFO_KEY_NAND_SCRUB  = 6,
  DALPLATFORMINFO_KEY_SLT         = 7,
  DALPLATFORMINFO_KEY_PMIC        = 8,
  DALPLATFORMINFO_NUM_KEYS        = 9,
  DALPLATFORMINFO_KEY_32BITS      = 2147483647,
 #endif
};

struct _DAL_LOCK {
  uint32    lock;
  uint32    reserved;
  uint32    type;
  uint32    version;
};

_Static_assert (sizeof (struct _DAL_LOCK) == 0x10, "_DAL_LOCK");

_Static_assert (__builtin_offsetof (struct _DAL_LOCK, lock) == 0x0, "_DAL_LOCK.lock");

_Static_assert (__builtin_offsetof (struct _DAL_LOCK, reserved) == 0x4, "_DAL_LOCK.reserved");

_Static_assert (__builtin_offsetof (struct _DAL_LOCK, type) == 0x8, "_DAL_LOCK.type");

_Static_assert (__builtin_offsetof (struct _DAL_LOCK, version) == 0xc, "_DAL_LOCK.version");

typedef struct _DAL_LOCK DAL_LOCK;

struct _DALGLB_HEADER {
  uint32      size;
  char        name[12];
  DAL_LOCK    lock;
};

_Static_assert (sizeof (struct _DALGLB_HEADER) == 0x20, "_DALGLB_HEADER");

_Static_assert (__builtin_offsetof (struct _DALGLB_HEADER, size) == 0x0, "_DALGLB_HEADER.size");

_Static_assert (__builtin_offsetof (struct _DALGLB_HEADER, name) == 0x4, "_DALGLB_HEADER.name");

_Static_assert (__builtin_offsetof (struct _DALGLB_HEADER, lock) == 0x10, "_DALGLB_HEADER.lock");

typedef struct _DALGLB_HEADER DALGLB_HEADER;

struct __anon_PlatformInfoGlbCtxType {
  DALGLB_HEADER                      DALGLBHeader;
  DalPlatformInfoPlatformInfoType    PlatformInfo;
  uint32                             nNumKVPS;
  PlatformInfoKVPSType               aKVPS[];
};

_Static_assert (sizeof (struct __anon_PlatformInfoGlbCtxType) == 0x34, "__anon_PlatformInfoGlbCtxType");

_Static_assert (__builtin_offsetof (struct __anon_PlatformInfoGlbCtxType, DALGLBHeader) == 0x0, "__anon_PlatformInfoGlbCtxType.DALGLBHeader");

_Static_assert (__builtin_offsetof (struct __anon_PlatformInfoGlbCtxType, PlatformInfo) == 0x20, "__anon_PlatformInfoGlbCtxType.PlatformInfo");

_Static_assert (__builtin_offsetof (struct __anon_PlatformInfoGlbCtxType, nNumKVPS) == 0x30, "__anon_PlatformInfoGlbCtxType.nNumKVPS");

_Static_assert (__builtin_offsetof (struct __anon_PlatformInfoGlbCtxType, aKVPS) == 0x34, "__anon_PlatformInfoGlbCtxType.aKVPS");

struct __anon_ACLogHistory {
  uint32    uHyp_assign_entry;
  uint32    uAc_hyp_assign_before_map_and_copy_and_unmap;
  uint32    uAc_hyp_assign_after_map_and_copy_and_unmap;
  uint32    uHyp_assign_beforeAC;
  uint32    uAC_after_validations;
  uint32    uAC_before_TZ_assign;
  uint32    uAC_before_smc;
  uint32    uAC_after_smc;
  uint32    uAC_after_TZ_assign;
  uint32    uAC_before_unmap;
  uint32    uAC_after_unmap;
  uint32    uAC_before_map;
  uint32    uAC_after_map;
  uint32    uHyp_assign_afterAC;
  uint32    uHyp_assign_exit;
};

_Static_assert (sizeof (struct __anon_ACLogHistory) == 0x3c, "__anon_ACLogHistory");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uHyp_assign_entry) == 0x0, "__anon_ACLogHistory.uHyp_assign_entry");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uAc_hyp_assign_before_map_and_copy_and_unmap) == 0x4, "__anon_ACLogHistory.uAc_hyp_assign_before_map_and_copy_and_unmap");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uAc_hyp_assign_after_map_and_copy_and_unmap) == 0x8, "__anon_ACLogHistory.uAc_hyp_assign_after_map_and_copy_and_unmap");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uHyp_assign_beforeAC) == 0xc, "__anon_ACLogHistory.uHyp_assign_beforeAC");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uAC_after_validations) == 0x10, "__anon_ACLogHistory.uAC_after_validations");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uAC_before_TZ_assign) == 0x14, "__anon_ACLogHistory.uAC_before_TZ_assign");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uAC_before_smc) == 0x18, "__anon_ACLogHistory.uAC_before_smc");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uAC_after_smc) == 0x1c, "__anon_ACLogHistory.uAC_after_smc");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uAC_after_TZ_assign) == 0x20, "__anon_ACLogHistory.uAC_after_TZ_assign");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uAC_before_unmap) == 0x24, "__anon_ACLogHistory.uAC_before_unmap");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uAC_after_unmap) == 0x28, "__anon_ACLogHistory.uAC_after_unmap");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uAC_before_map) == 0x2c, "__anon_ACLogHistory.uAC_before_map");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uAC_after_map) == 0x30, "__anon_ACLogHistory.uAC_after_map");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uHyp_assign_afterAC) == 0x34, "__anon_ACLogHistory.uHyp_assign_afterAC");

_Static_assert (__builtin_offsetof (struct __anon_ACLogHistory, uHyp_assign_exit) == 0x38, "__anon_ACLogHistory.uHyp_assign_exit");

enum __anon_ACSmmuTimeStampLocaiton {
  AC_HYP_ASSIGN_ENTRY                         = 0,
  AC_HYP_ASSIGN_BEFORE_MAP_AND_COPY_AND_UNMAP = 1,
  AC_HYP_ASSIGN_AFTER_MAP_AND_COPY_AND_UNMAP  = 2,
  AC_HYP_ASSIGN_BEFOREAC                      = 3,
  AC_AC_AFTER_VALIDATIONS                     = 4,
  AC_AC_BEFORE_TZ_ASSIGN                      = 5,
  AC_AC_AFTER_TZ_ASSIGN                       = 6,
  AC_AC_BEFORE_UNMAP                          = 7,
  AC_AC_AFTER_UNMAP                           = 8,
  AC_AC_BEFORE_MAP                            = 9,
  AC_AC_AFTER_MAP                             = 10,
  AC_HYP_ASSIGN_AFTERAC                       = 11,
  AC_HYP_ASSIGN_EXIT                          = 12,
  AC_AC_BEFORE_SMC                            = 13,
  AC_AC_AFTER_SMC                             = 14,
};

struct __anon_ACDestinationAttrType {
  ACMemoryShareabilityType    eShareability;
  ACMemoryAttributesType      eMemAttributes;
};

_Static_assert (sizeof (struct __anon_ACDestinationAttrType) == 0x8, "__anon_ACDestinationAttrType");

_Static_assert (__builtin_offsetof (struct __anon_ACDestinationAttrType, eShareability) == 0x0, "__anon_ACDestinationAttrType.eShareability");

_Static_assert (__builtin_offsetof (struct __anon_ACDestinationAttrType, eMemAttributes) == 0x4, "__anon_ACDestinationAttrType.eMemAttributes");

struct __anon_ACUnmapAttributesType {
  uint64    uSize;
  uint64    uInputAddr;
};

_Static_assert (sizeof (struct __anon_ACUnmapAttributesType) == 0x10, "__anon_ACUnmapAttributesType");

_Static_assert (__builtin_offsetof (struct __anon_ACUnmapAttributesType, uSize) == 0x0, "__anon_ACUnmapAttributesType.uSize");

_Static_assert (__builtin_offsetof (struct __anon_ACUnmapAttributesType, uInputAddr) == 0x8, "__anon_ACUnmapAttributesType.uInputAddr");

struct ACTZSubsysChannel {
  uint64    IPAaddr;
  uint64    IPAsize;
  uint32    dstVM[4];
  uint32    dstVMperm[4];
  uint32    dstVMCnt;
};

_Static_assert (sizeof (struct ACTZSubsysChannel) == 0x38, "ACTZSubsysChannel");

_Static_assert (__builtin_offsetof (struct ACTZSubsysChannel, IPAaddr) == 0x0, "ACTZSubsysChannel.IPAaddr");

_Static_assert (__builtin_offsetof (struct ACTZSubsysChannel, IPAsize) == 0x8, "ACTZSubsysChannel.IPAsize");

_Static_assert (__builtin_offsetof (struct ACTZSubsysChannel, dstVM) == 0x10, "ACTZSubsysChannel.dstVM");

_Static_assert (__builtin_offsetof (struct ACTZSubsysChannel, dstVMperm) == 0x20, "ACTZSubsysChannel.dstVMperm");

_Static_assert (__builtin_offsetof (struct ACTZSubsysChannel, dstVMCnt) == 0x30, "ACTZSubsysChannel.dstVMCnt");

union __anon_53789 {
  byte          *pbVal;
  char          *pszVal;
  uint32        dwVal;
  uint32        *pdwVal;
  const void    *pStruct;
};

_Static_assert (sizeof (union __anon_53789) == 0x8, "__anon_53789");

struct _ACMemoryVmInfo {
  uintptr_t    uStart;
  uint32       uSize;
  uint64       uReadVmMask;
  uint64       uWriteVmMask;
  uint32       uTzPerm;
};

_Static_assert (sizeof (struct _ACMemoryVmInfo) == 0x28, "_ACMemoryVmInfo");

_Static_assert (__builtin_offsetof (struct _ACMemoryVmInfo, uStart) == 0x0, "_ACMemoryVmInfo.uStart");

_Static_assert (__builtin_offsetof (struct _ACMemoryVmInfo, uSize) == 0x8, "_ACMemoryVmInfo.uSize");

_Static_assert (__builtin_offsetof (struct _ACMemoryVmInfo, uReadVmMask) == 0x10, "_ACMemoryVmInfo.uReadVmMask");

_Static_assert (__builtin_offsetof (struct _ACMemoryVmInfo, uWriteVmMask) == 0x18, "_ACMemoryVmInfo.uWriteVmMask");

_Static_assert (__builtin_offsetof (struct _ACMemoryVmInfo, uTzPerm) == 0x20, "_ACMemoryVmInfo.uTzPerm");

struct __anon_ACAssignRulesLog {
  int32     uRuleIdx;
  uint32    uNumMappings;
  uint64    uIpaAddr;
  uint64    uSize;
};

_Static_assert (sizeof (struct __anon_ACAssignRulesLog) == 0x18, "__anon_ACAssignRulesLog");

_Static_assert (__builtin_offsetof (struct __anon_ACAssignRulesLog, uRuleIdx) == 0x0, "__anon_ACAssignRulesLog.uRuleIdx");

_Static_assert (__builtin_offsetof (struct __anon_ACAssignRulesLog, uNumMappings) == 0x4, "__anon_ACAssignRulesLog.uNumMappings");

_Static_assert (__builtin_offsetof (struct __anon_ACAssignRulesLog, uIpaAddr) == 0x8, "__anon_ACAssignRulesLog.uIpaAddr");

_Static_assert (__builtin_offsetof (struct __anon_ACAssignRulesLog, uSize) == 0x10, "__anon_ACAssignRulesLog.uSize");

typedef struct _ACRulesInfo ACRulesInfo;

struct __anon_ACRulesGroup {
  ACRulesInfo    *pRule;
  uint32         uNumRules;
};

_Static_assert (sizeof (struct __anon_ACRulesGroup) == 0x10, "__anon_ACRulesGroup");

_Static_assert (__builtin_offsetof (struct __anon_ACRulesGroup, pRule) == 0x0, "__anon_ACRulesGroup.pRule");

_Static_assert (__builtin_offsetof (struct __anon_ACRulesGroup, uNumRules) == 0x8, "__anon_ACRulesGroup.uNumRules");

enum __anon_ACSmmuCfgType {
  AC_SMMU_IPA_EQUALS_PA     = 0,
  AC_SMMU_IPA_NOT_EQUALS_PA = 1,
  AC_SMMU_LAST              = 2,
  AC_SMMU_ERR               = 3,
  AC_SMMU_MAX               = 2147483647,
};

struct __anon_ACApertureGroup {
  uint32                       aperture_size;
  const ACMapAttributesType    *aperture;
  ACVirtualMachineId           eVM;
};

_Static_assert (sizeof (struct __anon_ACApertureGroup) == 0x18, "__anon_ACApertureGroup");

_Static_assert (__builtin_offsetof (struct __anon_ACApertureGroup, aperture_size) == 0x0, "__anon_ACApertureGroup.aperture_size");

_Static_assert (__builtin_offsetof (struct __anon_ACApertureGroup, aperture) == 0x8, "__anon_ACApertureGroup.aperture");

_Static_assert (__builtin_offsetof (struct __anon_ACApertureGroup, eVM) == 0x10, "__anon_ACApertureGroup.eVM");

typedef struct __anon_VMPageTableAttr_t VMPageTableAttr_t;

typedef enum __anon_fd8d ACVMTypeId;

typedef enum __anon_ACSmmuCfgType ACSmmuCfgType;

struct __anon_ACVmidCfg {
  ACVirtualMachineId    eVM;
  VMPageTableAttr_t     attr;
  ACVMTypeId            eVMType;
  ACSmmuCfgType         eSmmuType;
};

_Static_assert (sizeof (struct __anon_ACVmidCfg) == 0x14, "__anon_ACVmidCfg");

_Static_assert (__builtin_offsetof (struct __anon_ACVmidCfg, eVM) == 0x0, "__anon_ACVmidCfg.eVM");

_Static_assert (__builtin_offsetof (struct __anon_ACVmidCfg, attr) == 0x4, "__anon_ACVmidCfg.attr");

_Static_assert (__builtin_offsetof (struct __anon_ACVmidCfg, eVMType) == 0xc, "__anon_ACVmidCfg.eVMType");

_Static_assert (__builtin_offsetof (struct __anon_ACVmidCfg, eSmmuType) == 0x10, "__anon_ACVmidCfg.eSmmuType");

struct __anon_ACSharedVMType {
  ACVirtualMachineId    eSharedVM;
  ACVirtualMachineId    eMappingVM;
};

_Static_assert (sizeof (struct __anon_ACSharedVMType) == 0x8, "__anon_ACSharedVMType");

_Static_assert (__builtin_offsetof (struct __anon_ACSharedVMType, eSharedVM) == 0x0, "__anon_ACSharedVMType.eSharedVM");

_Static_assert (__builtin_offsetof (struct __anon_ACSharedVMType, eMappingVM) == 0x4, "__anon_ACSharedVMType.eMappingVM");

struct __anon_ACDeviceMemoryInfo {
  uint64     start;
  uint64     size;
  boolean    valid;
};

_Static_assert (sizeof (struct __anon_ACDeviceMemoryInfo) == 0x18, "__anon_ACDeviceMemoryInfo");

_Static_assert (__builtin_offsetof (struct __anon_ACDeviceMemoryInfo, start) == 0x0, "__anon_ACDeviceMemoryInfo.start");

_Static_assert (__builtin_offsetof (struct __anon_ACDeviceMemoryInfo, size) == 0x8, "__anon_ACDeviceMemoryInfo.size");

_Static_assert (__builtin_offsetof (struct __anon_ACDeviceMemoryInfo, valid) == 0x10, "__anon_ACDeviceMemoryInfo.valid");

typedef struct QNode QNode;

struct QNode {
  QNode    *pNext;
  QNode    *pPrev;
};

_Static_assert (sizeof (struct QNode) == 0x10, "QNode");

_Static_assert (__builtin_offsetof (struct QNode, pNext) == 0x0, "QNode.pNext");

_Static_assert (__builtin_offsetof (struct QNode, pPrev) == 0x8, "QNode.pPrev");

struct QList {
  QNode    n;
};

_Static_assert (sizeof (struct QList) == 0x10, "QList");

_Static_assert (__builtin_offsetof (struct QList, n) == 0x0, "QList.n");

struct ACLockedRegion {
  QNode        qn;
  uintptr_t    pAddr;
  size_t       uSize;
  uint64_t     uReadVmMask;
  uint64_t     uWriteVmMask;
  uint64_t     uWriteDCVmMask;
  uint32_t     uValidationType;
};

_Static_assert (sizeof (struct ACLockedRegion) == 0x40, "ACLockedRegion");

_Static_assert (__builtin_offsetof (struct ACLockedRegion, qn) == 0x0, "ACLockedRegion.qn");

_Static_assert (__builtin_offsetof (struct ACLockedRegion, pAddr) == 0x10, "ACLockedRegion.pAddr");

_Static_assert (__builtin_offsetof (struct ACLockedRegion, uSize) == 0x18, "ACLockedRegion.uSize");

_Static_assert (__builtin_offsetof (struct ACLockedRegion, uReadVmMask) == 0x20, "ACLockedRegion.uReadVmMask");

_Static_assert (__builtin_offsetof (struct ACLockedRegion, uWriteVmMask) == 0x28, "ACLockedRegion.uWriteVmMask");

_Static_assert (__builtin_offsetof (struct ACLockedRegion, uWriteDCVmMask) == 0x30, "ACLockedRegion.uWriteDCVmMask");

_Static_assert (__builtin_offsetof (struct ACLockedRegion, uValidationType) == 0x38, "ACLockedRegion.uValidationType");

union __anon_5baad {
  byte          *pbVal;
  char          *pszVal;
  uint32        dwVal;
  uint32        *pdwVal;
  const void    *pStruct;
};

_Static_assert (sizeof (union __anon_5baad) == 0x8, "__anon_5baad");

enum __anon_SMMUSecdispErrnoType {
  SMMU_SECDISP_SUCCESS         = 0,
  SMMU_SECDISP_CONFIG_REGS_ERR = 1,
  SMMU_SECDISP_INIT_SD_CTX_ERR = 2,
  SMMU_SECDISP_ATTACH_FAIL     = 3,
  SMMU_SECDISP_UNEXPECTED_ERR  = 4,
  SMMU_SECDISP_ERROR           = 5,
  SMMU_SECDISP_MAX_VAL         = 2147483647,
};

typedef uint32_t Elf64_Word;

typedef uint64_t Elf64_Off;

typedef uint64_t Elf64_Addr;

typedef uint64_t Elf64_Xword;

struct __anon_Elf64_Phdr {
  Elf64_Word     p_type;
  Elf64_Word     p_flags;
  Elf64_Off      p_offset;
  Elf64_Addr     p_vaddr;
  Elf64_Addr     p_paddr;
  Elf64_Xword    p_filesz;
  Elf64_Xword    p_memsz;
  Elf64_Xword    p_align;
};

_Static_assert (sizeof (struct __anon_Elf64_Phdr) == 0x38, "__anon_Elf64_Phdr");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Phdr, p_type) == 0x0, "__anon_Elf64_Phdr.p_type");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Phdr, p_flags) == 0x4, "__anon_Elf64_Phdr.p_flags");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Phdr, p_offset) == 0x8, "__anon_Elf64_Phdr.p_offset");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Phdr, p_vaddr) == 0x10, "__anon_Elf64_Phdr.p_vaddr");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Phdr, p_paddr) == 0x18, "__anon_Elf64_Phdr.p_paddr");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Phdr, p_filesz) == 0x20, "__anon_Elf64_Phdr.p_filesz");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Phdr, p_memsz) == 0x28, "__anon_Elf64_Phdr.p_memsz");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Phdr, p_align) == 0x30, "__anon_Elf64_Phdr.p_align");

typedef uint32_t Elf32_Word;

typedef uint32_t Elf32_Off;

typedef uint32_t Elf32_Addr;

struct __anon_Elf32_Phdr {
  Elf32_Word    p_type;
  Elf32_Off     p_offset;
  Elf32_Addr    p_vaddr;
  Elf32_Addr    p_paddr;
  Elf32_Word    p_filesz;
  Elf32_Word    p_memsz;
  Elf32_Word    p_flags;
  Elf32_Word    p_align;
};

_Static_assert (sizeof (struct __anon_Elf32_Phdr) == 0x20, "__anon_Elf32_Phdr");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Phdr, p_type) == 0x0, "__anon_Elf32_Phdr.p_type");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Phdr, p_offset) == 0x4, "__anon_Elf32_Phdr.p_offset");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Phdr, p_vaddr) == 0x8, "__anon_Elf32_Phdr.p_vaddr");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Phdr, p_paddr) == 0xc, "__anon_Elf32_Phdr.p_paddr");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Phdr, p_filesz) == 0x10, "__anon_Elf32_Phdr.p_filesz");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Phdr, p_memsz) == 0x14, "__anon_Elf32_Phdr.p_memsz");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Phdr, p_flags) == 0x18, "__anon_Elf32_Phdr.p_flags");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Phdr, p_align) == 0x1c, "__anon_Elf32_Phdr.p_align");

struct __anon_Elf64_Rel {
  Elf64_Addr     r_offset;
  Elf64_Xword    r_info;
};

_Static_assert (sizeof (struct __anon_Elf64_Rel) == 0x10, "__anon_Elf64_Rel");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Rel, r_offset) == 0x0, "__anon_Elf64_Rel.r_offset");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Rel, r_info) == 0x8, "__anon_Elf64_Rel.r_info");

typedef long long int64_t;

typedef int64_t Elf64_Sxword;

struct __anon_Elf64_Rela {
  Elf64_Addr      r_offset;
  Elf64_Xword     r_info;
  Elf64_Sxword    r_addend;
};

_Static_assert (sizeof (struct __anon_Elf64_Rela) == 0x18, "__anon_Elf64_Rela");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Rela, r_offset) == 0x0, "__anon_Elf64_Rela.r_offset");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Rela, r_info) == 0x8, "__anon_Elf64_Rela.r_info");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Rela, r_addend) == 0x10, "__anon_Elf64_Rela.r_addend");

struct __anon_Elf32_Rel {
  Elf32_Addr    r_offset;
  Elf32_Word    r_info;
};

_Static_assert (sizeof (struct __anon_Elf32_Rel) == 0x8, "__anon_Elf32_Rel");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Rel, r_offset) == 0x0, "__anon_Elf32_Rel.r_offset");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Rel, r_info) == 0x4, "__anon_Elf32_Rel.r_info");

typedef int32_t Elf32_Sword;

struct __anon_Elf32_Rela {
  Elf32_Addr     r_offset;
  Elf32_Word     r_info;
  Elf32_Sword    r_addend;
};

_Static_assert (sizeof (struct __anon_Elf32_Rela) == 0xc, "__anon_Elf32_Rela");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Rela, r_offset) == 0x0, "__anon_Elf32_Rela.r_offset");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Rela, r_info) == 0x4, "__anon_Elf32_Rela.r_info");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Rela, r_addend) == 0x8, "__anon_Elf32_Rela.r_addend");

typedef uint16_t Elf64_Half;

struct __anon_Elf64_Sym {
  Elf64_Word     st_name;
  uint8_t        st_info;
  uint8_t        st_other;
  Elf64_Half     st_shndx;
  Elf64_Addr     st_value;
  Elf64_Xword    st_size;
};

_Static_assert (sizeof (struct __anon_Elf64_Sym) == 0x18, "__anon_Elf64_Sym");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Sym, st_name) == 0x0, "__anon_Elf64_Sym.st_name");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Sym, st_info) == 0x4, "__anon_Elf64_Sym.st_info");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Sym, st_other) == 0x5, "__anon_Elf64_Sym.st_other");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Sym, st_shndx) == 0x6, "__anon_Elf64_Sym.st_shndx");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Sym, st_value) == 0x8, "__anon_Elf64_Sym.st_value");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Sym, st_size) == 0x10, "__anon_Elf64_Sym.st_size");

typedef uint16_t Elf32_Half;

struct __anon_Elf32_Sym {
  Elf32_Word    st_name;
  Elf32_Addr    st_value;
  Elf32_Word    st_size;
  uint8_t       st_info;
  uint8_t       st_other;
  Elf32_Half    st_shndx;
};

_Static_assert (sizeof (struct __anon_Elf32_Sym) == 0x10, "__anon_Elf32_Sym");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Sym, st_name) == 0x0, "__anon_Elf32_Sym.st_name");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Sym, st_value) == 0x4, "__anon_Elf32_Sym.st_value");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Sym, st_size) == 0x8, "__anon_Elf32_Sym.st_size");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Sym, st_info) == 0xc, "__anon_Elf32_Sym.st_info");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Sym, st_other) == 0xd, "__anon_Elf32_Sym.st_other");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Sym, st_shndx) == 0xe, "__anon_Elf32_Sym.st_shndx");

struct __anon_ElfRange {
  uintptr_t    start;
  uintptr_t    end;
};

_Static_assert (sizeof (struct __anon_ElfRange) == 0x10, "__anon_ElfRange");

_Static_assert (__builtin_offsetof (struct __anon_ElfRange, start) == 0x0, "__anon_ElfRange.start");

_Static_assert (__builtin_offsetof (struct __anon_ElfRange, end) == 0x8, "__anon_ElfRange.end");

typedef struct __anon_ElfRange ElfRange;

struct __anon_ElfRelInfo {
 #if QHYP_SDM855
  void      *ptr;
 #else
  char      *ptr;
 #endif
  _Bool     isRela;
  size_t    symIndex;
};

_Static_assert (sizeof (struct __anon_ElfRelInfo) == 0x18, "__anon_ElfRelInfo");

_Static_assert (__builtin_offsetof (struct __anon_ElfRelInfo, ptr) == 0x0, "__anon_ElfRelInfo.ptr");

_Static_assert (__builtin_offsetof (struct __anon_ElfRelInfo, isRela) == 0x8, "__anon_ElfRelInfo.isRela");

_Static_assert (__builtin_offsetof (struct __anon_ElfRelInfo, symIndex) == 0x10, "__anon_ElfRelInfo.symIndex");

typedef struct __anon_ElfRelInfo ElfRelInfo;

struct ElfImage {
  _Bool         is64;
  uint64_t      libnum;
  void          *dynTable;
  size_t        dynLen;
  const char    *stringTable;
  size_t        stringLen;
  void          *symTable;
  size_t        symLen;
  uint32_t      *hashTable;
  size_t        hashLen;
  size_t        nbucket;
  void          *relTable;
  size_t        relLen;
  void          *relaTable;
  size_t        relaLen;
  void          *pltrelTable;
  size_t        pltrelLen;
  _Bool         isPltRela;
  uintptr_t     base;
  ElfRange      ranges[8];
  size_t        rangeLen;
  size_t        relIndex;
  ElfRelInfo    relInfo;
};

_Static_assert (sizeof (struct ElfImage) == 0x140, "ElfImage");

_Static_assert (__builtin_offsetof (struct ElfImage, is64) == 0x0, "ElfImage.is64");

_Static_assert (__builtin_offsetof (struct ElfImage, libnum) == 0x8, "ElfImage.libnum");

_Static_assert (__builtin_offsetof (struct ElfImage, dynTable) == 0x10, "ElfImage.dynTable");

_Static_assert (__builtin_offsetof (struct ElfImage, dynLen) == 0x18, "ElfImage.dynLen");

_Static_assert (__builtin_offsetof (struct ElfImage, stringTable) == 0x20, "ElfImage.stringTable");

_Static_assert (__builtin_offsetof (struct ElfImage, stringLen) == 0x28, "ElfImage.stringLen");

_Static_assert (__builtin_offsetof (struct ElfImage, symTable) == 0x30, "ElfImage.symTable");

_Static_assert (__builtin_offsetof (struct ElfImage, symLen) == 0x38, "ElfImage.symLen");

_Static_assert (__builtin_offsetof (struct ElfImage, hashTable) == 0x40, "ElfImage.hashTable");

_Static_assert (__builtin_offsetof (struct ElfImage, hashLen) == 0x48, "ElfImage.hashLen");

_Static_assert (__builtin_offsetof (struct ElfImage, nbucket) == 0x50, "ElfImage.nbucket");

_Static_assert (__builtin_offsetof (struct ElfImage, relTable) == 0x58, "ElfImage.relTable");

_Static_assert (__builtin_offsetof (struct ElfImage, relLen) == 0x60, "ElfImage.relLen");

_Static_assert (__builtin_offsetof (struct ElfImage, relaTable) == 0x68, "ElfImage.relaTable");

_Static_assert (__builtin_offsetof (struct ElfImage, relaLen) == 0x70, "ElfImage.relaLen");

_Static_assert (__builtin_offsetof (struct ElfImage, pltrelTable) == 0x78, "ElfImage.pltrelTable");

_Static_assert (__builtin_offsetof (struct ElfImage, pltrelLen) == 0x80, "ElfImage.pltrelLen");

_Static_assert (__builtin_offsetof (struct ElfImage, isPltRela) == 0x88, "ElfImage.isPltRela");

_Static_assert (__builtin_offsetof (struct ElfImage, base) == 0x90, "ElfImage.base");

_Static_assert (__builtin_offsetof (struct ElfImage, ranges) == 0x98, "ElfImage.ranges");

_Static_assert (__builtin_offsetof (struct ElfImage, rangeLen) == 0x118, "ElfImage.rangeLen");

_Static_assert (__builtin_offsetof (struct ElfImage, relIndex) == 0x120, "ElfImage.relIndex");

_Static_assert (__builtin_offsetof (struct ElfImage, relInfo) == 0x128, "ElfImage.relInfo");

union __anon_5d82c {
  Elf64_Xword    d_val;
  Elf64_Addr     d_ptr;
};

_Static_assert (sizeof (union __anon_5d82c) == 0x8, "__anon_5d82c");

struct __anon_Elf64_Dyn {
  Elf64_Sxword          d_tag;
  union __anon_5d82c    d_un;
};

_Static_assert (sizeof (struct __anon_Elf64_Dyn) == 0x10, "__anon_Elf64_Dyn");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Dyn, d_tag) == 0x0, "__anon_Elf64_Dyn.d_tag");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Dyn, d_un) == 0x8, "__anon_Elf64_Dyn.d_un");

union __anon_5dbc1 {
  Elf32_Word    d_val;
  Elf32_Addr    d_ptr;
};

_Static_assert (sizeof (union __anon_5dbc1) == 0x4, "__anon_5dbc1");

struct __anon_Elf32_Dyn {
  Elf32_Sword           d_tag;
  union __anon_5dbc1    d_un;
};

_Static_assert (sizeof (struct __anon_Elf32_Dyn) == 0x8, "__anon_Elf32_Dyn");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Dyn, d_tag) == 0x0, "__anon_Elf32_Dyn.d_tag");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Dyn, d_un) == 0x4, "__anon_Elf32_Dyn.d_un");

struct __anon_ElfMagic {
  char    ident[16];
};

_Static_assert (sizeof (struct __anon_ElfMagic) == 0x10, "__anon_ElfMagic");

_Static_assert (__builtin_offsetof (struct __anon_ElfMagic, ident) == 0x0, "__anon_ElfMagic.ident");

struct __anon_Elf64_Ehdr {
  uint8_t       e_ident[16];
  Elf64_Half    e_type;
  Elf64_Half    e_machine;
  Elf64_Word    e_version;
  Elf64_Addr    e_entry;
  Elf64_Off     e_phoff;
  Elf64_Off     e_shoff;
  Elf64_Word    e_flags;
  Elf64_Half    e_ehsize;
  Elf64_Half    e_phentsize;
  Elf64_Half    e_phnum;
  Elf64_Half    e_shentsize;
  Elf64_Half    e_shnum;
  Elf64_Half    e_shstrndx;
};

_Static_assert (sizeof (struct __anon_Elf64_Ehdr) == 0x40, "__anon_Elf64_Ehdr");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_ident) == 0x0, "__anon_Elf64_Ehdr.e_ident");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_type) == 0x10, "__anon_Elf64_Ehdr.e_type");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_machine) == 0x12, "__anon_Elf64_Ehdr.e_machine");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_version) == 0x14, "__anon_Elf64_Ehdr.e_version");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_entry) == 0x18, "__anon_Elf64_Ehdr.e_entry");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_phoff) == 0x20, "__anon_Elf64_Ehdr.e_phoff");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_shoff) == 0x28, "__anon_Elf64_Ehdr.e_shoff");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_flags) == 0x30, "__anon_Elf64_Ehdr.e_flags");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_ehsize) == 0x34, "__anon_Elf64_Ehdr.e_ehsize");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_phentsize) == 0x36, "__anon_Elf64_Ehdr.e_phentsize");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_phnum) == 0x38, "__anon_Elf64_Ehdr.e_phnum");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_shentsize) == 0x3a, "__anon_Elf64_Ehdr.e_shentsize");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_shnum) == 0x3c, "__anon_Elf64_Ehdr.e_shnum");

_Static_assert (__builtin_offsetof (struct __anon_Elf64_Ehdr, e_shstrndx) == 0x3e, "__anon_Elf64_Ehdr.e_shstrndx");

struct __anon_Elf32_Ehdr {
  uint8_t       e_ident[16];
  Elf32_Half    e_type;
  Elf32_Half    e_machine;
  Elf32_Word    e_version;
  Elf32_Addr    e_entry;
  Elf32_Off     e_phoff;
  Elf32_Off     e_shoff;
  Elf32_Word    e_flags;
  Elf32_Half    e_ehsize;
  Elf32_Half    e_phentsize;
  Elf32_Half    e_phnum;
  Elf32_Half    e_shentsize;
  Elf32_Half    e_shnum;
  Elf32_Half    e_shstrndx;
};

_Static_assert (sizeof (struct __anon_Elf32_Ehdr) == 0x34, "__anon_Elf32_Ehdr");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_ident) == 0x0, "__anon_Elf32_Ehdr.e_ident");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_type) == 0x10, "__anon_Elf32_Ehdr.e_type");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_machine) == 0x12, "__anon_Elf32_Ehdr.e_machine");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_version) == 0x14, "__anon_Elf32_Ehdr.e_version");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_entry) == 0x18, "__anon_Elf32_Ehdr.e_entry");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_phoff) == 0x1c, "__anon_Elf32_Ehdr.e_phoff");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_shoff) == 0x20, "__anon_Elf32_Ehdr.e_shoff");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_flags) == 0x24, "__anon_Elf32_Ehdr.e_flags");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_ehsize) == 0x28, "__anon_Elf32_Ehdr.e_ehsize");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_phentsize) == 0x2a, "__anon_Elf32_Ehdr.e_phentsize");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_phnum) == 0x2c, "__anon_Elf32_Ehdr.e_phnum");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_shentsize) == 0x2e, "__anon_Elf32_Ehdr.e_shentsize");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_shnum) == 0x30, "__anon_Elf32_Ehdr.e_shnum");

_Static_assert (__builtin_offsetof (struct __anon_Elf32_Ehdr, e_shstrndx) == 0x32, "__anon_Elf32_Ehdr.e_shstrndx");

struct ElfSymbol {
  const char    *name;
  uint64_t      value;
  uint32_t      type;
  uint32_t      binding;
  _Bool         needsLookup;
  size_t        size;
};

_Static_assert (sizeof (struct ElfSymbol) == 0x28, "ElfSymbol");

_Static_assert (__builtin_offsetof (struct ElfSymbol, name) == 0x0, "ElfSymbol.name");

_Static_assert (__builtin_offsetof (struct ElfSymbol, value) == 0x8, "ElfSymbol.value");

_Static_assert (__builtin_offsetof (struct ElfSymbol, type) == 0x10, "ElfSymbol.type");

_Static_assert (__builtin_offsetof (struct ElfSymbol, binding) == 0x14, "ElfSymbol.binding");

_Static_assert (__builtin_offsetof (struct ElfSymbol, needsLookup) == 0x18, "ElfSymbol.needsLookup");

_Static_assert (__builtin_offsetof (struct ElfSymbol, size) == 0x20, "ElfSymbol.size");

struct __anon_QUPv3_se_current_assignments_type {
  boolean    bAssigned;
  uint32     uAC;
};

_Static_assert (sizeof (struct __anon_QUPv3_se_current_assignments_type) == 0x8, "__anon_QUPv3_se_current_assignments_type");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_se_current_assignments_type, bAssigned) == 0x0, "__anon_QUPv3_se_current_assignments_type.bAssigned");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_se_current_assignments_type, uAC) == 0x4, "__anon_QUPv3_se_current_assignments_type.uAC");

struct __anon_QUPv3_gpii_current_assignments_type {
  boolean    bAssigned;
  uint32     uAC;
};

_Static_assert (sizeof (struct __anon_QUPv3_gpii_current_assignments_type) == 0x8, "__anon_QUPv3_gpii_current_assignments_type");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_gpii_current_assignments_type, bAssigned) == 0x0, "__anon_QUPv3_gpii_current_assignments_type.bAssigned");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_gpii_current_assignments_type, uAC) == 0x4, "__anon_QUPv3_gpii_current_assignments_type.uAC");

enum __anon_QUPv3_protocol_type {
  QUPV3_PROTOCOL_NONE      = 0,
  QUPV3_PROTOCOL_SPI       = 1,
  QUPV3_PROTOCOL_UART      = 2,
  QUPV3_PROTOCOL_UART_2W   = 2,
  QUPV3_PROTOCOL_I2C       = 3,
  QUPV3_PROTOCOL_I3C       = 4,
  QUPV3_PROTOCOL_SPI_SLAVE = 5,
  QUPV3_PROTOCOL_AFC       = 6,
  QUPV3_PROTOCOL_MAX       = 7,
  QUPV3_PROTOCOL_UART_4W   = 18,
  QUPV3_PROTOCOL_UINT32    = 2147483647,
};

enum __anon_QUPv3_mode_type {
  QUPV3_MODE_FIFO    = 0,
  QUPV3_MODE_CPU_DMA = 1,
  QUPV3_MODE_GSI     = 2,
  QUPV3_MODE_MAX     = 3,
  QUPV3_MODE_UINT32  = 2147483647,
};

enum __anon_QUPv3_ACIO_device_type {
  QUPV3_ACIO_SE           = 0,
  QUPV3_ACIO_SE_SEC       = 1,
  QUPV3_ACIO_SE_GPIO_L0   = 2,
  QUPV3_ACIO_SE_GPIO_L2   = 3,
  QUPV3_ACIO_GPII         = 4,
  QUPV3_ACIO_GPII_GSI_SID = 5,
};

typedef enum __anon_QUPv3_protocol_type QUPv3_protocol_type;

typedef enum __anon_QUPv3_mode_type QUPv3_mode_type;

struct __anon_QUPv3_se_security_permissions_type {
  QUPV3_PERIPHID         periph;
  QUPv3_protocol_type    protocol;
  QUPv3_mode_type        mode;
  uint32                 uAC;
  boolean                bAllowFifo;
  boolean                bLoad;
  boolean                bModExclusive;
};

_Static_assert (sizeof (struct __anon_QUPv3_se_security_permissions_type) == 0x14, "__anon_QUPv3_se_security_permissions_type");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_se_security_permissions_type, periph) == 0x0, "__anon_QUPv3_se_security_permissions_type.periph");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_se_security_permissions_type, protocol) == 0x4, "__anon_QUPv3_se_security_permissions_type.protocol");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_se_security_permissions_type, mode) == 0x8, "__anon_QUPv3_se_security_permissions_type.mode");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_se_security_permissions_type, uAC) == 0xc, "__anon_QUPv3_se_security_permissions_type.uAC");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_se_security_permissions_type, bAllowFifo) == 0x10, "__anon_QUPv3_se_security_permissions_type.bAllowFifo");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_se_security_permissions_type, bLoad) == 0x11, "__anon_QUPv3_se_security_permissions_type.bLoad");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_se_security_permissions_type, bModExclusive) == 0x12, "__anon_QUPv3_se_security_permissions_type.bModExclusive");

struct __anon_QUPv3_gpii_security_permissions_type {
  QUPV3_PERIPHID    periph;
  uint32            uAC;
  uint32            uGsiAC;
};

_Static_assert (sizeof (struct __anon_QUPv3_gpii_security_permissions_type) == 0xc, "__anon_QUPv3_gpii_security_permissions_type");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_gpii_security_permissions_type, periph) == 0x0, "__anon_QUPv3_gpii_security_permissions_type.periph");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_gpii_security_permissions_type, uAC) == 0x4, "__anon_QUPv3_gpii_security_permissions_type.uAC");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_gpii_security_permissions_type, uGsiAC) == 0x8, "__anon_QUPv3_gpii_security_permissions_type.uGsiAC");

struct __anon_QUPv3_private_resources {
  const char      *sResourceName;
  const uint32    ResourceOwner;
};

_Static_assert (sizeof (struct __anon_QUPv3_private_resources) == 0x10, "__anon_QUPv3_private_resources");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_private_resources, sResourceName) == 0x0, "__anon_QUPv3_private_resources.sResourceName");

_Static_assert (__builtin_offsetof (struct __anon_QUPv3_private_resources, ResourceOwner) == 0x8, "__anon_QUPv3_private_resources.ResourceOwner");

union __anon_5f849 {
  byte          *pbVal;
  char          *pszVal;
  uint32        dwVal;
  uint32        *pdwVal;
  const void    *pStruct;
};

_Static_assert (sizeof (union __anon_5f849) == 0x8, "__anon_5f849");

union __anon_6047b {
  byte          *pbVal;
  char          *pszVal;
  uint32        dwVal;
  uint32        *pdwVal;
  const void    *pStruct;
};

_Static_assert (sizeof (union __anon_6047b) == 0x8, "__anon_6047b");

struct DALEventObject {
  uint32    obj[8];
};

_Static_assert (sizeof (struct DALEventObject) == 0x20, "DALEventObject");

_Static_assert (__builtin_offsetof (struct DALEventObject, obj) == 0x0, "DALEventObject.obj");

typedef UINTN DALSYSMemAddr;

typedef void *(*DALSYSCallbackFunc)(
  void *,
  uint32,
  void *,
  uint32
  );

typedef void *DALSYSCallbackFuncCtx;

struct _DALSYSEventObj {
  uint32                   dwObjInfo;
  uint32                   hOwnerProc;
  DALSYSMemAddr            thisVirtualAddr;
  DALSYSCallbackFunc       cbFunc;
  DALSYSCallbackFuncCtx    cbFuncCtx;
};

_Static_assert (sizeof (struct _DALSYSEventObj) == 0x20, "_DALSYSEventObj");

_Static_assert (__builtin_offsetof (struct _DALSYSEventObj, dwObjInfo) == 0x0, "_DALSYSEventObj.dwObjInfo");

_Static_assert (__builtin_offsetof (struct _DALSYSEventObj, hOwnerProc) == 0x4, "_DALSYSEventObj.hOwnerProc");

_Static_assert (__builtin_offsetof (struct _DALSYSEventObj, thisVirtualAddr) == 0x8, "_DALSYSEventObj.thisVirtualAddr");

_Static_assert (__builtin_offsetof (struct _DALSYSEventObj, cbFunc) == 0x10, "_DALSYSEventObj.cbFunc");

_Static_assert (__builtin_offsetof (struct _DALSYSEventObj, cbFuncCtx) == 0x18, "_DALSYSEventObj.cbFuncCtx");

typedef struct DALRemoteVtbl DALRemoteVtbl;

struct DALSYSConfig {
  void             *pNativeEnv;
  uint32           dwConfig;
  DALRemoteVtbl    *pRemoteVtbl;
};

_Static_assert (sizeof (struct DALSYSConfig) == 0x18, "DALSYSConfig");

_Static_assert (__builtin_offsetof (struct DALSYSConfig, pNativeEnv) == 0x0, "DALSYSConfig.pNativeEnv");

_Static_assert (__builtin_offsetof (struct DALSYSConfig, dwConfig) == 0x8, "DALSYSConfig.dwConfig");

_Static_assert (__builtin_offsetof (struct DALSYSConfig, pRemoteVtbl) == 0x10, "DALSYSConfig.pRemoteVtbl");

typedef DALResult (*DALRemote_NewFncPtr)(
  const char *,
  DALDEVICEID,
  DalDeviceHandle **
  );

typedef int (*DALRemote_CommonInitFncPtr)(
  void
  );

typedef void (*DALRemote_InitFncPtr)(
  void
  );

typedef void (*DALRemote_DeinitFncPtr)(
  void
  );

typedef void *DALSYSEventHandle;

typedef DALSYSEventHandle (*DALRemote_CreateEventFncPtr)(
  void *,
  DALSYSEventHandle
  );

typedef uint32 (*DALRemoteInterProcessCallFncPtr)(
  void *,
  void *
  );

typedef void (*DALRemote_IPCInitFcnPtr)(
  uint32
  );

struct DALRemoteVtbl {
  DALRemote_NewFncPtr                DALRemote_NewFnc;
  DALRemote_CommonInitFncPtr         DALRemote_CommonInitFnc;
  DALRemote_InitFncPtr               DALRemote_InitFnc;
  DALRemote_DeinitFncPtr             DALRemote_DeinitFnc;
  DALRemote_CreateEventFncPtr        DALRemote_CreateEventFnc;
  DALRemote_CreateEventFncPtr        DALRemote_CreatePayloadEventFnc;
  DALRemoteInterProcessCallFncPtr    DALRemoteInterProcessCallFnc;
  DALRemote_IPCInitFcnPtr            DALRemote_IPCInitFcn;
};

_Static_assert (sizeof (struct DALRemoteVtbl) == 0x40, "DALRemoteVtbl");

_Static_assert (__builtin_offsetof (struct DALRemoteVtbl, DALRemote_NewFnc) == 0x0, "DALRemoteVtbl.DALRemote_NewFnc");

_Static_assert (__builtin_offsetof (struct DALRemoteVtbl, DALRemote_CommonInitFnc) == 0x8, "DALRemoteVtbl.DALRemote_CommonInitFnc");

_Static_assert (__builtin_offsetof (struct DALRemoteVtbl, DALRemote_InitFnc) == 0x10, "DALRemoteVtbl.DALRemote_InitFnc");

_Static_assert (__builtin_offsetof (struct DALRemoteVtbl, DALRemote_DeinitFnc) == 0x18, "DALRemoteVtbl.DALRemote_DeinitFnc");

_Static_assert (__builtin_offsetof (struct DALRemoteVtbl, DALRemote_CreateEventFnc) == 0x20, "DALRemoteVtbl.DALRemote_CreateEventFnc");

_Static_assert (__builtin_offsetof (struct DALRemoteVtbl, DALRemote_CreatePayloadEventFnc) == 0x28, "DALRemoteVtbl.DALRemote_CreatePayloadEventFnc");

_Static_assert (__builtin_offsetof (struct DALRemoteVtbl, DALRemoteInterProcessCallFnc) == 0x30, "DALRemoteVtbl.DALRemoteInterProcessCallFnc");

_Static_assert (__builtin_offsetof (struct DALRemoteVtbl, DALRemote_IPCInitFcn) == 0x38, "DALRemoteVtbl.DALRemote_IPCInitFcn");

struct DALSYSWorkLoopObj {
  long long unsigned int    _bSpace[5];
};

_Static_assert (sizeof (struct DALSYSWorkLoopObj) == 0x28, "DALSYSWorkLoopObj");

_Static_assert (__builtin_offsetof (struct DALSYSWorkLoopObj, _bSpace) == 0x0, "DALSYSWorkLoopObj._bSpace");

struct DALSYSEventObj {
  long long unsigned int    _bSpace[8];
};

_Static_assert (sizeof (struct DALSYSEventObj) == 0x40, "DALSYSEventObj");

_Static_assert (__builtin_offsetof (struct DALSYSEventObj, _bSpace) == 0x0, "DALSYSEventObj._bSpace");

struct DALSYSSyncObj {
  long long unsigned int    _bSpace[5];
};

_Static_assert (sizeof (struct DALSYSSyncObj) == 0x28, "DALSYSSyncObj");

_Static_assert (__builtin_offsetof (struct DALSYSSyncObj, _bSpace) == 0x0, "DALSYSSyncObj._bSpace");

struct __anon_bam_smmu_map_type {
  ACVirtualMachineId           vm;
  const ACMapAttributesType    *maps;
  uint32                       num_maps;
};

_Static_assert (sizeof (struct __anon_bam_smmu_map_type) == 0x18, "__anon_bam_smmu_map_type");

_Static_assert (__builtin_offsetof (struct __anon_bam_smmu_map_type, vm) == 0x0, "__anon_bam_smmu_map_type.vm");

_Static_assert (__builtin_offsetof (struct __anon_bam_smmu_map_type, maps) == 0x8, "__anon_bam_smmu_map_type.maps");

_Static_assert (__builtin_offsetof (struct __anon_bam_smmu_map_type, num_maps) == 0x10, "__anon_bam_smmu_map_type.num_maps");

typedef struct __anon_bam_smmu_map_type bam_smmu_map_type;

struct __anon_bam_ac_map_type {
  const bam_smmu_map_type    *ac_maps;
  uint32                     num_map;
};

_Static_assert (sizeof (struct __anon_bam_ac_map_type) == 0x10, "__anon_bam_ac_map_type");

_Static_assert (__builtin_offsetof (struct __anon_bam_ac_map_type, ac_maps) == 0x0, "__anon_bam_ac_map_type.ac_maps");

_Static_assert (__builtin_offsetof (struct __anon_bam_ac_map_type, num_map) == 0x8, "__anon_bam_ac_map_type.num_map");

struct __anon_SpmiTargetConfig {
  char      *hwioAddrStr;
  uint32    interruptVec;
};

_Static_assert (sizeof (struct __anon_SpmiTargetConfig) == 0x10, "__anon_SpmiTargetConfig");

_Static_assert (__builtin_offsetof (struct __anon_SpmiTargetConfig, hwioAddrStr) == 0x0, "__anon_SpmiTargetConfig.hwioAddrStr");

_Static_assert (__builtin_offsetof (struct __anon_SpmiTargetConfig, interruptVec) == 0x8, "__anon_SpmiTargetConfig.interruptVec");

typedef struct DALREG_DriverInfoList DALREG_DriverInfoList;

typedef struct DALSYSPropStructTblType DALSYSPropStructTblType;

typedef struct SMMUImplDef1ConfigEntry_t SMMUImplDef1ConfigEntry_t;

typedef struct __anon_DEVCFG_TARGET_INFO DEVCFG_TARGET_INFO;

typedef long long int int64;

#if QHYP_SDM855
typedef uint64 (*hypxSMCHandler)(
  uint64,
  uint64,
  uint64,
  uint64,
  uint64,
  uint64,
  uint64
  );
#else
typedef uint64 (*hypxSMCHandler)(
  uint64,
  uint64,
  uint64,
  uint64,
  uint64,
  uint64,
  uint64,
  uint64 *,
  uint64 *,
  uint64 *
  );
#endif

typedef uint64 (*hypxTVMHandler)(
  uint64
  );

typedef uint64 (*hypxPFHandler)(
  uint64,
  uint64,
  uint64,
  boolean
  );

typedef union __anon_qhee_fpt_t qhee_fpt_t;

typedef union __anon_hypx_fpt_t hypx_fpt_t;

typedef struct qhee_dload_dump_region_info_type qhee_dload_dump_region_info_type_t;

typedef struct DALSYSPropertyVar DALSYSPropertyVar;

typedef struct __anon_ACMapAddrType ACMapAddrType;

typedef AC_ERROR_CODE (*ACHandler)(
  ACMapAddrType *,
  uint32,
  uint32
  );

typedef void (*hyp_err_fatal_wrapper)(
  void
  );

typedef enum __anon_IxErrnoType IxErrnoType;

typedef IxErrnoType (*hypx_read_write_reg)(
  uint32,
  boolean,
  uint64 *
  );

typedef uint64 (*hypxEntryHandle)(
  ACHandler,
  hyp_err_fatal_wrapper,
  hypx_read_write_reg,
  uint64 *,
  hypxSMCHandler *,
  hypxTVMHandler *
  );

typedef uint64 (*hypxEntryHandleFPT)(
  uint32,
  uint64 *,
  void *,
  void *
  );

typedef struct ram_part_export_table_entry memory_region;

typedef uintptr_t v_addr_t;

typedef struct __anon_HMM_attr_t HMM_attr_t;

typedef enum __anon_el1_register_saving_foramt_version el1_register_saving_foramt_version;

typedef struct __anon_ACDestinationVmAndMemAttrType ACDestinationVmAndMemAttrType;

typedef struct hyp_memprot_ipa_info_s hyp_memprot_ipa_info_t;

typedef int boolean_t;

typedef struct hyp_smc_log_regs_s hyp_smc_log_regs_t;

typedef struct hyp_diag_log_s hyp_diag_log_t;

typedef struct __anon_dump_table_type dump_table_type;

typedef struct __anon_dump_data_type dump_data_type;

typedef struct __anon_sdi_cpu_ctx_type sdi_cpu_ctx_type;

typedef __builtin_va_list va_list;

typedef unsigned long long vm_offset_t;

typedef struct tzbsp_syscall_entry_s tzbsp_syscall_entry_t;

typedef struct tzbsp_smc_rsp_s tzbsp_smc_rsp_t;

typedef struct hyp_msg_tracker_s hyp_msg_tracker_t;

typedef struct smc_result_t_s smc_result_t;

typedef struct hlos_boot_params_s hlos_boot_params_t;

typedef struct __anon_hyp_dynamic_stack_usage_log_t hyp_dynamic_stack_usage_log_t;

typedef struct __anon_hyp_tzComm_data_t hyp_tzComm_data_t;

typedef struct __anon_hyp_EL1_SP_Info_t hyp_EL1_SP_Info_t;

typedef struct secure_adsp_table_entry_s secure_adsp_table_entry_t;

typedef struct local_hyp_table_entry_s local_hyp_table_entry_t;

typedef struct hyp_memprot_dstVM_perm_info_s hyp_memprot_dstVM_perm_info_t;

typedef struct __anon_md_hyp_info_type md_hyp_info_type;

typedef enum __anon_md_subsys_type md_subsys_type;

typedef struct mem_heap_struct mem_heap_type;

typedef struct mem_magic_number_struct_type mem_magic_number_struct;

typedef struct teec_shm teec_shm_t;

typedef struct hyp_addr_range_info_s hyp_addr_range_info_t;

typedef enum hyp_msg_rouing_e hyp_msg_routing_t;

typedef uint32 hyp_msg_id_t;

typedef IxErrnoType errno_enum_type;

typedef errno_enum_type teec_result_t;

typedef struct teec_context teec_context_t;

typedef struct __anon_IMG_ENTRY_PARAMS IMG_ENTRY_PARAMS;

typedef struct __anon_SMC_PARAMETERS SMC_PARAMETERS;

typedef struct __anon_ACPI_SOCD_CSRT_TABLE ACPI_SOCD_CSRT_TABLE;

typedef struct __anon_XSDT_INFORMATION XSDT_INFORMATION;

typedef enum __anon_IMG_LAUNCH_ACTION IMG_LAUNCH_ACTION;

typedef struct __anon_VMMapPermInfo_t VMMapPermInfo_t;

typedef struct __anon_mssecapp_auth_req_t mssecapp_auth_req_t;

typedef struct __anon_mssecapp_auth_rsp_t mssecapp_auth_rsp_t;

typedef struct _ACPI_ACCESSCONTROLNODE ACPI_ACCESSCONTROLNODE;

typedef struct _ACMemoryInfoType ACMemoryInfoType;

typedef struct _ACEntryContext ACEntryContext;

typedef struct _AC_NODE_ENTRY_ AC_NODE_ENTRY;

typedef struct __anon_CMMU_context_t CMMU_context_t;

typedef struct __anon_TranslationResult_t TranslationResult_t;

typedef void (*LPAE_cache_clean_t)(
  void *,
  size_t
  );

typedef struct __anon_pt_context_t pt_context_t;

typedef uint64_t pt_entry_t;

typedef uint64_t uintn_t;

typedef struct ipa_table_s ipa_table;

typedef enum __anon_pt_level_t pt_level_t;

typedef enum __anon_ac_vmid_classifier_t ac_vmid_classifier_t;

typedef enum __anon_pt_block_type_t pt_block_type_t;

typedef IxErrnoType (*PFN_Stage2ACNodeEntry)(
  void *,
  AC_NODE_ENTRY *
  );

typedef struct __anon_hyp_dynamic_log hyp_dynamic_log;

typedef union SMMU_HAL_SMRn_t SMMU_HAL_SMRn_t;

typedef union SMMU_HAL_S2CRn_t SMMU_HAL_S2CRn_t;

typedef enum __anon_tz_device_e_type tz_device_e_type;

typedef union SMMU_HAL_Secure_IDR0_t SMMU_HAL_Secure_IDR0_t;

typedef union SMMU_HAL_Secure_IDR1_t SMMU_HAL_Secure_IDR1_t;

typedef enum SMMUSecState_t SMMUSecState_t;

typedef struct PILSubsys_s PILSubsys;

typedef long long ptrdiff_t;

typedef struct __anon_video_va_range_t video_va_range_t;

typedef enum __anon_video_start_state_t video_start_state_t;

typedef struct __anon_video_seg_info_t video_seg_info_t;

typedef struct __anon_XSDT_TABLE XSDT_TABLE;

typedef struct __anon_ACPI_HEADER_INFO ACPI_HEADER_INFO;

typedef struct __anon_ACPI_TABLE_INFO ACPI_TABLE_INFO;

typedef struct __anon_ACDeviceInfo ACDeviceInfo;

typedef struct __anon_QUPv3_se_resource_type QUPv3_se_resource_type;

typedef struct __anon_QUPv3_common_resource_type QUPv3_common_resource_type;

typedef struct _IORT IORT;

typedef uint64 addr_ptr_t;

typedef enum err_ret_s err_ret_t;

typedef enum cpz_hyp_err_s cpz_hyp_err_t;

typedef enum __anon_2755 SmcErrnoType;

typedef hyp_mutex_t pil_mutex_t;

typedef struct __anon_PILSourceNS PILSourceNS;

typedef void (*cache_op)(
  uintptr_t
  );

typedef struct __anon_spinlock_t spinlock_t;

typedef struct __anon_BBuf BBuf;

typedef UINTN DALHandle;

typedef struct DALInterface DALInterface;

typedef uint32 DALInterfaceVersion;

typedef struct DALPropsDir DALPropsDir;

typedef DALSYSMemAddr *DALSYSPropertyHandle;

typedef enum __anon_2622 DEVCFG_PROP_INFO_TYPE;

typedef struct __anon_DEVCFG_PLATFORM_INFO DEVCFG_PLATFORM_INFO;

typedef union SMMU_HAL_CBn_SCTLR_t SMMU_HAL_CBn_SCTLR_t;

typedef union SMMU_HAL_CBARn_t SMMU_HAL_CBARn_t;

typedef union SMMU_HAL_CBA2Rn_t SMMU_HAL_CBA2Rn_t;

typedef union SMMU_HAL_AS2CRn_t SMMU_HAL_AS2CRn_t;

typedef union SMMU_HAL_IDR2_t SMMU_HAL_IDR2_t;

typedef union SMMU_HAL_CR0_t SMMU_HAL_CR0_t;

typedef union SMMU_HAL_ACR_t SMMU_HAL_ACR_t;

typedef union SMMU_HAL_CR2_t SMMU_HAL_CR2_t;

typedef union SMMU_HAL_SCR1_t SMMU_HAL_SCR1_t;

typedef struct SMMU_HAL_GFSR_t SMMU_HAL_GFSR_t;

typedef union SMMU_HAL_CBn_FSR_t SMMU_HAL_CBn_FSR_t;

typedef union SMMU_HAL_CBn_TTBCR_t SMMU_HAL_CBn_TTBCR_t;

typedef union SMMU_HAL_CBn_TCR2_t SMMU_HAL_CBn_TCR2_t;

typedef union SMMU_HAL_CBn_ACTLR_t SMMU_HAL_CBn_ACTLR_t;

typedef union SMMU_HAL_REG_DYNCLK_CTRL_t SMMU_HAL_REG_DYNCLK_CTRL_t;

typedef union SMMU_HAL_MICRO_MMU_CTRL_t SMMU_HAL_MICRO_MMU_CTRL_t;

typedef struct SMMU_CBIntrInfo_t SMMU_CBIntrInfo_t;

typedef struct SMMU_GlbFaultMap_t SMMU_GlbFaultMap_t;

typedef struct SMMU_Clock_t SMMU_Clock_t;

typedef struct tbu_tlb_info tbu_tlb_info_t;

typedef struct tcu_tlb_info tcu_tlb_info_t;

typedef struct SMMU_MMUContext_t SMMU_MMUContext_t;

typedef union __anon_soc_hw_version_type soc_hw_version_type;

typedef struct smmu_dev_cb_info_s smmu_dev_cb_info_t;

typedef struct smmu_cfg_s smmu_cfg_t;

typedef struct smmu_master_sid_info_e smmu_master_sid_info_t;

typedef struct SMMU_HYP_Virt_Op_t SMMU_HYP_Virt_Op_t;

typedef enum __anon_SMMU_HYP_Oper_t SMMU_HYP_Oper_t;

typedef enum __anon_3a4ab SMMU_VBuffer_type;

typedef enum __anon_155ea SMMU_mutex_type;

typedef union SMMU_HAL_LOCAL_HALT_CTRL_t SMMU_HAL_LOCAL_HALT_CTRL_t;

typedef struct SMMUConfig_t SMMUConfig_t;

typedef struct __anon_smem_info_type smem_info_type;

typedef struct __anon_smem_static_allocs_type smem_static_allocs_type;

typedef struct __anon_smem_partition_info_type smem_partition_info_type;

typedef struct __anon_smem_partition_allocation_header_type smem_partition_allocation_header_type;

typedef struct __anon_smem_toc_type smem_toc_type;

typedef struct __anon_smem_legacy_info_type smem_legacy_info_type;

typedef struct __anon_smem_targ_info_type smem_targ_info_type;

typedef void *DALSYSSyncHandle;

typedef struct __anon_pm_reg_data_type pm_reg_data_type;

typedef enum __anon_Spmi_AccessPriority Spmi_AccessPriority;

typedef enum __anon_27dd pm_err_flag_type;

typedef struct __anon_pm_spmi_rpu_type pm_spmi_rpu_type;

typedef SpmiBusCfg_OwnerMask SpmiCfg_OwnerMask;

typedef struct __anon_SpmiBusCfg_ChannelCfg SpmiBusCfg_ChannelCfg;

typedef SpmiBusCfg_ChannelCfg SpmiCfg_ChannelCfg;

typedef struct __anon_SpmiBusCfg_RGConfig SpmiBusCfg_RGConfig;

typedef SpmiBusCfg_RGConfig SpmiCfg_RGConfig;

typedef struct __anon_pm_hyp_map_type pm_hyp_map_type;

typedef enum __anon_439a2 pm_on_off_type;

typedef struct __anon_SpmiDrv SpmiDrv;

typedef enum __anon_Spmi_Command Spmi_Command;

typedef struct __anon_SpmiToken SpmiToken;

typedef short int16_t;

typedef int16_t int16;

typedef struct __anon_SpmiBusCfg_InternalChnlCfg SpmiBusCfg_InternalChnlCfg;

typedef enum __anon_46bbe SpmiBusCfg_ConfigType;

typedef enum __anon_44f7e SpmiOs_ClkStatus;

typedef void *(*SpmiOs_IsrPtr)(
  void *
  );

typedef struct __anon_ChipInfoCtxtType ChipInfoCtxtType;

typedef struct __anon_DalPlatformInfoSMemType DalPlatformInfoSMemType;

typedef spinlock_t tzbsp_mutex_t;

typedef struct ClockDrvCtxt ClockDrvCtxtType;

typedef struct ClockRegRegion ClockRegRegionType;

typedef enum __anon_ClockGroupType ClockGroupType;

typedef enum __anon_191c8 ClockProcessorType;

typedef struct PlatformInfoDrvCtxt PlatformInfoDrvCtxt;

typedef struct __anon_PlatformInfoGlbCtxType PlatformInfoGlbCtxType;

typedef enum __anon_DalPlatformInfoKeyType DalPlatformInfoKeyType;

typedef struct __anon_ACLogHistory ACLogHistory;

typedef struct __anon_ACDestinationAttrType ACDestinationAttrType;

typedef struct __anon_ACUnmapAttributesType ACUnmapAttributesType;

typedef enum __anon_ACSmmuTimeStampLocaiton ACSmmuTimeStampLocaiton;

typedef struct _ACMemoryVmInfo ACMemoryVmInfo;

typedef struct __anon_ACAssignRulesLog ACAssignRulesLog;

typedef struct __anon_ACRulesGroup ACRulesGroup;

typedef struct __anon_ACApertureGroup ACApertureGroup;

typedef enum __anon_262b1 ACStatusTypeId;

typedef ACApertureGroup aperture;

typedef struct __anon_ACVmidCfg ACVmidCfg;

typedef struct __anon_ACSharedVMType ACSharedVMType;

typedef struct ACTZSubsysChannel ACTZSubsysSecChannel;

typedef struct __anon_ACDeviceMemoryInfo ACDeviceMemoryInfo;

typedef struct QList QList;

typedef struct ACLockedRegion ACLockedRegion;

typedef enum __anon_SMMUSecdispErrnoType SMMUSecdispErrnoType;

typedef struct __anon_Elf64_Phdr Elf64_Phdr;

typedef struct __anon_Elf32_Phdr Elf32_Phdr;

typedef struct __anon_Elf64_Rel Elf64_Rel;

typedef struct __anon_Elf64_Rela Elf64_Rela;

typedef struct __anon_Elf32_Rel Elf32_Rel;

typedef struct __anon_Elf32_Rela Elf32_Rela;

typedef struct __anon_Elf64_Sym Elf64_Sym;

typedef struct __anon_Elf32_Sym Elf32_Sym;

typedef enum ElfStatus ElfStatus;

typedef struct ElfImage ElfImage;

typedef struct __anon_Elf64_Dyn Elf64_Dyn;

typedef struct __anon_Elf32_Dyn Elf32_Dyn;

typedef struct __anon_ElfMagic ElfMagic;

typedef struct __anon_Elf64_Ehdr Elf64_Ehdr;

typedef struct __anon_Elf32_Ehdr Elf32_Ehdr;

typedef struct ElfSymbol ElfSymbol;

typedef struct __anon_QUPv3_se_current_assignments_type QUPv3_se_current_assignments_type;

typedef struct __anon_QUPv3_gpii_current_assignments_type QUPv3_gpii_current_assignments_type;

typedef struct __anon_QUPv3_se_security_permissions_type QUPv3_se_security_permissions_type;

typedef struct __anon_QUPv3_gpii_security_permissions_type QUPv3_gpii_security_permissions_type;

typedef struct __anon_QUPv3_private_resources QUPv3_private_resources;

typedef enum __anon_QUPv3_ACIO_device_type QUPv3_ACIO_device_type;

typedef struct DALEventObject DALEventObject;

typedef struct _DALSYSEventObj _DALSYSEventObj;

typedef struct DALSYSConfig DALSYSConfig;

typedef void *DALSYSObjHandle;

typedef struct DALSYSWorkLoopObj DALSYSWorkLoopObj;

typedef DALResult (*DALSYSWorkLoopExecute)(
  DALSYSEventHandle,
  void *
  );

typedef struct DALSYSEventObj DALSYSEventObj;

typedef struct DALSYSSyncObj DALSYSSyncObj;

typedef struct __anon_bam_ac_map_type bam_ac_map_type;

typedef struct __anon_SpmiTargetConfig SpmiTargetConfig;

typedef enum __anon_49ffd ChipInfoPartType;

typedef struct DalDevice                        DalDevice;
typedef struct qhee_FPT_v1_0                    qhee_FPT_v1_0;
typedef struct hypx_FPT_v1_0                    hypx_FPT_v1_0;
typedef struct qhee_dload_dump_region_info_type qhee_dload_dump_region_info_type;
typedef struct ram_part_export_table_entry      ram_part_export_table_entry;
typedef struct usable_ram_partition_table       usable_ram_partition_table;
typedef struct ram_partition_entry              ram_partition_entry;
typedef struct hyp_smc_result_s                 hyp_smc_result_s;
typedef struct hyp_memprot_ipa_info_s           hyp_memprot_ipa_info_s;
typedef struct hyp_smc_log_regs_s               hyp_smc_log_regs_s;
typedef enum hyp_smc_log_enum_s                 hyp_smc_log_enum_s;
typedef struct hyp_diag_log_s                   hyp_diag_log_s;
typedef struct hyp_log_pos_s                    hyp_log_pos_s;
typedef struct hyp_diag_boot_info_s             hyp_diag_boot_info_s;
typedef struct __va_list                        __va_list;
typedef struct ctx_reg_s                        ctx_reg_s;
typedef struct ctx_x18_x30_s                    ctx_x18_x30_s;
typedef struct ctx_x4_x17_s                     ctx_x4_x17_s;
typedef struct ctx_gpregs_t_s                   ctx_gpregs_t_s;
typedef struct hyp_syscall_entry_s              hyp_syscall_entry_s;
typedef enum smc_processing_status_e            smc_processing_status_e;
typedef enum hyp_msg_rouing_e                   hyp_msg_rouing_e;
typedef struct tzbsp_syscall_entry_s            tzbsp_syscall_entry_s;
typedef struct tzbsp_smc_rsp_s                  tzbsp_smc_rsp_s;
typedef struct smc_result_t_s                   smc_result_t_s;
typedef struct hlos_boot_params_s               hlos_boot_params_s;
typedef struct secure_adsp_table_entry_s        secure_adsp_table_entry_s;
typedef struct local_hyp_table_entry_s          local_hyp_table_entry_s;
typedef struct hyp_memprot_dstVM_perm_info_s    hyp_memprot_dstVM_perm_info_s;
typedef struct mem_heap_struct                  mem_heap_struct;
typedef struct mem_block_header_struct          mem_block_header_struct;
typedef struct _BIN                             _BIN;
typedef struct _mem_heap_section                _mem_heap_section;
typedef struct mem_magic_number_struct_type     mem_magic_number_struct_type;
typedef struct teec_shm                         teec_shm;
typedef struct hyp_addr_range_info_s            hyp_addr_range_info_s;
typedef struct hyp_msg_tracker_s                hyp_msg_tracker_s;
typedef enum hyp_msg_state_e                    hyp_msg_state_e;
typedef struct teec_context                     teec_context;
typedef enum _RD_TIMER_TYPE                     _RD_TIMER_TYPE;
typedef struct _ACPI_SOCDTABLE_SOCD             _ACPI_SOCDTABLE_SOCD;
typedef struct _ACPI_RESOURCEDESCRIPTOR_RD      _ACPI_RESOURCEDESCRIPTOR_RD;
typedef struct _ACPI_ACCESSCONTROLNODE          _ACPI_ACCESSCONTROLNODE;
typedef struct _ACPI_ACENTRY                    _ACPI_ACENTRY;
typedef struct _ACMemoryInfoType                _ACMemoryInfoType;
typedef struct _ACEntryContext                  _ACEntryContext;
typedef struct _AC_NODE_ENTRY_                  _AC_NODE_ENTRY_;
typedef struct ipa_table_s                      ipa_table_s;
typedef enum smmu_arch_type                     smmu_arch_type;
typedef struct PILSubsys_s                      PILSubsys_s;
typedef struct PIL_s                            PIL_s;
typedef struct secboot_code_hash_info_type      secboot_code_hash_info_type;
typedef struct _secboot_pbl_profile_marker      _secboot_pbl_profile_marker;
typedef struct _IORT                            _IORT;
typedef struct _SMMUV2NODE_SMMU_APPS            _SMMUV2NODE_SMMU_APPS;
typedef struct _INTERRUPT                       _INTERRUPT;
typedef struct _SIDMAPPING                      _SIDMAPPING;
typedef struct _NAMEDNODE_SDC2                  _NAMEDNODE_SDC2;
typedef struct _NAMEDNODE_SDC4                  _NAMEDNODE_SDC4;
typedef struct _NAMEDNODE_UFS                   _NAMEDNODE_UFS;
typedef struct _NAMEDNODE_PCI0                  _NAMEDNODE_PCI0;
typedef struct _NAMEDNODE_PCI1                  _NAMEDNODE_PCI1;
typedef struct _NAMEDNODE_USB3_0                _NAMEDNODE_USB3_0;
typedef struct _NAMEDNODE_USB3_1                _NAMEDNODE_USB3_1;
typedef struct _NAMEDNODE_MDP                   _NAMEDNODE_MDP;
typedef struct _NAMEDNODE_QGP0                  _NAMEDNODE_QGP0;
typedef struct _NAMEDNODE_QGP1                  _NAMEDNODE_QGP1;
typedef enum err_ret_s                          err_ret_s;
typedef enum cpz_hyp_err_s                      cpz_hyp_err_s;
typedef struct _ACRulesInfo                     _ACRulesInfo;
typedef struct PILMemProtector_s                PILMemProtector_s;
typedef enum cpu_exp_pend_state_s               cpu_exp_pend_state_s;
typedef enum int_type_bmsk_s                    int_type_bmsk_s;
typedef enum cpu_exp_bit_mask_s                 cpu_exp_bit_mask_s;
typedef struct smmu_tlb_info_s                  smmu_tlb_info_s;
typedef struct tbu_tlb_info                     tbu_tlb_info;
typedef struct tcu_tlb_info                     tcu_tlb_info;
typedef struct aperture_reg_map_element         aperture_reg_map_element;
typedef enum master_id_e                        master_id_e;
typedef enum GranuleSize                        GranuleSize;
typedef struct smmu_cb_info_s                   smmu_cb_info_s;
typedef struct smmu_dev_cb_info_s               smmu_dev_cb_info_s;
typedef struct smmu_cfg_s                       smmu_cfg_s;
typedef struct smmu_master_sid_info_e           smmu_master_sid_info_e;
typedef struct _SpmiBusIsrConfig                _SpmiBusIsrConfig;
typedef struct HAL_clk_PowerDomainDesc          HAL_clk_PowerDomainDesc;
typedef struct ClockICBRequest                  ClockICBRequest;
typedef struct ClockVoltageRequest              ClockVoltageRequest;
typedef struct ClockRegRegion                   ClockRegRegion;
typedef struct _DALGLB_HEADER                   _DALGLB_HEADER;
typedef struct _DAL_LOCK                        _DAL_LOCK;
typedef struct ACTZSubsysChannel                ACTZSubsysChannel;
typedef struct _ACMemoryVmInfo                  _ACMemoryVmInfo;

//
// Types only present in the SDM855 (SM8150) build.
//
#if QHYP_SDM855

struct qhee_dload_dump_shared_imem_cookie_type;
struct npu_sid_tuple_t;
struct npu_sid_table_t;
struct __anon_ACOEMConfigRegion;
struct __anon_kp_perm_fault_t;
struct __anon_RTICDTBType;
struct __anon_EL2ReportRegionInfoType;
struct __anon_el2_report_header_t;
struct __anon_el2_report_debug_info_t;
struct __anon_el2_report_mp_hash_t;
struct __anon_el2_actor_report_t;
struct __anon_el2_actor_data_t;
struct __anon_rtic_mp_data_t;
struct __anon_mp_hlos_kernel_specs_t;
struct __anon_mp_feature_locator_t;
struct __anon_mp_feature_discovery_t;
struct __anon_mp_rtic_header_t;
struct __anon_mp_section_t;
struct __anon_mp_attestation_ro_section_t;
struct __anon_mp_authorized_writers_t;
struct __anon_mp_attestation_write_once_t;
struct __anon_mp_attestation_black_listed_t;
struct __anon_mp_kernel_task_struct_offsets_t;
struct __anon_rtic_mp_monitor_t;
struct kp_temp_unprotection_region;

typedef struct __anon_el2_report_header_t              el2_report_header_t;
typedef struct __anon_el2_report_debug_info_t          el2_report_debug_info_t;
typedef struct __anon_el2_report_mp_hash_t             el2_report_mp_hash_t;
typedef struct __anon_el2_actor_report_t               el2_actor_report_t;
typedef struct __anon_mp_rtic_header_t                 mp_rtic_header_t;
typedef struct __anon_mp_attestation_ro_section_t      mp_attestation_ro_section_t;
typedef struct __anon_mp_attestation_write_once_t      mp_attestation_write_once_t;
typedef struct __anon_mp_attestation_black_listed_t    mp_attestation_black_listed_t;
typedef struct __anon_mp_kernel_task_struct_offsets_t  mp_kernel_task_struct_offsets_t;
typedef struct __anon_rtic_mp_monitor_t                rtic_mp_monitor_t;
typedef struct __anon_mp_hlos_kernel_specs_t           mp_hlos_kernel_specs_t;
typedef struct __anon_mp_feature_locator_t             mp_feature_locator_t;
typedef struct __anon_mp_feature_discovery_t           mp_feature_discovery_t;
typedef struct __anon_mp_section_t                     mp_section_t;
typedef struct __anon_mp_authorized_writers_t          mp_authorized_writers_t;
typedef struct qhee_dload_dump_shared_imem_cookie_type qhee_dload_dump_shared_imem_cookie_type_t;
typedef struct __anon_ACOEMConfigRegion                ACOEMConfigRegion;
typedef struct ACTZSubsysChannel                       ACTZSubsysMSAChannel;
typedef struct __anon_kp_perm_fault_t                  kp_perm_fault_t;
typedef struct __anon_RTICDTBType                      RTICDTBType;
typedef struct __anon_EL2ReportRegionInfoType          EL2ReportRegionInfoType;
typedef struct __anon_el2_actor_data_t                 el2_actor_data_t;
typedef enum __anon_PFCounters_t                       PFCounters_t;
typedef struct __anon_rtic_mp_data_t                   rtic_mp_data_t;
typedef struct kp_temp_unprotection_region             kp_temp_unprotection_region_t;
typedef uint32_t                                       u32;
typedef uint64_t                                       u64;
typedef struct qhee_dload_dump_shared_imem_cookie_type qhee_dload_dump_shared_imem_cookie_type;
typedef struct npu_sid_table_t                         npu_sid_table_t;
typedef struct npu_sid_tuple_t                         npu_sid_tuple_t;
typedef struct kp_temp_unprotection_region             kp_temp_unprotection_region;

struct qhee_dload_dump_shared_imem_cookie_type {
  uint32    magic_num;
  uint64    src_addr;
};

_Static_assert (sizeof (struct qhee_dload_dump_shared_imem_cookie_type) == 0x10, "qhee_dload_dump_shared_imem_cookie_type");
_Static_assert (__builtin_offsetof (struct qhee_dload_dump_shared_imem_cookie_type, magic_num) == 0x0, "qhee_dload_dump_shared_imem_cookie_type.magic_num");
_Static_assert (__builtin_offsetof (struct qhee_dload_dump_shared_imem_cookie_type, src_addr) == 0x8, "qhee_dload_dump_shared_imem_cookie_type.src_addr");

struct npu_sid_tuple_t {
  uint32_t    index;
  uint32_t    sidDma0;
  uint32_t    sidDma1;
  uint32_t    sidDma2;
  uint32_t    sidDma3;
  uint32_t    sidDma4;
};

_Static_assert (sizeof (struct npu_sid_tuple_t) == 0x18, "npu_sid_tuple_t");
_Static_assert (__builtin_offsetof (struct npu_sid_tuple_t, index) == 0x0, "npu_sid_tuple_t.index");
_Static_assert (__builtin_offsetof (struct npu_sid_tuple_t, sidDma0) == 0x4, "npu_sid_tuple_t.sidDma0");
_Static_assert (__builtin_offsetof (struct npu_sid_tuple_t, sidDma1) == 0x8, "npu_sid_tuple_t.sidDma1");
_Static_assert (__builtin_offsetof (struct npu_sid_tuple_t, sidDma2) == 0xc, "npu_sid_tuple_t.sidDma2");
_Static_assert (__builtin_offsetof (struct npu_sid_tuple_t, sidDma3) == 0x10, "npu_sid_tuple_t.sidDma3");
_Static_assert (__builtin_offsetof (struct npu_sid_tuple_t, sidDma4) == 0x14, "npu_sid_tuple_t.sidDma4");

struct npu_sid_table_t {
  uint32_t                  numEntries;
  uint32_t                  indexPreFwLoad;
  uint32_t                  indexPostFwLoad;
  struct npu_sid_tuple_t    table[4];
};

_Static_assert (sizeof (struct npu_sid_table_t) == 0x6c, "npu_sid_table_t");
_Static_assert (__builtin_offsetof (struct npu_sid_table_t, numEntries) == 0x0, "npu_sid_table_t.numEntries");
_Static_assert (__builtin_offsetof (struct npu_sid_table_t, indexPreFwLoad) == 0x4, "npu_sid_table_t.indexPreFwLoad");
_Static_assert (__builtin_offsetof (struct npu_sid_table_t, indexPostFwLoad) == 0x8, "npu_sid_table_t.indexPostFwLoad");
_Static_assert (__builtin_offsetof (struct npu_sid_table_t, table) == 0xc, "npu_sid_table_t.table");

struct __anon_ACOEMConfigRegion {
  int    rgId;
  int    xpuId;
};

_Static_assert (sizeof (struct __anon_ACOEMConfigRegion) == 0x8, "__anon_ACOEMConfigRegion");
_Static_assert (__builtin_offsetof (struct __anon_ACOEMConfigRegion, rgId) == 0x0, "__anon_ACOEMConfigRegion.rgId");
_Static_assert (__builtin_offsetof (struct __anon_ACOEMConfigRegion, xpuId) == 0x4, "__anon_ACOEMConfigRegion.xpuId");

struct __anon_kp_perm_fault_t {
  uintptr_t    kp_perm_fault_addr;
  uintptr_t    kp_perm_fault_virtaddr;
  uint32_t     kp_perm_fault_core_data;
  uint8_t      kp_perm_fault_isv_data;
};

_Static_assert (sizeof (struct __anon_kp_perm_fault_t) == 0x18, "__anon_kp_perm_fault_t");
_Static_assert (__builtin_offsetof (struct __anon_kp_perm_fault_t, kp_perm_fault_addr) == 0x0, "__anon_kp_perm_fault_t.kp_perm_fault_addr");
_Static_assert (__builtin_offsetof (struct __anon_kp_perm_fault_t, kp_perm_fault_virtaddr) == 0x8, "__anon_kp_perm_fault_t.kp_perm_fault_virtaddr");
_Static_assert (__builtin_offsetof (struct __anon_kp_perm_fault_t, kp_perm_fault_core_data) == 0x10, "__anon_kp_perm_fault_t.kp_perm_fault_core_data");
_Static_assert (__builtin_offsetof (struct __anon_kp_perm_fault_t, kp_perm_fault_isv_data) == 0x14, "__anon_kp_perm_fault_t.kp_perm_fault_isv_data");

struct __anon_RTICDTBType {
  uintptr_t    MPCompileVirtAddr;
  size_t       MPDataOffset;
  uint32_t     MPDataSize;
  uint8_t      sha256[32];
} __attribute__ ((packed, aligned (4)));

_Static_assert (sizeof (struct __anon_RTICDTBType) == 0x34, "__anon_RTICDTBType");
_Static_assert (__builtin_offsetof (struct __anon_RTICDTBType, MPCompileVirtAddr) == 0x0, "__anon_RTICDTBType.MPCompileVirtAddr");
_Static_assert (__builtin_offsetof (struct __anon_RTICDTBType, MPDataOffset) == 0x8, "__anon_RTICDTBType.MPDataOffset");
_Static_assert (__builtin_offsetof (struct __anon_RTICDTBType, MPDataSize) == 0x10, "__anon_RTICDTBType.MPDataSize");
_Static_assert (__builtin_offsetof (struct __anon_RTICDTBType, sha256) == 0x14, "__anon_RTICDTBType.sha256");

enum __anon_5a675 {
  KP_SUCCESS                      = 0,
  KP_ERR_SYSCALL_REISSUED         = 1,
  KP_ERR_FEATURE_CFG_DISABLED     = 2,
  KP_ERR_FEATURE_DISABLED         = 3,
  KP_ERR_INVAL_ARGS_NULL          = 4,
  KP_ERR_INVAL_ARGS_OVERFLOW      = 5,
  KP_ERR_INSUFFICIENT_REGION_SIZE = 6,
  KP_ERR_INVAL_REGION             = 7,
  KP_ERR_FAILED_PROTECT_REGION    = 8,
  KP_ERR_FAILED_MAP_REGION        = 9,
  KP_ERR_FAILED_UNMAP_REGION      = 10,
  KP_ERR_FAILED_PROCESS_MP        = 11,
  KP_INVAL_DATA                   = 12,
  KP_INVAL_DTB_DATA               = 13,
};

_Static_assert (sizeof (struct __anon_RTICDTBType) == 0x34, "__anon_RTICDTBType");
_Static_assert (__builtin_offsetof (struct __anon_RTICDTBType, MPCompileVirtAddr) == 0x0, "__anon_RTICDTBType.MPCompileVirtAddr");
_Static_assert (__builtin_offsetof (struct __anon_RTICDTBType, MPDataOffset) == 0x8, "__anon_RTICDTBType.MPDataOffset");
_Static_assert (__builtin_offsetof (struct __anon_RTICDTBType, MPDataSize) == 0x10, "__anon_RTICDTBType.MPDataSize");
_Static_assert (__builtin_offsetof (struct __anon_RTICDTBType, sha256) == 0x14, "__anon_RTICDTBType.sha256");

struct __anon_EL2ReportRegionInfoType {
  el2_report_header_t        *reportHeaderPtr;
  el2_report_debug_info_t    *debugInfoPtr;
  el2_report_mp_hash_t       *MPHashPtr;
  uintptr_t                  reportBufferStartAddress;
  uintptr_t                  reportBufferEndAddress;
  el2_actor_report_t         *reportWritePtr;
  el2_actor_report_t         *reportReadPtr;
  unsigned char              __pad0[72];
  hyp_mutex_t                reportMutex;
  uint64_t                   writeSequenceNumber;
  uint64_t                   readSequenceNumber;
  uint8_t                    reportRegionReady;
  unsigned char              __pad1[111];
};

_Static_assert (sizeof (struct __anon_EL2ReportRegionInfoType) == 0x180, "__anon_EL2ReportRegionInfoType");
_Static_assert (__builtin_offsetof (struct __anon_EL2ReportRegionInfoType, reportHeaderPtr) == 0x0, "__anon_EL2ReportRegionInfoType.reportHeaderPtr");
_Static_assert (__builtin_offsetof (struct __anon_EL2ReportRegionInfoType, debugInfoPtr) == 0x8, "__anon_EL2ReportRegionInfoType.debugInfoPtr");
_Static_assert (__builtin_offsetof (struct __anon_EL2ReportRegionInfoType, MPHashPtr) == 0x10, "__anon_EL2ReportRegionInfoType.MPHashPtr");
_Static_assert (__builtin_offsetof (struct __anon_EL2ReportRegionInfoType, reportBufferStartAddress) == 0x18, "__anon_EL2ReportRegionInfoType.reportBufferStartAddress");
_Static_assert (__builtin_offsetof (struct __anon_EL2ReportRegionInfoType, reportBufferEndAddress) == 0x20, "__anon_EL2ReportRegionInfoType.reportBufferEndAddress");
_Static_assert (__builtin_offsetof (struct __anon_EL2ReportRegionInfoType, reportWritePtr) == 0x28, "__anon_EL2ReportRegionInfoType.reportWritePtr");
_Static_assert (__builtin_offsetof (struct __anon_EL2ReportRegionInfoType, reportReadPtr) == 0x30, "__anon_EL2ReportRegionInfoType.reportReadPtr");
_Static_assert (__builtin_offsetof (struct __anon_EL2ReportRegionInfoType, reportMutex) == 0x80, "__anon_EL2ReportRegionInfoType.reportMutex");
_Static_assert (__builtin_offsetof (struct __anon_EL2ReportRegionInfoType, writeSequenceNumber) == 0x100, "__anon_EL2ReportRegionInfoType.writeSequenceNumber");
_Static_assert (__builtin_offsetof (struct __anon_EL2ReportRegionInfoType, readSequenceNumber) == 0x108, "__anon_EL2ReportRegionInfoType.readSequenceNumber");
_Static_assert (__builtin_offsetof (struct __anon_EL2ReportRegionInfoType, reportRegionReady) == 0x110, "__anon_EL2ReportRegionInfoType.reportRegionReady");

struct __anon_el2_report_header_t {
  uint64_t    reportVersion;
  uint64_t    mpCatalogVersion;
  uint64_t    numIncidents;
  uint8_t     protectionEnabled;
  uint8_t     pad1;
  uint8_t     pad2;
  uint8_t     pad3;
  uint32_t    pad4;
};

_Static_assert (sizeof (struct __anon_el2_report_header_t) == 0x20, "__anon_el2_report_header_t");
_Static_assert (__builtin_offsetof (struct __anon_el2_report_header_t, reportVersion) == 0x0, "__anon_el2_report_header_t.reportVersion");
_Static_assert (__builtin_offsetof (struct __anon_el2_report_header_t, mpCatalogVersion) == 0x8, "__anon_el2_report_header_t.mpCatalogVersion");
_Static_assert (__builtin_offsetof (struct __anon_el2_report_header_t, numIncidents) == 0x10, "__anon_el2_report_header_t.numIncidents");
_Static_assert (__builtin_offsetof (struct __anon_el2_report_header_t, protectionEnabled) == 0x18, "__anon_el2_report_header_t.protectionEnabled");
_Static_assert (__builtin_offsetof (struct __anon_el2_report_header_t, pad1) == 0x19, "__anon_el2_report_header_t.pad1");
_Static_assert (__builtin_offsetof (struct __anon_el2_report_header_t, pad2) == 0x1a, "__anon_el2_report_header_t.pad2");
_Static_assert (__builtin_offsetof (struct __anon_el2_report_header_t, pad3) == 0x1b, "__anon_el2_report_header_t.pad3");
_Static_assert (__builtin_offsetof (struct __anon_el2_report_header_t, pad4) == 0x1c, "__anon_el2_report_header_t.pad4");

struct __anon_el2_report_debug_info_t {
  uint32_t    PFCounters[10];
};

_Static_assert (sizeof (struct __anon_el2_report_debug_info_t) == 0x28, "__anon_el2_report_debug_info_t");
_Static_assert (__builtin_offsetof (struct __anon_el2_report_debug_info_t, PFCounters) == 0x0, "__anon_el2_report_debug_info_t.PFCounters");

struct __anon_el2_report_mp_hash_t {
  uint8_t    MPHash[32];
};

_Static_assert (sizeof (struct __anon_el2_report_mp_hash_t) == 0x20, "__anon_el2_report_mp_hash_t");
_Static_assert (__builtin_offsetof (struct __anon_el2_report_mp_hash_t, MPHash) == 0x0, "__anon_el2_report_mp_hash_t.MPHash");

struct __anon_el2_actor_report_t {
  unsigned int              mpgen_interface_ver;
  long long unsigned int    num_incidents;
  unsigned char             protection_enabled;
  long long unsigned int    spare;
  long long unsigned int    timestamp;
  unsigned char             report_type;
  unsigned char             asset_category;
  char                      asset_name[24];
  unsigned char             response;
  unsigned int              actor_count;
};

_Static_assert (sizeof (struct __anon_el2_actor_report_t) == 0x48, "__anon_el2_actor_report_t");
_Static_assert (__builtin_offsetof (struct __anon_el2_actor_report_t, mpgen_interface_ver) == 0x0, "__anon_el2_actor_report_t.mpgen_interface_ver");
_Static_assert (__builtin_offsetof (struct __anon_el2_actor_report_t, num_incidents) == 0x8, "__anon_el2_actor_report_t.num_incidents");
_Static_assert (__builtin_offsetof (struct __anon_el2_actor_report_t, protection_enabled) == 0x10, "__anon_el2_actor_report_t.protection_enabled");
_Static_assert (__builtin_offsetof (struct __anon_el2_actor_report_t, spare) == 0x18, "__anon_el2_actor_report_t.spare");
_Static_assert (__builtin_offsetof (struct __anon_el2_actor_report_t, timestamp) == 0x20, "__anon_el2_actor_report_t.timestamp");
_Static_assert (__builtin_offsetof (struct __anon_el2_actor_report_t, report_type) == 0x28, "__anon_el2_actor_report_t.report_type");
_Static_assert (__builtin_offsetof (struct __anon_el2_actor_report_t, asset_category) == 0x29, "__anon_el2_actor_report_t.asset_category");
_Static_assert (__builtin_offsetof (struct __anon_el2_actor_report_t, asset_name) == 0x2a, "__anon_el2_actor_report_t.asset_name");
_Static_assert (__builtin_offsetof (struct __anon_el2_actor_report_t, response) == 0x42, "__anon_el2_actor_report_t.response");
_Static_assert (__builtin_offsetof (struct __anon_el2_actor_report_t, actor_count) == 0x44, "__anon_el2_actor_report_t.actor_count");

enum __anon_PFCounters_t {
  PF_COUNTER             = 0,
  PF_COUNTER_ASSET       = 1,
  PF_COUNTER_NON_ASSET   = 2,
  PF_COUNTER_RO          = 3,
  PF_COUNTER_WN          = 4,
  PF_COUNTER_WU          = 5,
  PF_COUNTER_AW          = 6,
  PF_COUNTER_ENFORCE     = 7,
  PF_COUNTER_WRITER      = 8,
  PF_COUNTER_ISV_INVALID = 9,
  PF_COUNTER_END         = 10,
};

struct __anon_el2_actor_data_t {
  int          pid;
  long long    state;
  char         name[16];
};

_Static_assert (sizeof (struct __anon_el2_actor_data_t) == 0x20, "__anon_el2_actor_data_t");
_Static_assert (__builtin_offsetof (struct __anon_el2_actor_data_t, pid) == 0x0, "__anon_el2_actor_data_t.pid");
_Static_assert (__builtin_offsetof (struct __anon_el2_actor_data_t, state) == 0x8, "__anon_el2_actor_data_t.state");
_Static_assert (__builtin_offsetof (struct __anon_el2_actor_data_t, name) == 0x10, "__anon_el2_actor_data_t.name");

struct __anon_rtic_mp_data_t {
  mp_rtic_header_t                   *mp_header;
  mp_attestation_ro_section_t        *mp_read_only_addr;
  mp_attestation_write_once_t        *mp_wo_known_addr;
  mp_attestation_write_once_t        *mp_wo_unknown_addr;
  mp_attestation_black_listed_t      *mp_black_listed_addr;
  mp_kernel_task_struct_offsets_t    *mp_kernel_task_struct_offsets;
  rtic_mp_monitor_t                  *mp_monitor;
  size_t                             mp_read_only_size;
  size_t                             mp_wo_known_size;
  size_t                             mp_wo_unknown_size;
  size_t                             mp_black_listed_size;
  size_t                             mp_monitor_len;
  uintptr_t                          kernel_text_compile_VA_start;
  uintptr_t                          kernel_text_compile_VA_end;
  uintptr_t                          linux_entry_task_va;
  uintptr_t                          linux_per_cpu_offset_va;
  uintptr_t                          kernel_modules_VA_start;
  uintptr_t                          kernel_modules_VA_end;
};

_Static_assert (sizeof (struct __anon_rtic_mp_data_t) == 0x90, "__anon_rtic_mp_data_t");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, mp_header) == 0x0, "__anon_rtic_mp_data_t.mp_header");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, mp_read_only_addr) == 0x8, "__anon_rtic_mp_data_t.mp_read_only_addr");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, mp_wo_known_addr) == 0x10, "__anon_rtic_mp_data_t.mp_wo_known_addr");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, mp_wo_unknown_addr) == 0x18, "__anon_rtic_mp_data_t.mp_wo_unknown_addr");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, mp_black_listed_addr) == 0x20, "__anon_rtic_mp_data_t.mp_black_listed_addr");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, mp_kernel_task_struct_offsets) == 0x28, "__anon_rtic_mp_data_t.mp_kernel_task_struct_offsets");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, mp_monitor) == 0x30, "__anon_rtic_mp_data_t.mp_monitor");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, mp_read_only_size) == 0x38, "__anon_rtic_mp_data_t.mp_read_only_size");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, mp_wo_known_size) == 0x40, "__anon_rtic_mp_data_t.mp_wo_known_size");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, mp_wo_unknown_size) == 0x48, "__anon_rtic_mp_data_t.mp_wo_unknown_size");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, mp_black_listed_size) == 0x50, "__anon_rtic_mp_data_t.mp_black_listed_size");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, mp_monitor_len) == 0x58, "__anon_rtic_mp_data_t.mp_monitor_len");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, kernel_text_compile_VA_start) == 0x60, "__anon_rtic_mp_data_t.kernel_text_compile_VA_start");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, kernel_text_compile_VA_end) == 0x68, "__anon_rtic_mp_data_t.kernel_text_compile_VA_end");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, linux_entry_task_va) == 0x70, "__anon_rtic_mp_data_t.linux_entry_task_va");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, linux_per_cpu_offset_va) == 0x78, "__anon_rtic_mp_data_t.linux_per_cpu_offset_va");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, kernel_modules_VA_start) == 0x80, "__anon_rtic_mp_data_t.kernel_modules_VA_start");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_data_t, kernel_modules_VA_end) == 0x88, "__anon_rtic_mp_data_t.kernel_modules_VA_end");

struct __anon_mp_hlos_kernel_specs_t {
  const char                      linux_banner_content[256];
  const long long unsigned int    linux_banner_el1_va;
  const long long unsigned int    linux_banner_size;
  const long long unsigned int    linux_kernel_module_base_va;
  const long long unsigned int    linux_kernel_module_size;
  const long long unsigned int    vectors_el1_va;
  const long long unsigned int    kernel_offset_le;
  const long long unsigned int    kernel_size_le;
  const unsigned char             is_checkable_kernel;
  const unsigned char             mpgen_message[239];
  const long long unsigned int    linux_entry_task_va;
  const long long unsigned int    linux_per_cpu_offset_va;
};

_Static_assert (sizeof (struct __anon_mp_hlos_kernel_specs_t) == 0x238, "__anon_mp_hlos_kernel_specs_t");
_Static_assert (__builtin_offsetof (struct __anon_mp_hlos_kernel_specs_t, linux_banner_content) == 0x0, "__anon_mp_hlos_kernel_specs_t.linux_banner_content");
_Static_assert (__builtin_offsetof (struct __anon_mp_hlos_kernel_specs_t, linux_banner_el1_va) == 0x100, "__anon_mp_hlos_kernel_specs_t.linux_banner_el1_va");
_Static_assert (__builtin_offsetof (struct __anon_mp_hlos_kernel_specs_t, linux_banner_size) == 0x108, "__anon_mp_hlos_kernel_specs_t.linux_banner_size");
_Static_assert (__builtin_offsetof (struct __anon_mp_hlos_kernel_specs_t, linux_kernel_module_base_va) == 0x110, "__anon_mp_hlos_kernel_specs_t.linux_kernel_module_base_va");
_Static_assert (__builtin_offsetof (struct __anon_mp_hlos_kernel_specs_t, linux_kernel_module_size) == 0x118, "__anon_mp_hlos_kernel_specs_t.linux_kernel_module_size");
_Static_assert (__builtin_offsetof (struct __anon_mp_hlos_kernel_specs_t, vectors_el1_va) == 0x120, "__anon_mp_hlos_kernel_specs_t.vectors_el1_va");
_Static_assert (__builtin_offsetof (struct __anon_mp_hlos_kernel_specs_t, kernel_offset_le) == 0x128, "__anon_mp_hlos_kernel_specs_t.kernel_offset_le");
_Static_assert (__builtin_offsetof (struct __anon_mp_hlos_kernel_specs_t, kernel_size_le) == 0x130, "__anon_mp_hlos_kernel_specs_t.kernel_size_le");
_Static_assert (__builtin_offsetof (struct __anon_mp_hlos_kernel_specs_t, is_checkable_kernel) == 0x138, "__anon_mp_hlos_kernel_specs_t.is_checkable_kernel");
_Static_assert (__builtin_offsetof (struct __anon_mp_hlos_kernel_specs_t, mpgen_message) == 0x139, "__anon_mp_hlos_kernel_specs_t.mpgen_message");
_Static_assert (__builtin_offsetof (struct __anon_mp_hlos_kernel_specs_t, linux_entry_task_va) == 0x228, "__anon_mp_hlos_kernel_specs_t.linux_entry_task_va");
_Static_assert (__builtin_offsetof (struct __anon_mp_hlos_kernel_specs_t, linux_per_cpu_offset_va) == 0x230, "__anon_mp_hlos_kernel_specs_t.linux_per_cpu_offset_va");

struct __anon_mp_feature_locator_t {
  const unsigned int    offset;
  const unsigned int    size;
};

_Static_assert (sizeof (struct __anon_mp_feature_locator_t) == 0x8, "__anon_mp_feature_locator_t");
_Static_assert (__builtin_offsetof (struct __anon_mp_feature_locator_t, offset) == 0x0, "__anon_mp_feature_locator_t.offset");
_Static_assert (__builtin_offsetof (struct __anon_mp_feature_locator_t, size) == 0x4, "__anon_mp_feature_locator_t.size");

struct __anon_mp_feature_discovery_t {
  const char            name[32];
  const unsigned int    offset;
  const unsigned int    size;
};

_Static_assert (sizeof (struct __anon_mp_feature_discovery_t) == 0x28, "__anon_mp_feature_discovery_t");
_Static_assert (__builtin_offsetof (struct __anon_mp_feature_discovery_t, name) == 0x0, "__anon_mp_feature_discovery_t.name");
_Static_assert (__builtin_offsetof (struct __anon_mp_feature_discovery_t, offset) == 0x20, "__anon_mp_feature_discovery_t.offset");
_Static_assert (__builtin_offsetof (struct __anon_mp_feature_discovery_t, size) == 0x24, "__anon_mp_feature_discovery_t.size");

struct __anon_mp_rtic_header_t {
  const unsigned char             marker_str[24];
  const unsigned int              mpgen_interface_ver;
  const unsigned char             mpgen_ver[16];
  const unsigned int              whole_rtic_size;
  const long long unsigned int    created_tmstmp;
  const mp_hlos_kernel_specs_t    hks;
  mp_feature_locator_t            features[7];
  const unsigned int              num_discovery_items;
  const unsigned int              featture_discovery_size;
  mp_feature_discovery_t          feature_discovery[];
};

_Static_assert (sizeof (struct __anon_mp_rtic_header_t) == 0x2b0, "__anon_mp_rtic_header_t");
_Static_assert (__builtin_offsetof (struct __anon_mp_rtic_header_t, marker_str) == 0x0, "__anon_mp_rtic_header_t.marker_str");
_Static_assert (__builtin_offsetof (struct __anon_mp_rtic_header_t, mpgen_interface_ver) == 0x18, "__anon_mp_rtic_header_t.mpgen_interface_ver");
_Static_assert (__builtin_offsetof (struct __anon_mp_rtic_header_t, mpgen_ver) == 0x1c, "__anon_mp_rtic_header_t.mpgen_ver");
_Static_assert (__builtin_offsetof (struct __anon_mp_rtic_header_t, whole_rtic_size) == 0x2c, "__anon_mp_rtic_header_t.whole_rtic_size");
_Static_assert (__builtin_offsetof (struct __anon_mp_rtic_header_t, created_tmstmp) == 0x30, "__anon_mp_rtic_header_t.created_tmstmp");
_Static_assert (__builtin_offsetof (struct __anon_mp_rtic_header_t, hks) == 0x38, "__anon_mp_rtic_header_t.hks");
_Static_assert (__builtin_offsetof (struct __anon_mp_rtic_header_t, features) == 0x270, "__anon_mp_rtic_header_t.features");
_Static_assert (__builtin_offsetof (struct __anon_mp_rtic_header_t, num_discovery_items) == 0x2a8, "__anon_mp_rtic_header_t.num_discovery_items");
_Static_assert (__builtin_offsetof (struct __anon_mp_rtic_header_t, featture_discovery_size) == 0x2ac, "__anon_mp_rtic_header_t.featture_discovery_size");
_Static_assert (__builtin_offsetof (struct __anon_mp_rtic_header_t, feature_discovery) == 0x2b0, "__anon_mp_rtic_header_t.feature_discovery");

struct __anon_mp_section_t {
  const unsigned char             name[24];
  const long long unsigned int    start_addr;
  const unsigned int              length;
  const unsigned int              attributes;
};

_Static_assert (sizeof (struct __anon_mp_section_t) == 0x28, "__anon_mp_section_t");
_Static_assert (__builtin_offsetof (struct __anon_mp_section_t, name) == 0x0, "__anon_mp_section_t.name");
_Static_assert (__builtin_offsetof (struct __anon_mp_section_t, start_addr) == 0x18, "__anon_mp_section_t.start_addr");
_Static_assert (__builtin_offsetof (struct __anon_mp_section_t, length) == 0x20, "__anon_mp_section_t.length");
_Static_assert (__builtin_offsetof (struct __anon_mp_section_t, attributes) == 0x24, "__anon_mp_section_t.attributes");

struct __anon_mp_attestation_ro_section_t {
  const mp_section_t     section;
  const unsigned char    sha256[32];
};

_Static_assert (sizeof (struct __anon_mp_attestation_ro_section_t) == 0x48, "__anon_mp_attestation_ro_section_t");
_Static_assert (__builtin_offsetof (struct __anon_mp_attestation_ro_section_t, section) == 0x0, "__anon_mp_attestation_ro_section_t.section");
_Static_assert (__builtin_offsetof (struct __anon_mp_attestation_ro_section_t, sha256) == 0x28, "__anon_mp_attestation_ro_section_t.sha256");

struct __anon_mp_authorized_writers_t {
  const long long unsigned int    start_addr;
  const long long unsigned int    length;
};

_Static_assert (sizeof (struct __anon_mp_authorized_writers_t) == 0x10, "__anon_mp_authorized_writers_t");
_Static_assert (__builtin_offsetof (struct __anon_mp_authorized_writers_t, start_addr) == 0x0, "__anon_mp_authorized_writers_t.start_addr");
_Static_assert (__builtin_offsetof (struct __anon_mp_authorized_writers_t, length) == 0x8, "__anon_mp_authorized_writers_t.length");

struct __anon_mp_attestation_write_once_t {
  const mp_section_t               section;
  unsigned char                    sha256[32];
  const mp_authorized_writers_t    writers[2];
};

_Static_assert (sizeof (struct __anon_mp_attestation_write_once_t) == 0x68, "__anon_mp_attestation_write_once_t");
_Static_assert (__builtin_offsetof (struct __anon_mp_attestation_write_once_t, section) == 0x0, "__anon_mp_attestation_write_once_t.section");
_Static_assert (__builtin_offsetof (struct __anon_mp_attestation_write_once_t, sha256) == 0x28, "__anon_mp_attestation_write_once_t.sha256");
_Static_assert (__builtin_offsetof (struct __anon_mp_attestation_write_once_t, writers) == 0x48, "__anon_mp_attestation_write_once_t.writers");

struct __anon_mp_attestation_black_listed_t {
  const mp_section_t               section;
  const mp_authorized_writers_t    writers[2];
};

_Static_assert (sizeof (struct __anon_mp_attestation_black_listed_t) == 0x48, "__anon_mp_attestation_black_listed_t");
_Static_assert (__builtin_offsetof (struct __anon_mp_attestation_black_listed_t, section) == 0x0, "__anon_mp_attestation_black_listed_t.section");
_Static_assert (__builtin_offsetof (struct __anon_mp_attestation_black_listed_t, writers) == 0x28, "__anon_mp_attestation_black_listed_t.writers");

struct __anon_mp_kernel_task_struct_offsets_t {
  const int    offset_state;
  const int    offset_pid;
  const int    offset_parent;
  const int    offset_comm;
};

_Static_assert (sizeof (struct __anon_mp_kernel_task_struct_offsets_t) == 0x10, "__anon_mp_kernel_task_struct_offsets_t");
_Static_assert (__builtin_offsetof (struct __anon_mp_kernel_task_struct_offsets_t, offset_state) == 0x0, "__anon_mp_kernel_task_struct_offsets_t.offset_state");
_Static_assert (__builtin_offsetof (struct __anon_mp_kernel_task_struct_offsets_t, offset_pid) == 0x4, "__anon_mp_kernel_task_struct_offsets_t.offset_pid");
_Static_assert (__builtin_offsetof (struct __anon_mp_kernel_task_struct_offsets_t, offset_parent) == 0x8, "__anon_mp_kernel_task_struct_offsets_t.offset_parent");
_Static_assert (__builtin_offsetof (struct __anon_mp_kernel_task_struct_offsets_t, offset_comm) == 0xc, "__anon_mp_kernel_task_struct_offsets_t.offset_comm");

struct __anon_rtic_mp_monitor_t {
  uintptr_t        mp_start_addr;
  unsigned char    mp_category;
  _Bool            writes_permitted;
};

_Static_assert (sizeof (struct __anon_rtic_mp_monitor_t) == 0x10, "__anon_rtic_mp_monitor_t");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_monitor_t, mp_start_addr) == 0x0, "__anon_rtic_mp_monitor_t.mp_start_addr");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_monitor_t, mp_category) == 0x8, "__anon_rtic_mp_monitor_t.mp_category");
_Static_assert (__builtin_offsetof (struct __anon_rtic_mp_monitor_t, writes_permitted) == 0x9, "__anon_rtic_mp_monitor_t.writes_permitted");

struct kp_temp_unprotection_region {
  uintptr_t                             addr;
  uint32_t                              perm;
  _Bool                                 protected_asset;
  uintptr_t                             backed_up_asset_ptr;
  struct kp_temp_unprotection_region    *next;
};

_Static_assert (sizeof (struct kp_temp_unprotection_region) == 0x20, "kp_temp_unprotection_region");
_Static_assert (__builtin_offsetof (struct kp_temp_unprotection_region, addr) == 0x0, "kp_temp_unprotection_region.addr");
_Static_assert (__builtin_offsetof (struct kp_temp_unprotection_region, perm) == 0x8, "kp_temp_unprotection_region.perm");
_Static_assert (__builtin_offsetof (struct kp_temp_unprotection_region, protected_asset) == 0xc, "kp_temp_unprotection_region.protected_asset");
_Static_assert (__builtin_offsetof (struct kp_temp_unprotection_region, backed_up_asset_ptr) == 0x10, "kp_temp_unprotection_region.backed_up_asset_ptr");
_Static_assert (__builtin_offsetof (struct kp_temp_unprotection_region, next) == 0x18, "kp_temp_unprotection_region.next");

#endif // QHYP_SDM855

#endif
