## @file
#  Standalone build of the Qhyp EL2 image.
#
#  build -p QhypPkg/QhypPkg.dsc -a AARCH64 -t CLANGPDB -b RELEASE
#
#  SPDX-License-Identifier: BSD-2-Clause-Patent
##

[Defines]
  PLATFORM_NAME                  = QhypPkg
  PLATFORM_GUID                  = 0c1f6a3e-4b8e-4f7a-9d2c-5e8b7a6d3f10
  PLATFORM_VERSION               = 0.1
  DSC_SPECIFICATION              = 0x00010005
  OUTPUT_DIRECTORY               = Build/QhypPkg
  SUPPORTED_ARCHITECTURES        = AARCH64
  BUILD_TARGETS                  = DEBUG|RELEASE|NOOPT
  SKUID_IDENTIFIER               = DEFAULT

  #
  # Chipset implementation backing the hypervisor: the name of a folder under
  # QhypImage/Target/. Change this single define to switch every
  # target-specific source file (SoC tables, clocks, SMMU, AC rules, devcfg).
  #
  DEFINE QHYP_TARGET             = Sdm1000

  #
  # Stock SC8180X hyp only has in-image SoC properties for soc_number 0x6006.
  # On other silicon (SM8150 is 0x6003) no table matches and every SoC DAL
  # property lookup fails, exactly as with the stock image. Set this to TRUE
  # to also select the SDM1000 SoC properties on SM8150 (a non-stock change).
  #
  DEFINE QHYP_ACCEPT_SM8150_SOC  = FALSE

[LibraryClasses.AARCH64]
  QhypTargetLib|QhypPkg/QhypImage/Target/$(QHYP_TARGET)/QhypTargetLib.inf

[Components.AARCH64]
  QhypPkg/QhypImage/QhypImage.inf

!if $(QHYP_ACCEPT_SM8150_SOC) == TRUE
[BuildOptions.AARCH64]
  CLANGPDB:*_*_AARCH64_CC_FLAGS = -DQHYP_ACCEPT_SM8150_SOC=1
!endif
