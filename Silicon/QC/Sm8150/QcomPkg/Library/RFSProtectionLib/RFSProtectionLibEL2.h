/** @file

  Copyright (c) 2022-2024 DuoWoA authors

  SPDX-License-Identifier: MIT

**/
#ifndef RFS_PROTECTION_LIB_EL2_H_
#define RFS_PROTECTION_LIB_EL2_H_

#include <Uefi.h>

EFI_STATUS
RFSSetStage2ReadWriteEL2 (
  IN UINT64  efsBaseAddr,
  IN UINT64  efsBaseSize
  );

#endif
