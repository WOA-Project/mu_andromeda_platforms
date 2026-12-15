## @file
#  Surface Duo (SM8150) firmware image: BootShim + UEFI FD + boot
#  configuration + Qhyp hypervisor, in FD.SM8150_SHIM.
#
#  Included by BootShim.8150[.nosb].dsc, which set SHIM_FDF (the FDF with
#  their boot configuration) in their [Defines].
#
#  SPDX-License-Identifier: BSD-2-Clause-Patent
##

  #
  # Offsets are inside FD.SM8150_SHIM and must match $(SHIM_FDF).
  #
  # Size of FD.SM8150_SHIM (Size in the FDF). A multiple of 2 MiB, so that a
  # kernel appended for dual boot lands at a valid arm64 Image base.
  DEFINE SHIM_SIZE               = 0x00600000

  # BootShim itself (BootShim.dll, run in place, 4 KiB aligned). Its
  # SizeOfImage (.bss included) must fit in LOADER_SIZE.
  DEFINE LOADER_OFFSET           = 0x00001000
  DEFINE LOADER_SIZE             = 0x000FF000

  # UEFI FD: run-time address and size are those of FD.SM8150_EFI in
  # SurfaceDuo1Pkg/SurfaceDuo1.fdf (the SEC core is linked for that base).
  DEFINE FD_OFFSET               = 0x00100000
  DEFINE FD_TARGET_ADDR          = 0x9FC01000
  DEFINE FD_SIZE                 = 0x002EF000

  # Boot configuration, copied right after the FD (0x9FEF0000..0x9FF00000,
  # the end of the "UEFI FD" memory region). At most 0xFFFF bytes.
  DEFINE CONFIG_OFFSET           = 0x003EF000
  DEFINE CONFIG_TARGET_ADDR      = 0x9FEF0000
  DEFINE CONFIG_SIZE             = 0x00010000

  # Qhyp: QhypImage.dll and its fixed layout. Must match
  # QhypPkg/Include/Qhyp/QhypLayout.h (QHYP_ENTRY_ADDR, QHYP_IMAGE_BASE,
  # QHYP_STACK_TOP, QHYP_BUFF_ALLOC_BASE + QHYP_BUFF_ALLOC_SIZE).
  #
  # QHYP_TARGET picks the stock hypervisor Qhyp follows (a folder under
  # QhypPkg/QhypImage/Target/, as in QhypPkg/QhypPkg.dsc):
  #   Sdm855   SM8150,  stock TZ.XF.5.2-577283
  #   Sdm1000  SC8180X, stock TZ.XF.5.7-00182
  #
  DEFINE ENABLE_HYP              = TRUE
  DEFINE QHYP_ACPI_PIL           = TRUE
  DEFINE QHYP_TARGET             = Sdm855
  DEFINE HYP_OFFSET              = 0x00400000
  DEFINE HYP_SIZE                = 0x00200000
  DEFINE HYP_CARVEOUT_BASE       = 0x85700000
  DEFINE HYP_DEVCFG_OEM_BASE     = 0x85CFD000
  DEFINE HYP_ENTRY_ADDR          = 0x85710000
  DEFINE HYP_IMAGE_BASE          = 0x85711000
!if $(QHYP_TARGET) == Sdm855
  DEFINE HYP_IMAGE_LIMIT         = 0x858BE000
  DEFINE HYP_RUNTIME_END         = 0x85962000
  DEFINE QHYP_SOC_FLAGS          = -DQHYP_SDM855=1
!elseif $(QHYP_TARGET) == Sdm1000
  DEFINE HYP_IMAGE_LIMIT         = 0x858C1000
  DEFINE HYP_RUNTIME_END         = 0x85965000
  DEFINE QHYP_SOC_FLAGS          = -DQHYP_SDM1000=1
!else
  !error "QHYP_TARGET must be Sdm855 or Sdm1000"
!endif
!if $(QHYP_ACPI_PIL) == TRUE
  DEFINE QHYP_SOC_FLAGS          = $(QHYP_SOC_FLAGS) -DQHYP_ACPI_PIL=1
!endif

  # EL1 entry stub that Qhyp returns to: the free page right below the FD,
  # inside the "UEFI FD" memory region.
  DEFINE EL1_STUB_ADDR           = 0x9FC00000

!if $(ENABLE_HYP) == TRUE
  DEFINE SHIM_HYP_CC_FLAGS       = -DENABLE_HYP -DSHIM_HYP_OFFSET=$(HYP_OFFSET)ULL -DSHIM_HYP_CARVEOUT_BASE=$(HYP_CARVEOUT_BASE)ULL -DSHIM_HYP_DEVCFG_OEM_BASE=$(HYP_DEVCFG_OEM_BASE)ULL -DSHIM_HYP_ENTRY_ADDR=$(HYP_ENTRY_ADDR)ULL -DSHIM_HYP_IMAGE_BASE=$(HYP_IMAGE_BASE)ULL -DSHIM_HYP_IMAGE_LIMIT=$(HYP_IMAGE_LIMIT)ULL -DSHIM_HYP_RUNTIME_END=$(HYP_RUNTIME_END)ULL -DSHIM_EL1_STUB_ADDR=$(EL1_STUB_ADDR)ULL
!else
  DEFINE SHIM_HYP_CC_FLAGS       = -UENABLE_HYP
!endif


#
# The SurfaceDuo1 platform (the UEFI FD). It must come after the first
# [Defines]: BaseTools drops a DSC included before it. Its own [Defines]
# then override ours, so the ones below restate them.
#
!include SurfaceDuo1Pkg/SurfaceDuo1.dsc

[Defines]
  PLATFORM_NAME                  = BootShimPkg
  PLATFORM_GUID                  = 1A2B3C4D-5E6F-7081-92A3-B4C5D6E7F809
  FLASH_DEFINITION               = $(SHIM_FDF)

[PcdsFixedAtBuild]
  #
  # Optional BootShim features, all off by default (see Platform.c).
  #
  gBootShimPkgTokenSpaceGuid.PcdBootShimBootMenu|FALSE
  gBootShimPkgTokenSpaceGuid.PcdBootShimDisplayTestImage|FALSE
  gBootShimPkgTokenSpaceGuid.PcdBootShimUfsReinit|FALSE

  # Scratch RAM for BootShim's allocations: the "DXE Heap" memory region,
  # unused until UEFI starts.
  gBootShimPkgTokenSpaceGuid.PcdBootShimScratchBase|0x9AB00000
  gBootShimPkgTokenSpaceGuid.PcdBootShimScratchSize|0x03500000

  # The "Display Reserved" memory region.
  gBootShimPkgTokenSpaceGuid.PcdBootShimFrameBufferBase|0x80600000
  gBootShimPkgTokenSpaceGuid.PcdBootShimFrameBufferSize|0x02400000
  gBootShimPkgTokenSpaceGuid.PcdBootShimFrameBufferWidth|1350
  gBootShimPkgTokenSpaceGuid.PcdBootShimFrameBufferHeight|1800
  gBootShimPkgTokenSpaceGuid.PcdBootShimFrameBufferPixelBpp|32
  gBootShimPkgTokenSpaceGuid.PcdBootShimSecondaryDisplay|FALSE

  # Keep no APPS SMMU stream IDs attached.
  gBootShimPkgTokenSpaceGuid.PcdBootShimSmmuStreamIdsToKeep|{0x0}

[Components]
  #
  # BootShim runs with the MMU off from FD.SHIM: it gets its own instances of
  # the base libraries (BootShimRuntimeLib), which make no unaligned accesses
  # and use no global constructors.
  #
  BootShimPkg/Application/BootShim/BootShim.inf {
    <LibraryClasses>
      DualBootLib|BootShimPkg/Library/DualBootLibSm8150/DualBootLibSm8150.inf
      PlatformReinitLib|BootShimPkg/Library/PlatformReinitLibSm8150/PlatformReinitLibSm8150.inf
      SmmuDetachLib|BootShimPkg/Library/SmmuDetachLib/SmmuDetachLib.inf
      ShimDisplayLib|BootShimPkg/Library/ShimDisplayLibSm8150/ShimDisplayLibSm8150.inf
      ShimUfsLib|BootShimPkg/Library/ShimUfsLibSm8150/ShimUfsLibSm8150.inf
      ShimMenuButtonsLib|BootShimPkg/Library/ShimMenuButtonsLibSm8150/ShimMenuButtonsLibSm8150.inf
      ShimBootMenuLib|BootShimPkg/Library/ShimBootMenuLib/ShimBootMenuLib.inf
      BaseLib|BootShimPkg/Library/BootShimRuntimeLib/BootShimRuntimeLib.inf
      BaseMemoryLib|BootShimPkg/Library/BootShimRuntimeLib/BootShimRuntimeLib.inf
      CacheMaintenanceLib|BootShimPkg/Library/BootShimRuntimeLib/BootShimRuntimeLib.inf
      IoLib|BootShimPkg/Library/BootShimRuntimeLib/BootShimRuntimeLib.inf
      MemoryAllocationLib|BootShimPkg/Library/BootShimRuntimeLib/BootShimRuntimeLib.inf
      PrintLib|BootShimPkg/Library/BootShimRuntimeLib/BootShimRuntimeLib.inf
      TimerLib|BootShimPkg/Library/BootShimRuntimeLib/BootShimRuntimeLib.inf
      DebugLib|MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf
      PcdLib|MdePkg/Library/BasePcdLibNull/BasePcdLibNull.inf
    <BuildOptions>
      *_*_AARCH64_CC_FLAGS = -DSHIM_SIZE=$(SHIM_SIZE)ULL -DSHIM_LOADER_OFFSET=$(LOADER_OFFSET)ULL -DSHIM_LOADER_SIZE=$(LOADER_SIZE)ULL -DSHIM_FD_OFFSET=$(FD_OFFSET)ULL -DSHIM_FD_TARGET_ADDR=$(FD_TARGET_ADDR)ULL -DSHIM_FD_SIZE=$(FD_SIZE)ULL -DSHIM_CONFIG_OFFSET=$(CONFIG_OFFSET)ULL -DSHIM_CONFIG_TARGET_ADDR=$(CONFIG_TARGET_ADDR)ULL -DSHIM_CONFIG_SIZE=$(CONFIG_SIZE)ULL $(SHIM_HYP_CC_FLAGS)
  }

!if $(ENABLE_HYP) == TRUE
  #
  # Qhyp, built as in QhypPkg/QhypPkg.dsc. Pin -march to the standalone
  # default so the platform-wide -march does not change its code.
  #
  # <BuildOptions> in a component's scope do not reach the libraries linked
  # into it: BaseTools only applies them to a module that is itself listed in
  # [Components]. QhypTargetLib is therefore listed too, with the same
  # options, so that it is also built with QHYP_SOC_FLAGS (QhypPkg.dsc gets
  # this from its platform-wide [BuildOptions]).
  #
  QhypPkg/QhypImage/Target/$(QHYP_TARGET)/QhypTargetLib.inf {
    <BuildOptions>
      CLANGPDB:*_*_AARCH64_CC_FLAGS = -march=armv8-a $(QHYP_SOC_FLAGS)
      CLANGPDB:*_*_AARCH64_PP_FLAGS = $(QHYP_SOC_FLAGS)
  }

  QhypPkg/QhypImage/QhypImage.inf {
    <LibraryClasses>
      QhypTargetLib|QhypPkg/QhypImage/Target/$(QHYP_TARGET)/QhypTargetLib.inf
    <BuildOptions>
      CLANGPDB:*_*_AARCH64_CC_FLAGS = -march=armv8-a $(QHYP_SOC_FLAGS)
      CLANGPDB:*_*_AARCH64_PP_FLAGS = $(QHYP_SOC_FLAGS)
  }
!endif
