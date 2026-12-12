/** @file
  QHYP port of core/kernel/hypervisor/src/components/image_manager/hyp_image_manager.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static int
hyp_manager_validate_params (
  SMC_PARAMETERS  *params
  );

static int
hyp_manager_handle_auth (
  SMC_PARAMETERS_AUTHENTICATE  *auth
  );

static int
hyp_manager_init_memory_regions (
  void
  );

static int
hyp_manager_handle_map_memory (
  SMC_PARAMETERS_MAP_MEMORY  *memmap
  );

static int
hyp_manager_handle_launch (
  SMC_PARAMETERS_LAUNCH  *launch
  );

static int
hyp_manager_entry_params (
  SMC_PARAMETERS_LAUNCH  *launch
  );

static int
hyp_manager_prepare_ns_mem (
  void
  );

static int
hyp_manager_map_memory_hlos_to_el2 (
  uint64_t  addr,
  uint64_t  size,
  uint64_t  permission
  );

static void
hyp_manager_cancel_launch (
  void
  );

static int
hyp_manager_map_memory_el2_to_hlos (
  uint64_t  addr,
  uint64_t  size
  );

static int
hyp_manager_add_memory_node (
  hyp_memory_node_t  **root,
  uint64_t           address,
  uint64_t           size
  );

static int
hyp_manager_map (
  ACVirtualMachineId  dstVmId,
  const VMMapAttr_t   *pMapAttrVar
  );

static boolean
hyp_manager_validate_region (
  uint64_t  base,
  uint64_t  size
  );

static int
hyp_manager_add_region (
  uint64_t  addr,
  uint64_t  size,
  uint64_t  flag
  );

static int
hyp_manager_unmap_skip_dma (
  uint64_t  addr,
  uint64_t  size
  );

//
// Data
//
static uint32_t                  hyp_image_manager_gHypManagerState;
static IMG_ENTRY_PARAMS          ImgParams;
static struct hyp_memory_node_t  *hyp_memory_root;

/* 0x858a3740 HYP_ZI */
bool32  bIsNonSecureDevice;

/* 0x858a3744 HYP_ZI */
static uint32_t  hyp_image_manager_gHypManagerState;

/* 0x858a3748 HYP_ZI */
static IMG_ENTRY_PARAMS  ImgParams;

/* 0x858a3790 HYP_ZI */
static struct hyp_memory_node_t  *hyp_memory_root;

//
// Data without debug information (types and values recovered from the image)
//
/* 0x858a3798 */
char  bDmaMemoryMapped;

/* 0x8575a000 */
uint8  hyp_cpu_boot_state[8] = { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u };

//
// Code
//

// Original: 0x85719100
int
hyp_image_manager (
  SMC_PARAMETERS     *smcParams,
  IMG_LAUNCH_ACTION  action
  )
{
  int                    xsdt_table_info;
  IMG_MEMORY_DESCRIPTOR  *buffer;
  uint64                 MemoryMappingSize;
  uint64                 MemoryMappingCount;
  uint64_t               el2_map_size;
  UINT64                 ImageBase;
  UINT64                 ImageSize;
  UINT32                 value;
  UINT32                 i;
  UINT64                 value2;
  UINT64                 flags;
  uintnt                 value3;
  uintnt                 value4;
  uint32                 value5;
  int                    value6;
  UINT32                 MemoryRegionsCount;
  IMG_MEMORY_DESCRIPTOR  *imgMEMORYDESCRIPTOR;
  uint64                 numberOfPages;
  UINT32                 configFlags;
  int                    majorVersion;
  UINT64                 TzAppDataBase;
  UINT64                 TzAppDataSize;
  uint8                  byteValue;
  XSDT_ACPI_TABLE        *configurationTable;
  uint32                 value7;
  uint32                 value8;
  uint8                  *ptr;
  uint8                  byteValue2;
  ACPI_SOCD_CSRT_TABLE   *csrt_info;
  int                    managerAddRegion;
  int                    managerAddRegion2;
  int                    value9;
  uint32                 value10;
  memory_region          *available_regions;
  uint32_t               value11;
  int                    value12;
  uint64_t               *p_address;
  int                    value13;
  memory_region          *ddr_region;
  uint64_t               size;
  uint64_t               *p_length;
  uint64_t               length;
  int                    gHypManagerState;
  int64                  value14;
  UINT64                 entryAddr;
  uint32_t               region_count;
  tzbsp_smc_rsp_t        pMapAttrVar;
  ACMapAttributesType    dccAttr;

  hyp_log (2u, "hyp_manager_launch: smcParams:0x%lx action:0x%x", smcParams, action);
  if (hyp_secure_launch_enabled != 1) {
    hyp_log (3u, "hyp_manager_launch: hyp_secure_launch_enabled=0 in devcfg");
    return 4;
  }

  xsdt_table_info = hyp_manager_map_memory_hlos_to_el2 ((uint64_t)smcParams, 0x1000u, 6u);
  if (!xsdt_table_info) {
    *(_DWORD *) &smcParams->Header.MajorVersion = 1;
    if (action == HYP_IMG_VERSION) {
      xsdt_table_info                     = 0;
      hyp_image_manager_gHypManagerState |= 8u;
LABEL_10:
      hyp_manager_map_memory_el2_to_hlos ((uint64_t)smcParams, 0x1000u);
      hyp_log (2u, "hyp_manager_launch: status:0x%x", xsdt_table_info);
      return xsdt_table_info;
    }

    if ((smcParams->Header.Size != 16) || (smcParams->Header.Action >= 6)) {
      hyp_log (3u, "hyp_manager_validate_params: Invalid revision or pointer\n");
      hyp_log (3u, "hyp_manager_launch: hyp_manager_validate_params failed\n");
      xsdt_table_info = 16;
      goto LABEL_10;
    }

    if (!ImgParams.MemoryRegions) {
      *(_QWORD *) &ImgParams.MemoryRegionsCount = 0x3000000000LL;
      buffer                                    = (IMG_MEMORY_DESCRIPTOR *)hyp_malloc (0xC00u);
      ImgParams.MemoryRegions                   = buffer;
      if (!buffer) {
        hyp_log (3u, "hyp_manager_launch: hyp_manager_init_memory_regions failed\n");
LABEL_28:
        xsdt_table_info = 15;
        goto LABEL_10;
      }

      memset (buffer, 0, ImgParams.MemoryRegionsEntrySize << 6);
      if (ACSmmuIsDeviceNonSecure (&bIsNonSecureDevice)) {
        bIsNonSecureDevice = 0;
      }
    }

    switch (action) {
      case HYP_IMG_AUTHENTICATE:
        if (  !hyp_manager_validate_region (smcParams->Authenticate.ImageBase, smcParams->Authenticate.ImageSize)
           && hyp_manager_map_memory_hlos_to_el2 (
                smcParams->Authenticate.ImageBase,
                smcParams->Authenticate.ImageSize,
                6u
                ))
        {
          hyp_log (3u, "hyp_manager_handle_auth: Launch Image not fully mapped in EL2\n");
          goto LABEL_39;
        }

        if (  !hyp_manager_validate_region (smcParams->Authenticate.TzAppDataBase, smcParams->Authenticate.TzAppDataSize)
           && hyp_manager_map_memory_hlos_to_el2 (
                smcParams->Authenticate.TzAppDataBase,
                smcParams->Authenticate.TzAppDataSize,
                6u
                ))
        {
          hyp_log (3u, "hyp_manager_handle_auth: TzAppData not fully mapped in EL2\n");
          goto LABEL_39;
        }

        if (hyp_query_tz_busy () == -12) {
          xsdt_table_info = 55;
        } else {
          xsdt_table_info = hyp_manager_tzapp_send (smcParams, HYP_IMG_AUTHENTICATE, 0);
          if (xsdt_table_info) {
            hyp_log (3u, "hyp_manager_handle_auth: hyp_manager_tzapp_send failed\n");
          } else {
            hyp_image_manager_gHypManagerState |= 2u;
          }
        }

        goto LABEL_10;
      case HYP_IMG_MAP_MEMORY:
        MemoryMappingCount = smcParams->MapMemory.MemoryMappingCount;
        MemoryMappingSize  = smcParams->MapMemory.MemoryMappingSize;
        if (0xFFFFFFFFFFFFFFFFLL / MemoryMappingSize < MemoryMappingCount) {
LABEL_39:
          xsdt_table_info = 17;
        } else {
          el2_map_size    = (uint32)(MemoryMappingSize * MemoryMappingCount);
          xsdt_table_info = hyp_manager_map_memory_hlos_to_el2 (smcParams->Authenticate.TzAppDataBase, el2_map_size, 4u);
          if (xsdt_table_info) {
            hyp_log (3u, "hyp_manager_handle_map_memory: hyp_manager_map_memory_hlos_to_el2 failed\n");
          } else {
            value = smcParams->MapMemory.MemoryMappingCount;
            if (value) {
              for (i = 0; i < value; ++i) {
                value2 = smcParams->Authenticate.TzAppDataBase
                         + smcParams->MapMemory.MemoryMappingSize * (uint64)i;
                if ((smcParams->MapMemory.MemoryMappingVersion >= 2) && (flags = *(_QWORD *)(value2 + 32), ((flags & 1) != 0))) {
                  MemoryRegionsCount = ImgParams.MemoryRegionsCount;
                  bDmaMemoryMapped   = 1;
                  if (ImgParams.MemoryRegionsCount > 0x3F) {
                    goto LABEL_28;
                  }

                  imgMEMORYDESCRIPTOR                          = &ImgParams.MemoryRegions[ImgParams.MemoryRegionsCount];
                  numberOfPages                                = (uint64)(*(_QWORD *)(value2 + 16) + 4095LL) >> 12;
                  imgMEMORYDESCRIPTOR->EfiMemory.PhysicalStart = *(_QWORD *)(value2 + 8);
                  imgMEMORYDESCRIPTOR->EfiMemory.NumberOfPages = numberOfPages;
                  imgMEMORYDESCRIPTOR->Flags                   = flags;
                  ImgParams.MemoryRegionsCount                 = MemoryRegionsCount + 1;
                } else if (bIsNonSecureDevice) {
                  value3                       = *(_QWORD *)(value2 + 8);
                  value4                       = *(_QWORD *)(value2 + 16);
                  pMapAttrVar.rsp[1]           = *(_QWORD *)value2;
                  value5                       = *(_DWORD *)(value2 + 24);
                  pMapAttrVar.rsp[2]           = value3;
                  value6                       = *(_DWORD *)(value2 + 28);
                  pMapAttrVar.rsp[0]           = value4;
                  pMapAttrVar.rsp[3]           = value5;
                  LODWORD (pMapAttrVar.rsp[4]) = value6;
                  if (hyp_manager_map (AC_VM_HYP, (const VMMapAttr_t *)&pMapAttrVar)) {
                    break;
                  }

                  value = smcParams->MapMemory.MemoryMappingCount;
                }
              }
            }

            xsdt_table_info = hyp_manager_map_memory_el2_to_hlos (smcParams->Authenticate.TzAppDataBase, el2_map_size);
            if (xsdt_table_info) {
              hyp_log (3u, "hyp_manager_handle_map_memory: hyp_manager_map_memory_el2_to_hlos failed\n");
            } else {
              hyp_image_manager_gHypManagerState |= 1u;
            }
          }
        }

        goto LABEL_10;
      case HYP_IMG_LAUNCH:
        if ((hyp_image_manager_gHypManagerState & 2) == 0) {
          goto LABEL_25;
        }

        ImageBase = smcParams->Authenticate.ImageBase;
        ImageSize = smcParams->Authenticate.ImageSize;
        entryAddr = 0;
        if (  !hyp_manager_validate_region (ImageBase, ImageSize)
           && hyp_manager_map_memory_hlos_to_el2 (
                smcParams->Authenticate.ImageBase,
                smcParams->Authenticate.ImageSize,
                6u
                ))
        {
          hyp_log (3u, "hyp_manager_handle_launch: Launch Image not fully mapped in EL2\n");
LABEL_59:
          xsdt_table_info = 17;
          goto LABEL_99;
        }

        if (  !hyp_manager_validate_region (smcParams->Authenticate.TzAppDataBase, smcParams->Authenticate.TzAppDataSize)
           && hyp_manager_map_memory_hlos_to_el2 (
                smcParams->Authenticate.TzAppDataBase,
                smcParams->Authenticate.TzAppDataSize,
                6u
                ))
        {
          hyp_log (3u, "hyp_manager_handle_launch: SecLaunchData not fully mapped in EL2\n");
          goto LABEL_59;
        }

        if (hyp_query_tz_busy () == -12) {
          xsdt_table_info = 55;
LABEL_99:
          hyp_manager_cancel_launch ();
          hyp_image_manager_gHypManagerState = 0;
          goto LABEL_10;
        }

        xsdt_table_info = hyp_manager_tzapp_send (smcParams, HYP_IMG_LAUNCH, &entryAddr);
        if (xsdt_table_info) {
          hyp_log (3u, "hyp_manager_handle_launch: hyp_manager_tzapp_send failed\n");
          goto LABEL_99;
        }

        xsdt_table_info = hyp_image_soc_config ();
        if (xsdt_table_info) {
          hyp_log (3u, "hyp_manager_handle_launch: hyp_image_soc_config failed\n");
          goto LABEL_99;
        }

        configFlags = bIsNonSecureDevice;
        if (!bIsNonSecureDevice) {
          goto LABEL_74;
        }

        //
        // As in stock, eShareability and eMemAttributes are never set: they hold
        // whatever the stack held before.
        //
        dccAttr.uPermissions = 6;
        dccAttr.uInputAddr   = hyp_dcc_sram_base;
        dccAttr.uOutputAddr  = hyp_dcc_sram_base;
        dccAttr.uSize        = hyp_dcc_sram_size;
        hyp_log (3u, "hyp_manager_handle_launch: Mapping dcc SRAM region to HLOS.....\n");
        if (ACMapIoRange (AC_VM_HLOS, &dccAttr, 1u)) {
          hyp_log (3u, "hyp_manager_handle_launch: Failure mapping DCC SRAM region to HLOS.\n");
        } else {
          hyp_log (3u, "hyp_manager_handle_launch: Successfully mapped DCC  SRAM region to HLOS.\n");
          dccAttr.uPermissions = 6;
          dccAttr.uInputAddr   = hyp_dcc_config_base;
          dccAttr.uOutputAddr  = hyp_dcc_config_base;
          dccAttr.uSize        = hyp_dcc_config_size;
          hyp_log (3u, "hyp_manager_handle_launch: Mapping dcc config region to HLOS.....\n");
          if (!ACMapIoRange (AC_VM_HLOS, &dccAttr, 1u)) {
            hyp_log (3u, "hyp_manager_handle_launch: Successfully mapped DCC config region to HLOS.\n");
            if (bIsNonSecureDevice) {
              configFlags = 2;
            } else {
              configFlags = 0;
            }

LABEL_74:
            majorVersion                           = *(_DWORD *)&smcParams->Header.MajorVersion;
            TzAppDataBase                          = smcParams->Authenticate.TzAppDataBase;
            TzAppDataSize                          = smcParams->Authenticate.TzAppDataSize;
            ImgParams.TableSize                    = 72;
            *(_DWORD *) &ImgParams.MajorVersion    = majorVersion;
            ImgParams.NumberOfConfigurationEntries = 1;
            ImgParams.ImgDataSize                  = TzAppDataSize;
            ImgParams.ImgDataPtr                   = TzAppDataBase;
            ImgParams.ConfigFlags                  = configFlags;
            xsdt_table_info                        = hyp_get_xsdt_table_info ((XSDT_INFORMATION **)&pMapAttrVar);
            if (!xsdt_table_info) {
              byteValue          = *(_BYTE *)(pMapAttrVar.rsp[0] + 17);
              configurationTable = (XSDT_ACPI_TABLE *)(*(uint8 *)(pMapAttrVar.rsp[0] + 8)
                                                       | (uint16)(*(uint8 *)(pMapAttrVar.rsp[0] + 9) << 8)
                                                       | ((uint16)(*(uint8 *)(pMapAttrVar.rsp[0] + 10)
                                                                   | (*(uint8 *)(pMapAttrVar.rsp[0] + 11) << 8)) << 16)
                                                       | ((uint64)((uint16)(*(uint8 *)(pMapAttrVar.rsp[0]
                                                                                       + 12)
                                                                            | (*(uint8 *)(pMapAttrVar.rsp[0] + 13) << 8))
                                                                   | ((uint16)(*(uint8 *)(pMapAttrVar.rsp[0] + 14)
                                                                               | (*(uint8 *)(pMapAttrVar.rsp[0] + 15) << 8)) << 16)) << 32));
              ImgParams.ConfigurationTable = configurationTable;
              value7                       = 0;
              value8                       = (uint16)(*(uint8 *)(pMapAttrVar.rsp[0] + 16) | (byteValue << 8))
                                             | ((uint16)(*(uint8 *)(pMapAttrVar.rsp[0] + 18)
                                                         | (*(uint8 *)(pMapAttrVar.rsp[0] + 19) << 8)) << 16);
              if (value8) {
                while (1) {
                  ptr        = (uint8 *)configurationTable + 8 * value7;
                  byteValue2 = ptr[36];
                  ptr       += 36;
                  csrt_info  = (ACPI_SOCD_CSRT_TABLE *)(byteValue2
                                                        | (uint16)(ptr[1] << 8)
                                                        | ((uint16)(ptr[2] | (ptr[3] << 8)) << 16)
                                                        | ((uint64)((uint16)(ptr[4] | (ptr[5] << 8))
                                                                    | ((uint16)(ptr[6] | (ptr[7] << 8)) << 16)) << 32));
                  if (((uint16)(LOBYTE (csrt_info->CsrtHeader.Signature) | (BYTE1 (csrt_info->CsrtHeader.Signature) << 8))
                       | ((uint16)(BYTE2 (csrt_info->CsrtHeader.Signature) | (HIBYTE (csrt_info->CsrtHeader.Signature) << 8)) << 16)) == 0x54525343)
                  {
                    break;
                  }

                  if (++value7 >= value8) {
                    goto LABEL_78;
                  }
                }

                xsdt_table_info = AddToAcpi_ACConfigNodes_CSRT (csrt_info);
                if (xsdt_table_info) {
                  hyp_log (3u, "hyp_manager_entry_params: AddToAcpi_ACConfigNodes_CSRT failed: 0x%x\n", xsdt_table_info);
                }
              } else {
LABEL_78:
                xsdt_table_info = 0;
              }

              if (value7 >= ((uint16)(*(uint8 *)(pMapAttrVar.rsp[0] + 16)
                                      | (*(uint8 *)(pMapAttrVar.rsp[0] + 17) << 8))
                             | ((uint16)(*(uint8 *)(pMapAttrVar.rsp[0] + 18)
                                         | (*(uint8 *)(pMapAttrVar.rsp[0] + 19) << 8)) << 16)))
              {
                hyp_log (3u, "hyp_manager_entry_params: CSRT table not found in XSDT\n");
                xsdt_table_info = 118;
              } else if (!xsdt_table_info) {
                managerAddRegion  = hyp_manager_add_region (hyp_mdp_db_start, hyp_mdp_db_len, 1u);
                managerAddRegion2 = hyp_manager_add_region (0x85700000, 0x600000u, 2u) | managerAddRegion;
                value9            = managerAddRegion2 | hyp_manager_add_region (g_hyp_pt_addr, g_hyp_pt_space_size, 2u);
                if (hyp_num_sk_map_reserved_ranges) {
                  value10 = 0;
                  do {
                    value9 |= hyp_manager_add_region (
                                hyp_sk_map_reserved_ranges[value10][0],
                                hyp_sk_map_reserved_ranges[value10][1],
                                4u
                                );
                    ++value10;
                  } while (value10 < hyp_num_sk_map_reserved_ranges);
                }

                region_count      = 0;
                available_regions = hyp_get_available_regions (&region_count);
                if (available_regions) {
                  value11 = region_count;
                  if (region_count) {
                    value12 = 0;
                    do {
                      p_address = &available_regions[value12].address;
                      value13   = value12;
                      if (*p_address) {
                        ddr_region = &available_regions[value12];
                        length     = ddr_region->length;
                        p_length   = &ddr_region->length;
                        size       = length;
                        if (length) {
                          gHypManagerState = hyp_manager_add_region (*p_address, size, 0);
                          if (gHypManagerState) {
                            goto LABEL_95;
                          }

                          hyp_manager_unmap_skip_dma (*p_address, *p_length);
                          value11 = region_count;
                        }
                      }

                      value12 = value13 + 1;
                    } while (value13 + 1 < value11);
                  }
                }

                VMCommitMappings (AC_VM_HLOS);
                gHypManagerState = 0;
LABEL_95:
                xsdt_table_info = gHypManagerState | value9;
                if (!(gHypManagerState | value9)) {
                  hyp_make_smc (0x2001504u, 0, 0, 1u, 1u);
                  if (!bSHMBridgeHypEnabled) {
                    hyp_enable_shm_bridge (&pMapAttrVar);
                    if (!bSHMBridgeHypEnabled) {
                      xsdt_table_info = 1;
                      hyp_log (3u, "hyp_manager_tzapp_send: hyp_enable_shm_bridge status 0x%x\n", 1);
                      goto LABEL_99;
                    }
                  }

                  value14 = 0;
                  while (hyp_cpu_boot_state[value14 + 1] != 1) {
                    if (++value14 > 6) {
                      hyp_log (2u, "hyp_manager_handle_launch: Jumping to Image:0x%x", entryAddr);
                      hyp_log (2u, "hyp_manager_handle_launch: Address of params:0x%x", (uint32)&ImgParams);
                      hyp_int_disable_all ();
                      // Stock passes stale x2/x3 (don't-care) as the 2nd/3rd image arguments.
                      hyp_execute_image ((uint64)entryAddr, (uint64)&ImgParams, 0, 0);
                      hyp_log (4u, "Secure Launch should never return!");
                      xsdt_table_info = 0;
                      goto LABEL_10;
                    }
                  }

                  hyp_log (3u, "hyp_manager_handle_launch: cores in addition to 0 active\n");
                  goto LABEL_70;
                }

                hyp_log (3u, "hyp_manager_entry_params: hyp_manager_prepare_ns_mem failed\n");
              }
            }

            hyp_log (3u, "hyp_manager_handle_launch: hyp_manager_entry_params failed\n");
            goto LABEL_99;
          }

          hyp_log (3u, "hyp_manager_handle_launch: Failure mapping DCC config region to HLOS.\n");
        }

        hyp_log (3u, "hyp_manager_handle_launch: dcc assign to HLOS failed.\n");
LABEL_70:
        xsdt_table_info = 1;
        goto LABEL_99;
      case HYP_IMG_CANCEL:
        hyp_manager_cancel_launch ();
        xsdt_table_info                    = 0;
        hyp_image_manager_gHypManagerState = 0;
        goto LABEL_10;
      default:
LABEL_25:
        hyp_log (3u, "hyp_manager_launch: invalid request\n");
        xsdt_table_info = 4;
        goto LABEL_10;
    }
  }

  hyp_log (3u, "hyp_manager_handle_map_memory: Failed to map structure to EL2\n");
  return xsdt_table_info;
}

// Original: 0x85719a48
int
hyp_manager_map_memory_hlos_to_el2 (
  uint64_t  addr,
  uint64_t  size,
  uint64_t  permission
  )
{
  int          managerMap;
  VMMapAttr_t  vmMemoryAttr;

  if ((permission | 2) == 6) {
    vmMemoryAttr.inputAddr  = addr;
    vmMemoryAttr.outputAddr = addr;
    vmMemoryAttr.size       = size;
    vmMemoryAttr.perm       = permission;
    vmMemoryAttr.shareAttr  = VM_SHARE_INNER;
    vmMemoryAttr.cacheAttr  = VM_CACHE_OUTER_NC_INNER_NC;
    managerMap              = hyp_manager_map (AC_VM_HYP, &vmMemoryAttr);
    if (managerMap) {
      hyp_log (
        3u,
        "hyp_manager_map_memory_hlos_to_el2: inputAddr:0x%lx size:0x%lx status: 0x%x",
        vmMemoryAttr.inputAddr,
        vmMemoryAttr.size,
        managerMap
        );
    }
  } else {
    hyp_log (3u, "Invalid permission parameter. Map memory HLOS to EL2 FAILED\n");
    return 1;
  }

  return managerMap;
}

// Original: 0x85719af8
void
hyp_manager_cancel_launch (
  void
  )
{
  if (ImgParams.MemoryRegions) {
    hyp_free (ImgParams.MemoryRegions);
    ImgParams.MemoryRegions = 0;
    bDmaMemoryMapped        = 0;
  }

  while (hyp_memory_root) {
    hyp_manager_map_memory_el2_to_hlos (hyp_memory_root->address, hyp_memory_root->size);
  }
}

// Original: 0x85719b48
int
hyp_manager_map_memory_el2_to_hlos (
  uint64_t  addr,
  uint64_t  size
  )
{
  int          status;
  __uint128_t  pMapPermInfo;
  VMMapAttr_t  pMapAttrVar;

  pMapPermInfo = 0u;
  status       = VMIsMappedExt (AC_VM_HYP, addr, size, (VMMapPermInfo_t *)&pMapPermInfo);
  if (status) {
    hyp_log (3u, "VMIsMappedExt Failed");
  } else {
    pMapAttrVar.inputAddr         = addr;
    pMapAttrVar.outputAddr        = addr;
    pMapAttrVar.size              = size;
    pMapAttrVar.cacheAttr         = VM_CACHE_OUTER_WB_INNER_WB;
    *(_QWORD *) &pMapAttrVar.perm = 7;
    if ((BYTE4 (pMapPermInfo) & 2) != 0) {
      memset ((_BYTE *)addr, 0, size);
    }

    status = hyp_manager_map (AC_VM_HLOS, &pMapAttrVar);
    if (status) {
      hyp_log (
        3u,
        "hyp_manager_map_memory_el2_to_hlos: inputAddr:0x%lx size:0x%lx status: 0x%x",
        pMapAttrVar.inputAddr,
        pMapAttrVar.size,
        status
        );
    }
  }

  return status;
}

// Original: 0x85719c30
int
hyp_manager_map (
  ACVirtualMachineId  dstVmId,
  const VMMapAttr_t   *pMapAttrVar
  )
{
  v_addr_t            inputAddr;
  ACVirtualMachineId  srcVmId;
  IxErrnoType         status;
  uint64_t            size;
  uint64_t            address2;
  hyp_memory_node_t   *buffer;
  hyp_memory_node_t   *next2;
  hyp_memory_node_t   *pmem;
  hyp_memory_node_t   *next3;
  hyp_memory_node_t   *hypMemoryRoot;
  hyp_memory_node_t   *node;
  hyp_memory_node_t   *next;

  inputAddr = pMapAttrVar->inputAddr;
  if (inputAddr != pMapAttrVar->outputAddr) {
    return 18;
  }

  if (dstVmId == AC_VM_HLOS) {
    cache_d_clean_and_inval_region (inputAddr, pMapAttrVar->size);
    inputAddr = pMapAttrVar->inputAddr;
    srcVmId   = AC_VM_HYP;
  } else {
    srcVmId = AC_VM_HLOS;
  }

  status = VMUnmap (srcVmId, inputAddr, pMapAttrVar->size);
  if (status || ((status = VMMap_NoCommit_Forced (dstVmId, pMapAttrVar)) != E_SUCCESS)) {
    hyp_log (3u, "hyp_manager_map: ACMapMemoryRangeExt failed status: 0x%x", status);
  } else {
    size     = pMapAttrVar->size;
    address2 = pMapAttrVar->inputAddr;
    if (dstVmId == AC_VM_HYP) {
      buffer = (hyp_memory_node_t *)hyp_malloc (0x18u);
      if (buffer) {
        status          = E_SUCCESS;
        next2           = hyp_memory_root;
        buffer->address = address2;
        buffer->size    = size;
        buffer->next    = next2;
        hyp_memory_root = buffer;
      } else {
        hyp_log (3u, "hyp_manager_add_memory_node: Failed to allocate memory for hyp_memory_node");
        status = E_NO_MEMORY;
      }

      cache_d_clean_and_inval_region (pMapAttrVar->inputAddr, pMapAttrVar->size);
    } else {
      pmem = hyp_memory_root;
      if (hyp_memory_root) {
        status        = E_NOT_FOUND;
        next3         = hyp_memory_root;
        hypMemoryRoot = hyp_memory_root;
        while (1) {
          node = next3;
          if ((next3->address == address2) && (next3->size == size)) {
            break;
          }

          next3         = next3->next;
          hypMemoryRoot = node;
          if (!node->next) {
            return status;
          }
        }

        next = next3->next;
        if (node == hyp_memory_root) {
          hyp_memory_root = node->next;
        } else {
          hypMemoryRoot->next = next;
          pmem                = node;
        }

        hyp_free (pmem);
        return 0;
      } else {
        return 118;
      }
    }
  }

  return status;
}

// Original: 0x85719da0
boolean
hyp_manager_validate_region (
  uint64_t  base,
  uint64_t  size
  )
{
  hyp_memory_node_t  *node;
  uint64_t           address;

  if (~base < size) {
    hyp_log (3u, "hyp_manager_validate_region: overflow\n");
    return 0;
  }

  node = hyp_memory_root;
  if (!hyp_memory_root) {
LABEL_7:
    hyp_log (3u, "hyp_manager_validate_region: Failed region not mapped\n");
    return 0;
  }

  while (1) {
    address = node->address;
    if ((address <= base) && (size + base <= node->size + address)) {
      return 1;
    }

    node = node->next;
    if (!node) {
      goto LABEL_7;
    }
  }
}

// Original: 0x85719e18
int
hyp_manager_add_region (
  uint64_t  addr,
  uint64_t  size,
  uint64_t  flag
  )
{
  UINT32                 MemoryRegionsCount;
  IMG_MEMORY_DESCRIPTOR  *imgMEMORYDESCRIPTOR;

  MemoryRegionsCount = ImgParams.MemoryRegionsCount;
  if (ImgParams.MemoryRegionsCount < 0x40) {
    imgMEMORYDESCRIPTOR                          = &ImgParams.MemoryRegions[ImgParams.MemoryRegionsCount];
    imgMEMORYDESCRIPTOR->EfiMemory.Type          = 7;
    imgMEMORYDESCRIPTOR->EfiMemory.PhysicalStart = addr;
    imgMEMORYDESCRIPTOR->EfiMemory.VirtualStart  = addr;
    imgMEMORYDESCRIPTOR->Flags                   = flag;
    imgMEMORYDESCRIPTOR->EfiMemory.NumberOfPages = (size + 4095) >> 12;
    imgMEMORYDESCRIPTOR->EfiMemory.Attribute     = 8;
    ImgParams.MemoryRegionsCount                 = MemoryRegionsCount + 1;
    return 0;
  } else {
    hyp_log (3u, "hyp_manager_entry_params: Insufficent memory mapping parameters\n", flag);
    return 15;
  }
}

// Original: 0x85719e90
int
hyp_manager_unmap_skip_dma (
  uint64_t  addr,
  uint64_t  size
  )
{
  uint64_t               reg_size;
  int                    result;
  int                    value;
  char                   bDmaOverlap;
  int                    value2;
  IMG_MEMORY_DESCRIPTOR  *imgMEMORYDESCRIPTOR;
  EFI_PHYSICAL_ADDRESS   PhysicalStart;
  UINT64                 NumberOfPages;
  uint64_t               reg_addr;

  reg_size = size + addr;
  if (__CFADD__ (size, addr)) {
    return 16;
  }

  if (!ImgParams.MemoryRegionsCount) {
    result = 0;
LABEL_23:
    if (((bDmaMemoryMapped & 1) != 0) || !bIsNonSecureDevice) {
      return VMUnmap_NoCommit (AC_VM_HLOS, addr, size);
    }

    return result;
  }

  result      = 0;
  value       = 0;
  bDmaOverlap = 0;
  do {
    value2 = value;
    if ((ImgParams.MemoryRegions[value].Flags & 1) != 0) {
      imgMEMORYDESCRIPTOR = &ImgParams.MemoryRegions[value];
      PhysicalStart       = imgMEMORYDESCRIPTOR->EfiMemory.PhysicalStart;
      NumberOfPages       = imgMEMORYDESCRIPTOR->EfiMemory.NumberOfPages;
      reg_addr            = PhysicalStart + (NumberOfPages << 12);
      if (__CFADD__ (PhysicalStart, NumberOfPages << 12)) {
        return 16;
      }

      if ((PhysicalStart < reg_size) && (reg_addr > addr)) {
        if (PhysicalStart > addr) {
          result = hyp_manager_unmap_skip_dma (addr, PhysicalStart - addr);
        }

        if (reg_addr < reg_size) {
          result = hyp_manager_unmap_skip_dma (reg_addr, reg_size);
        }

        bDmaOverlap = 1;
      }
    }

    value = value2 + 1;
  } while (value2 + 1 < ImgParams.MemoryRegionsCount);

  if (!bDmaOverlap) {
    goto LABEL_23;
  }

  return result;
}
