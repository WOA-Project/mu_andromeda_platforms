/** @file
  SmmuDetachLib: detach every stream from an ARM SMMUv2 left configured by
  the previous boot stages, so the next stage starts from a clean SMMU.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef SMMU_DETACH_LIB_H_
#define SMMU_DETACH_LIB_H_

#include <Base.h>

/**
  Detach all streams from an ARM SMMUv2, except the ones to keep:

  - every valid stream mapping (SMR) not matching a stream ID to keep is
    invalidated, its S2CR set to fault;
  - the TLBs are invalidated;
  - every context bank not used by a kept stream is disabled, cleared and
    left free (stage 1 translation, stage 2 bypass).

  @param[in] SmmuBase         SMMU register base.
  @param[in] StreamIdsToKeep  Stream IDs whose mappings and context banks
                              stay as they are (e.g. the display's),
                              little-endian; need not be 16-bit aligned.
                              May be NULL if StreamIdsToKeepCount is 0.
  @param[in] StreamIdsToKeepCount  Number of entries in StreamIdsToKeep.
**/
VOID
EFIAPI
SmmuDetach (
  IN UINTN         SmmuBase,
  IN CONST UINT16  *StreamIdsToKeep,
  IN UINTN         StreamIdsToKeepCount
  );

#endif // SMMU_DETACH_LIB_H_
