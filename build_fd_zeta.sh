#!/bin/bash
set -e

# Andromeda888 BootShim FD (FD.SM8350_SHIM: BootShim + UEFI FD + boot configuration)
#
# BootShimPkg/BootShim.8350[.nosb].dsc builds the SurfaceDuo2 UEFI FD and wraps it
# in FD.SM8350_SHIM, an arm64 Linux Image that both the fast boot image and the
# dual boot loader start.
export BOARD=SurfaceDuo2
mkdir -p ./ImageResources/Zeta

python3 ./Platforms/AndromedaPkg/PlatformBuild.py TARGET=RELEASE ACTIVE_PLATFORM=BootShimPkg/BootShim.8350.dsc
mv ./Build/SurfaceDuo2Pkg/RELEASE_CLANGPDB/FV/SM8350_SHIM.fd ./ImageResources/Zeta/SM8350_SHIM.fd

# Secure Boot disabled: same build, different boot configuration
python3 ./Platforms/AndromedaPkg/PlatformBuild.py TARGET=RELEASE ACTIVE_PLATFORM=BootShimPkg/BootShim.8350.nosb.dsc
mv ./Build/SurfaceDuo2Pkg/RELEASE_CLANGPDB/FV/SM8350_SHIM.fd ./ImageResources/Zeta/SM8350_SHIM_NoSb.fd
