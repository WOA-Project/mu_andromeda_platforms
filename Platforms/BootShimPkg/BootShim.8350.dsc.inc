## @file
#  Surface Duo 2 (SM8350) firmware image: BootShim + UEFI FD + boot
#  configuration, in FD.SM8350_SHIM.
#
#  The SM8350 boot loader enters BootShim at EL1 and there is no hypervisor
#  to install: BootShim copies the FD and the configuration and enters the
#  UEFI FD at EL1.
#
#  Included by BootShim.8350[.nosb].dsc, which set SHIM_FDF (the FDF with
#  their boot configuration) in their [Defines].
#
#  SPDX-License-Identifier: BSD-2-Clause-Patent
##

  #
  # Offsets are inside FD.SM8350_SHIM and must match $(SHIM_FDF).
  #
  # Size of FD.SM8350_SHIM (Size in the FDF). A multiple of 2 MiB, so that a
  # kernel appended for dual boot lands at a valid arm64 Image base.
  DEFINE SHIM_SIZE               = 0x00400000

  # BootShim itself (BootShim.dll, run in place, 4 KiB aligned). Its
  # SizeOfImage (.bss included) must fit in LOADER_SIZE.
  DEFINE LOADER_OFFSET           = 0x00001000
  DEFINE LOADER_SIZE             = 0x000FF000

  # UEFI FD: run-time address and size are those of FD.SM8350_EFI in
  # SurfaceDuo2Pkg/SurfaceDuo2.fdf (the SEC core is linked for that base).
  # It sits in the "UEFI FD" memory region (0x9FC41000..0x9FF00000, see
  # Sm8350 AndromedaMemoryMapLib), one page above its start.
  DEFINE FD_OFFSET               = 0x00100000
  DEFINE FD_TARGET_ADDR          = 0x9FC42000
  DEFINE FD_SIZE                 = 0x002AE000

  # Boot configuration, copied right after the FD (0x9FEF0000..0x9FF00000,
  # the end of the "UEFI FD" memory region). At most 0xFFFF bytes.
  DEFINE CONFIG_OFFSET           = 0x003AE000
  DEFINE CONFIG_TARGET_ADDR      = 0x9FEF0000
  DEFINE CONFIG_SIZE             = 0x00010000


#
# The SurfaceDuo2 platform (the UEFI FD). It must come after the first
# [Defines]: BaseTools drops a DSC included before it. Its own [Defines]
# then override ours, so the ones below restate them.
#
!include SurfaceDuo2Pkg/SurfaceDuo2.dsc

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
  gBootShimPkgTokenSpaceGuid.PcdBootShimScratchBase|0x9BE00000
  gBootShimPkgTokenSpaceGuid.PcdBootShimScratchSize|0x03600000

  # The "Display Reserved" memory region.
  gBootShimPkgTokenSpaceGuid.PcdBootShimFrameBufferBase|0xE1000000
  gBootShimPkgTokenSpaceGuid.PcdBootShimFrameBufferSize|0x02400000
  gBootShimPkgTokenSpaceGuid.PcdBootShimFrameBufferWidth|1344
  gBootShimPkgTokenSpaceGuid.PcdBootShimFrameBufferHeight|1892
  gBootShimPkgTokenSpaceGuid.PcdBootShimFrameBufferPixelBpp|32

  # Keep the MDP stream IDs attached (UINT16 0x0820, 0x0821, 0x0C21).
  gBootShimPkgTokenSpaceGuid.PcdBootShimSmmuStreamIdsToKeep|{0x20, 0x08,    0x21, 0x08,    0x21, 0x0C}

  gBootShimPkgTokenSpaceGuid.PcdBootShimGicRedistributorsBase|0x17A60000

[Components]
  #
  # No ENABLE_HYP: BootShim enters the UEFI FD directly at the current EL.
  #
  # BootShim runs with the MMU off from FD.SHIM: it gets its own instances of
  # the base libraries (BootShimRuntimeLib), which make no unaligned accesses
  # and use no global constructors.
  #
  BootShimPkg/Application/BootShim/BootShim.inf {
    <LibraryClasses>
      DualBootLib|BootShimPkg/Library/DualBootLibSm8350/DualBootLibSm8350.inf
      PlatformReinitLib|BootShimPkg/Library/PlatformReinitLibSm8350/PlatformReinitLibSm8350.inf
      SmmuDetachLib|BootShimPkg/Library/SmmuDetachLib/SmmuDetachLib.inf
      ShimDisplayLib|BootShimPkg/Library/ShimDisplayLibSm8350/ShimDisplayLibSm8350.inf
      ShimUfsLib|BootShimPkg/Library/ShimUfsLibSm8350/ShimUfsLibSm8350.inf
      ShimMenuButtonsLib|BootShimPkg/Library/ShimMenuButtonsLibSm8350/ShimMenuButtonsLibSm8350.inf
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
      *_*_AARCH64_CC_FLAGS = -DSHIM_SIZE=$(SHIM_SIZE)ULL -DSHIM_LOADER_OFFSET=$(LOADER_OFFSET)ULL -DSHIM_LOADER_SIZE=$(LOADER_SIZE)ULL -DSHIM_FD_OFFSET=$(FD_OFFSET)ULL -DSHIM_FD_TARGET_ADDR=$(FD_TARGET_ADDR)ULL -DSHIM_FD_SIZE=$(FD_SIZE)ULL -DSHIM_CONFIG_OFFSET=$(CONFIG_OFFSET)ULL -DSHIM_CONFIG_TARGET_ADDR=$(CONFIG_TARGET_ADDR)ULL -DSHIM_CONFIG_SIZE=$(CONFIG_SIZE)ULL
  }

