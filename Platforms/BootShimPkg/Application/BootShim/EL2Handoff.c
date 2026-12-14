/** @file
  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Library/IoLib.h>
#include <Library/CacheMaintenanceLib.h>

#include "BootShim.h"

#define HYP_BASE_ADDRESS           0x85700000ULL

#define HYP_SYSCALL_PAGE_ADDRESS   (HYP_BASE_ADDRESS + 0x60000)

#define HYP_SYSCALL_ENTRY_ADDRESS  (HYP_SYSCALL_PAGE_ADDRESS + 0xC00)
#define HYP_SYSCALL_HANDLER_OFFSET 0x10

#define HYP_SYSCALL_START_ADDRESS  (HYP_SYSCALL_PAGE_ADDRESS + 0x1C10)
#define HYP_SYSCALL_END_ADDRESS    (HYP_SYSCALL_PAGE_ADDRESS + 0x1C18)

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

/*----------------------------------------------------------------------------
 * Preprocessor Definitions and Constants
 * -------------------------------------------------------------------------*/
/** @name Helper Macros
@{ */
/** General helper macro to create a bitmask from bits low to high. */
#define TZ_MASK_BITS(h, l) ((0xffffffff >> (32 - ((h - l) + 1))) << l)

/**
   Macro used to define an SMC ID based on the owner ID,
   service ID, and function number.
*/
#define TZ_SYSCALL_CREATE_SMC_ID(o, s, f)                                      \
  ((UINT32) ((((o & 0x3f) << 24) | (s & 0xff) << 8) | (f & 0xff)))

#define TZ_SYSCALL_PARAM_NARGS_MASK TZ_MASK_BITS (3, 0)
#define TZ_SYSCALL_PARAM_TYPE_MASK TZ_MASK_BITS (1, 0)

#define _TZ_SYSCALL_CREATE_PARAM_ID(nargs, p1, p2, p3, p4, p5, p6, p7, p8, p9, \
                                    p10)                                       \
  ((nargs & TZ_SYSCALL_PARAM_NARGS_MASK) +                                     \
   ((p1 & TZ_SYSCALL_PARAM_TYPE_MASK) << 4) +                                  \
   ((p2 & TZ_SYSCALL_PARAM_TYPE_MASK) << 6) +                                  \
   ((p3 & TZ_SYSCALL_PARAM_TYPE_MASK) << 8) +                                  \
   ((p4 & TZ_SYSCALL_PARAM_TYPE_MASK) << 10) +                                 \
   ((p5 & TZ_SYSCALL_PARAM_TYPE_MASK) << 12) +                                 \
   ((p6 & TZ_SYSCALL_PARAM_TYPE_MASK) << 14) +                                 \
   ((p7 & TZ_SYSCALL_PARAM_TYPE_MASK) << 16) +                                 \
   ((p8 & TZ_SYSCALL_PARAM_TYPE_MASK) << 18) +                                 \
   ((p9 & TZ_SYSCALL_PARAM_TYPE_MASK) << 20) +                                 \
   ((p10 & TZ_SYSCALL_PARAM_TYPE_MASK) << 22))

/**
   Macros used to create the Parameter ID associated with the syscall
 */
#define TZ_SYSCALL_CREATE_PARAM_ID_1(p1)                                       \
  _TZ_SYSCALL_CREATE_PARAM_ID (1, p1, 0, 0, 0, 0, 0, 0, 0, 0, 0)
#define TZ_SYSCALL_CREATE_PARAM_ID_3(p1, p2, p3)                               \
  _TZ_SYSCALL_CREATE_PARAM_ID (3, p1, p2, p3, 0, 0, 0, 0, 0, 0, 0)

/** SIP service call groups */
#define TZ_SVC_INFO 6                       /* Misc. information services.    */

/** SIP service call ID */
#define TZ_OWNER_SIP 2

/*----------------------------------------------------------------------------
 * Parameter ID values
 * -------------------------------------------------------------------------*/
/** @name Parameter ID values
@{ */

/** A parameter of type value */
#define TZ_SYSCALL_PARAM_TYPE_VAL 0x0
/** A parameter of type buffer read-only */
#define TZ_SYSCALL_PARAM_TYPE_BUF_RO 0x1

/**
   @ingroup is_svc_avail

   Checks if a system call is available.

   @smc_id
     0x02000601

   @param_id
     0x00000001

   @sys_call_req_params{tz_info_is_svc_available_req_s}
     @table{weak__tz__info__is__svc__available__req__s}

   @sys_call_rsp_params{tz_info_is_svc_available_rsp_s}
     @table{weak__tz__info__is__svc__available__rsp__s}

   @return
     E_SUCCESS on success; an error code otherwise.
*/
#define TZ_INFO_IS_SVC_AVAILABLE_ID                                            \
  TZ_SYSCALL_CREATE_SMC_ID (TZ_OWNER_SIP, TZ_SVC_INFO, 0x01)

#define TZ_INFO_IS_SVC_AVAILABLE_ID_PARAM_ID                                   \
  TZ_SYSCALL_CREATE_PARAM_ID_1 (TZ_SYSCALL_PARAM_TYPE_VAL)


/**
   @ingroup ...

   ...

   @smc_id
     ...

   @param_id
     ...

   @sys_call_req_params{...}
     @table{...}

   @sys_call_rsp_params{...}
     @table{...}

   @return
     E_SUCCESS on success; an error code otherwise.
*/
#define RTIC_NOTIFY_DTB_ADDRESS                                   \
  TZ_SYSCALL_CREATE_SMC_ID (TZ_OWNER_SIP, 25, 0x1)

#define RTIC_NOTIFY_DTB_ADDRESS_PARAM_ID                                   \
  TZ_SYSCALL_CREATE_PARAM_ID_3 (TZ_SYSCALL_PARAM_TYPE_VAL, TZ_SYSCALL_PARAM_TYPE_BUF_RO, TZ_SYSCALL_PARAM_TYPE_VAL)


/**
   @ingroup ...

   ...

   @smc_id
     ...

   @param_id
     ...

   @sys_call_req_params{...}
     @table{...}

   @sys_call_rsp_params{...}
     @table{...}

   @return
     E_SUCCESS on success; an error code otherwise.
*/
#define RTIC_PROTECT_HLOS_MEM                                   \
  TZ_SYSCALL_CREATE_SMC_ID (TZ_OWNER_SIP, 25, 0x4)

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

// The payload runs from the QHEE slot with the MMU off, so it reads its
// addresses from a literal pool that JumpToEL2 patches after the copy.
__asm__ (
  ".pushsection .rodata.HypPayload, \"a\"\n"
  ".balign 8\n"
  ".globl HypPayloadBegin\n"
  "HypPayloadBegin:\n"
  // Clear SCTLR_EL2.M, C and I to turn off the EL2 MMU and caches.
  "  mrs   x16, sctlr_el2\n"
  "  bic   x16, x16, #1\n"
  "  bic   x16, x16, #4\n"
  "  bic   x16, x16, #0x1000\n"
  "  msr   sctlr_el2, x16\n"
  "  isb\n"

  // Switch to the EL2 stack.
  "  ldr   x16, HypPayloadStackTop\n"
  "  mov   sp, x16\n"

  // Restore the syscall handler that JumpToEL2 replaced.
  "  ldr   x16, HypPayloadHandlerSlot\n"
  "  ldr   x17, HypPayloadHandlerBefore\n"
  "  str   x17, [x16]\n"
  "  dsb   sy\n"

  // Enter the EL2 setup block, which then enters PrePi's entry point.
  "  ldr   x16, HypPayloadSetup\n"
  "  br    x16\n"

  // Literal pool, patched by SetPayloadLiteral before the trigger.
  "  .balign 8\n"
  ".globl HypPayloadStackTop\n"
  "HypPayloadStackTop:\n"
  "  .quad 0\n"
  ".globl HypPayloadHandlerSlot\n"
  "HypPayloadHandlerSlot:\n"
  "  .quad 0\n"
  ".globl HypPayloadHandlerBefore\n"
  "HypPayloadHandlerBefore:\n"
  "  .quad 0\n"
  ".globl HypPayloadSetup\n"
  "HypPayloadSetup:\n"
  "  .quad 0\n"
  ".globl HypPayloadEnd\n"
  "HypPayloadEnd:\n"
  ".popsection\n"

  // EL2 setup, outside the copied payload. It runs with the MMU off and
  // preserves X0 and X1, which carry the boot configuration to PrePi.
  ".pushsection .text.HypEl2Setup, \"ax\"\n"
  ".balign 4\n"
  ".globl HypEl2Setup\n"
  "HypEl2Setup:\n"
  // Reset HCR_EL2 to RW only: clears inherited TGE, stage 2 (VM) and traps.
  "  movz  x2, #0x8000, lsl #16\n"
  "  msr   hcr_el2, x2\n"
  "  dsb   sy\n"
  "  tlbi  alle1\n"
  "  dsb   sy\n"
  "  isb\n"

  // Clear inherited EL2 traps, keeping all other bits:
  // CPTR_EL2: TZ(8), TFP(10), TTA(20), TCPAC(31) = 0x80100500
  // MDCR_EL2: TPMCR(5), TPM(6), TDE(8), TDA(9), TDOSA(10), TDRA(11), TTRF(19) = 0x80F60
  "  mov   x3, #0x0500\n"
  "  movk  x3, #0x8010, lsl #16\n"
  "  mrs   x2, cptr_el2\n"
  "  bic   x2, x2, x3\n"
  "  msr   cptr_el2, x2\n"

  "  mov   x3, #0x0F60\n"
  "  movk  x3, #0x0008, lsl #16\n"
  "  mrs   x2, mdcr_el2\n"
  "  bic   x2, x2, x3\n"
  "  msr   mdcr_el2, x2\n"

  // Write only the RES1 bits of these registers, so the architectural RES1
  // fields keep their required value. This value also clears WXN (bit 19),
  // which would make writable PrePi pages execute-never once the MMU is on.
  "  mov   x2, #0x0830\n"
  "  movk  x2, #0x30C5, lsl #16\n"
  "  msr   sctlr_el2, x2\n"
  "  movz  x2, #0x8080, lsl #16\n"
  "  msr   tcr_el2, x2\n"
  "  movz  x2, #0x8000, lsl #16\n"
  "  msr   vtcr_el2, x2\n"

  "  msr   hstr_el2, xzr\n"
  "  msr   vttbr_el2, xzr\n"
  "  msr   ttbr0_el2, xzr\n"
  "  msr   mair_el2, xzr\n"
  "  msr   amair_el2, xzr\n"
  "  msr   cntvoff_el2, xzr\n"
  "  msr   cnthp_ctl_el2, xzr\n"
  "  msr   cnthp_cval_el2, xzr\n"
  "  msr   ich_hcr_el2, xzr\n"
  "  isb\n"

  "  b     _ModuleEntryPoint\n"
  ".popsection\n"
  );

extern CONST UINT8  HypPayloadBegin[];
extern CONST UINT8  HypPayloadEnd[];
extern CONST UINT8  HypPayloadStackTop[];
extern CONST UINT8  HypPayloadHandlerSlot[];
extern CONST UINT8  HypPayloadHandlerBefore[];
extern CONST UINT8  HypPayloadConfigAddress[];
extern CONST UINT8  HypPayloadConfigSize[];
extern CONST UINT8  HypPayloadSetup[];
extern CONST UINT8  HypEl2Setup[];

/**
  Writes back and invalidates a data cache range, then invalidates the
  instruction cache.

  @param[in]  Address  Start address of the range.
  @param[in]  Length   Length of the range, in bytes.
**/
STATIC
VOID
FlushRangeAndIcache (
  IN UINT64  Address,
  IN UINTN   Length
  )
{
  WriteBackInvalidateDataCacheRange ((VOID *)(UINTN)Address, Length);
  __asm__ volatile (
    "ic   iallu\n"
    "dsb  sy\n"
    "isb\n"
    ::: "memory"
    );
}

/**
  Cleans and invalidates the QHEE syscall page one cache line at a time, then
  invalidates the instruction cache.
**/
STATIC
VOID
FlushHypSyscallPage (
  VOID
  )
{
  UINT64  Start;
  UINT64  Addr;

  Start = HYP_SYSCALL_PAGE_ADDRESS;

  __asm__ volatile ("dsb sy" ::: "memory");

  for (Addr = Start & ~(UINT64)63;
       Addr < Start + HYP_SYSCALL_PAGE_SIZE;
       Addr += 64) {
    __asm__ volatile ("dc civac, %0" :: "r" (Addr) : "memory");
  }

  __asm__ volatile (
    "dsb  sy\n"
    "ic   iallu\n"
    "dsb  sy\n"
    "isb\n"
    ::: "memory"
    );
}

/**
  Writes a value into one literal of the payload copy in the QHEE slot.

  @param[in]  Literal  Address of the literal inside HypPayloadBegin's image.
  @param[in]  Value    The 64-bit value to store.
**/
STATIC
VOID
SetPayloadLiteral (
  IN CONST UINT8  *Literal,
  IN UINT64       Value
  )
{
  UINTN  Offset;

  Offset = (UINTN)(Literal - HypPayloadBegin);

  MmioWrite64 (HYP_PAYLOAD_SLOT_ADDRESS + Offset, Value);
}

/**
  Stores to the QHEE fault slot so that QHEE's fault handler opens its syscall
  page for writing.

  The store is a paired STP, not STR: ESR_EL2.ISV is 0 only for paired
  loads and stores, and that is what makes the fault handler open the page.
**/
STATIC
VOID
OpenHypSyscallPage (
  VOID
  )
{
  __asm__ volatile (
    "stp xzr, xzr, [%0]"
    :
    : "r" ((UINT64)HYP_FAULT_SLOT_ADDRESS)
    : "memory"
    );
}

/**
  Issues an SMC to QHEE with up to four arguments after the function ID.

  @param[in]   Function  SMC function ID, passed in X0.
  @param[in]   Param     First argument, passed in X1.
  @param[in]   Arg2      Second argument, passed in X2.
  @param[in]   Arg3      Third argument, passed in X3.
  @param[in]   Arg4      Fourth argument, passed in X4.
  @param[out]  Result    Optional. Receives the second return value from X1.

  @return The first return value from X0.
**/
STATIC
INT64
HypCallSmc (
  IN  UINT64  Function,
  IN  UINT64  Param,
  IN  UINT64  Arg2,
  IN  UINT64  Arg3,
  IN  UINT64  Arg4,
  OUT INT64   *Result
  )
{
  register UINT64  X0 __asm__ ("x0") = Function;
  register UINT64  X1 __asm__ ("x1") = Param;
  register UINT64  X2 __asm__ ("x2") = Arg2;
  register UINT64  X3 __asm__ ("x3") = Arg3;
  register UINT64  X4 __asm__ ("x4") = Arg4;
  register UINT64  X5 __asm__ ("x5") = 0;
  register UINT64  X6 __asm__ ("x6") = 0;
  register UINT64  X7 __asm__ ("x7") = 0;

  __asm__ volatile (
    "smc #0"
    : "+r" (X0), "+r" (X1), "+r" (X2), "+r" (X3),
      "+r" (X4), "+r" (X5), "+r" (X6), "+r" (X7)
    :
    : "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15", "x16", "x17", "memory"
    );

  if (Result != NULL) {
    *Result = (INT64)X1;
  }

  return (INT64)X0;
}


/**
  Builds the MP blob that QHEE reads during the RTIC notify call, and the DTB
  pointers to it, in the RTIC blocks. Both blocks are flushed to memory.
**/
STATIC
VOID
BuildRticMpBlob (
  VOID
  )
{
  CONST CHAR8  *Banner = "--==!!!RTIC MP!!!==--";
  UINTN        Index;
  UINT64       MpOffset;

  RTIC_MP_BLOB*       MpBlob    = (RTIC_MP_BLOB*)RTIC_MP_BLOB_ADDRESS;
  RTIC_DT_BLOB*       DtBlob    = (RTIC_DT_BLOB*)RTIC_DTB_ADDRESS;
  RTIC_MP_RO_SECTION* RoSection = (VOID*)MpBlob + sizeof(RTIC_MP_BLOB);

  FlushRangeAndIcache (RTIC_MP_BLOB_ADDRESS, RTIC_BLOCK_SIZE);
  FlushRangeAndIcache (RTIC_DTB_ADDRESS, RTIC_BLOCK_SIZE);

  // Start from a zeroed blob, then write the banner at its base.
  for (Index = 0; Index < sizeof(RTIC_MP_BLOB) + sizeof(RTIC_MP_RO_SECTION); Index += sizeof (UINT64)) {
    MmioWrite64 (RTIC_MP_BLOB_ADDRESS + Index, 0);
  }

  for (Index = 0; Banner[Index] != '\0'; Index++) {
    MmioWrite8 ((UINT64)(MpBlob->Banner) + Index, (UINT8)Banner[Index]);
  }

  // Offset of the MP blob from the syscall page, as seen by QHEE.
  MpOffset = (UINT64)MpBlob - HYP_SYSCALL_PAGE_ADDRESS;

  // Fixed header fields of the MP blob.
  MpBlob->Magic = 0x1E;
  MpBlob->BannerVirtualAddress = MpOffset + 56;
  MpBlob->KernelSize = 0x20000000;
  MpBlob->Checkable = TRUE;

  // Feature and read-only section descriptors.
  MpBlob->Features[3].Offset = (UINT64)RoSection - (UINT64)MpBlob;
  MpBlob->Features[3].Size = sizeof(RTIC_MP_RO_SECTION);
  RoSection->Address = 0;
  RoSection->Size = 0x1000;
  RoSection->Attributes = 0;

  // Point the DTB at the MP blob.
  DtBlob->VirtualAddress = MpOffset;
  DtBlob->DataOffset = MpOffset;
  DtBlob->Size = 0x1000;

  FlushRangeAndIcache (RTIC_MP_BLOB_ADDRESS, RTIC_BLOCK_SIZE);
  FlushRangeAndIcache (RTIC_DTB_ADDRESS, RTIC_BLOCK_SIZE);
}

/**
  Implements JumpToEL2().
**/
EFI_STATUS
EFIAPI
JumpToEL2 (
  VOID
  )
{
  INT64    Result;
  UINT64   HandlerAddress = HYP_SYSCALL_ENTRY_ADDRESS + HYP_SYSCALL_HANDLER_OFFSET;
  UINT64   HandlerBefore;
  UINT32   EntryWord;
  UINT32   StackBase = 0x9ffb0000; // Hardcoded
  UINT32   StackSize = 0x00020000;
  UINTN    PayloadWords;
  UINTN    Index;
  BOOLEAN  Writable;

  // The handoff is only defined from EL1.
  if (GetCurrentEl () != 1) {
    return EFI_UNSUPPORTED;
  }

  // The payload is copied as 32-bit words, so it must fit the QHEE slot.
  PayloadWords = (UINTN)((CONST UINT8 *)HypPayloadEnd -
                         (CONST UINT8 *)HypPayloadBegin) / sizeof (UINT32);

  if (PayloadWords * sizeof (UINT32) > HYP_PAYLOAD_SLOT_SIZE) {
    return EFI_BAD_BUFFER_SIZE;
  }

  // Step 1: prepare the MP blob, then ask QHEE to read it (one-shot per boot).
  BuildRticMpBlob ();

  HypCallSmc (
    RTIC_NOTIFY_DTB_ADDRESS, 
    RTIC_NOTIFY_DTB_ADDRESS_PARAM_ID, 
    HYP_SYSCALL_PAGE_ADDRESS,
    RTIC_DTB_ADDRESS, 
    RTIC_NOTIFY_ARG, 
    &Result
  );

  if (Result != 0) {
    return EFI_DEVICE_ERROR;
  }

  // Step 2: open QHEE's syscall page for writing.
  HypCallSmc (
    RTIC_PROTECT_HLOS_MEM, 
    0, 
    0, 
    0, 
    0, 
    &Result);

  // Step 3: check that the page is writable. Write a test pattern, then put
  // back the original word.
  OpenHypSyscallPage ();
  FlushHypSyscallPage ();

  EntryWord = MmioRead32 (HYP_SYSCALL_ENTRY_ADDRESS);
  MmioWrite32 (HYP_SYSCALL_ENTRY_ADDRESS, 0xA5A5A5A5);
  Writable = (MmioRead32 (HYP_SYSCALL_ENTRY_ADDRESS) == 0xA5A5A5A5);
  MmioWrite32 (HYP_SYSCALL_ENTRY_ADDRESS, EntryWord);

  if (!Writable) {
    return EFI_DEVICE_ERROR;
  }

  // Step 4: copy the payload into the QHEE slot.
  for (Index = 0; Index < PayloadWords; Index++) {
    MmioWrite32 (HYP_PAYLOAD_SLOT_ADDRESS + Index * sizeof (UINT32), ((CONST UINT32 *)HypPayloadBegin)[Index]);
  }

  // Step 5: fill in the payload literals. Save the current handler first, so
  // it can be restored if the trigger returns.
  HandlerBefore = MmioRead64 (HandlerAddress);

  SetPayloadLiteral (HypPayloadStackTop, (UINT64)StackBase + StackSize);
  SetPayloadLiteral (HypPayloadHandlerSlot, HandlerAddress);
  SetPayloadLiteral (HypPayloadHandlerBefore, HandlerBefore);

  // PrePi's entry point reads the boot configuration from x0/x1 on every
  // entry, so the EL2 re-entry must carry the configuration published by EL1.
  SetPayloadLiteral (HypPayloadSetup, (UINT64)(UINTN)HypEl2Setup);

  FlushRangeAndIcache (HYP_SYSCALL_PAGE_ADDRESS, HYP_SYSCALL_PAGE_SIZE);

  // Step 6: point the syscall handler at the payload, and flush it to memory.
  MmioWrite64 (HandlerAddress, HYP_PAYLOAD_SLOT_ADDRESS);

  FlushRangeAndIcache (HYP_SYSCALL_PAGE_ADDRESS, HYP_SYSCALL_PAGE_SIZE);

  // Stage0 turns off the EL2 MMU, so EL2 reads DRAM directly. Push our image
  // and stack out of the caches first.
  FlushRangeAndIcache (0x9FC01000, 0x002EF000); // Hardcoded

  FlushRangeAndIcache (StackBase, StackSize);

  // Step 7: dispatch the payload at EL2 through the trigger syscall.
  HypCallSmc (
    TZ_INFO_IS_SVC_AVAILABLE_ID, 
    TZ_INFO_IS_SVC_AVAILABLE_ID_PARAM_ID, 
    1, 
    0, 
    0, 
    &Result);

  // Only reached when QHEE returned without running the payload.
  MmioWrite64 (HandlerAddress, HandlerBefore);

  FlushRangeAndIcache (HYP_SYSCALL_PAGE_ADDRESS, HYP_SYSCALL_PAGE_SIZE);

  return EFI_DEVICE_ERROR;
}