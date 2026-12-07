/** @file

  Addresses and constants for the EL1 -> EL2 on QHEE.
  Included by EL2Handoff.c.

  Hyp addresses are offsets from HYP_BASE_ADDRESS, the HYP region in
  AndromedaMemoryMapLib.c. The RTIC blocks come from the RAM Partition at
  0x89B00000..0x8B6FFFFF, which sits between TZApps and PIL_REGION. It is
  mapped write-back and identity, so it is compatible.
  Each RTIC block is in its own 2 MB region.

  SPDX-License-Identifier: BSD-2-Clause-Patent

**/

#ifndef EL2_HANDOFF_CONFIG_H_
#define EL2_HANDOFF_CONFIG_H_

#define HYP_BASE_ADDRESS           0x85700000ULL
#define HYP_SYSCALL_PAGE_ADDRESS   (HYP_BASE_ADDRESS + 0x60000)
#define HYP_SYSCALL_ENTRY_ADDRESS  (HYP_SYSCALL_PAGE_ADDRESS + 0xC00)
#define HYP_SYSCALL_HANDLER_OFFSET 0x10
#define HYP_FAULT_SLOT_ADDRESS     (HYP_SYSCALL_PAGE_ADDRESS + 0xA80)
#define HYP_PAYLOAD_SLOT_ADDRESS   (HYP_SYSCALL_PAGE_ADDRESS + 0xF78)
#define HYP_PAYLOAD_SLOT_SIZE      136
#define HYP_SYSCALL_PAGE_SIZE      0x1000

#define RTIC_MP_BLOB_ADDRESS       0x89C00000ULL
#define RTIC_DTB_ADDRESS           0x8A000000ULL
#define RTIC_BLOCK_SIZE            0x1000

#define RTIC_NOTIFY_SMC            0x02001901ULL
#define RTIC_NOTIFY_PARAM          0x43ULL
#define RTIC_NOTIFY_ARG            0x40ULL
#define HYP_MEM_PROTECT_SMC        0x02001904ULL
#define HYP_TRIGGER_SMC            0x02000601ULL
#define HYP_TRIGGER_PARAM          0x1ULL

// Field offsets in the RTIC MP blob. The 512-byte banner is part of this image's layout.
#define RTIC_MP_BANNER_SIZE        512
#define RTIC_MP_BANNER_VA_OFFSET   (56 + RTIC_MP_BANNER_SIZE)
#define RTIC_MP_KERNEL_SIZE_OFFSET (RTIC_MP_BANNER_VA_OFFSET + 48)
#define RTIC_MP_CHECKABLE_OFFSET   (RTIC_MP_BANNER_VA_OFFSET + 56)
#define RTIC_MP_FEATURES_OFFSET    (RTIC_MP_BANNER_VA_OFFSET + 312)
#define RTIC_MP_RO_SECTION_OFFSET  (RTIC_MP_FEATURES_OFFSET + 64)
#define RTIC_MP_BLOB_CLEAR_SIZE    0x400

#endif
