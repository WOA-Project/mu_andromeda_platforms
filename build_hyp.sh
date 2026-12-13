#!/bin/bash
R=/mnt/c/Users/Gus/Documents/Github/mu_andromeda_platforms
source ~/mu_venv/bin/activate
export WORKSPACE=$R
export PACKAGES_PATH=$R/MU_BASECORE:$R/Silicon/QC/Sm8150
export EDK_TOOLS_PATH=$R/MU_BASECORE/BaseTools
export CONF_PATH=$R/Conf
export CLANG_BIN=/usr/bin/
BT=$(find $R/MU_BASECORE/BaseTools/Bin/Mu-Basetools_extdep -maxdepth 2 -type d -name "Linux-x86" | head -1)
export PATH=$BT:$R/MU_BASECORE/BaseTools/BinWrappers/PosixLike:$PATH
export PYTHONPATH=$R/MU_BASECORE/BaseTools/Source/Python
cd $R
python3 $R/MU_BASECORE/BaseTools/Source/Python/build/build.py -p QhypPkg/QhypPkg.dsc -a AARCH64 -t CLANGPDB -b RELEASE -n 8 2>&1
