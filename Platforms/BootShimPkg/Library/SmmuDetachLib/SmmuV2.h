/** @file
  ARM SMMUv2 registers used by SmmuDetachLib (ARM IHI 0062,
  linux/drivers/iommu/arm/arm-smmu/arm-smmu.h).

  Copyright (c) 2024-2025. Project Aloha Authors. All rights reserved.
  Copyright (c) 2022-2025. DuoWoA Authors.

  SPDX-License-Identifier: MIT
**/

#ifndef SMMU_V2_H_
#define SMMU_V2_H_

//
// Register pages: GR0 is page 0, GR1 page 1, context bank n page NUMPAGE + n.
//
#define SMMU_GR0  0
#define SMMU_GR1  1

//
// GR0 registers.
//
#define SMMU_GR0_ID0                 0x20
#define SMMU_GR0_ID1                 0x24
#define SMMU_GR0_TLBIALLNSNH         0x70
#define SMMU_GR0_STLBGSTATUS         0x74
#define SMMU_GR0_SMR(n)              (0x800 + ((n) << 2))
#define SMMU_GR0_S2CR(n)             (0xC00 + ((n) << 2))

#define SMMU_ID0_NUMSMRG_MASK        0xFF
#define SMMU_ID1_PAGESIZE            BIT31          // 64 KiB register pages
#define SMMU_ID1_NUMPAGENDXB_SHIFT   28
#define SMMU_ID1_NUMPAGENDXB_MASK    0x7
#define SMMU_ID1_NUMCB_MASK          0xFF

#define SMMU_STLBGSTATUS_GSACTIVE    BIT0

#define SMMU_SMR_VALID               BIT31
#define SMMU_SMR_ID_SHIFT            0
#define SMMU_SMR_MASK_SHIFT          16
#define SMMU_SMR_ID_MASK             0xFFFF

#define SMMU_S2CR_CBNDX_SHIFT        0
#define SMMU_S2CR_CBNDX_MASK         0xFF
#define SMMU_S2CR_TYPE_SHIFT         16
#define SMMU_S2CR_TYPE_MASK          0x3
#define SMMU_S2CR_TYPE_FAULT         2

//
// GR1 registers.
//
#define SMMU_GR1_CBAR(n)             ((n) << 2)

#define SMMU_CBAR_VMID_SHIFT         0
#define SMMU_CBAR_VMID_MASK          0xFF
#define SMMU_CBAR_TYPE_SHIFT         16
#define SMMU_CBAR_TYPE_MASK          0x3
#define SMMU_CBAR_TYPE_S2_TRANS            0
#define SMMU_CBAR_TYPE_S1_TRANS_S2_BYPASS  1
#define SMMU_CBAR_TYPE_S1_TRANS_S2_FAULT   2
#define SMMU_CBAR_VMID_FREE          0xFF

//
// Context bank registers.
//
#define SMMU_CB_SCTLR                0x00
#define SMMU_CB_TTBR0                0x20
#define SMMU_CB_TTBR1                0x28
#define SMMU_CB_TCR                  0x30
#define SMMU_CB_FSR                  0x58

#define SMMU_CB_SCTLR_M              BIT0           // translation enable

//
// Most context banks tracked as used by kept streams.
//
#define SMMU_MAX_KEPT_CONTEXT_BANKS  16

typedef struct {
  UINTN   Base;
  UINTN   PageShift;
  UINT32  NumPage;
  UINT32  NumContextBanks;
} SMMU_V2;

#endif // SMMU_V2_H_
