# QhypPkg porting notes

QhypPkg is a reimplementation of the Qualcomm EL2 hypervisor from the
SC8180X `hyp.elf` (TZ.XF.5.7-00041, unstripped, with DWARF), updated to the
behaviour of the stripped TZ.XF.5.7-00182 `hyp.mbn` (see "Stock version").
A second build follows the SM8150 `hyp.elf` (TZ.XF.5.2.2-00117, unstripped,
updated to the stripped TZ.XF.5.2-577283 `hyp.elf`) instead; `QHYP_TARGET` picks one (see "Targets" and "SDM855 build").
It is written in
portable C plus one generated assembly file, and builds with the UEFI
toolchain (CLANGPDB, AArch64). It is meant to run at EL2 underneath this
UEFI on SM8150 (Surface Duo 1), with UEFI and the OS at EL1.

## Layout

| Path | Contents |
| --- | --- |
| `Include/Qhyp/QhypTypes.h`, `QhypProtos.h`, `QhypGlobals.h` | Types, prototypes and globals generated from DWARF |
| `Include/Qhyp/QhypAsm.h` | Hand-written signatures of the assembly routines |
| `Include/Qhyp/QhypCompat.h` | Decompiler helper macros (`LODWORD`, `_DWORD`, ...); the width types are `volatile` |
| `Include/Qhyp/QhypLayout.h` | Fixed memory layout (entry, image base, stacks, DIAG log, page allocator) |
| `Include/Library/QhypTargetLib.h` | The contract between the generic core and a target library (see "Targets") |
| `QhypImage/Src/...` | Target-independent code: one C file per stock compilation unit, same tree as the Qualcomm sources |
| `Include/Qhyp/QhypSoc.h` | `QHYP_SDM855` / `QHYP_SDM1000`, set from `QHYP_TARGET` |
| `QhypImage/Target/<Target>/...` | Target-specific code (the stock `1000`/`sdm1000` or `855`/`sdm855` files), same subpaths as in `Src/` |
| `QhypImage/Target/<Target>/QhypDalValues.h`, `QhypDalOem.c` | Hardcoded DAL/devcfg values and OEM property image (generated, see below) |
| `QhypImage/Asm/QhypEntry.S`, `QhypEntrySdm855.S` | Stock assembly regions (entry, vectors, SMC paths, cache/MMU helpers), one per build |
| `QhypImage/Asm/QhypLibc.S` | Stock libc routines (memcpy, memset, str*), one body per build |
| `QhypImage/Port/` | Port-only code: libc, syscall table, layout helper, missing tiny functions |
| `Tools/` | The generators used to produce the above, and `mkhypelf.py` (see "Drop-in replacement") |

Every function carries a `// Original: 0xADDR` marker with its stock address.
Every global carries a `/* 0xADDR SECTION */` marker. Both are addresses in
the unstripped 00041 image, the one with symbols and DWARF. Code that exists
only in the SDM855 build (whole files, `#if QHYP_SDM855` blocks and
`Target/Sdm855/`) gives SM8150 hyp.elf addresses instead.

## Targets

Everything that the stock image builds from a chipset folder (`.../1000/...`,
`sdm1000`, `1000_xml`) lives in `QhypImage/Target/Sdm1000/`, built as the
`QhypTargetLib` library class. The SM8150 build's chipset folders (`855`,
`sdm855`, `855_xml`) live in `QhypImage/Target/Sdm855/`.

`QHYP_TARGET` in `QhypPkg.dsc` (`Sdm1000`, the default, or `Sdm855`) selects
both the library and the define the core is compiled with (`QHYP_SDM1000=1`
or `QHYP_SDM855=1`, CC and PP flags). Build the other one with
`-D QHYP_TARGET=Sdm855`. The core never includes target files; it only
uses the symbols listed in `Include/Library/QhypTargetLib.h` (SMMU and AC
tables, clock PIL, secure camera, QUP regions, the in-image DAL SoC table).

To add a target:

1. Copy `QhypImage/Target/Sdm1000/` to `QhypImage/Target/<New>/` and replace
   the chipset files. Keep every symbol from `QhypTargetLib.h`.
2. Give the new `QhypTargetLib.inf` its own `FILE_GUID` and `BASE_NAME`.
3. In `QhypPkg.dsc`, set `DEFINE QHYP_TARGET = <New>` and give it a
   `QHYP_SOC_FLAGS` entry.

## Configuration: devcfg

As in stock, the configuration comes from two places:

- The in-image SoC properties (`DALPROP_PropsInfo_1000_hyp`), selected through
  `devcfg_target_soc_info_hyp[]` by the soc_number in TCSR_SOC_HW_VERSION.
  `DALSYS_ReadSocHwInfo` and `DevCfg_Init` read that register unchanged.
  As in stock, the table only has the SC8180X key (0x6006). On SM8150
  hardware (0x6003) nothing matches, so every SoC property lookup fails,
  just as it does with the stock image. The SDM855 build has
  the SM8150 key (0x6003, `DALPROP_PropsInfo_855_hyp`) as in its stock image.
- The OEM properties, read from the devcfg.mbn segment that the boot loader
  places at `QHYP_DEVCFG_OEM_BASE` (0x85CFD000), inside the carve-out. This
  segment must be present, with an entry for the running soc_number.

The earlier compile-time OEM table, built from the SC8180X HypV devcfg, is no
longer built. It is kept in `Tools/HardcodedDal/` with its generator
`Tools/gen_qhypdal.py` for later work. The device's own devcfg is the stock
SM8150 one. It has `hyp_secure_mor_enabled = 0`, and TZ gates the PSCI
MEM_PROTECT sec-halt SCM on that flag: with 0, Windows (hvaa64) bugchecks
0x22/0x8003. Handle this before booting Windows with the device devcfg.

## Memory layout

See `Include/Qhyp/QhypLayout.h`. In short (SDM1000; the SDM855 build moves
everything after the image down by 0x3000, as its stock image does: stacks
0x858BE000..0x858E0000, DIAG log 0x858E0000, page allocator 0x858E2000,
end 0x85962000):

- `0x85710000`: trampoline to `hyp_main`, the stock entry address. TZ warm-boots CPUs here.
- `0x85711000`: PE/COFF image (`/ALIGN:4096`). It must end below `0x858C1000`.
  It is about as large as the stock `HYP_CODE..HYP_ZI` span, so the margin is small.
- `0x858C1000..0x858E3000`: per-CPU stacks, then the dynamic SMC stacks.
- `0x858E3000`: DIAG log (`hyp_log_area`). Its address is published in IMEM at 0x146BFB30.
- `0x858E5000`: page allocator (`hyp_alloc_region`, 0x80000).

`hyp_mm_cold_init` maps `[0x85710000, RW base)` RX and `[RW base, 0x858E3000)`
RW. The RW base is the first writable PE section, read from the loaded
image's own headers (`Port/QhypLayout.c`). The stock code passes
`Image$$HYP_RW$$Base` instead.

## Build

Standalone build (only MdePkg is needed):

```
build -p QhypPkg/QhypPkg.dsc -a AARCH64 -t CLANGPDB -b RELEASE
```

The output is `Build/QhypPkg/RELEASE_CLANGPDB/AARCH64/QhypPkg/QhypImage/QhypImage/QhypImage.dll`.
The current RELEASE build gives `.text` 0x2BBC0 with the entry point first
(RVA 0x1000), `.data` (with `.rdata` merged in) 0x18135E, `.reloc` 0x8CC, and
SizeOfImage 0x1B0000. At `0x85711000` the image ends at exactly
`0x858C1000`, the stock stack base (`QHYP_STACK_TOP`); `mkhypelf.py` fails the
build if it ever goes past it. There is no headroom left: a larger image needs
the trampoline page or `.reloc` taken out of the loaded range.

The SDM855 build gives `.text` 0x31900, `.data` 0x176C82, `.reloc` 0xACC and
SizeOfImage 0x1AB000. Without `.reloc` it ends at 0x858BB000, below its
stack base 0x858BE000.

`.bss` is merged into `.data`, so the file is about 1.6 MiB, mostly zeros. It
must go into the FD compressed (inside FvMain or an LZMA GUIDED section), not
raw in FVMAIN_COMPACT. `USER_DEFINED` produces no `.efi`. Either take the
`.dll` in the FDF rule or switch to a module type that runs GenFw.

`QhypImage.inf` is a `USER_DEFINED` module:

- The entry point is `_ModuleEntryPoint`, an alias of `hyp_main` in `QhypEntry.S`.
- `-mstrict-align`: all C up to `hyp_mm_cold_init` runs with the EL2 MMU off, on Device memory.
- `-fstack-protector-strong`, the canary level of the stock image. On the MSVC
  target, clang reads the canary from `__security_cookie`, so
  `__stack_chk_guard` is declared under that name. Each protected function
  then calls `__security_check_cookie`, which logs through `__stack_chk_fail`
  and parks the CPU on a mismatch. In stock, `__stack_chk_fail` returns into
  the next function in the image, which then repeats forever. The canary
  starts as 0xdeadd00d and is replaced from the PRNG at cold boot, from
  assembly with no C frame live.
- `-fno-lto`, and the linker runs with `/OPT:NOREF /OPT:NOICF`. Stock was
  built without LTO: every stock function keeps its own body, and only the
  functions stock inlined are inlined.
- `-fno-asynchronous-unwind-tables`: stock has no unwind data, and `.pdata`
  would not fit under the stack base.
- `-fno-builtin` (from the EDK2 defaults) is kept on purpose, because stock was
  built the same way: an explicit `memset (p, 0, 16)` stays a call in stock
  (`mem_init_block_header`), and `strncmp`/`strlcpy` with literals are not
  folded. Where stock expanded a zero-fill or copy inline (a `= {0}`
  initialiser or a struct assignment in the original source), the port writes
  `__builtin_memset`/`__builtin_memcpy`, which lowers to the same intrinsic.
- The pointer/int conversion warnings are silenced, because the decompiled
  sources keep the stock casts.

## Drop-in replacement for the stock hyp.mbn

The port keeps the stock interface, so it can also be loaded by the stock
boot chain in place of `hyp.mbn`:

- Same entry (0x85710000, cold and warm boot), same memory footprint
  (0x85710000..0x85965000), same SMC/HVC interface.
- All 32 syscall entries match stock: SMC ID, parameter ID, flags, handler and
  order. Every stock function has a counterpart.
- Initialised data matches stock, value for value. The only differences are
  pointers to functions, which sit at other addresses in the port.

To build a stock-shaped image:

```
python Tools/mkhypelf.py QhypImage.dll hyp.elf [Sdm1000|Sdm855]
```

The target must match the `QHYP_TARGET` the DLL was built with (default
`Sdm1000`); it selects the stack limit and memsz (0x85962000 on SDM855).

This applies the PE base relocations for 0x85711000, puts the
`b hyp_main` trampoline at 0x85710000, and writes an ELF64 with one RWX
PT_LOAD (vaddr = paddr = entry = 0x85710000, memsz up to 0x85965000). Hash and
sign it into `hyp.mbn` with Qualcomm sectools, like the stock image.

Notes:

- The loader must zero `[end of file data, 0x85965000)`. Stock relies on the
  loader for its ZI section too.
- PSCI CPU_ON/SUSPEND hand TZ the run-time addresses of `hyp_main` /
  `hyp_leave_cpuoff`, so the warm-boot entry follows the image wherever it is
  linked.

## Stock version

The port follows TZ.XF.5.7-00182. It was first written from 00041, the last
image with symbols. 00182 has the same layout: the same load segment,
entry, vectors and assembly. The 00182 changes, found by matching every
00041 function in the 00182 image and diffing the code and the initialised
data:

| Function | Change in 00182 |
| --- | --- |
| `hyp_mm_cold_init` | Secure MOR runs after `pm_init`, just before `pil_init`, instead of right after `initHypPT` |
| `acpi_bring_up` | `XSDT_TABLES_INFO` gains SDEV (7 tables). A missing SDEV is skipped; the XSDT lists only the tables found |
| `mapBuffersToHyp` | The error path clears the caller's pointers after freeing the copies |
| `unmapBuffersFromHyp` | Takes only the HLOS lists and frees nothing; the callers free the copies once |
| `ACHypCreateSHMBridge` | PFN and IPFN must be equal (`AC_ERR_MAPPING_TYPE_NOT_SUPPORTED`) |
| `PILSource_getData` | The range must end within the PIL source copy |
| `SMMU_HYP_VirtualizeWriteReg`, `SMMU_HYP_ValidateGlbRange` | Emulated SMRn range up to 0xBFC (was 0x9FC), S2CRn up to 0xFCC (was 0xDFC) |
| `smem_part_process_item` | Returns a status: found, not found, or a corrupted header |
| `smem_part_get_addr_ex` | Rejects a free offset below the partition header; scans only whole headers inside the partition; returns the error for a corrupted header |
| `smem_part_alloc_ex` | The `info == NULL` check comes first |
| `smem_part_init` | Hosts out of range become invalid; partitions as large as SMEM are skipped; assert order and line numbers |
| `ACRemoveMemoryFromMemoryList` | An overflowing range to cut is reported with `ACFatalError(0x1001CA)` |
| `QC_IMAGE_VERSION_STRING` | `TZ.XF.5.7-00182` |

Everything else is unchanged; addresses after the changed functions moved.
The vector-table padding words also differ, but they are never executed.

## SDM855 build

`QHYP_TARGET = Sdm855` follows the SM8150 `hyp.elf` (TZ.XF.5.2.2-00117,
unstripped), updated to the stripped TZ.XF.5.2-577283 `hyp.elf` from an
instruction and data alignment of the two (`SDM855.md`, section 9). Every
function and global was matched between the two stock images; the differences are behind `#if QHYP_SDM855` / `#if !QHYP_SDM855`
in the core, or in `Target/Sdm855/`. The SDM1000 build is unchanged by them
(same binary). The main differences:

| Area | SDM855 |
| --- | --- |
| Layout | Stacks, log and allocator 0x3000 lower (see "Memory layout") |
| Entry assembly | `QhypEntrySdm855.S`: cold boot calls `hyp_config_download_mode_backup` first and skips the rest of cold init when it returns non-zero; SMCCC_ARCH_WORKAROUND_2 sets a per-gold-core `spv4_flag` and the SSBD bit in `s3_0_c15_c1_1` instead of forwarding the SMC; no `hyp_smc_set_ctx_sp`; Spectre-BHB loop on the lower EL synchronous entries |
| Syscalls | 37 entries: adds the camera PHY protection, RTIC and EL2 report memory (kernel protect) syscalls |
| New units | Kernel protect (`kp*.c`), NPU PIL, secure camera (`seccam`), minidump `get_qhee_md_regions`, download mode backup, Spectre-BHB init, PMIC SUI protection for secure display, second external DSP |
| Image manager | No DCC assignment to HLOS; PIL and MPSS EFS regions are SK-mapped; the header major/minor version is checked; `hyp_manager_map_memory_el2_to_hlos` runs after the map loop, its result ignored (as in stock) |
| hyp_mm / devcfg | Reads `hyp_mpss_efs_*`, no DCC, debug, SK-map or socdata-exclude ranges and no `hyp_enable_smc_log`; `AC_VM_HYP` translation is enabled right after the SHM bridge map; `clean_evict_rw_workaround` records the PIL region |
| ACPI dynamic AC data | No excluded-window filter |
| ACPI XSDT | Six tables (IORT, APIC, CSRT, GTDT, FACP, MCFG), no SDEV; any missing table fails the XSDT build |
| 00182 changes | Only `mapBuffersToHyp` / `unmapBuffersFromHyp` and the SHM-bridge identity check (TZ.XF.5.2-577283 has them); the other rows of the table in "Stock version" are `#if !QHYP_SDM855` and SDM855 keeps the 00041 behaviour |
| hyp_assign limits | 93 source VMs (0x177 bytes) and 93 destination entries (0x467 bytes), instead of 95 |
| Data | Own version (`TZ.XF.5.2-577283`) and variant (`YAQAANAA`) strings, SMMU TLB / context interrupt / global fault tables, four `ACTZOEMConfigRegions`, `bam_ac_map` |
| Logging | Many error logs are followed by a separate newline record (`HYP_LOGN`) |
| libc | The 8150 routines (`QhypLibc.S`) |

Verified the same way as SDM1000: every function compared against the SM8150
image (calls, data, strings), and the entry/libc assembly word for word.

## Source style

The sources were cleaned up from the decompiler output:

- Locals are named after the stock DWARF where it has them (about 460), and
  from their use elsewhere. No `vNN` names are left. Some temporaries still
  have generic names (`value`, `ptr`, `byteValue`, `LABEL_nn`); those are
  being renamed by hand, file by file.
- Types use `uint8/16/32/64` and `int64` throughout.
- Every function has an EDK2 doc block that keeps the `Original: 0xADDR`
  line. Stock functions inlined everywhere (DWARF inline, no symbol) are
  `static inline __attribute__ ((always_inline))`; those that also have a
  symbol are extern `always_inline` and say where stock inlined them.
- Stock quirks kept on purpose are marked with an "As in stock, ..." comment.
- Magic numbers are named in a "Local definitions" block at the top of each
  file (SMC IDs, register addresses, error codes, table sizes).
- `hyp_log` priorities are the TZ message levels, defined once in
  `Include/Qhyp/QhypInternal.h`: `HYP_LOG_LOW` 0, `MED` 1, `HIGH` 2,
  `ERROR` 3, `FATAL` 4 (triggers the secure watchdog), `DEBUG` 5.
- Formatted with the EDK2 uncrustify configuration
  (`--set sp_inside_sparen=remove`).

Every cleanup batch is checked by compiling each changed file before and after
(same flags, no LTO) and diffing the disassembly, relocations and data.
Renames and formatting must give identical code. Any code change is reviewed
against the stock disassembly before it is accepted.

## Bugs fixed against the decompiled code

The decompiler turned some stock stack arrays into separate scalars, and
emulated VLAs with addresses below a local. Both compile, but in the port they
read or write memory that the compiler never reserved. Each fix was checked
against the stock frame layout and DWARF:

| Function | Problem | Effect before the fix |
| --- | --- | --- |
| `ACIODeviceAssignMultipleDest` | `pMapAttr[10]`/`pUnmapAttr[10]` were single structs | Stack overwrite for every device with 2+ regions (66 QUP devices on SDM1000) |
| `QUPV3_ACIOCommonAssign` | `destinationInfo[2]`/`uACBitMask[3]` split into scalars | Second destination and the masks of wrappers 1-2 on unreserved stack (now an exact model of the stock frame, see below) |
| `map_DIAG_Regions_to_HLOS_S2` | `dest_list[2]` was one struct | Second destination (hypervisor RW) read from garbage |
| `hyp_add/remove_shared_heap_entry` | VLA emulated below a local | Writes below the stack pointer |
| `PmicArb_ExecuteCommand` | NULL `bytesTransacted` redirected to a 1-byte local | 3-byte stack overwrite |
| `testGetRamPartTableFunc` | One entry passed as a 33-entry buffer | Stack overwrite (debug helper) |
| `SMMUHAL_GetMaxOAS/IAS` | Table indexed with a pre-scaled offset | Wrong OAS/IAS values |
| `hyp_log` abort/level strings | 2D table indexed with a byte offset | Wrong strings in exception logs |
| `busywait` | Loop on a constant, no QTimer read | Spun forever (any nonzero delay) or not at all |
| `SpmiPic_HandleIrq` | Status poll was a non-volatile read | Infinite loop on the first pending SPMI interrupt |
| `PILSubsys_envInit` | Response buffer was a lone `uint64` | TZ wrote 24 bytes over the stack; region size was never read |
| `hyp_is_psci_std_call` | `1 << smc_id` | Undefined shift for real SMC IDs |
| `SMMU_DynamicCfgSyscall` | "Unexpected VMID" branch dropped; two logs without arguments | Wrong context bank for unexpected VMIDs; garbage log arguments |
| `smem_targ_init` | Log without its address argument; target registers hard-coded | Garbage log argument; target tables ignored |
| `AddToAcpi_ACConfigNodes_RD` | `ACEntryContext` split into an `int64` and two scalars | `Acpi_AddACNode` wrote `u32ErrorEntry`/`pACEntry` over unreserved stack |
| `ElfImage_relocate` | `getRelInfo` cast to a 1-argument function | Relocation index and output struct passed as garbage registers |
| `ElfFile_ctor`, `ElfFile64/32_ctor` | `freeData` cast to `void (*)(void)` / called without the buffer | Free callback got garbage `me`/`ptr` |
| `_DALSYSCMN_GetDeviceObject` | Driver `Attach` cast to 2 arguments | Device handle pointer never passed to the driver |
| `DAL_DeviceAttach*`, `DAL_DeviceDetach` | Vtable `Init`/`DeInit`/`Detach` called with no arguments | Driver callbacks got a garbage handle |
| `DalConfigChkHypX` | HypX v1 entry called with no arguments | HypX got garbage instead of version, `&hypxSMC`, `&g_qhee_fpt`, `&g_oem_fpt` |
| `smc_interrupted_return_to_assembly`, `hyp_execute_image` | Declared `noreturn` | Stock code after the call (the "Secure Launch should never return!" log) was dropped |

The last six came from decompiler casts that dropped arguments. Every call
through a cast function pointer in the port was checked against the stock
argument registers; the remaining ones (syscall dispatch, HypX legacy entry,
DAL event callback) match.

Const-folded target data: IDA treated `const` target globals as constants.
The loops on `uUnmapRegionsCount` (`get_HLOS_ddrMap`, `ACSmmuMapDDRForHLOS`),
`subsys_info_size` (`peripheral_register`), `uSidWhitelistCount`
(`ACValidateSid`, whose loop was dropped completely), `uVmidCfgArrCount`
(`ACSmmuStaticConfigInit`, `ACSmmuUnmapIoRange`, `ACSmmuGetVmCfgType`,
`ACTypeIs`) and `uDebugWhiteListCount` (`ACAllowAccessToSmmuProtectedRegions`,
whose whitelist and VMMap phases were missing) now read the symbols, so
another target gets its own counts. `debugWhiteList[]` and `sidWhitelist[]`
are defined (empty) in the target.

Undefined stock behaviour, reproduced. Where stock reads uninitialised or
stale state, the port does the same thing in the same way. Uninitialised
locals stay uninitialised. A model is used only where the literal C would
itself be undefined behaviour the compiler may exploit (an out-of-bounds
array write):

- `hyp_global_consts_init`, PSCI_VERSION: stock asks for a response but
  passes no pointer, so `hyp_make_smc` uses x5 as the previous SMC left it.
  That is 0, so the result store is skipped. The port passes NULL.
- `ACAllowAccessToSmmuProtectedRegions`: `cacheAttr` is set on every path
  that reaches `VMMap`, as in stock (no extra initialisation).
- `ACValidateSid`: reads the whitelist count and the entries as 32-bit
  values, as stock does. The 2-byte stock symbol is followed by 2 zero
  bytes, so the count is 0.
- `ACIODeviceAssignMultipleDest`: no region-count check, as in stock. The
  largest SDM1000 device has 4 regions (arrays hold 10).
- `QUPV3_ACIOCommonAssign`: the stock frame (`destinationInfo[2]`,
  `uACBitMask[3]`, the unwritten pad word, the canary) is a union, and the
  writes match stock. A third destination (AC 3 + 5 + 6) overwrites the
  masks and the low half of the canary. Later wrappers re-read the masks from
  the frame, and the final canary check fails into the stock hang. A
  corrupted mask with bits outside AC 3/5/6 parks the CPU where stock would
  write up the stack until it aborts. Two cases are not modelled: the pad
  word's residue (taken as 0), and wrapper indices past the canary, where
  stock reads saved registers (taken as 0, and needs more than 6 wrappers).
- `hyp_manager_smc_handler`, DCC SRAM/config mappings: stock writes only
  `uPermissions`; `eShareability`/`eMemAttributes` keep whatever the stack
  held. The port leaves them unset too.
- `Acpi_LogACNode` (inlined into `Acpi_AddACNode`): the `szType` buffer is
  never initialised, and names are copied without a terminator, as in stock.
- `hyp_log_lel_s`: `fault_ipa` is stale only when it is never read.

## What was changed from the decompiler output, and why

All of these were checked against the stock disassembly:

- **Variadics.** The Windows AArch64 `va_list` is `char *`. `_doprnt`,
  `hyp_create_smc_param_id` and the other variadic users were rewritten
  portably. They keep the Mach semantics: every argument is 64-bit and `l` is ignored.
- **Syscall table.** The stock image walks the linker section `_hyp_syscall$$Base`.
  PE/COFF gives no ordering or retention guarantee for that, so
  `Port/QhypSyscallTable.c` lists the 32 entries explicitly, in stock address order.
- **Syscall dispatch.** Rewritten as a switch on the exact arity (0..10 arguments).
- **IPA-trimmed static functions.** The stock compiler dropped unused
  parameters from some static functions (`QUPV3_ACIODeviceAssign`,
  `ACSmmuUnmapIfValidIORange`). Callers that passed stale registers for
  unused parameters now pass 0.
- **Absolute MMIO accesses.** IDA's `MEMORY[x]` was emitted as an `unsigned char`
  access whatever the real width. `Tools/memwidth.py` recovered the real width
  of all 146 accesses from the load/store instructions. 19 more were fixed by hand,
  for example the `TCSR_SOC_HW_VERSION >> 16` read in `SMMU_vm.c`.
- **Split stack arrays, `.formatted` instead of `.raw` union members,
  uninitialised temporaries.** Fixed one at a time; each fix has a comment.
- **Missing functions.** The decompiler skipped single-instruction functions
  (a bare `ret`, or a tail-call `b`). These are in `Port/QhypTinyFuncs.c`, or in
  their own CU when they call static functions.
- **libc.** `Asm/QhypLibc.S` is the stock `memset`, `memcmp`, `memcpy`,
  `strcmp`, `strlcpy`, `strlen` and `strncmp` (0x85758c00..0x8575936c),
  instruction for instruction, generated by `re/asm2s.py`.
- **Inlined static helpers.** Static functions that exist only as inlined
  copies in stock (DWARF `DW_AT_inline`, no address) are restored as static
  functions where a caller was rewritten: `Acpi_LogACNode`,
  `IsMarkedForExclude`, `elfHash`, `satMul`, `ElfSource_getData/freeData`,
  `DalDevice_Init/DeInit/Detach`, `SMMU_HAL_CTX_BANK0_OFFSET` (always
  inline). 272 such helpers exist; most callers still have them flattened.
- **Assembly helpers.** `programMMU` calls `CMMUEL1Enable`, `CMMUEL1Disable`
  and `CMMUEL2Enable` like stock, instead of inlining their bodies.
- **MMIO.** HAL register accesses (SMMU HAL, PMIC arbiter, SPMI firmware load)
  are volatile, with stock's access count and order, including the dummy
  reads and the per-access IDR1 reads.
- **Packed ACPI entries.** `ACPI_ACENTRY` is packed (it is written at a
  4-byte-aligned offset in the ACPI table), so its fields are stored byte by
  byte as in stock.

## Remaining review items

- Partial reads and writes (`LODWORD`, `LOBYTE`, `BYTEn`, ...): **reviewed.**
  Reads through these macros are exact little-endian views. All 160 writes were checked:
  - 74 write into memory: packed structs rebuilt byte by byte (ACPI header,
    `ipa_table`, AOP/AC IPA copies), or stack buffers reused as `uint32`
    arrays. All match the stock stores, and every value is written completely.
  - 86 write into locals. Almost all are register reuse where only the written
    part is read back, or where the upper bits were already known to be zero.
  - Changed: register locals whose upper bits were never set. These are now
    full assignments, which is what AArch64 `w`-register and `ldrh` writes
    actually do: hyp_mm counters, PmicArb `periphMap` load, DCC list base,
    `HAL_clk_IsPowerDomainOn`, two clock booleans.
  - hyp_image_manager DCC SRAM/config mappings: see "Undefined stock
    behaviour, reproduced" above.
- `Note: the stock compiler folded a conditional select ...` comments are
  value-range facts IDA used, not errors.
- Per-function audit against stock (calls, data, strings, constants,
  offsets): the remaining differences are compiler-only. These are
  constant materialization, udiv vs magic multiply, loop rotation and
  trip-count merging, tail duplication, csel vs branches, load/store
  pairing and scheduling, jump tables, the stack protector, dead argument
  removal in static functions, constant folding of const tables, and
  stock's speculative devirtualization of the `hyp_virtualization` handler
  call.
- Not validated on hardware yet.

## Not done yet

- On-device validation of the SDM855 build.
- PrePi integration: load the FFS at `QHYP_IMAGE_BASE`, write the trampoline,
  and call `hyp_main(PrePi entry, 2, 0)` from EL2. Then skip `JumpToEL2` when
  PrePi comes back at EL1.
- DSC/FDF wiring for SurfaceDuo1.
- UEFI code that assumes it runs at EL2 needs adapting.
