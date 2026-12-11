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

// Constant ranges passed to hyp's ACMapMemoryRangeExt. Function and table names
// are from the symbolized TZ.XF.5.2.2 hyp.elf; the values were checked against the
// same tables in the device's sde3 QHEE image. VM masks are bit-per-VMID. Read and write masks come from the caller's
// A-list flags: bit 0x4 is read and bit 0x2 is write (ACConvertVmlistToReadMask and
// ACConvertVmlistToWriteMask). Flags 6 are read+write, and flags 4 are read-only.

// DIAG region (map_DIAG_Regions_to_HLOS_S2). Base is the link-time hyp_log_base
// pointer (value 0x858df000). Size is the constant 0x2000. A-list: VMID 3 flags 4 (read),
// VMID 4 flags 6 (read+write).
#define QC_SL_HYP_DIAG_REGION_BASE              0x858DF000ULL
#define QC_SL_HYP_DIAG_REGION_SIZE              0x00002000ULL
#define QC_SL_HYP_DIAG_VM_MASK                  0x18ULL
#define QC_SL_HYP_DIAG_READ_MASK                0x18ULL
#define QC_SL_HYP_DIAG_WRITE_MASK               0x10ULL

// ACTZSecChannels (ACTZSecChannelLength = 4), mapped by ACSubsysChannelCreation.
// Every record has flags 6 (read+write) for both VMIDs.
#define QC_SL_HYP_AC_TZ_SEC_CHANNEL0_BASE          0x862C0000ULL
#define QC_SL_HYP_AC_TZ_SEC_CHANNEL0_SIZE          0x00001000ULL
#define QC_SL_HYP_AC_TZ_SEC_CHANNEL0_MASK          0x00208000ULL   // VMIDs 0x15, 0x0F
#define QC_SL_HYP_AC_TZ_SEC_CHANNEL1_BASE          0x862C1000ULL
#define QC_SL_HYP_AC_TZ_SEC_CHANNEL1_SIZE          0x00001000ULL
#define QC_SL_HYP_AC_TZ_SEC_CHANNEL1_MASK          0x00600000ULL   // VMIDs 0x15, 0x16
#define QC_SL_HYP_AC_TZ_SEC_CHANNEL2_BASE          0x862C2000ULL
#define QC_SL_HYP_AC_TZ_SEC_CHANNEL2_SIZE          0x00001000ULL
#define QC_SL_HYP_AC_TZ_SEC_CHANNEL2_MASK          0x01200000ULL   // VMIDs 0x15, 0x18
#define QC_SL_HYP_AC_TZ_SEC_CHANNEL3_BASE          0x862DC000ULL
#define QC_SL_HYP_AC_TZ_SEC_CHANNEL3_SIZE          0x00001000ULL
#define QC_SL_HYP_AC_TZ_SEC_CHANNEL3_MASK          0x40000200000ULL   // VMIDs 0x15, 0x2A

// ACIPADatabuffer (uACIPADatabufferSize = 3), mapped by
// ACMapIPADataBuffersForModem. The three ranges are contiguous. VMID 0x1C has
// flags 4 (read-only) in buffer 0. Buffers 1 and 2 are read+write for all their VMIDs.
#define QC_SL_HYP_AC_IPA_DATA_BUFFER0_BASE         0xA0000000ULL
#define QC_SL_HYP_AC_IPA_DATA_BUFFER0_SIZE         0x01000000ULL
#define QC_SL_HYP_AC_IPA_DATA_BUFFER0_VM_MASK      0x80010008000ULL   // VMIDs 0x1C, 0x0F, 0x2B
#define QC_SL_HYP_AC_IPA_DATA_BUFFER0_READ_MASK    0x80010008000ULL
#define QC_SL_HYP_AC_IPA_DATA_BUFFER0_WRITE_MASK   0x80000008000ULL   // VMIDs 0x0F, 0x2B
#define QC_SL_HYP_AC_IPA_DATA_BUFFER1_BASE         0xA1000000ULL
#define QC_SL_HYP_AC_IPA_DATA_BUFFER1_SIZE         0x02C00000ULL
#define QC_SL_HYP_AC_IPA_DATA_BUFFER1_MASK         0x80010008000ULL   // VMIDs 0x1C, 0x0F, 0x2B
#define QC_SL_HYP_AC_IPA_DATA_BUFFER2_BASE         0xA3C00000ULL
#define QC_SL_HYP_AC_IPA_DATA_BUFFER2_SIZE         0x01000000ULL
#define QC_SL_HYP_AC_IPA_DATA_BUFFER2_MASK         0x10000008ULL   // VMIDs 0x1C, 0x03

// AOP static range (aop_accesscontrol_init). The base and size are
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
// PIL video (VENUS), pil_video_mem_assign.
#define QC_SL_PIL_VIDEO_BASE                    0x96E00000ULL
#define QC_SL_PIL_VIDEO_SIZE                    0x00500000ULL
#define QC_SL_PIL_VIDEO_VM_MASK                 0x00004010ULL
#define QC_SL_PIL_VIDEO_READ_MASK               0x00004010ULL
#define QC_SL_PIL_VIDEO_WRITE_MASK              0x00004010ULL
// PIL input list, pil_map_memory: one entry per non-video subsystem image. Base and size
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
// hyp devcfg hyp_socdata_exclude_range (SC8180X Hyper-V devcfg, see
// QcSecureLaunchLib/QcSecureLaunchDalValues.h): { 0x0, 0x4, 0x0, 0x7 }, two
// UINT64 values (low word first) giving the window [0x400000000, 0x700000000).
// The SC8180X hyp.elf (TZ.XF.5.7) Acpi_AddACNode drops any AC node whose range
// overlaps it, before the RD budget check. No SM8150 DDR lies in it, so no
// record is dropped on this device.
#define QC_SL_HYP_SOCDATA_EXCLUDE_START         0x400000000ULL   // Deviation from stock (stock: not defined, no exclusion)
#define QC_SL_HYP_SOCDATA_EXCLUDE_END           0x700000000ULL   // Deviation from stock (stock: not defined, no exclusion)

// SMEM partitions, smem_init_partitions. Base and size match the SMEM entry in AndromedaMemoryMapLib.c.
#define QC_SL_SMEM_PART_BASE                    0x86000000ULL
#define QC_SL_SMEM_PART_SIZE                    0x00200000ULL

#endif
