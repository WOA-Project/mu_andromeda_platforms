/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_smc_ac.c (SC8180X hyp.elf, TZ.XF.5.7).

  ADSP secure channel table. The ADSP sees a table of shared heap ranges
  (hyp_adsp_secure_channel_pointer, ADSP_TABLE_SLOTS entries) that is filled
  in when memory is hyp_assign'ed to it. The hypervisor keeps a private copy
  (hyp_adsp_local_table) to detect tampering before reusing or clearing a
  slot.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define ADSP_TABLE_SLOTS  170

//
// HLOS passes the IPA list as a raw buffer; stock reads it with byte loads
// (no alignment assumed), which this packed view reproduces.
//
typedef struct {
  uint64    IPAaddr;
  uint64    IPAsize;
} __attribute__ ((packed)) hyp_ipa_info_unaligned_t;

//
// Data
//

/* 0x857753b8 HYP_RW */
local_hyp_table_entry_t  hyp_adsp_local_table[170];

/* 0x85775e58 HYP_RW */
secure_adsp_table_entry_t  *hyp_adsp_secure_channel_pointer;

/* 0x85775e80 HYP_RW */
hyp_mutex_t  adsp_table_mutex;

//
// Code
//

/**
  Hook for target-specific validation of hyp_assign requests: accepts all.

  Original: 0x85718098
**/
int
qhee_hyp_assign_pre_validation (
  const hyp_memprot_ipa_info_t         *IPAinfo_hyp,
  uint32_t                             IPAinfolistsize,
  const uint32_t                       *srcVMlist_hyp,
  uint32_t                             srcVMlistsize,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist_hyp,
  uint32_t                             dstVMlistsize
  )
{
  return 0;
}

/**
  Copy IPA ranges into the given slots of both ADSP tables.

  @param[in]  IPAinfo      Ranges to record (raw HLOS buffer).
  @param[in]  num_entries  Number of ranges.
  @param[in]  index_array  Slot for each range.

  Original: 0x857180a0
**/
void
hyp_populate_table_entries (
  const hyp_memprot_ipa_info_t  *IPAinfo,
  uint32                        num_entries,
  uint32                        *index_array
  )
{
  const hyp_ipa_info_unaligned_t  *ipa;
  secure_adsp_table_entry_t       *secure_table;
  uint32                          i;
  uint32                          slot;
  uint64                          address;
  uint64                          size;

  ipa          = (const hyp_ipa_info_unaligned_t *)IPAinfo;
  secure_table = hyp_adsp_secure_channel_pointer;
  for (i = 0; i < num_entries; i++) {
    slot    = index_array[i];
    address = ipa[i].IPAaddr;
    size    = ipa[i].IPAsize;

    secure_table[slot].address         = address;
    hyp_adsp_local_table[slot].address = address;
    secure_table[slot].size            = size;
    hyp_adsp_local_table[slot].size    = size;
  }
}

/**
  Clear the given slots of both ADSP tables.

  Original: 0x85718174
**/
void
hyp_clear_table_entries (
  uint32  num_entries,
  uint32  *index_array
  )
{
  int64                      i;
  secure_adsp_table_entry_t  *secure_table;
  int                        slot;
  local_hyp_table_entry_t    *local_entry;
  secure_adsp_table_entry_t  *secure_entry;

  if (num_entries) {
    i            = 0;
    secure_table = hyp_adsp_secure_channel_pointer;
    do {
      slot = *index_array++;
      ++i;
      local_entry           = &hyp_adsp_local_table[slot];
      secure_entry          = &secure_table[slot];
      local_entry->address  = 0;
      local_entry->size     = 0;
      secure_entry->address = 0;
      secure_entry->size    = 0;

      //
      // Clears is_old_entry and is_done with one store.
      //
      *(_QWORD *)&secure_entry->is_old_entry = 0;
    } while (i != num_entries);
  }
}

/**
  Return TRUE if the private copy of a slot holds the given range.

  Original: 0x857181bc
**/
boolean
hyp_verify_local_table_entry (
  uint64  address,
  uint64  size,
  uint32  index
  )
{
  return hyp_adsp_local_table[index].address == address && hyp_adsp_local_table[index].size == size;
}

/**
  Record ranges assigned to the ADSP in free slots of the secure channel table.

  A slot is free when it is empty in the ADSP-visible table; its private copy
  must be empty too, otherwise the table was tampered with.

  @param[in]  IPAinfo          Ranges to add (raw HLOS buffer).
  @param[in]  IPAinfolistsize  Size of IPAinfo in bytes (16 per range).

  @retval 0   All ranges recorded.
  @retval 1   The ADSP table does not match the private copy.
  @retval 15  Not enough free slots.

  Original: 0x857181f4
**/
uint32
hyp_add_shared_heap_entry (
  const hyp_memprot_ipa_info_t  *IPAinfo,
  uint32                        IPAinfolistsize
  )
{
  uint64                     num_entries;
  uint32                     *free_slots;
  uint64                     entry;
  uint32                     next_slot;
  int                        found;
  uint64                     slot;
  secure_adsp_table_entry_t  *secure_table;
  uint32                     ret;

  //
  // Stock allocates the slot list on the stack (a VLA); it must really be
  // reserved because hyp_populate_table_entries runs below it.
  //
  num_entries = IPAinfolistsize >> 4;
  free_slots  = __builtin_alloca (sizeof (uint32) * (uint32)num_entries);

  hyp_mutex_lock ((uint32 *)&adsp_table_mutex.lock);
  if ((uint32)num_entries) {
    entry        = 0;
    next_slot    = 0;
    found        = 0;
    secure_table = hyp_adsp_secure_channel_pointer;
    while (1) {
      if (next_slot < ADSP_TABLE_SLOTS) {
        slot = next_slot;
        while (secure_table[slot].address || secure_table[slot].size) {
          ++slot;
          if (slot >= ADSP_TABLE_SLOTS) {
            next_slot = slot;
            goto NextEntry;
          }
        }

        if (hyp_adsp_local_table[slot].address || hyp_adsp_local_table[slot].size) {
          hyp_log (3u, "ADSP Table: Mismatch with Hyp copy at index %d, possible corruption !", slot);
          ret = 1;
          goto Unlock;
        }

        next_slot         = slot + 1;
        free_slots[entry] = slot;
        ++found;
      }

NextEntry:
      ++entry;
      if (entry >= num_entries) {
        goto CheckFound;
      }
    }
  }

  found = 0;
CheckFound:
  if (found == (uint32)num_entries) {
    hyp_populate_table_entries (IPAinfo, num_entries, free_slots);
    ret = 0;
  } else {
    hyp_log (3u, "ADSP Table: Could not populate requested number of entries %d - only populated %d entries!", num_entries, found);
    ret = 15;
  }

Unlock:
  hyp_mutex_unlock ((uint32 *)&adsp_table_mutex.lock);
  return ret;
}

/**
  Clear the secure channel slots that hold the given ranges.

  Every matching slot must be unchanged in the private copy and marked done
  by the ADSP.

  @param[in]  IPAinfo          Ranges to remove (raw HLOS buffer).
  @param[in]  IPAinfolistsize  Size of IPAinfo in bytes (16 per range).

  @retval 0    All ranges cleared.
  @retval 20   A slot is still in use or was tampered with.
  @retval 118  Not all ranges were found.

  Original: 0x85718374
**/
uint32
hyp_remove_shared_heap_entry (
  const hyp_memprot_ipa_info_t  *IPAinfo,
  uint32                        IPAinfolistsize
  )
{
  uint64                          num_entries;
  uint32                          *slots;
  const hyp_ipa_info_unaligned_t  *ipa;
  secure_adsp_table_entry_t       *secure_table;
  secure_adsp_table_entry_t       *secure_entry;
  uint32                          slot;
  int                             removed;
  uint64                          i;
  uint32                          ret;

  //
  // Slot list on the stack, as stock (a VLA).
  //
  num_entries = IPAinfolistsize >> 4;
  slots       = __builtin_alloca (sizeof (uint32) * (uint32)num_entries);
  ipa         = (const hyp_ipa_info_unaligned_t *)IPAinfo;

  hyp_mutex_lock ((uint32 *)&adsp_table_mutex.lock);
  secure_table = hyp_adsp_secure_channel_pointer;
  removed      = 0;
  slot         = 0;
  do {
    if ((uint32)num_entries) {
      //
      // Is this slot one of the ranges being removed?
      //
      secure_entry = &secure_table[slot];
      for (i = 0; secure_entry->address != ipa[i].IPAaddr || secure_entry->size != ipa[i].IPAsize; ) {
        ++i;
        if (i >= num_entries) {
          goto NextSlot;
        }
      }

      if (  (hyp_adsp_local_table[slot].address != secure_entry->address)
         || (hyp_adsp_local_table[slot].size != secure_entry->size)
         || (secure_entry->is_done != 1))
      {
        hyp_log (3u, "ADSP Table: Attempt to clear entry at index %d while it is in use!", slot);
        ret = 20;
        goto Unlock;
      }

      slots[i] = slot;
      ++removed;
    }

NextSlot:
    ++slot;
  } while (slot < ADSP_TABLE_SLOTS);

  if (removed == (uint32)num_entries) {
    hyp_clear_table_entries (num_entries, slots);
    ret = 0;
  } else {
    hyp_log (3u, "ADSP Table: Could not find requested number of entries %d - only removed %d entries!", num_entries, removed);
    ret = 118;
  }

Unlock:
  hyp_mutex_unlock ((uint32 *)&adsp_table_mutex.lock);
  return ret;
}
