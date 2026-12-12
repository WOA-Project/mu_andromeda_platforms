/** @file
  QHYP port of core/systemdrivers/clock/hw/sdm1000/src/hyp/ClockPIL.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x857327a4
boolean
Clock_SetupProcessor (
  ClockProcessorType  eProcessorType
  )
{
  boolean  result;
  int      value;
  int      value2;
  int      value3;
  int      value4;
  int      value5;
  int      value6;
  int      value7;
  int      value8;
  int      value9;
  int      value10;
  int      value11;
  int      value12;
  int      value13;
  int      value14;
  int      value15;
  int      value16;
  int      value17;
  int      value18;
  int      value19;
  int      value20;
  int      value21;
  int      value22;
  int      value23;
  int      value24;
  int      value25;
  int      value26;
  int      value27;
  int      value28;
  int      value29;

  result = 0;
  switch (eProcessorType) {
    case CLOCK_PROCESSOR_LPASS:
      ((volatile uint32 *)0x145018ULL)[2045] = ((volatile uint32 *)0x145018ULL)[2045] & 0x80100006 | 1;
      if ((((volatile uint32 *)0x145018ULL)[2045] & 2) == 0) {
        value = 500;
        while ((((volatile uint32 *)0x145018ULL)[2045] & 0x80000000) != 0) {
          busywait (1u);
          if (!--value) {
            return 0;
          }
        }
      }

      ((volatile uint32 *)0x17014000ULL)[38] = ((volatile uint32 *)0x17014000ULL)[38] & 0x80000002 | 1;
      if ((((volatile uint32 *)0x17014000ULL)[38] & 2) == 0) {
        value5 = 500;
        while ((((volatile uint32 *)0x17014000ULL)[38] & 0x80000000) != 0) {
          busywait (1u);
          if (!--value5) {
            return 0;
          }
        }
      }

      ((volatile uint32 *)0x17014000ULL)[1] = 0;
      ((volatile uint32 *)0x17014000ULL)[0] = 1;
      while ((((volatile uint32 *)0x17014000ULL)[0] & 1) != 0) {
        busywait (1u);
      }

      ((volatile uint32 *)0x17014000ULL)[31744] = ((volatile uint32 *)0x17014000ULL)[31744] & 0x80000002 | 1;
      if ((((volatile uint32 *)0x17014000ULL)[31744] & 2) == 0) {
        value8 = 500;
        while ((((volatile uint32 *)0x17014000ULL)[31744] & 0x80000000) != 0) {
          busywait (1u);
          --value8;
          result = 0;
          if (!value8) {
            return result;
          }
        }
      }

      ((volatile uint32 *)0x17014000ULL)[18432] = ((volatile uint32 *)0x17014000ULL)[18432] & 0x80000002 | 1;
      if ((((volatile uint32 *)0x17014000ULL)[18432] & 2) == 0) {
        value10 = 500;
        while ((((volatile uint32 *)0x17014000ULL)[18432] & 0x80000000) != 0) {
          busywait (1u);
          --value10;
          result = 0;
          if (!value10) {
            return result;
          }
        }
      }

      (*(volatile uint32 *)0x17300038ULL)       = (*(volatile uint32 *)0x17300038ULL) & 0x80000000 | 1;
      (*(volatile uint32 *)0x1730003CULL)       = (*(volatile uint32 *)0x1730003CULL) & 0x80000000 | 1;
      (*(volatile uint32 *)0x17300020ULL)       = (*(volatile uint32 *)0x17300020ULL) & 0x80000000 | 1;
      ((volatile uint32 *)0x17014000ULL)[10240] = ((volatile uint32 *)0x17014000ULL)[10240] & 0x80007F03 | 0x10;
      ((volatile uint32 *)0x17014000ULL)[3078]  = ((volatile uint32 *)0x17014000ULL)[3078] & 0x80007F03 | 0x10;
      ((volatile uint32 *)0x17014000ULL)[4102]  = ((volatile uint32 *)0x17014000ULL)[4102] & 0x80007F03 | 0x10;
      ((volatile uint32 *)0x17014000ULL)[2086]  = ((volatile uint32 *)0x17014000ULL)[2086] & 0x80007F03 | 0x10;
      ((volatile uint32 *)0x17014000ULL)[54272] = ((volatile uint32 *)0x17014000ULL)[54272] & 0x80007F03 | 0x10;
      ((volatile uint32 *)0x17014000ULL)[54273] = ((volatile uint32 *)0x17014000ULL)[54273] & 0x80007F03 | 0x10;
      ((volatile uint32 *)0x17014000ULL)[59397] = ((volatile uint32 *)0x17014000ULL)[59397] & 0x80007F03 | 0x10;
      ((volatile uint32 *)0x17014000ULL)[59398] = ((volatile uint32 *)0x17014000ULL)[59398] & 0x80007F03 | 0x10;
      (*(volatile uint32 *)0x1700B000ULL)       = (*(volatile uint32 *)0x1700B000ULL) & 0xF8FF0FFF | 0x5000;
      result                                    = 1;
      break;
    case CLOCK_PROCESSOR_SSC:
      if ((((volatile uint32 *)0x163008ULL)[3] & 0x80000000) != 0) {
        ((volatile uint32 *)0x163008ULL)[3] = ((volatile uint32 *)0x163008ULL)[3] & 0x80000004 | 1;
      }

      ((volatile uint32 *)0x163008ULL)[0] = ((volatile uint32 *)0x163008ULL)[0] & 0x80107FF6 | 1;
      if ((((volatile uint32 *)0x163008ULL)[0] & 2) == 0) {
        value2 = 500;
        while ((((volatile uint32 *)0x163008ULL)[0] & 0x80000000) != 0) {
          busywait (1u);
          if (!--value2) {
            return 0;
          }
        }
      }

      value6                            = 500;
      (*(volatile uint32 *)0x163004ULL) = (*(volatile uint32 *)0x163004ULL) & 0x80100004 | 1;
      while (((*(volatile uint32 *)0x163004ULL) & 0x80000000) != 0) {
        busywait (1u);
        if (!--value6) {
          return 0;
        }
      }

      value11                             = 500;
      ((volatile uint32 *)0x163008ULL)[1] = ((volatile uint32 *)0x163008ULL)[1] & 0x80100004 | 1;
      while ((((volatile uint32 *)0x163008ULL)[1] & 0x80000000) != 0) {
        busywait (1u);
        if (!--value11) {
          return 0;
        }
      }

      value14                             = 500;
      ((volatile uint32 *)0x163008ULL)[2] = ((volatile uint32 *)0x163008ULL)[2] & 0x80100004 | 1;
      while ((((volatile uint32 *)0x163008ULL)[2] & 0x80000000) != 0) {
        busywait (1u);
        --value14;
        result = 0;
        if (!value14) {
          return result;
        }
      }

      ((volatile uint32 *)0x2B05014ULL)[20486] = ((volatile uint32 *)0x2B05014ULL)[20486] & 0x80000006 | 1;
      if ((((volatile uint32 *)0x2B05014ULL)[20486] & 2) == 0) {
        value17 = 500;
        while ((((volatile uint32 *)0x2B05014ULL)[20486] & 0x80000000) != 0) {
          busywait (1u);
          --value17;
          result = 0;
          if (!value17) {
            return result;
          }
        }
      }

      ((volatile uint32 *)0x2B05014ULL)[20485] = ((volatile uint32 *)0x2B05014ULL)[20485] & 0x80000006 | 1;
      if ((((volatile uint32 *)0x2B05014ULL)[20485] & 2) == 0) {
        value20 = 500;
        while ((((volatile uint32 *)0x2B05014ULL)[20485] & 0x80000000) != 0) {
          busywait (1u);
          --value20;
          result = 0;
          if (!value20) {
            return result;
          }
        }
      }

      value21                             = (*(volatile uint32 *)0x2400018ULL);
      ((volatile uint32 *)0x163008ULL)[6] = 0;
      busywait (0xFAu);
      ((volatile uint32 *)0x2B05014ULL)[3] = ((volatile uint32 *)0x2B05014ULL)[3] & 3;
      ((volatile uint32 *)0x2B05014ULL)[0] = ((volatile uint32 *)0x2B05014ULL)[0] & 3;
      ((volatile uint32 *)0x2B05014ULL)[1] = ((volatile uint32 *)0x2B05014ULL)[1] & 3;
      ((volatile uint32 *)0x2B05014ULL)[2] = ((volatile uint32 *)0x2B05014ULL)[2] & 3;
      busywait (0xC8u);
      ((volatile uint32 *)0x163008ULL)[6] = 1;
      busywait (0xC8u);
      (*(volatile uint32 *)0xC240008ULL) &= ~0x80000000;
      ((volatile uint32 *)0x163008ULL)[6] = 0;
      busywait (0xC8u);
      (*(volatile uint32 *)0xC2D1000ULL) = 1;
      busywait (0x64u);
      (*(volatile uint32 *)0xC2D1000ULL) = 0;
      busywait (0x64u);
      ((volatile uint32 *)0x2B05014ULL)[20486] = ((volatile uint32 *)0x2B05014ULL)[20486] & 0x80000006 | 1;
      if ((((volatile uint32 *)0x2B05014ULL)[20486] & 2) == 0) {
        value22 = 500;
        while ((((volatile uint32 *)0x2B05014ULL)[20486] & 0x80000000) != 0) {
          busywait (1u);
          --value22;
          result = 0;
          if (!value22) {
            return result;
          }
        }
      }

      ((volatile uint32 *)0x2B05014ULL)[20485] = ((volatile uint32 *)0x2B05014ULL)[20485] & 0x80000006 | 1;
      if ((((volatile uint32 *)0x2B05014ULL)[20485] & 2) == 0) {
        value25 = 500;
        while ((((volatile uint32 *)0x2B05014ULL)[20485] & 0x80000000) != 0) {
          busywait (1u);
          --value25;
          result = 0;
          if (!value25) {
            return result;
          }
        }
      }

      value26                                  = 500;
      ((volatile uint32 *)0x2B05014ULL)[21501] = ((volatile uint32 *)0x2B05014ULL)[21501] & 0x80007FF4 | 1;
      while ((((volatile uint32 *)0x2B05014ULL)[21501] & 0x80000000) != 0) {
        busywait (1u);
        --value26;
        result = 0;
        if (!value26) {
          return result;
        }
      }

      value29                                  = 500;
      ((volatile uint32 *)0x2B05014ULL)[21503] = ((volatile uint32 *)0x2B05014ULL)[21503] & 0x80000004 | 1;
      while ((((volatile uint32 *)0x2B05014ULL)[21503] & 0x80000000) != 0) {
        busywait (1u);
        --value29;
        result = 0;
        if (!value29) {
          return result;
        }
      }

      (*(volatile uint32 *)0x2400038ULL)       = (*(volatile uint32 *)0x2400038ULL) & 0x80000000 | 1;
      (*(volatile uint32 *)0x240003CULL)       = (*(volatile uint32 *)0x240003CULL) & 0x80000000 | 1;
      (*(volatile uint32 *)0x2400018ULL)       = value21 & 0xFFFF0002;
      (*(volatile uint32 *)0x2400020ULL)       = (*(volatile uint32 *)0x2400020ULL) & 0x80000000 | 1;
      (*(volatile uint32 *)0xC240008ULL)      |= 4u;
      ((volatile uint32 *)0x2B05014ULL)[26621] = ((volatile uint32 *)0x2B05014ULL)[26621] & 0x80000001 | 4;
      ((volatile uint32 *)0x2B05014ULL)[26622] = ((volatile uint32 *)0x2B05014ULL)[26622] & 0x80000003 | 4;
      ((volatile uint32 *)0x2B05014ULL)[26619] = 0;
      result                                   = 1;
      break;
    case CLOCK_PROCESSOR_SPSS:
      value3                                  = 500;
      ((volatile uint32 *)0x163008ULL)[15367] = ((volatile uint32 *)0x163008ULL)[15367] & 0x80100004 | 1;
      while ((((volatile uint32 *)0x163008ULL)[15367] & 0x80000000) != 0) {
        busywait (1u);
        if (!--value3) {
          return 0;
        }
      }

      ((volatile uint32 *)0x163008ULL)[15360] = ((volatile uint32 *)0x163008ULL)[15360] & 0x80100006 | 1;
      if ((((volatile uint32 *)0x163008ULL)[15360] & 2) == 0) {
        value9 = 500;
        while ((((volatile uint32 *)0x163008ULL)[15360] & 0x80000000) != 0) {
          busywait (1u);
          --value9;
          result = 0;
          if (!value9) {
            return result;
          }
        }
      }

      value13                                 = 500;
      ((volatile uint32 *)0x163008ULL)[15361] = ((volatile uint32 *)0x163008ULL)[15361] & 0x80100004 | 1;
      while ((((volatile uint32 *)0x163008ULL)[15361] & 0x80000000) != 0) {
        busywait (1u);
        if (!--value13) {
          return 0;
        }
      }

      value16                                 = 500;
      ((volatile uint32 *)0x163008ULL)[15358] = ((volatile uint32 *)0x163008ULL)[15358] & 0x80100004 | 1;
      while ((((volatile uint32 *)0x163008ULL)[15358] & 0x80000000) != 0) {
        busywait (1u);
        --value16;
        result = 0;
        if (!value16) {
          return result;
        }
      }

      value19                                 = 500;
      ((volatile uint32 *)0x163008ULL)[15364] = ((volatile uint32 *)0x163008ULL)[15364] & 0x80000004 | 1;
      while ((((volatile uint32 *)0x163008ULL)[15364] & 0x80000000) != 0) {
        busywait (1u);
        --value19;
        result = 0;
        if (!value19) {
          return result;
        }
      }

      value24                                 = 500;
      ((volatile uint32 *)0x163008ULL)[15359] = ((volatile uint32 *)0x163008ULL)[15359] & 0x80100004 | 1;
      while ((((volatile uint32 *)0x163008ULL)[15359] & 0x80000000) != 0) {
        busywait (1u);
        --value24;
        result = 0;
        if (!value24) {
          return result;
        }
      }

      ((volatile uint32 *)0x163008ULL)[6060036] = ((volatile uint32 *)0x163008ULL)[6060036] & 8 | 7;
      result                                    = 1;
      break;
    case CLOCK_PROCESSOR_TURING:
      ((volatile uint32 *)0x145018ULL)[0] = ((volatile uint32 *)0x145018ULL)[0] & 0x80100006 | 1;
      if ((((volatile uint32 *)0x145018ULL)[0] & 2) == 0) {
        value4 = 500;
        while ((((volatile uint32 *)0x145018ULL)[0] & 0x80000000) != 0) {
          busywait (1u);
          if (!--value4) {
            return 0;
          }
        }
      }

      value7                            = 500;
      (*(volatile uint32 *)0x10502CULL) = (*(volatile uint32 *)0x10502CULL) & 0x80100004 | 1;
      while (((*(volatile uint32 *)0x10502CULL) & 0x80000000) != 0) {
        busywait (1u);
        if (!--value7) {
          return 0;
        }
      }

      value12                           = 500;
      (*(volatile uint32 *)0x145010ULL) = (*(volatile uint32 *)0x145010ULL) & 0x80100004 | 1;
      while (((*(volatile uint32 *)0x145010ULL) & 0x80000000) != 0) {
        busywait (1u);
        if (!--value12) {
          return 0;
        }
      }

      value15                           = 500;
      (*(volatile uint32 *)0x145014ULL) = (*(volatile uint32 *)0x145014ULL) & 0x80100004 | 1;
      while (((*(volatile uint32 *)0x145014ULL) & 0x80000000) != 0) {
        busywait (1u);
        --value15;
        result = 0;
        if (!value15) {
          return result;
        }
      }

      value18                            = 500;
      (*(volatile uint32 *)0x8005098ULL) = (*(volatile uint32 *)0x8005098ULL) & 0x80000004 | 1;
      while (((*(volatile uint32 *)0x8005098ULL) & 0x80000000) != 0) {
        busywait (1u);
        --value18;
        result = 0;
        if (!value18) {
          return result;
        }
      }

      (*(volatile uint32 *)0x8005004ULL)     &= 0x11001Fu;
      value23                                 = 500;
      ((volatile uint32 *)0x8009000ULL)[7168] = ((volatile uint32 *)0x8009000ULL)[7168] & 0x80000004 | 1;
      while ((((volatile uint32 *)0x8009000ULL)[7168] & 0x80000000) != 0) {
        busywait (1u);
        --value23;
        result = 0;
        if (!value23) {
          return result;
        }
      }

      ((volatile uint32 *)0x8009000ULL)[0] = ((volatile uint32 *)0x8009000ULL)[0] & 0x80000006 | 1;
      if ((((volatile uint32 *)0x8009000ULL)[0] & 2) == 0) {
        value27 = 500;
        while ((((volatile uint32 *)0x8009000ULL)[0] & 0x80000000) != 0) {
          busywait (1u);
          --value27;
          result = 0;
          if (!value27) {
            return result;
          }
        }
      }

      value28                                 = 500;
      ((volatile uint32 *)0x8009000ULL)[2048] = ((volatile uint32 *)0x8009000ULL)[2048] & 0x80000004 | 1;
      while ((((volatile uint32 *)0x8009000ULL)[2048] & 0x80000000) != 0) {
        busywait (1u);
        --value28;
        result = 0;
        if (!value28) {
          return result;
        }
      }

      ((volatile uint32 *)0x8009000ULL)[777230] = ((volatile uint32 *)0x8009000ULL)[777230] & 0x80000000 | 1;
      ((volatile uint32 *)0x8009000ULL)[777231] = ((volatile uint32 *)0x8009000ULL)[777231] & 0x80000000 | 1;
      ((volatile uint32 *)0x8009000ULL)[777224] = ((volatile uint32 *)0x8009000ULL)[777224] & 0x80000000 | 1;
      result                                    = 1;
      break;
    default:
      return result;
  }

  return result;
}

// Original: 0x857331bc
boolean
Clock_EnableProcessor (
  ClockProcessorType  eProcessorType
  )
{
  boolean  result;
  int      nQ6SequenceTimeout;

  result             = 0;
  nQ6SequenceTimeout = 200000;
  switch (eProcessorType) {
    case CLOCK_PROCESSOR_LPASS:
      (*(volatile uint32 *)0x17300400ULL) = 1;
      (*(volatile uint32 *)0x17300404ULL) = 1;
      if (((*(volatile uint32 *)0x17300408ULL) & 1) == 0) {
        do {
          --nQ6SequenceTimeout;
          busywait (5u);
        } while (nQ6SequenceTimeout && ((*(volatile uint32 *)0x17300408ULL) & 1) == 0);
      }

      goto LABEL_14;
    case CLOCK_PROCESSOR_SSC:
      (*(volatile uint32 *)0x2400400ULL) = 1;
      (*(volatile uint32 *)0x2400404ULL) = 1;
      if (((*(volatile uint32 *)0x2400408ULL) & 1) == 0) {
        do {
          --nQ6SequenceTimeout;
          busywait (5u);
        } while (nQ6SequenceTimeout && ((*(volatile uint32 *)0x2400408ULL) & 1) == 0);
      }

      goto LABEL_14;
    case CLOCK_PROCESSOR_SPSS:
      ((volatile uint32 *)0x163008ULL)[6060036] = ((volatile uint32 *)0x163008ULL)[6060036] & 7 | 8;
      return 1;
    case CLOCK_PROCESSOR_TURING:
      ((volatile uint32 *)0x8009000ULL)[777472] = 1;
      busywait (5u);
      ((volatile uint32 *)0x8009000ULL)[777473] = 1;
      if ((((volatile uint32 *)0x8009000ULL)[777474] & 1) == 0) {
        do {
          --nQ6SequenceTimeout;
          busywait (5u);
        } while (nQ6SequenceTimeout && (((volatile uint32 *)0x8009000ULL)[777474] & 1) == 0);
      }

LABEL_14:
      busywait (5u);
      result = 1;
      break;
    default:
      return result;
  }

  return result;
}

// Original: 0x857332f8
boolean
Clock_ResetProcessor (
  ClockProcessorType  eProcessorType
  )
{
  boolean  ret;
  int      value;

  ret   = 0;
  value = 200000;
  switch (eProcessorType) {
    case CLOCK_PROCESSOR_LPASS:
      ret                                     = 1;
      (*(volatile uint32 *)0x1730001CULL)     = 1;
      ((volatile uint32 *)0x145018ULL)[2045] &= 0x80100006;
      if (((((volatile uint32 *)0x163008ULL)[7863298] & 1) != 0) && ((((volatile uint32 *)0x163008ULL)[7863296] & 1) == 0)) {
        ((volatile uint32 *)0x163008ULL)[7863294] = 1;
        if ((((volatile uint32 *)0x163008ULL)[7863295] & 1) == 0) {
          do {
            busywait (5u);
            --value;
          } while (value && (((volatile uint32 *)0x163008ULL)[7863295] & 1) == 0);
        }
      }

      (*(volatile _DWORD *)0xB2E0100ULL) = (*(volatile uint32 *)0xB2E0100ULL) & 0x3FB | 4;
      (*(volatile uint32 *)0xC2D0000ULL) = 1;
      busywait (0xC8u);
      busywait (0x2710u);
      ((volatile uint32 *)0x163008ULL)[7863294] = 0;
      (*(volatile _DWORD *)0xB2E0100ULL)        = (*(volatile uint32 *)0xB2E0100ULL) & 0x3FB;
      (*(volatile uint32 *)0xC2D0000ULL)        = 0;
      goto LABEL_21;
    case CLOCK_PROCESSOR_SSC:
      (*(volatile uint32 *)0xC240008ULL) &= ~4u;
      if (((((volatile uint32 *)0x163008ULL)[7867394] & 1) != 0) && ((((volatile uint32 *)0x163008ULL)[7867392] & 1) == 0)) {
        ((volatile uint32 *)0x163008ULL)[7867390] = 1;
        if ((((volatile uint32 *)0x163008ULL)[7867391] & 1) == 0) {
          do {
            busywait (5u);
            --value;
          } while (value && (((volatile uint32 *)0x163008ULL)[7867391] & 1) == 0);
        }
      }

      ret                                 = 1;
      (*(volatile uint32 *)0xC240008ULL) |= 0x80000000;
      ((volatile uint32 *)0x163008ULL)[6] = 1;
      memory_barrier ();
      busywait (0xC8u);
      (*(volatile _DWORD *)0xB2E0100ULL) = (*(volatile uint32 *)0xB2E0100ULL) & 0x3F7 | 8;
      (*(volatile uint32 *)0xC2D1000ULL) = 1;
      memory_barrier ();
      busywait (0xC8u);
      busywait (0x2710u);
      ((volatile uint32 *)0x163008ULL)[7867390] = 0;
      (*(volatile _DWORD *)0xB2E0100ULL)        = (*(volatile uint32 *)0xB2E0100ULL) & 0x3F7;
      (*(volatile uint32 *)0xC2D1000ULL)        = 0;
      memory_barrier ();
      busywait (0xC8u);
      ((volatile uint32 *)0x163008ULL)[6] = 0;
      memory_barrier ();
      goto LABEL_21;
    case CLOCK_PROCESSOR_SPSS:
      ret                                       = 1;
      ((volatile uint32 *)0x163008ULL)[6060036] = ((volatile uint32 *)0x163008ULL)[6060036] & 7;
      ((volatile uint32 *)0x163008ULL)[6061061] = 1;
      (*(volatile uint32 *)0xC2D2000ULL)        = 1;
      busywait (0xC8u);
      ((volatile uint32 *)0x163008ULL)[6060039] = -1;
      (*(volatile uint32 *)0xC2D2000ULL)        = 0;
      ((volatile uint32 *)0x163008ULL)[6064134] = 57005;
      return ret;
    case CLOCK_PROCESSOR_TURING:
      ret                                       = 1;
      ((volatile uint32 *)0x8009000ULL)[777223] = 1;
      ((volatile uint32 *)0x145018ULL)[0]      &= 0x80100006;
      if ((((volatile uint32 *)0x163008ULL)[7881729] & 1) == 0) {
        return ret;
      }

      if ((((volatile uint32 *)0x163008ULL)[7881728] & 1) == 0) {
        ((volatile uint32 *)0x163008ULL)[7881726] = 1;
        if ((((volatile uint32 *)0x163008ULL)[7881727] & 1) == 0) {
          do {
            busywait (5u);
            --value;
          } while (value && (((volatile uint32 *)0x163008ULL)[7881727] & 1) == 0);
        }
      }

      ret                                = 1;
      (*(volatile _DWORD *)0xB2E0100ULL) = (*(volatile uint32 *)0xB2E0100ULL) & 0x2FF | 0x100;
      (*(volatile uint32 *)0xC2E0000ULL) = 1;
      busywait (0xC8u);
      busywait (0x2710u);
      ((volatile uint32 *)0x163008ULL)[7881726] = 0;
      (*(volatile _DWORD *)0xB2E0100ULL)        = (*(volatile uint32 *)0xB2E0100ULL) & 0x2FF;
      (*(volatile uint32 *)0xC2E0000ULL)        = 0;
LABEL_21:
      busywait (0xC8u);
      return ret;
    default:
      return ret;
  }
}
