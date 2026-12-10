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

#include <Protocol/scm_sip_interface.h>

#define HYP_BASE_ADDRESS           0x85700000ULL

#define HYP_SYSCALL_PAGE_ADDRESS   (HYP_BASE_ADDRESS + 0x60000)

#define HYP_SYSCALL_ENTRY_ADDRESS  (HYP_SYSCALL_PAGE_ADDRESS + 0xC00)
#define HYP_SYSCALL_HANDLER_OFFSET 0x10

#define HYP_SYSCALL_START_ADDRESS  (HYP_SYSCALL_ENTRY_ADDRESS + HYP_SYSCALL_HANDLER_OFFSET)
#define HYP_SYSCALL_END_ADDRESS    (HYP_SYSCALL_START_ADDRESS + 0x8)

#define HYP_FAULT_SLOT_ADDRESS     (HYP_SYSCALL_PAGE_ADDRESS + 0xA80)

#define HYP_PAYLOAD_SLOT_ADDRESS   (HYP_SYSCALL_PAGE_ADDRESS + 0xF78)
#define HYP_PAYLOAD_SLOT_SIZE      136

#define HYP_SYSCALL_PAGE_SIZE      0x1000

// Record prefix used by tzbsp_syscall_lookup (id, argument count, handler).
#define HYP_RECORD_SIZE            0x18

// One-shot RTIC notify state variable (sDTBLocationSyscallServed).
#define HYP_RTIC_NOTIFY_GATE       HYP_BASE_ADDRESS + 0x1BC68CULL

#define RTIC_MP_BLOB_ADDRESS       0x89C00000ULL
#define RTIC_DTB_ADDRESS           0x8A000000ULL
#define RTIC_BLOCK_SIZE            0x1000

#define RTIC_NOTIFY_DTB_ADDRESS           TZ_SYSCALL_CREATE_SMC_ID (TZ_OWNER_SIP, 25, 0x1)
#define RTIC_NOTIFY_DTB_ADDRESS_PARAM_ID  TZ_SYSCALL_CREATE_PARAM_ID_3 (TZ_SYSCALL_PARAM_TYPE_VAL, TZ_SYSCALL_PARAM_TYPE_BUF_RO, TZ_SYSCALL_PARAM_TYPE_VAL)

#define RTIC_PROTECT_HLOS_MEM             TZ_SYSCALL_CREATE_SMC_ID (TZ_OWNER_SIP, 25, 0x4)

#define RTIC_NOTIFY_ARG            0x40ULL

typedef struct {
  UINT64 VirtualAddress;
  UINT64 DataOffset;
  UINT32 Size;
  CHAR8 Unknown[32];
} RTIC_DT_BLOB;

typedef struct {
  UINT32 Offset;
  UINT32 Size;
} RTIC_MP_FEATURE;

typedef struct {
  CHAR8 Banner[24];
  UINT32 Magic;
  CHAR8 Unknown1[540];
  UINT64 BannerVirtualAddress;
  CHAR8 Unknown2[40];
  UINT64 KernelSize;
  UINT32 Checkable;
  CHAR8 Unknown3[252];
  RTIC_MP_FEATURE Features[7];
  CHAR8 Unknown4[8];
} RTIC_MP_BLOB;

typedef struct {
  CHAR8 Name[24];
  UINT64 Address;
  UINT32 Size;
  UINT32 Attributes;
  CHAR8 Unknown[32];
} RTIC_MP_RO_SECTION;

#endif
