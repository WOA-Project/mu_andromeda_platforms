#ifndef _EL2_HANDOFF_H_
#define _EL2_HANDOFF_H_

#include "scm_sip.h"

#define STACK_BASE                 0x9FFB0000ULL
#define STACK_SIZE                 0x00020000ULL

#define UEFI_BASE                  0x9FC01000ULL
#define UEFI_SIZE                  0x002EF000ULL

#define HYP_BASE_ADDRESS           0x85700000ULL

#define HYP_SYSCALL_PAGE_ADDRESS   (HYP_BASE_ADDRESS + 0x60000)
#define HYP_SYSCALL_PAGE_SIZE      0x1000

#define HYP_FAULT_SLOT_ADDRESS     (HYP_SYSCALL_PAGE_ADDRESS + 0xA80)

#define HYP_SYSCALL_ENTRY_ADDRESS  (HYP_SYSCALL_PAGE_ADDRESS + 0xC00)
#define HYP_SYSCALL_HANDLER_OFFSET 0x10

#define HYP_PAYLOAD_SLOT_ADDRESS   (HYP_SYSCALL_PAGE_ADDRESS + 0xF78)
#define HYP_PAYLOAD_SLOT_SIZE      136

#define RTIC_MP_BLOB_ADDRESS       0x89C00000ULL
#define RTIC_DTB_ADDRESS           0x8A000000ULL
#define RTIC_BLOCK_SIZE            0x1000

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