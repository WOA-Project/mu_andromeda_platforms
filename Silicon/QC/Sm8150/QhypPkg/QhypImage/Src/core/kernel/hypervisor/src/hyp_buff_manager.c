/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_buff_manager.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//

/* 0x8575ac48 HYP_RW */
void  *hyp_buffer_region_base = hyp_alloc_region;

/* 0x85775f00 HYP_RW */
hyp_addr_range_info_t  hyp_region_list_arch;

/* 0x858a33f8 HYP_ZI */
uint32  hyp_buff_bit_mask_physical_mem[4];

/* 0x858e5000 HYP_BUFF_CODE
 * Port: hyp_alloc_region is the fixed QHYP_BUFF_ALLOC_BASE (see QhypLayout.h). */

//
// Code
//

// Original: 0x85718b2c
void
hyp_buff_region_init (
  void
  )
{
  hyp_region_list_arch.size       = 0x80000;
  hyp_region_list_arch.addr_start = (uint64)hyp_buffer_region_base;
}

// Original: 0x85718b4c
uint64
hyp_allocate_pages_aligned (
  uint32  len
  )
{
  uint32      value;
  uint32      value2;
  signed int  value3;
  uint32      value4;
  uint64      addr_start;
  signed int  value5;
  int         value6;
  int         value7;
  int         value8;
  int         value9;
  int         value10;
  int64       value11;
  uint32      value12;
  char        byteValue;

  value = len - 1;
  if (len - 1 >= 0x80000) {
    hyp_log (3u, "invalid size specified in hyp buff allocation");
    return 0;
  }

  value2     = 0;
  value3     = 0;
  value4     = 0;
  addr_start = hyp_region_list_arch.addr_start;
  value5     = value >> 12;
  value6     = (value >> 12) + 1;
  value7     = 0x7FFFFFFF;
  value8     = -1;
  do {
    if ((hyp_buff_bit_mask_physical_mem[value2 >> 5] & (1 << (value2 & 0x1F))) != 0) {
      if ((value3 <= value5) || (value9 = value3 - value6, (value3 - value6 >= value7))) {
        value3 = 0;
      } else {
        value3 = 0;
        value7 = value9;
        value8 = value4;
      }
    } else {
      if (!value3) {
        value4 = value2;
      }

      ++value3;
    }
  } while (value2++ != (hyp_region_list_arch.size - 1) >> 12);

  if ((value3 - value6 >= value7) || (value3 <= value5)) {
    value4 = value8;
  }

  if ((value4 & 0x80000000) != 0) {
    hyp_log (3u, "No Space left in memory bitmask");
    return 0;
  }

  value10 = 0;
  value11 = (int)(value4 << 12);
  do {
    value12   = value4 >> 5;
    byteValue = value4 & 0x1F;
    ++value10;
    ++value4;
    hyp_buff_bit_mask_physical_mem[value12] |= 1 << byteValue;
  } while (value10 != value6);

  return addr_start + value11;
}

// Original: 0x85718c7c
int
hyp_free_pages_aligned (
  uint64  addr,
  uint32  len
  )
{
  int64   value;
  uint64  value2;
  int64   value3;
  uint32  value4;
  int     value5;
  bool    flag;

  if (addr && len && (len <= ~addr)) {
    if (  (hyp_region_list_arch.addr_start <= addr)
       && (len + addr <= hyp_region_list_arch.addr_start + hyp_region_list_arch.size))
    {
      value  = 0;
      value2 = (addr - hyp_region_list_arch.addr_start) >> 12;
      while (1) {
        value3 = (uint32)(value2 + value) >> 5;
        value4 = hyp_buff_bit_mask_physical_mem[value3];
        value5 = 1 << ((value2 + value) & 0x1F);
        if ((value4 & value5) == 0) {
          break;
        }

        flag                                   = value++ < (len - 1) >> 12;
        hyp_buff_bit_mask_physical_mem[value3] = value4 & ~value5;
        if (!flag) {
          return 0;
        }
      }

      hyp_log (4u, "Attempt to Double Free in hyp_free_pages_aligned!");
    } else {
      hyp_log (3u, "Bad Input params alignment?");
    }

    return 18;
  } else {
    hyp_log (3u, "address and/or length params cannot be NULL or length causing integer overflow");
    return 16;
  }
}
