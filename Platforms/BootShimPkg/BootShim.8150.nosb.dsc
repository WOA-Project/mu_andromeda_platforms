
!include SurfaceDuo1Pkg/SurfaceDuo1.dsc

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

  DEFINE FD_OFFSET               = 0x00010000
  DEFINE FD_TARGET_ADDR          = 0x9FC00000
  DEFINE FD_SIZE                 = 0x002FF000

  DEFINE CONFIG_OFFSET           = 0x0030F000
  DEFINE CONFIG_TARGET_ADDR      = 0x9FEFF000
  DEFINE CONFIG_SIZE             = 0x00001000

  DEFINE HYP_OFFSET              = 0x00310000
  DEFINE HYP_TARGET_ADDR         = 0x85700000
  DEFINE HYP_SIZE                = 0x00600000

[LibraryClasses]
  BaseLib|MdePkg/Library/BaseLib/BaseLib.inf
  BaseMemoryLib|MdePkg/Library/BaseMemoryLib/BaseMemoryLib.inf
  DebugLib|MdePkg/Library/BaseDebugLibNull/BaseDebugLibNull.inf
  IoLib|MdePkg/Library/BaseIoLibIntrinsic/BaseIoLibIntrinsic.inf
  PcdLib|MdePkg/Library/BasePcdLibNull/BasePcdLibNull.inf
  PrintLib|MdePkg/Library/BasePrintLib/BasePrintLib.inf
  RegisterFilterLib|MdePkg/Library/RegisterFilterLibNull/RegisterFilterLibNull.inf

[Components]
  BootShimPkg/Application/BootShim/BootShim.inf

[BuildOptions]
  *_*_AARCH64_CC_FLAGS = -DSHIM_FD_OFFSET=$(FD_OFFSET)ULL \
                             -DSHIM_FD_TARGET_ADDR=$(FD_TARGET_ADDR)ULL \
                             -DSHIM_FD_SIZE=$(FD_SIZE)ULL

  *_*_AARCH64_CC_FLAGS = -DSHIM_CONFIG_OFFSET=$(CONFIG_OFFSET)ULL \
                             -DSHIM_CONFIG_TARGET_ADDR=$(CONFIG_TARGET_ADDR)ULL \
                             -DSHIM_CONFIG_SIZE=$(CONFIG_SIZE)ULL

  *_*_AARCH64_CC_FLAGS = -DENABLE_HYP \
                             -DSHIM_HYP_OFFSET=$(HYP_OFFSET)ULL \
                             -DSHIM_HYP_TARGET_ADDR=$(HYP_TARGET_ADDR)ULL \
                             -DSHIM_HYP_SIZE=$(HYP_SIZE)ULL