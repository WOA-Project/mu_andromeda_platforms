#!/bin/bash
set -e

# Android kernel (unmodified arm64 Image) appended to the BootShim FD
KERNEL=${DUALBOOT_KERNEL:-./ImageResources/Zeta/kernel}

# Andromeda888 UEFI as Boot (Dual Boot): the BootShim FD (build_fd_zeta.sh)
# with the Android kernel appended. BootShim boots the kernel when the
# dual-boot GPIO is set, UEFI otherwise.
cat ./ImageResources/Zeta/SM8350_SHIM.fd "$KERNEL" > ./ImageResources/Zeta/boot.payload.bin
python3 ./ImageResources/mkbootimg.py \
  --kernel ./ImageResources/Zeta/boot.payload.bin \
  --ramdisk ./ImageResources/Zeta/ramdisk \
  -o ./ImageResources/Zeta/boot.img \
  --pagesize 4096 \
  --header_version 3 \
  --cmdline "" \
  --base 0x0 \
  --os_version 11.0.0 \
  --os_patch_level 2024-10-01

# Andromeda888 UEFI as Boot (Dual Boot) (SecureBoot Disabled)
cat ./ImageResources/Zeta/SM8350_SHIM_NoSb.fd "$KERNEL" > ./ImageResources/Zeta/boot_nosb.payload.bin
python3 ./ImageResources/mkbootimg.py \
  --kernel ./ImageResources/Zeta/boot_nosb.payload.bin \
  --ramdisk ./ImageResources/Zeta/ramdisk \
  -o ./ImageResources/Zeta/boot_nosb.img \
  --pagesize 4096 \
  --header_version 3 \
  --cmdline "" \
  --base 0x0 \
  --os_version 11.0.0 \
  --os_patch_level 2024-10-01