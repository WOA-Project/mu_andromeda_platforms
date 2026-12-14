## @file
#  Surface Duo (SM8150) firmware image with the UefiPlatEpsilonNoSb.cfg boot configuration
#  (BootShim.8150.nosb.fdf). Everything else is in BootShim.8150.dsc.inc.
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
  DEFINE SHIM_FDF                = BootShimPkg/BootShim.8150.nosb.fdf

!include BootShimPkg/BootShim.8150.dsc.inc
