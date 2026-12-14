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
  # target-specific source file (SoC tables, clocks, SMMU, AC rules, devcfg)
  # and the matching stock hypervisor build:
  #   Sdm1000  SC8180X, stock TZ.XF.5.7-00182
  #   Sdm855   SM8150,  stock TZ.XF.5.2-577283
  #
  DEFINE QHYP_TARGET             = Sdm1000

  #
  # The core sources select the stock build they follow with QHYP_SDM855 /
  # QHYP_SDM1000 (Include/Qhyp/QhypSoc.h).
  #
  !if $(QHYP_TARGET) == Sdm855
    DEFINE QHYP_SOC_FLAGS          = -DQHYP_SDM855=1
  !elseif $(QHYP_TARGET) == Sdm1000
    DEFINE QHYP_SOC_FLAGS          = -DQHYP_SDM1000=1
  !else
    !error "QHYP_TARGET must be Sdm1000 or Sdm855"
  !endif

  DEFINE QHYP_ACPI_PIL           = FALSE
  !if $(QHYP_ACPI_PIL) == TRUE
    DEFINE QHYP_SOC_FLAGS          = $(QHYP_SOC_FLAGS) -DQHYP_ACPI_PIL=1
  !endif

[LibraryClasses.AARCH64]
  QhypTargetLib|QhypPkg/QhypImage/Target/$(QHYP_TARGET)/QhypTargetLib.inf

[Components.AARCH64]
  QhypPkg/QhypImage/QhypImage.inf

[BuildOptions.AARCH64]
  CLANGPDB:*_*_AARCH64_CC_FLAGS = $(QHYP_SOC_FLAGS)
  CLANGPDB:*_*_AARCH64_PP_FLAGS = $(QHYP_SOC_FLAGS)
