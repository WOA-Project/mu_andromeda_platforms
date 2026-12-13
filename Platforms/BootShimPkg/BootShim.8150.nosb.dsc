## @file
#  Surface Duo (SM8150) firmware image: BootShim + UEFI FD + boot
#  configuration + Qhyp hypervisor, in FD.SM8150_SHIM (BootShim.8150.fdf).
#
#  SPDX-License-Identifier: BSD-2-Clause-Patent
##

[Defines]
  PLATFORM_NAME                  = BootShimPkg
  PLATFORM_GUID                  = 1A2B3C4D-5E6F-7081-92A3-B4C5D6E7F809
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x0001001A
  OUTPUT_DIRECTORY               = Build/SurfaceDuo1Pkg
  SUPPORTED_ARCHITECTURES        = AARCH64
  BUILD_TARGETS                  = DEBUG|RELEASE|NOOPT
  SKUID_IDENTIFIER               = DEFAULT
  FLASH_DEFINITION               = BootShimPkg/BootShim.8150.nosb.fdf

  #
  # Offsets are inside FD.SM8150_SHIM and must match BootShim.8150.fdf.
  #
  # Size of FD.SM8150_SHIM (Size in the FDF). A multiple of 2 MiB, so that a
  # kernel appended for dual boot lands at a valid arm64 Image base.
  DEFINE SHIM_SIZE               = 0x00600000

  # BootShim itself (BootShim.dll, run in place, 4 KiB aligned).
  DEFINE LOADER_OFFSET           = 0x00001000

  # UEFI FD: run-time address and size are those of FD.SM8150_EFI in
  # SurfaceDuo1Pkg/SurfaceDuo1.fdf (the SEC core is linked for that base).
  DEFINE FD_OFFSET               = 0x00010000
  DEFINE FD_TARGET_ADDR          = 0x9FC01000
  DEFINE FD_SIZE                 = 0x002EF000

  # Boot configuration, copied right after the FD (0x9FEF0000..0x9FF00000,
  # the end of the "UEFI FD" memory region). At most 0xFFFF bytes.
  DEFINE CONFIG_OFFSET           = 0x002FF000
  DEFINE CONFIG_TARGET_ADDR      = 0x9FEF0000
  DEFINE CONFIG_SIZE             = 0x00010000

  # Qhyp: QhypImage.dll and its fixed layout. Must match
  # QhypPkg/Include/Qhyp/QhypLayout.h (QHYP_ENTRY_ADDR, QHYP_IMAGE_BASE,
  # QHYP_STACK_TOP, QHYP_BUFF_ALLOC_BASE + QHYP_BUFF_ALLOC_SIZE).
  DEFINE ENABLE_HYP              = TRUE
  DEFINE HYP_OFFSET              = 0x00310000
  DEFINE HYP_SIZE                = 0x00200000
  DEFINE HYP_ENTRY_ADDR          = 0x85710000
  DEFINE HYP_IMAGE_BASE          = 0x85711000
  DEFINE HYP_IMAGE_LIMIT         = 0x858C1000
  DEFINE HYP_RUNTIME_END         = 0x85965000

  # EL1 entry stub that Qhyp returns to: the free page right below the FD,
  # inside the "UEFI FD" memory region.
  DEFINE EL1_STUB_ADDR           = 0x9FC00000

!if $(ENABLE_HYP) == TRUE
  DEFINE SHIM_HYP_CC_FLAGS       = -DENABLE_HYP -DSHIM_HYP_OFFSET=$(HYP_OFFSET)ULL -DSHIM_HYP_ENTRY_ADDR=$(HYP_ENTRY_ADDR)ULL -DSHIM_HYP_IMAGE_BASE=$(HYP_IMAGE_BASE)ULL -DSHIM_HYP_IMAGE_LIMIT=$(HYP_IMAGE_LIMIT)ULL -DSHIM_HYP_RUNTIME_END=$(HYP_RUNTIME_END)ULL -DSHIM_EL1_STUB_ADDR=$(EL1_STUB_ADDR)ULL
!else
  DEFINE SHIM_HYP_CC_FLAGS       = -UENABLE_HYP
!endif

  # Dual boot: when DualBootLib selects the secondary OS (IsSecondaryBoot;
  # DualBootLibSm8150 reads the dual-boot GPIO), BootShim boots the arm64 Linux
  # Image appended to FD.SM8150_SHIM (cat FD Image), if any, with the boot
  # loader's x0-x3, instead of UEFI. FALSE: DualBootLibNull, always UEFI.
!ifndef ENABLE_DUALBOOT
  DEFINE ENABLE_DUALBOOT         = TRUE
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
  FLASH_DEFINITION               = BootShimPkg/BootShim.8150.nosb.fdf

[Components]
  BootShimPkg/Application/BootShim/BootShim.inf {
    <LibraryClasses>
!if $(ENABLE_DUALBOOT) == TRUE
      DualBootLib|BootShimPkg/Library/DualBootLibSm8150/DualBootLibSm8150.inf
!else
      DualBootLib|BootShimPkg/Library/DualBootLibNull/DualBootLibNull.inf
!endif
    <BuildOptions>
      *_*_AARCH64_CC_FLAGS = -DSHIM_SIZE=$(SHIM_SIZE)ULL -DSHIM_LOADER_OFFSET=$(LOADER_OFFSET)ULL -DSHIM_FD_OFFSET=$(FD_OFFSET)ULL -DSHIM_FD_TARGET_ADDR=$(FD_TARGET_ADDR)ULL -DSHIM_FD_SIZE=$(FD_SIZE)ULL -DSHIM_CONFIG_OFFSET=$(CONFIG_OFFSET)ULL -DSHIM_CONFIG_TARGET_ADDR=$(CONFIG_TARGET_ADDR)ULL -DSHIM_CONFIG_SIZE=$(CONFIG_SIZE)ULL $(SHIM_HYP_CC_FLAGS)
  }

!if $(ENABLE_HYP) == TRUE
  #
  # Qhyp, built as in QhypPkg/QhypPkg.dsc. Pin -march to the standalone
  # default so the platform-wide -march does not change its code.
  #
  QhypPkg/QhypImage/QhypImage.inf {
    <LibraryClasses>
      QhypTargetLib|QhypPkg/QhypImage/Target/Sdm1000/QhypTargetLib.inf
    <BuildOptions>
      CLANGPDB:*_*_AARCH64_CC_FLAGS = -march=armv8-a
  }
!endif
