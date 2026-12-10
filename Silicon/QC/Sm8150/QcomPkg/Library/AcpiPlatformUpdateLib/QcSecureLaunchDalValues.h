/** @file
  DAL hypervisor property values for the Surface Duo 1 (SM8150) QHEE-equivalent
  Secure Launch setup.

  Values were decoded from the on-device devcfg_b partition (64 KB ELF image)
  and are hardcoded per platform. The values are byte-verified against devcfg_b
  and match devcfg_a. The GPU PRR write order is verified against the hyp.elf
  SMMU_Program_GPU_PRR disassembly. The register and base meanings are not
  verified against hardware.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QC_SECURE_LAUNCH_DAL_VALUES_H_
#define QC_SECURE_LAUNCH_DAL_VALUES_H_

// Constant ranges passed to hyp ACMapMemoryRangeExt. Sources are hyp.elf constant
// sites; VM masks are bit-per-VMID. Read and write masks come from the caller's
// A-list flags: bit 0x4 is read and bit 0x2 is write (ACConvertVmlistToReadMask and
// ACConvertVmlistToWriteMask). Flags 6 are read+write, and flags 4 are read-only.

// DIAG region (hyp 0x857121a0). Base is the link-time pointer at hyp 0x857609e8
// (value 0x858df000). Size is the constant 0x2000. A-list: VMID 3 flags 4 (read),
// VMID 4 flags 6 (read+write).
#define QC_SL_HYP_DIAG_REGION_BASE              0x858DF000ULL
#define QC_SL_HYP_DIAG_REGION_SIZE              0x00002000ULL
#define QC_SL_HYP_DIAG_VM_MASK                  0x18ULL
#define QC_SL_HYP_DIAG_READ_MASK                0x18ULL
#define QC_SL_HYP_DIAG_WRITE_MASK               0x10ULL

// ACSubsys table 1 (hyp 0x85772328, count 4 at 0x85772408). Every record has
// flags 6 (read+write) for both VMIDs.
#define QC_SL_HYP_ACSUBSYS_S0_BASE              0x862C0000ULL
#define QC_SL_HYP_ACSUBSYS_S0_SIZE              0x00001000ULL
#define QC_SL_HYP_ACSUBSYS_S0_MASK              0x00208000ULL   // VMIDs 0x15, 0x0F
#define QC_SL_HYP_ACSUBSYS_S1_BASE              0x862C1000ULL
#define QC_SL_HYP_ACSUBSYS_S1_SIZE              0x00001000ULL
#define QC_SL_HYP_ACSUBSYS_S1_MASK              0x00600000ULL   // VMIDs 0x15, 0x16
#define QC_SL_HYP_ACSUBSYS_S2_BASE              0x862C2000ULL
#define QC_SL_HYP_ACSUBSYS_S2_SIZE              0x00001000ULL
#define QC_SL_HYP_ACSUBSYS_S2_MASK              0x01200000ULL   // VMIDs 0x15, 0x18
#define QC_SL_HYP_ACSUBSYS_S3_BASE              0x862DC000ULL
#define QC_SL_HYP_ACSUBSYS_S3_SIZE              0x00001000ULL
#define QC_SL_HYP_ACSUBSYS_S3_MASK              0x40000200000ULL // VMIDs 0x15, 0x2A

// ACSubsys table 2 (hyp 0x85772430, count 3 at 0x857724D8, used by
// ACMapIPADataBuffersForModem). The three ranges are contiguous. VMID 0x1C has
// flags 4 (read-only) in R0. R1 and R2 are read+write for all their VMIDs.
#define QC_SL_HYP_IPA_R0_BASE                   0xA0000000ULL
#define QC_SL_HYP_IPA_R0_SIZE                   0x01000000ULL
#define QC_SL_HYP_IPA_R0_VM_MASK                0x80010008000ULL // VMIDs 0x1C, 0x0F, 0x2B
#define QC_SL_HYP_IPA_R0_READ_MASK              0x80010008000ULL
#define QC_SL_HYP_IPA_R0_WRITE_MASK             0x80000008000ULL // VMIDs 0x0F, 0x2B
#define QC_SL_HYP_IPA_R1_BASE                   0xA1000000ULL
#define QC_SL_HYP_IPA_R1_SIZE                   0x02C00000ULL
#define QC_SL_HYP_IPA_R1_MASK                   0x80010008000ULL // VMIDs 0x1C, 0x0F, 0x2B
#define QC_SL_HYP_IPA_R2_BASE                   0xA3C00000ULL
#define QC_SL_HYP_IPA_R2_SIZE                   0x01000000ULL
#define QC_SL_HYP_IPA_R2_MASK                   0x10000008ULL   // VMIDs 0x1C, 0x03

// AOP static range (hyp 0x8573ac08, aop_accesscontrol_init). The base and size are
// constants. A-list: nine VMIDs, all flags 4 (read-only), so write is zero.
#define QC_SL_HYP_AOP_BASE                      0x85F20000ULL
#define QC_SL_HYP_AOP_SIZE                      0x00020000ULL
#define QC_SL_HYP_AOP_VM_MASK                   0x4440806EULL   // VMIDs 1,F,2,5,3,6,1A,1E,16
#define QC_SL_HYP_AOP_READ_MASK                 0x4440806EULL
#define QC_SL_HYP_AOP_WRITE_MASK                0x0ULL

// RUNTIME RANGES. Base and size come from the Windows driver INFs under
// components\Devices\Epsilon: surfaceduo_pilext.inf (MemoryAddress, and MemoryReservation for
// VENUS/IPA/SPSS/WCNSS/ADSP/CDSP/SLPI) and surfaceduo_subextmpss.inf (MODEM). Only the PIL
// video masks are fixed (see below). The other VM and rw masks stay 0 because the caller
// evidence does not fix them, and a zero VM mask writes no RD record.
// PIL video (VENUS), hyp 0x8571fe08 and 0x8571fe54.
#define QC_SL_PIL_VIDEO_BASE                    0x96E00000ULL
#define QC_SL_PIL_VIDEO_SIZE                    0x00500000ULL
#define QC_SL_PIL_VIDEO_VM_MASK                 0x00004010ULL
#define QC_SL_PIL_VIDEO_READ_MASK               0x00004010ULL
#define QC_SL_PIL_VIDEO_WRITE_MASK              0x00004010ULL
// PIL input list, hyp 0x85726600: one entry per non-video subsystem image. Base and size
// come from the INFs. Pairing each subsystem with its own record in hyp's loop is not
// confirmed statically.
#define QC_SL_PIL_INPUT_ADSP_BASE               0x8BE00000ULL
#define QC_SL_PIL_INPUT_ADSP_SIZE               0x01A00000ULL
#define QC_SL_PIL_INPUT_CDSP_BASE               0x98900000ULL
#define QC_SL_PIL_INPUT_CDSP_SIZE               0x01400000ULL
#define QC_SL_PIL_INPUT_IPA_BASE                0x98700000ULL
#define QC_SL_PIL_INPUT_IPA_SIZE                0x00100000ULL
#define QC_SL_PIL_INPUT_SLPI_BASE               0x97300000ULL
#define QC_SL_PIL_INPUT_SLPI_SIZE               0x01400000ULL
#define QC_SL_PIL_INPUT_SPSS_BASE               0x98800000ULL
#define QC_SL_PIL_INPUT_SPSS_SIZE               0x00100000ULL
#define QC_SL_PIL_INPUT_WCNSS_BASE              0x8BC00000ULL
#define QC_SL_PIL_INPUT_WCNSS_SIZE              0x00180000ULL
#define QC_SL_PIL_INPUT_MODEM_BASE              0x8D800000ULL
#define QC_SL_PIL_INPUT_MODEM_SIZE              0x09600000ULL
// SMEM partitions, hyp 0x8572ff14. Base and size match the SMEM entry in AndromedaMemoryMapLib.c.
#define QC_SL_SMEM_PART_BASE                    0x86000000ULL
#define QC_SL_SMEM_PART_SIZE                    0x00200000ULL

#endif
