/** @file
  Interfaces shared between the Secure Launch setup source files.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QC_SECURE_LAUNCH_INTERNAL_H_
#define QC_SECURE_LAUNCH_INTERNAL_H_

#include <Uefi.h>
#include <Base.h>
#include <IndustryStandard/Acpi.h>

VOID
QcSlProgramGpuPrr (
  VOID
  );

VOID
QcSlPrepareDisplaySmmuForHandoff (
  VOID
  );

VOID
QcSlSecureMor (
  VOID
  );

VOID
QcSlMorSetSdamFlag (
  VOID
  );

#endif
