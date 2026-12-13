## @file
#  Surface Duo 2 (SM8350) firmware image: BootShim + UEFI FD + boot
#  configuration, in FD.SM8350_SHIM (BootShim.8350.nosb.fdf).
#
#  The SM8350 boot loader enters BootShim at EL1 and there is no hypervisor
#  to install: BootShim copies the FD and the configuration and enters the
#  UEFI FD at EL1.
#
#  SPDX-License-Identifier: BSD-2-Clause-Patent
##

[Defines]
  PLATFORM_NAME                  = BootShimPkg
  PLATFORM_GUID                  = 1A2B3C4D-5E6F-7081-92A3-B4C5D6E7F809
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x0001001A
  OUTPUT_DIRECTORY               = Build/SurfaceDuo2Pkg
  SUPPORTED_ARCHITECTURES        = AARCH64
  BUILD_TARGETS                  = DEBUG|RELEASE|NOOPT
  SKUID_IDENTIFIER               = DEFAULT
  FLASH_DEFINITION               = BootShimPkg/BootShim.8350.nosb.fdf

  #
  # Offsets are inside FD.SM8350_SHIM and must match BootShim.8350.nosb.fdf.
  #
  # Size of FD.SM8350_SHIM (Size in the FDF). A multiple of 2 MiB, so that a
  # kernel appended for dual boot lands at a valid arm64 Image base.
  DEFINE SHIM_SIZE               = 0x00400000

  # BootShim itself (BootShim.dll, run in place, 4 KiB aligned).
  DEFINE LOADER_OFFSET           = 0x00001000

  # UEFI FD: run-time address and size are those of FD.SM8350_EFI in
  # SurfaceDuo2Pkg/SurfaceDuo2.fdf (the SEC core is linked for that base).
  # It sits in the "UEFI FD" memory region (0x9FC41000..0x9FF00000, see
  # Sm8350 AndromedaMemoryMapLib), one page above its start.
  DEFINE FD_OFFSET               = 0x00010000
  DEFINE FD_TARGET_ADDR          = 0x9FC42000
  DEFINE FD_SIZE                 = 0x002AE000

  # Boot configuration, copied right after the FD (0x9FEF0000..0x9FF00000,
  # the end of the "UEFI FD" memory region). At most 0xFFFF bytes.
  DEFINE CONFIG_OFFSET           = 0x002BE000
  DEFINE CONFIG_TARGET_ADDR      = 0x9FEF0000
  DEFINE CONFIG_SIZE             = 0x00010000

  # Dual boot: when DualBootLib selects the secondary OS (IsSecondaryBoot;
  # DualBootLibSm8350 reads the dual-boot GPIO), BootShim boots the arm64 Linux
  # Image appended to FD.SM8350_SHIM (cat FD Image), if any, with the boot
  # loader's x0-x3, instead of UEFI. FALSE: DualBootLibNull, always UEFI.
!ifndef ENABLE_DUALBOOT
  DEFINE ENABLE_DUALBOOT         = TRUE
!endif

#
# The SurfaceDuo2 platform (the UEFI FD). It must come after the first
# [Defines]: BaseTools drops a DSC included before it. Its own [Defines]
# then override ours, so the ones below restate them.
#
!include SurfaceDuo2Pkg/SurfaceDuo2.dsc

[Defines]
  PLATFORM_NAME                  = BootShimPkg
  PLATFORM_GUID                  = 1A2B3C4D-5E6F-7081-92A3-B4C5D6E7F809
  FLASH_DEFINITION               = BootShimPkg/BootShim.8350.nosb.fdf

[Components]
  #
  # No ENABLE_HYP: BootShim enters the UEFI FD directly at the current EL.
  #
  BootShimPkg/Application/BootShim/BootShim.inf {
    <LibraryClasses>
!if $(ENABLE_DUALBOOT) == TRUE
      DualBootLib|BootShimPkg/Library/DualBootLibSm8350/DualBootLibSm8350.inf
!else
      DualBootLib|BootShimPkg/Library/DualBootLibNull/DualBootLibNull.inf
!endif
    <BuildOptions>
      *_*_AARCH64_CC_FLAGS = -DSHIM_SIZE=$(SHIM_SIZE)ULL -DSHIM_LOADER_OFFSET=$(LOADER_OFFSET)ULL -DSHIM_FD_OFFSET=$(FD_OFFSET)ULL -DSHIM_FD_TARGET_ADDR=$(FD_TARGET_ADDR)ULL -DSHIM_FD_SIZE=$(FD_SIZE)ULL -DSHIM_CONFIG_OFFSET=$(CONFIG_OFFSET)ULL -DSHIM_CONFIG_TARGET_ADDR=$(CONFIG_TARGET_ADDR)ULL -DSHIM_CONFIG_SIZE=$(CONFIG_SIZE)ULL
  }
