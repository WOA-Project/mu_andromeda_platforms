#ifndef ANDROMEDA_MEMORY_MAP_INTERNAL_H_
#define ANDROMEDA_MEMORY_MAP_INTERNAL_H_

// QHEE Exclusions for EL2
//
// QTEE/QSEE:
// { 0x86200000, length 0x000C0000 } NoHob
// { 0x862C3000, length 0x00019000 } NoHob
// { 0x862DD000, length 0x00023000 } NoHob
// { 0x86300000, length 0x01200000 } NoHob
// { 0x87500000, length 0x00400000 } NoHob
//
// AOP:
// { 0x85F20000, length 0x00020000 } Uncached Read-Write (attr 5, perm 6), fallback to 0x861DF000/0x20000 if (0x0C3F000C)!=0x85F20000
//
// PT pool:
// { 0x83F00000, length 0x01800000 } (if bad map)
//
// SMEM:
// Reserved Uncached

/* Installed DRAM size selects the carveout length. The carveout ends at DDR_BANK1_BASE. */
#ifndef ANDROMEDA_MEMORY_CONFIG_GB
#define ANDROMEDA_MEMORY_CONFIG_GB 6
#endif

#define RAM_PARTITION0_BASE    0x80000000
#define DDR_BANK1_BASE         0xC0000000
#define GPU_CPR_BASE           0x02C9A000

//
// PT Pool Block
//

#define CARVEOUT_BASE          (DDR_BANK1_BASE - CARVEOUT_LENGTH)

#if ANDROMEDA_MEMORY_CONFIG_GB == 4
#define CARVEOUT_LENGTH        0x02300000
#elif ANDROMEDA_MEMORY_CONFIG_GB == 6
#define CARVEOUT_LENGTH        0x03400000
#elif ANDROMEDA_MEMORY_CONFIG_GB == 8
#define CARVEOUT_LENGTH        0x04500000
#elif ANDROMEDA_MEMORY_CONFIG_GB == 10
#define CARVEOUT_LENGTH        0x05600000
#elif ANDROMEDA_MEMORY_CONFIG_GB == 12
#define CARVEOUT_LENGTH        0x06700000
#else
#error "ANDROMEDA_MEMORY_CONFIG_GB must be 4, 6, 8, 10 or 12"
#endif

/* hyp devcfg hyp_mdp_db_start/len is 0x80400000/0x960000. Its head lies in the
   first RAM partition, so EL2 reserves 0x80400000-0x80600000 as well. */

//
// MDP DB Block
//

#define MDP_DB_BASE            0x80400000
#define MDP_DB_HEAD_LENGTH     0x00200000

/* hyp devcfg hyp_uncached_ranges[0] is 0x8B700000/0xE600000. The sde3 hyp_image_manager
   reports it to the launched image with perm 4 (TZ.XF.5.2.2 hyp.elf reads it from
   hyp_PILregion_base_address_phys/hyp_PILregion_address_space_size instead). hyp
   leaves the rest of PIL_REGION cacheable, so it keeps the reserved type with
   cacheable attributes. */

//
// PIL Block
//

// Deviate from devcfg to satisfy Hyper-V conditions for forwarding SMCs to QcSkExt

#define PIL_REGION_BASE        0x8B700000
#define PIL_REGION_EL2_LENGTH  0x0EC00000 // 0x0E600000 // Deviation from devcfg

#define PIL_TAIL_BASE          0x9A300000 // 0x99D00000 // Deviation from devcfg
#define PIL_TAIL_LENGTH        0x00800000 // 0x00E00000 // Deviation from devcfg

//
// GPU PRR Block
//

#define GPU_PRR_BLK_BASE       0x02CA0000
#define GPU_PRR_BLK_LENGTH     0x00010000

#endif