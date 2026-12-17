#!/bin/bash
set -e

# Andromeda855 BootShim FD (FD.SM8150_SHIM: BootShim + UEFI FD + boot configuration + Qhyp)
#
# BootShimPkg/BootShim.8150[.nosb].dsc builds the SurfaceDuo1 UEFI FD and wraps it
# in FD.SM8150_SHIM, an arm64 Linux Image that both the fast boot image and the
# dual boot loader start.
export BOARD=SurfaceDuo1
mkdir -p ./ImageResources/Epsilon

python3 ./Platforms/AndromedaPkg/PlatformBuild.py TARGET=RELEASE ACTIVE_PLATFORM=BootShimPkg/BootShim.8150.dsc
mv ./Build/SurfaceDuo1Pkg/RELEASE_CLANGPDB/FV/SM8150_SHIM.fd ./ImageResources/Epsilon/SM8150_SHIM.fd

# Secure Boot disabled: same build, different boot configuration
python3 ./Platforms/AndromedaPkg/PlatformBuild.py TARGET=RELEASE ACTIVE_PLATFORM=BootShimPkg/BootShim.8150.nosb.dsc
mv ./Build/SurfaceDuo1Pkg/RELEASE_CLANGPDB/FV/SM8150_SHIM.fd ./ImageResources/Epsilon/SM8150_SHIM_NoSb.fd
