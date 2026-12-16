/** @file
  QHYP port of core/peripherals/src/video/sdm855/video_arch.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  Video (Venus) chipset layer: secure SID registers, hardware version, halt,
  firmware / CPA / non-pixel range programming and clock enable.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x85720a6c
void
video_program_sec_sid_registers (
  void
  )
{
  (*(volatile uint32 *)0xAAE3084ULL) = 3;
  (*(volatile uint32 *)0xAAE3050ULL) = 1344;
  (*(volatile uint32 *)0xAAE3054ULL) = 270;
  (*(volatile uint32 *)0xAAE3058ULL) = 46;
  (*(volatile uint32 *)0xAAE306CULL) = 3800;
  (*(volatile uint32 *)0xAAE3070ULL) = 12600;
  (*(volatile uint32 *)0xAAE3078ULL) = 1600;
  (*(volatile uint32 *)0xAAE3088ULL) = 0;
  (*(volatile uint32 *)0xAAE308CULL) = 0;
  (*(volatile uint32 *)0xAAE304CULL) = 1;
  (*(volatile uint32 *)0xAAE3028ULL) = 1;
}

// Original: 0x85720af0
uint32_t
pil_video_read_hw_ver (
  void
  )
{
  return (*(volatile uint32 *)0xAAE0000ULL);
}

// Original: 0x85720afc
void
pil_video_halt (
  void
  )
{
  (*(volatile uint32 *)0xAAE3000ULL) = 16;
}

// Original: 0x85720b14
_Bool
pil_video_is_halted (
  void
  )
{
  return ((*(volatile uint32 *)0xAAE3000ULL) >> 4) & 1;
}

// Original: 0x85720b28
void
pil_video_program_fw_vars (
  uintnt  fw_start,
  uintnt  fw_end
  )
{
  (*(volatile uint32 *)0xAAE1028ULL) = fw_start;
  (*(volatile uint32 *)0xAAE102CULL) = fw_end;
}

// Original: 0x85720b3c
void
pil_video_program_cpa_vars (
  uintnt  cpa_start,
  uintnt  cpa_end
  )
{
  (*(volatile uint32 *)0xAAE1020ULL) = cpa_start;
  (*(volatile uint32 *)0xAAE1024ULL) = cpa_end;
}

// Original: 0x85720b50
void
pil_video_program_nonpix_vars (
  uintnt  nonpix_start,
  uintnt  nonpix_end
  )
{
  (*(volatile uint32 *)0xAAE1030ULL) = nonpix_start;
  (*(volatile uint32 *)0xAAE1034ULL) = nonpix_end;
  (*(volatile uint32 *)0xAAE3004ULL) = 0;
  (*(volatile uint32 *)0xAAE1000ULL) = 0;
  (*(volatile uint32 *)0xAAE1004ULL) = 0;
  (*(volatile uint32 *)0xAAE1008ULL) = 0;
  (*(volatile uint32 *)0xAAE100CULL) = 0;
  (*(volatile uint32 *)0xAAE1010ULL) = 0;
  (*(volatile uint32 *)0xAAE1014ULL) = 0;
  (*(volatile uint32 *)0xAAE1018ULL) = 0;
  (*(volatile uint32 *)0xAAE101CULL) = 0;
  (*(volatile uint32 *)0xAAE1040ULL) = 0;
  (*(volatile uint32 *)0xAAE1044ULL) = 0;
  (*(volatile uint32 *)0xAAE1048ULL) = 0;
  (*(volatile uint32 *)0xAAE104CULL) = 0;
  (*(volatile uint32 *)0xAAE1050ULL) = 0;
  (*(volatile uint32 *)0xAAE1054ULL) = 0;
  (*(volatile uint32 *)0xAAE1058ULL) = 0;
  (*(volatile uint32 *)0xAAE105CULL) = 0;
  (*(volatile uint32 *)0xAAE1114ULL) = 0;
  (*(volatile uint32 *)0xAAE1118ULL) = 0;
  (*(volatile uint32 *)0xAAE111CULL) = 0;
  (*(volatile uint32 *)0xAAE1120ULL) = 0;
  (*(volatile uint32 *)0xAAE1124ULL) = 0;
  (*(volatile uint32 *)0xAAE1128ULL) = 0;
  (*(volatile uint32 *)0xAAE112CULL) = 0;
  (*(volatile uint32 *)0xAAE1130ULL) = 0;
  (*(volatile uint32 *)0xAAE1134ULL) = 0;
  (*(volatile uint32 *)0xAAE1138ULL) = 0;
  (*(volatile uint32 *)0xAAE113CULL) = 0;
  (*(volatile uint32 *)0xAAE1140ULL) = 0;
  (*(volatile uint32 *)0xAAE1144ULL) = 0;
  (*(volatile uint32 *)0xAAE1148ULL) = 0;
  (*(volatile uint32 *)0xAAE114CULL) = 0;
  (*(volatile uint32 *)0xAAE1150ULL) = 0;
}

/**
  Enables the video clocks needed for PIL; nothing to do on this target.

  Original: 0x85720bf0
**/
void
pil_video_enable_clocks (
  void
  )
{
}

// Original: 0x85720bf4
void
pil_video_enable (
  void
  )
{
  (*(volatile uint32 *)0xAAE2010ULL) = 0;
  (*(volatile uint32 *)0xAAE2000ULL) = 0;
  (*(volatile uint32 *)0xAAE3000ULL) = 0;
}
