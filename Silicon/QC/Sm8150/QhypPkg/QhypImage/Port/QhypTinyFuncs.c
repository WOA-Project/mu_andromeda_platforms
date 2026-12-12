/** @file
  Functions and data the decompiler did not emit.

  Mostly single-instruction stock functions (a bare RET, or a tail call B),
  plus the asm-owned words at the start of Image$$HYP_RW. Each body is checked
  against the SC8180X hyp.elf (TZ.XF.5.7) disassembly at the listed address.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Asm-owned data (stock: defined in the assembly HYP_RW area).
//

/* 0x8575a008 */
uint64  hyp_config_bmsk;

/* 0x8575a010 */
uint64  tlb_conflict_cnt;

/* 0x8575a018 */
uint8  hyp_is_init;

/* 0x8575a019 */
uint8  hyp_s2_fatal_flag;

//
// Tail calls (stock: single B instruction).
//

// Original: 0x8572e874
pm_err_flag_type
pm_init (
  void
  )
{
  return pm_init_image ();
}

// Original: 0x85725f3c
void
int_restore_at_cpu (
  uint32_t  prev_state
  )
{
  cpu_exp_state_restore (prev_state);
}

// Original: 0x8571cfd4
IxErrnoType
VMCommitMappings (
  ACVirtualMachineId  vmid
  )
{
  return LPAE_Post_Update (vmid);
}

// Original: 0x85731050
void
SpmiOs_Wait (
  uint32  us
  )
{
  busywait (us);
}

// Original: 0x85733f1c
int
ACMapIoRange (
  ACVirtualMachineId         eVm,
  const ACMapAttributesType  *pAttr,
  uint32                     uNumMappings
  )
{
  return ACSmmuMapIoRange (eVm, pAttr, uNumMappings);
}

// Original: 0x8573490c
// Stock tail-calls ACHypGetMemoryPerm; checkTzMemoryList (w4) is ignored.
uint32
ACGetMemoryPermCommon (
  uint64          uStart,
  uint64          uSize,
  ACMemoryVmInfo  *pVMInfo,
  uint32          uVMInfoSize,
  bool32          checkTzMemoryList
  )
{
  return ACHypGetMemoryPerm (uStart, uSize, pVMInfo, uVMInfoSize);
}

// Original: 0x85714414
void
hyp_mm_cold_init_test_wrapper (
  uint64_t  image_data_start_addr,
  uint64_t  image_data_end_addr
  )
{
  hyp_mm_cold_init (image_data_start_addr, image_data_end_addr);
}

// Original: 0x85714f84
void
term_put (
  char  character
  )
{
  hyp_log_put_ch (character);
}

// Original: 0x85714f88
void
char_out (
  char  c
  )
{
  hyp_log_put_ch (c);
}

// Original: 0x85718994
// x1-x3 are passed through unchanged, as the stock B does.
uint64 *
hyp_alloc_buffer_aligned_def (
  uint64  size
  )
{
  return ((uint64 *(*)(uint64)) hyp_alloc_buffer_aligned)(size);
}

// Original: 0x85725a90
int
pil_is_subsystem_mandated_api_ns (
  unsigned int  proc
  )
{
  return pil_is_subsystem_supported (proc);
}

// Original: 0x85725a94
int
pil_is_subsystem_supported_api_ns (
  unsigned int  proc
  )
{
  return pil_is_subsystem_supported (proc);
}

// Original: 0x857317d4
void
ChipInfo_Init_RCINIT (
  void
  )
{
  ChipInfo_Init ();
}

// Original: 0x857336f4
void
PlatformInfo_DriverInit (
  void
  )
{
  PlatformInfo_Init ();
}

// Original: 0x85733f20
int
ACUnmapIoRange (
  ACVirtualMachineId           eVm,
  const ACUnmapAttributesType  *pUnmapAttributes,
  uint32                       uNumMappings
  )
{
  return ACSmmuUnmapIoRange (eVm, pUnmapAttributes, uNumMappings);
}

// Original: 0x8573c560
void
DALSYS_DeInitMod (
  void
  )
{
  DALDeviceFwk_DeInit ();
}

// Original: 0x8573c664
void
DALSYS_BusyWait (
  uint32  pause_time_us
  )
{
  busywait (pause_time_us);
}

//
// Empty functions (stock: bare RET).
//
// Original: 0x85712f4c
void
map_ADSP_Secure_Table (
  void
  )
{
}

// Original: 0x85718f28
void
hyp_msg_tracker_delete (
  hyp_msg_tracker_t  *tracker
  )
{
}

// Original: 0x8572e448
void
smem_spin_locks_clear (
  smem_host_type  host
  )
{
}

// Original: 0x8573c680
void
DALSYS_InitSystemHandle (
  DalDeviceHandle  *hDalDevice
  )
{
}

// Original: 0x8572e3d4
// RET with x0 untouched: returns phys_addr (hyp runs 1:1).
void *
smem_os_map_memory_va (
  void    *phys_addr,
  uint32  size
  )
{
  return phys_addr;
}

// Original: 0x8572e43c
void
smem_spin_lock_init (
  void
  )
{
}

// Original: 0x8572e440
void
smem_spin_lock (
  uint8  lock
  )
{
}

// Original: 0x8572e444
void
smem_spin_unlock (
  uint8  lock
  )
{
}

// Original: 0x8571fcbc
void
pil_video_enable_clocks (
  void
  )
{
}

// Original: 0x85725138
void
pil_env_state_vars_dtor (
  pil_env_state_t  *env_state
  )
{
}

// Original: 0x85729178
void
SMMU_hackVirtualizationImpl (
  void
  )
{
}

// Original: 0x8573c65c
void
DALSYS_SyncEnter (
  DALSYSSyncHandle  hSync
  )
{
}

// Original: 0x8573c660
void
DALSYS_SyncLeave (
  DALSYSSyncHandle  hSync
  )
{
}

// Original: 0x85731948
void
ChipInfo_UnmapSMem (
  void
  )
{
}
