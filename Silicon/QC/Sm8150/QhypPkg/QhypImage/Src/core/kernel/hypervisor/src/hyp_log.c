/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_log.c (SC8180X hyp.elf, TZ.XF.5.7).

  Hypervisor DIAG log: a text ring in QHYP_LOG_AREA (published in IMEM),
  the _doprnt formatter, the SMC trace log, and the lower-EL abort report
  that also stores the faulting context in the SDI crash dump.

  The #if QHYP_SDM855 parts follow the SM8150 hyp.elf (TZ.XF.5.2-577283) instead.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static void
cnputc (
  char         ch,
  vm_offset_t  bogus
  );

static void
hyp_populate_context_dump_in_diag (
  uint64                    cpu_id,
  sdi_cpu64_ctxt_regs_type  *regs_p
  );

//
// The DIAG log (QHYP_LOG_AREA, published in IMEM) starts with a
// hyp_diag_log_t header followed by the text ring at offset 0x200.
//
#define HYP_DIAG_LOG          ((hyp_diag_log_t *)hyp_log_area)
#define HYP_DIAG_LOG_MAGIC    0x6879706D   // "hypm"
#define HYP_DIAG_RING_OFFSET  0x200
#define HYP_DIAG_LOG_CPUS     8

#define HYP_DIAG_LOG_IMEM_ADDR  0x146BFB30u /* IMEM: DIAG log address */
#define HYP_DIAG_LOG_IMEM_SIZE  0x146BFB34u /* IMEM: DIAG log size */
#define HYP_DIAG_LOG_IMEM_LEN   0x2000u

#define SPSR_MODE_MASK     0x1Fu
#define SPSR_MODE_AARCH32  0x10u

#define ESR_EC_SHIFT     26
#define ESR_EC_IABT_LOW  0x20u
#define ESR_EC_IABT_CUR  0x21u
#define ESR_EC_DABT_LOW  0x24u
#define ESR_EC_DABT_CUR  0x25u

#define ABORT_TYPE_DATA         0u
#define ABORT_TYPE_INSTRUCTION  1u
#define ABORT_TYPE_OTHER        2u

#define ESR_ISS_WNR  0x40u

#define TZ_SECURE_WDOG_TRIGGER_ID     0x02000108u
#define TZ_SECURE_WDOG_TRIGGER_PARAM  1u

//
// SDI (system debug image) dump table, published in IMEM.
//
#define SDI_IMEM_BASE             0x146BF000u
#define SDI_IMEM_DUMP_TABLE_ADDR  0x146BF010u
#define SDI_MAP_SIZE              0x1000u
#define SDI_APPS_TABLE_ENTRY      0
#define SDI_DUMP_DATA_VERSION     0x13u
#define SDI_DUMP_DATA_MAGIC       0x42445953u  /* "SYDB" */

//
// Data
//
static char                      _doprnt_digits[17];
static hyp_smc_log_regs_t        hyp_smc_log[256];
static hyp_diag_log_t            *g_pHyp_log;
static boolean                   hyp_logging_initialized;
static hyp_mutex_t               log_lock;
static sdi_cpu64_ctxt_regs_type  *hyp_reg_dump[8];
static hyp_mutex_t               hyp_smc_log_lock;
static uint32                    hyp_smc_log_idx;

/* No address: declared in the stock debug info, not placed in the image. */
volatile char  input_port;

/* No address: declared in the stock debug info, not placed in the image. */
volatile char  output_port;

/* 0x85741260 HYP_CODE1 */
const char  lvl_string[4][10] = {
  "0th level",
  "1st level",
  "2nd level",
  "3rd level"
};

/* 0x85741288 HYP_CODE1 */
const char  abort_string[12][40] = {
  "Address size fault",
  "Translation fault",
  "Access flag fault",
  "Permission fault",
  "Sync Ext Abt, non wlk",
  "Sync Ext Abt, tbl wlk",
  "Sync parity err, non wlk",
  "Sync parity err, tbl wlk",
  "",
  "Alignment fault",
  "TLB conflict abort"
};

/* 0x85741501 HYP_CODE1 */
static char  _doprnt_digits[17] = "0123456789abcdef";

/* 0x8575abe0 HYP_RW */
volatile uint32  *qtimer_counter_low_addr = (void *)0x17c23000ULL;

/* 0x8575abe8 HYP_RW */
volatile uint32  *qtimer_counter_high_addr = (void *)0x17c23004ULL;

/* 0x85792000 HYP_ZI */
static hyp_smc_log_regs_t  hyp_smc_log[256];

/* 0x858a2d00 HYP_ZI */
boolean_t  _doprnt_truncates;

/* 0x858a2d08 HYP_ZI */
static hyp_diag_log_t  *g_pHyp_log;

/* 0x858a2d10 HYP_ZI */
static boolean  hyp_logging_initialized;

/* 0x858a2d80 HYP_ZI */
static hyp_mutex_t  log_lock;

/* 0x858a2e00 HYP_ZI */
static sdi_cpu64_ctxt_regs_type  *hyp_reg_dump[8];

/* 0x858a2e80 HYP_ZI */
static hyp_mutex_t  hyp_smc_log_lock;

/* 0x858a2f00 HYP_ZI */
static uint32  hyp_smc_log_idx;

/* 0x858e3000 HYP_LOG
 * Port: hyp_log_area is the fixed QHYP_LOG_AREA (see QhypLayout.h). */

//
// Code
//

/**
  Print an unsigned number in the given base (Mach printnum).

  Portable reimplementation; behaviour matches the stock disassembly.

  Original: 0x85714568
**/
void
printnum (
  uint64 u,
  int base,
  void ( *putc )(char, vm_offset_t),
  vm_offset_t putc_arg
  )
{
  char  buf[66];
  char  *p = &buf[sizeof (buf) - 1];

  do {
    *p-- = _doprnt_digits[u % (uint64)base];
    u   /= (uint64)base;
  } while (u != 0);

  while (++p != &buf[sizeof (buf)]) {
    putc (*p, putc_arg);
  }
}

/**
  Formatted output engine (Mach _doprnt), as compiled in the stock hyp.elf.

  Portable reimplementation (the Windows AArch64 va_list differs):
    - every integer argument is fetched as a 64-bit value ('l' is ignored),
    - _doprnt_truncates truncates d/o/u/x/z/r/n conversions to 32 bits,
    - 'b' and 'B' behave identically (no bit-number inversion for 'B'),
    - string precision limits output; field width is padding only.

  Original: 0x85714640
**/
void
_doprnt (
  char *fmt,
  va_list *argp,
  void ( *putc )(char, vm_offset_t),
  int radix,
  vm_offset_t putc_arg
  )
{
  int        length;
  int        prec;
  boolean_t  ladjust;
  char       padc;
  int64      n;
  uint64     u;
  int        plus_sign;
  int        sign_char;
  boolean_t  altfmt, truncate;
  int        base;
  char       c;

  while ((c = *fmt) != '\0') {
    if (c != '%') {
      putc (c, putc_arg);
      fmt++;
      continue;
    }

    fmt++;

    length    = 0;
    prec      = -1;
    ladjust   = FALSE;
    padc      = ' ';
    plus_sign = 0;
    sign_char = 0;
    altfmt    = FALSE;

    while (TRUE) {
      c = *fmt;
      if (c == '#') {
        altfmt = TRUE;
      } else if (c == '-') {
        ladjust = TRUE;
      } else if (c == '+') {
        plus_sign = '+';
      } else if (c == ' ') {
        if (plus_sign == 0) {
          plus_sign = ' ';
        }
      } else {
        break;
      }

      fmt++;
    }

    if (c == '0') {
      padc = '0';
      c    = *++fmt;
    }

    if ((c >= '0') && (c <= '9')) {
      while ((c >= '0') && (c <= '9')) {
        length = 10 * length + (c - '0');
        c      = *++fmt;
      }
    } else if (c == '*') {
      length = (int)va_arg (*argp, int64);
      c      = *++fmt;

      if (length < 0) {
        ladjust = !ladjust;
        length  = -length;
      }
    }

    if (c == '.') {
      c = *++fmt;
      if ((c >= '0') && (c <= '9')) {
        prec = 0;

        while ((c >= '0') && (c <= '9')) {
          prec = 10 * prec + (c - '0');
          c    = *++fmt;
        }
      } else if (c == '*') {
        prec = (int)va_arg (*argp, int64);
        c    = *++fmt;
      }
    }

    if (c == 'l') {
      c = *++fmt;
    }

    truncate = FALSE;

    switch (c) {
      case 'b':
      case 'B':
      {
        char       *p;
        boolean_t  any;
        int        i;
        int        j;

        u    = va_arg (*argp, uint64);
        p    = va_arg (*argp, char *);
        base = *p++;
        printnum (u, base, putc, putc_arg);

        if (u == 0) {
          break;
        }

        any = FALSE;

        while ((i = (uint8)*p++) != '\0') {
          if ((uint8)*p <= 32) {
            //
            // Bit field
            //
            if (any) {
              putc (',', putc_arg);
            } else {
              putc ('<', putc_arg);
              any = TRUE;
            }

            j = (uint8)*p++;

            for ( ; (uint8)(c = *p) > 32; p++) {
              putc (c, putc_arg);
            }

            printnum ((uint32)((u >> (j - 1)) & ((2 << (i - j)) - 1)), base, putc, putc_arg);
          } else if (u & (1 << (i - 1))) {
            if (any) {
              putc (',', putc_arg);
            } else {
              putc ('<', putc_arg);
              any = TRUE;
            }

            for ( ; (uint8)(c = *p) > 32; p++) {
              putc (c, putc_arg);
            }
          } else {
            for ( ; (uint8)*p > 32; p++) {
            }
          }
        }

        if (any) {
          putc ('>', putc_arg);
        }

        break;
      }

      case 'c':
        c = (char)va_arg (*argp, int64);
        putc (c, putc_arg);
        break;

      case 's':
      {
        char  *p;
        char  *p2;

        if (prec == -1) {
          prec = 0x7fffffff;
        }

        p = va_arg (*argp, char *);
        if (p == NULL) {
          p = "";
        }

        if ((length > 0) && !ladjust) {
          n  = 0;
          p2 = p;

          for ( ; *p != '\0' && n < prec; p++) {
            n++;
          }

          p = p2;

          while (n < length) {
            putc (' ', putc_arg);
            n++;
          }
        }

        n = 0;

        while (*p != '\0') {
          if (n >= prec) {
            break;
          }

          putc (*p++, putc_arg);
          n++;
        }

        if ((n < length) && ladjust) {
          while (n < length) {
            putc (' ', putc_arg);
            n++;
          }
        }

        break;
      }

      case 'o':
        truncate = _doprnt_truncates;
      case 'O':
        base = 8;
        goto print_unsigned;

      case 'd':
        truncate = _doprnt_truncates;
      case 'D':
        base = 10;
        goto print_signed;

      case 'u':
        truncate = _doprnt_truncates;
      case 'U':
        base = 10;
        goto print_unsigned;

      case 'x':
        truncate = _doprnt_truncates;
      case 'X':
        base = 16;
        goto print_unsigned;

      case 'z':
        truncate = _doprnt_truncates;
      case 'Z':
        base = 16;
        goto print_signed;

      case 'r':
        truncate = _doprnt_truncates;
      case 'R':
        base = radix;
        goto print_signed;

      case 'n':
        truncate = _doprnt_truncates;
      case 'N':
        base = radix;
        goto print_unsigned;

print_signed:
        n = va_arg (*argp, int64);
        if (n >= 0) {
          u         = (uint64)n;
          sign_char = plus_sign;
        } else {
          u         = (uint64)-n;
          sign_char = '-';
        }

        goto print_num;

print_unsigned:
        u         = va_arg (*argp, uint64);
        sign_char = 0;
        goto print_num;

print_num:
        {
          char        buf[66];
          char        *p      = &buf[sizeof (buf) - 1];
          const char  *prefix = NULL;

          if (truncate) {
            u = (uint64)(int64)(int)u;
          }

          if ((u != 0) && altfmt) {
            if (base == 8) {
              prefix = "0";
            } else if (base == 16) {
              prefix = "0x";
            }
          }

          do {
            *p-- = _doprnt_digits[u % (uint64)base];
            u   /= (uint64)base;
          } while (u != 0);

          length -= (int)(&buf[sizeof (buf) - 1] - p);

          if (sign_char) {
            length--;
          }

          if (prefix) {
            length -= (int)strlen (prefix);
          }

          if ((padc == ' ') && !ladjust) {
            while (--length >= 0) {
              putc (' ', putc_arg);
            }
          }

          if (sign_char) {
            putc ((char)sign_char, putc_arg);
          }

          if (prefix) {
            while (*prefix) {
              putc (*prefix++, putc_arg);
            }
          }

          if (padc == '0') {
            while (--length >= 0) {
              putc ('0', putc_arg);
            }
          }

          while (++p != &buf[sizeof (buf)]) {
            putc (*p, putc_arg);
          }

          if (ladjust) {
            while (--length >= 0) {
              putc (' ', putc_arg);
            }
          }

          break;
        }

      case '\0':
        fmt--;
        break;

      default:
        putc (c, putc_arg);
    }

    fmt++;
  }
}

/**
  Append one character to the DIAG log ring, counting wrap-arounds.

  Original: 0x85714f30
**/
void
hyp_log_put_ch (
  const char  c
  )
{
  if (g_pHyp_log == NULL) {
    return;
  }

  HYP_DIAG_LOG->log_buf_p[HYP_DIAG_LOG->log_pos.offset] = c;

  HYP_DIAG_LOG->log_pos.offset = (HYP_DIAG_LOG->log_pos.offset + 1) % HYP_DIAG_LOG->log_len;
  if (HYP_DIAG_LOG->log_pos.offset == 0) {
    HYP_DIAG_LOG->log_pos.wrap++;
  }
}

/**
  Terminal output primitive: one character into the DIAG log.

  Original: 0x85714f84. Also inlined (through char_out) into cnputc,
  hyp_append and hyp_put_log_into_buffer in stock.
**/
__attribute__ ((always_inline))
void
term_put (
  char  character
  )
{
  hyp_log_put_ch (character);
}

/**
  Writes one character of log output.

  Original: 0x85714f88. Also inlined into cnputc, hyp_append and
  hyp_put_log_into_buffer in stock.
**/
__attribute__ ((always_inline))
void
char_out (
  char  c
  )
{
  term_put (c);
}

/**
  Formats into the DIAG log.

  Original: 0x85714f8c. Also inlined into hyp_append and
  hyp_put_log_into_buffer in stock.
**/
__attribute__ ((always_inline))
void
hyp_vprintf (
  const char  *fmt,
  va_list     *plistp
  )
{
  _doprnt ((char *)fmt, plistp, cnputc, 16, 0);
}

/**
  _doprnt output callback: writes to the DIAG log, "\n" becomes "\r\n".

  Original: 0x85714fa0
**/
static void
cnputc (
  char         ch,
  vm_offset_t  bogus
  )
{
  if (ch == '\n') {
    char_out ('\r');
  }

  char_out (ch);
}

/**
  Asks TZ to bite the secure watchdog so the fault reaches the crash dump
  path.

  Original: 0x85714fd4
**/
void
hyp_trigger_sec_wdog_bite (
  void
  )
{
  HYP_LOGN (HYP_LOG_ERROR, "Making SMC call with ID: TZ_SECURE_WDOG_TRIGGER_ID to ensure the fault is handled");
  hyp_make_smc (TZ_SECURE_WDOG_TRIGGER_ID, TZ_SECURE_WDOG_TRIGGER_PARAM, 0x7FFFFFFFu, 1u, 1u, 0);
}

/**
  Logs a timestamped message to the DIAG log.

  HYP_LOG_FATAL is fatal: the secure watchdog is triggered and the CPU
  hangs.

  Original: 0x85715010
**/
void
hyp_log (
  uint32      pri,
  const char  *fmt,
  ...
  )
{
  va_list  args;

  va_start (args, fmt);
  hyp_put_log_into_buffer (fmt, &args);
  va_end (args);

  __dsb (0xFu);

  if (pri == HYP_LOG_FATAL) {
    hyp_trigger_sec_wdog_bite ();

    while (1) {
    }
  }
}

#if !QHYP_SDM855

/**
  Appends formatted text plus a space to the current DIAG log line.

  Original: 0x857150a0
**/
void
hyp_append (
  const char  *fmt,
  va_list     *pList
  )
{
  if (hyp_logging_initialized == TRUE) {
    hyp_vprintf (fmt, pList);
    char_out (' ');
  }
}

/**
  Variadic wrapper of hyp_append.

  Original: 0x857150dc
**/
void
hyp_log_append (
  const char  *fmt,
  ...
  )
{
  va_list  args;

  va_start (args, fmt);
  hyp_append (fmt, &args);
  va_end (args);

  __dsb (0xFu);
}

#endif

/**
  Writes one log line: "<cpu> <seconds>.<microseconds> <message>\r\n"
  (on SDM855 "<message>\r\n", with no prefix).

  Runs with interrupts masked and the log lock held.

  Original: 0x8571514c
**/
void
hyp_put_log_into_buffer (
  const char  *fmt,
  va_list     *pList
  )
{
  if ((hyp_logging_initialized == TRUE) && (fmt != NULL) && (g_pHyp_log != NULL)) {
    uint64  mask;
 #if !QHYP_SDM855
    uint64  time;
    uint64  time_in_sec;
    uint32  curr_cpu;
    uint64  time_in_us;
 #endif

    mask = hyp_int_disable_all ();

    hyp_mutex_lock ((uint32 *)&log_lock.lock);

 #if !QHYP_SDM855
    time        = hyp_get_uptime_usecs ();
    time_in_sec = time / 1000000;
    time_in_us  = time % 1000000;
    curr_cpu    = (uint32)hyp_current_cpu ();

    hyp_log_append ("%d % 7lu.%06lu", curr_cpu, time_in_sec, time_in_us);
 #endif
    hyp_vprintf (fmt, pList);
    char_out ('\r');
    char_out ('\n');

    hyp_mutex_unlock ((uint32 *)&log_lock.lock);

    hyp_int_restore (mask);
  }
}

/**
  Fatal error hook exported to hypx modules.

  Original: 0x85715244
**/
void
Hypx_log_fatal_wrapper (
  void
  )
{
  HYP_LOGN (HYP_LOG_FATAL, "Error Fatal Triggered by Hypx Module!");
}

/**
  Logging hook exported to hypx modules.

  Original: 0x85715254
**/
void
Hypx_log_func_wrapper (
  const char  *fmt,
  ...
  )
{
  va_list  args;

  va_start (args, fmt);
  hyp_put_log_into_buffer (fmt, &args);
  va_end (args);
  __dsb (0xFu);
}

/**
  Set up the DIAG log header and publish its address and size in IMEM.

  Original: 0x857152c4
**/
void
hyp_log_init (
  void
  )
{
  if (hyp_logging_initialized) {
    return;
  }

  hyp_logging_initialized = 1;
  hyp_mutex_init (&log_lock);

  //
  // Publish the DIAG log in IMEM.
  //
  {
    uint32  *addr_p = (uint32 *)(uintptr_t)HYP_DIAG_LOG_IMEM_ADDR;
    uint32  *size_p = (uint32 *)(uintptr_t)HYP_DIAG_LOG_IMEM_SIZE;

    *addr_p = (uint32)(uintptr_t)hyp_log_area;
    *size_p = HYP_DIAG_LOG_IMEM_LEN;
  }

  g_pHyp_log = HYP_DIAG_LOG;

  HYP_DIAG_LOG->log_len   = QHYP_LOG_AREA_SIZE - HYP_DIAG_RING_OFFSET;
  HYP_DIAG_LOG->log_buf_p = &hyp_log_area[HYP_DIAG_RING_OFFSET];
  HYP_DIAG_LOG->ring_off  = HYP_DIAG_RING_OFFSET;
  HYP_DIAG_LOG->magic_num = HYP_DIAG_LOG_MAGIC;
  HYP_DIAG_LOG->cpu_count = HYP_DIAG_LOG_CPUS;

  HYP_LOGN (HYP_LOG_ERROR, "HYP Timestamp Log Init: %lu", hyp_get_uptime_usecs ());
  HYP_LOGN (HYP_LOG_ERROR, "HYP Version Info: %s", QC_IMAGE_VERSION_STRING_AUTO_UPDATED);
  HYP_LOGN (HYP_LOG_ERROR, "HYP Version Info: %s", IMAGE_VARIANT_STRING_AUTO_UPDATED);
  HYP_LOGN (HYP_LOG_ERROR, "OEM Version Info: %s", OEM_IMAGE_VERSION_STRING_AUTO_UPDATED);
}

/**
  Log a boot milestone code.

  Original: 0x857153a4
**/
void
hyp_milestone (
  uint64  code
  )
{
  HYP_LOGN (HYP_LOG_DEBUG, "(%u)", code);
}

/**
  Count a warm boot of a CPU in the DIAG log header.

  Original: 0x857153bc
**/
void
hyp_update_warmboot_marker (
  uint32  cpu
  )
{
  if (cpu <= 7) {
    if (g_pHyp_log) {
      ++g_pHyp_log->boot_info[cpu].warmboot_marker;
      __dsb (0xFu);
    }
  }
}

/**
  Reset the warm boot marker of a CPU.

  Original: 0x857153ec
**/
void
hyp_clear_warmboot_marker (
  uint32  cpu
  )
{
  if (cpu <= 7) {
    if (g_pHyp_log) {
      g_pHyp_log->boot_info[cpu].warmboot_marker = 0;
      __dsb (0xFu);
    }
  }
}

/**
  Count a warm boot entry of a CPU.

  Original: 0x85715414
**/
void
hyp_log_warmboot_entry (
  uint32  cpu
  )
{
  if (cpu <= 7) {
    if (g_pHyp_log) {
      ++g_pHyp_log->boot_info[cpu].warm_entry_cnt;
    }
  }
}

/**
  Count a warm boot exit of a CPU.

  Original: 0x85715440
**/
void
hyp_log_warmboot_exit (
  uint32  cpu
  )
{
  if (cpu <= 7) {
    if (g_pHyp_log) {
      ++g_pHyp_log->boot_info[cpu].warm_exit_cnt;
    }
  }
}

/**
  Log an unexpected exception taken at EL2 (vector index ex).

  Original: 0x8571546c
**/
void
hyp_log_exception (
  uint64  ex,
  uint64  code
  )
{
  const char  *fmt;

  switch (ex) {
    case 8uLL:
      fmt = "EL2 with SP_EL0 sync(%x).";
      goto LogFormat;
    case 9uLL:
      fmt = "EL2 with SP_EL0 irq.";
      goto LogFormat;
    case 0xAuLL:
      HYP_LOGN (HYP_LOG_ERROR, "EL2 with SP_EL0 fiq.");
      return;
    case 0xBuLL:
      HYP_LOGN (HYP_LOG_ERROR, "EL2 with SP_EL0 error.");
      return;
    case 0xCuLL:
      HYP_LOGN (HYP_LOG_ERROR, "EL2 with SP_EL2 sync.");
      return;
    case 0xDuLL:
      HYP_LOGN (HYP_LOG_ERROR, "EL2 with SP_EL2 irq.");
      return;
    case 0xEuLL:
      HYP_LOGN (HYP_LOG_ERROR, "EL2 with SP_EL2 fiq.");
      return;
    case 0xFuLL:
      fmt = "EL2 with SP_EL2 error (%u)";
LogFormat:
      HYP_LOGN (HYP_LOG_ERROR, fmt);
      break;
    case 0x10uLL:
      HYP_LOGN (HYP_LOG_ERROR, "LoA64 sync.");
      break;
    case 0x11uLL:
      HYP_LOGN (HYP_LOG_ERROR, "LoA64 irq.");
      break;
    case 0x12uLL:
      HYP_LOGN (HYP_LOG_ERROR, "LoA64 fiq.");
      break;
    case 0x13uLL:
      HYP_LOGN (HYP_LOG_ERROR, "LoA64 error.");
      break;
    case 0x15uLL:
      HYP_LOGN (HYP_LOG_ERROR, "LoA32 irq.");
      break;
    case 0x16uLL:
      HYP_LOGN (HYP_LOG_ERROR, "LoA32 fiq.");
      break;
    case 0x17uLL:
      HYP_LOGN (HYP_LOG_ERROR, "LoA32 error.");
      break;
    default:
      HYP_LOGN (HYP_LOG_ERROR, "Non-defined exception code (%u)", ex);
      break;
  }
}

/**
  Maps a range of the SDI dump area (1:1, RW, rounded out to pages) in the
  hypervisor page table.

  Original: 0x85715594. Also inlined into hyp_log_lel_s in stock.
**/
__attribute__ ((always_inline))
IxErrnoType
hyp_log_map_sdi (
  uint64  addr,
  uint64  size
  )
{
  HMM_attr_t  map_attr;

  map_attr.va   = addr & ~(uint64)0xFFF;
  map_attr.pa   = addr & ~(uint64)0xFFF;
  map_attr.size = (size + 0xFFF) & ~(uint64)0xFFF;
  map_attr.perm = VM_PERM_RW;

  return HMM_Map (&map_attr, 1);
}

/**
  Classify a trapped exception for the abort log.

  exception_el: 0..3 from SPSR_EL2.M; abort_type: 0 data, 1 instruction,
  2 anything else (from the ESR_EL2 exception class).

  Original: 0x857155f8
**/
void
prepare_exception_debug_info (
  uint64                    *exception_el,
  uint64                    *abort_type,
  sdi_cpu64_ctxt_regs_type  *regs_p
  )
{
  uint64  error_code;

  *exception_el = regs_p->spsr_el2 & SPSR_MODE_MASK;

  error_code = regs_p->esr_el2 >> ESR_EC_SHIFT;

  switch (error_code) {
    case ESR_EC_IABT_LOW:
    case ESR_EC_IABT_CUR:
      *abort_type = ABORT_TYPE_INSTRUCTION;
      break;
    case ESR_EC_DABT_LOW:
    case ESR_EC_DABT_CUR:
      *abort_type = ABORT_TYPE_DATA;
      break;
    default:
      *abort_type = ABORT_TYPE_OTHER;
      break;
  }

  if ((*exception_el & SPSR_MODE_AARCH32) == 0) {
    //
    // AArch64 mode. As in stock, EL3 is matched as 0xB.
    //
    switch (*exception_el) {
      case 0x0:
        *exception_el = 0;
        break;
      case 0x9:
        *exception_el = 2;
        break;
      case 0xB:
        *exception_el = 3;
        break;
      default:
        *exception_el = 1;
        break;
    }
  } else {
    //
    // AArch32 mode. As in stock, the case values lack the M[4] bit, so every
    // AArch32 mode reports EL1.
    //
    switch (*exception_el) {
      case 0x0: /* usr */
        *exception_el = 0;
        break;
      case 0x6: /* mon */
        *exception_el = 3;
        break;
      case 0xA: /* hyp */
        *exception_el = 2;
        break;
      default:
        *exception_el = 1;
        break;
    }
  }
}

/**
  Translate an EL1 virtual address with AT S1E1R/W.

  @return The page-aligned IPA, or 0xFFF if the translation failed.

  Original: 0x8571568c
**/
uint64
get_ipa_perm_abort (
  uint64   virtual_address,
  boolean  is_write
  )
{
  uint64  par;

  if (is_write) {
    par = CMMUS1E1W (virtual_address);
    if ((par & 1) == 0) {
      return par & 0xFFFFFFFFF000LL;
    }
  } else {
    par = CMMUS1E1R (virtual_address);
    if ((par & 1) == 0) {
      return par & 0xFFFFFFFFF000LL;
    }
  }

  HYP_LOGN (HYP_LOG_ERROR, "Unable to retrieve correct IPA through ATOS operation");

  return 4095;
}

/**
  Report a stage 2 abort from a lower EL, then hand over to the crash path.

  Logs the fault and the system registers, stores the register context in
  the SDI (system debug image) dump table found through IMEM so it appears
  in the crash dump, then triggers the secure watchdog.

  Original: 0x857156d0
**/
void
hyp_log_lel_s (
  uint64                    cpu_id,
  sdi_cpu64_ctxt_regs_type  *regs_p
  )
{
  uint64            dump_entry_id;
  uint64            max_table_entries_cnt;
  IxErrnoType       ret;
  uint64            abort_type;
  uint64            exception_el;
  uint64            faulting_ipa = 0; /* stock: stale register when exception_el >= 2, never read */
  uint64            par;
  sdi_cpu_ctx_type  *cpuctx;
  uint64            *addr_p;
  dump_table_type   *table_p;
  dump_data_type    *data_p;

  if (cpu_id >= HYP_DIAG_LOG_CPUS) {
    HYP_LOGN (HYP_LOG_ERROR, "Core(%d)Context DUMP Error\n", cpu_id);
    return;
  }

  if (hyp_reg_dump[cpu_id] != NULL) {
    HYP_LOGN (HYP_LOG_FATAL, "Core(%d), Abort Nesting happend.", cpu_id);
  }

  hyp_reg_dump[cpu_id] = regs_p;

  HYP_DIAG_LOG->s2_fault_counter++;

  prepare_exception_debug_info (&exception_el, &abort_type, regs_p);

  if (exception_el <= 1) {
    faulting_ipa = (regs_p->far_el2 & 0xFFF) | (regs_p->hpfar_el2 << 8);
  }

  if (abort_type != ABORT_TYPE_OTHER) {
    uint32  iss;
    uint32  lv;

    iss = (regs_p->esr_el2 >> 2) & 0xF; /* fault status code, without the level */
    lv  = regs_p->esr_el2 & 0x3;        /* lookup level */

    switch (iss) {
      case 0x0: /* address size */
      case 0x1: /* translation */
      case 0x2: /* access flag */
      case 0x3: /* permission */
      case 0x5: /* synchronous external abort on table walk */
      case 0x7: /* synchronous parity/ECC error on table walk */
        HYP_LOGN (
          HYP_LOG_ERROR,
          "Core:%d, %s abort from EL%d, %s %s",
          cpu_id,
          abort_type ? "Instruction" : "Data",
          exception_el,
          abort_string[iss],
          lvl_string[lv]
          );
        break;

      case 0x4:
      case 0x6:
      case 0x8:
      case 0xA:
        HYP_LOGN (
          HYP_LOG_ERROR,
          "Core:%d, %s abort from EL%d, %s",
          cpu_id,
          abort_type ? "Instruction" : "Data",
          exception_el,
          abort_string[iss]
          );
        break;

      default:
        HYP_LOGN (HYP_LOG_ERROR, "Core:%d, %s abort from EL%d", cpu_id, abort_type ? "Instruction" : "Data", exception_el);
        break;
    }

    if (abort_type == ABORT_TYPE_DATA) {
      HYP_LOGN (HYP_LOG_ERROR, " %s operation", (regs_p->esr_el2 & ESR_ISS_WNR) ? "Write" : "Read");
    }

    //
    // For a stage 1 permission fault HPFAR_EL2 is not valid: translate FAR.
    //
    if ((iss == 0x3) && (exception_el <= 1)) {
      par = get_ipa_perm_abort (regs_p->far_el2, regs_p->esr_el2 & ESR_ISS_WNR);
      if (par != 0xFFF) {
        faulting_ipa = par;
      }
    }

    hyp_log (
      HYP_LOG_ERROR,
      " Faulting Address: 0x%X\n"
      " Address of Last Instruction Executed: 0x%X at EL%d\n"
      " System Registers:\n"
      "  ESR_EL2(%X)\n"
      "  FAR_EL2(%X)\n"
      "  HPFAR_EL2(%X)\n"
      "  ELR_EL2(%X)\n"
      "  HCR_EL2(%X)\n",
      (exception_el < 2) ? faulting_ipa : regs_p->far_el2,
      regs_p->elr_el2,
      exception_el,
      regs_p->esr_el2,
      regs_p->far_el2,
      regs_p->hpfar_el2,
      regs_p->elr_el2,
      regs_p->hcr_el2
      );
  } else {
    hyp_log (
      HYP_LOG_ERROR,
      "Irregular Exception from EL%d on Core%d:\n"
      "Please Refer to ARMv8 Documentation on ESR_EL2 for more specifics\n"
      "System Registers:\n"
      " ESR_EL2(%X)\n"
      " FAR_EL2(%X)\n"
      " HPFAR_EL2(%X)\n"
      " ELR_EL2(%X)\n"
      " HCR_EL2(%X)\n",
      exception_el,
      cpu_id,
      regs_p->esr_el2,
      regs_p->far_el2,
      regs_p->hpfar_el2,
      regs_p->elr_el2,
      regs_p->hcr_el2
      );
  }

  //
  // Store the context in this CPU's SDI dump entry ("hyp<n>"). As in stock,
  // mapping failures only add a DIAG log dump and carry on.
  //
  ret     = hyp_log_map_sdi (SDI_IMEM_BASE, SDI_MAP_SIZE);
  addr_p  = (uint64 *)(uintptr_t)SDI_IMEM_DUMP_TABLE_ADDR;
  table_p = (dump_table_type *)(uintptr_t)*addr_p;
  if ((ret != E_SUCCESS) || (table_p == NULL)) {
    hyp_populate_context_dump_in_diag (cpu_id, regs_p);
  }

  if (hyp_log_map_sdi ((uint64)(uintptr_t)table_p, SDI_MAP_SIZE) != E_SUCCESS) {
    hyp_populate_context_dump_in_diag (cpu_id, regs_p);
  }

  if ((table_p != NULL) && (table_p->entries[SDI_APPS_TABLE_ENTRY].addr != 0)) {
    table_p = (dump_table_type *)(uintptr_t)table_p->entries[SDI_APPS_TABLE_ENTRY].addr;

    max_table_entries_cnt = table_p->num_entries;

    if (hyp_log_map_sdi ((uint64)(uintptr_t)table_p, SDI_MAP_SIZE) != E_SUCCESS) {
      hyp_populate_context_dump_in_diag (cpu_id, regs_p);
    }

    for (dump_entry_id = 0; dump_entry_id < max_table_entries_cnt; dump_entry_id++) {
      if (table_p->entries[dump_entry_id].id != cpu_id) {
        continue;
      }

      data_p = (dump_data_type *)(uintptr_t)table_p->entries[dump_entry_id].addr;
      if (data_p == NULL) {
        break;
      }

      if (hyp_log_map_sdi ((uint64)(uintptr_t)data_p, SDI_MAP_SIZE) != E_SUCCESS) {
        hyp_populate_context_dump_in_diag (cpu_id, regs_p);
      }

      if (data_p->addr == 0) {
        hyp_populate_context_dump_in_diag (cpu_id, regs_p);
      }

      if (hyp_log_map_sdi (data_p->addr, SDI_MAP_SIZE) != E_SUCCESS) {
        hyp_populate_context_dump_in_diag (cpu_id, regs_p);
      }

      data_p->version = SDI_DUMP_DATA_VERSION;
      data_p->magic   = SDI_DUMP_DATA_MAGIC;
      data_p->name[0] = 'h';
      data_p->name[1] = 'y';
      data_p->name[2] = 'p';
      data_p->name[3] = (char)('0' + cpu_id);

      cpuctx = (sdi_cpu_ctx_type *)(uintptr_t)data_p->addr;
      memscpy (&cpuctx->cpu_regs, SDI_MAP_SIZE - sizeof (cpuctx->status), regs_p, sizeof (sdi_cpu64_ctxt_regs_type));

      hyp_trigger_sec_wdog_bite ();

      return;
    }
  }

  hyp_populate_context_dump_in_diag (cpu_id, regs_p);
  hyp_trigger_sec_wdog_bite ();
}

/**
  Write the general purpose and system registers of a CPU context to the
  DIAG log.

  Original: 0x85715b30
**/
void
hyp_populate_context_dump_in_diag (
  uint64                    cpu_id,
  sdi_cpu64_ctxt_regs_type  *regs_p
  )
{
  HYP_LOGN (HYP_LOG_ERROR, "Core(%d) context dump:", cpu_id);
  HYP_LOGN (
    HYP_LOG_ERROR,
    "x 0(%8X) x 1(%8X) x 2(%8X) x 3(%8X) x 4(%8X)",
    regs_p->x0,
    regs_p->x1,
    regs_p->x2,
    regs_p->x3,
    regs_p->x4
    );
  HYP_LOGN (
    HYP_LOG_ERROR,
    "x 5(%8X) x 6(%8X) x 7(%8X) x 8(%8X) x 9(%8X)",
    regs_p->x5,
    regs_p->x6,
    regs_p->x7,
    regs_p->x8,
    regs_p->x9
    );
  HYP_LOGN (
    HYP_LOG_ERROR,
    "x10(%8X) x11(%8X) x12(%8X) x13(%8X) x14(%8X)",
    regs_p->x10,
    regs_p->x11,
    regs_p->x12,
    regs_p->x13,
    regs_p->x14
    );
  HYP_LOGN (HYP_LOG_ERROR, "x15(%8X) x16(%8X) x17(%8X) x18(%8X) x19(%8X)", regs_p->x15, regs_p->x16, regs_p->x17, regs_p->x18, regs_p->x19);
  HYP_LOGN (
    HYP_LOG_ERROR,
    "x20(%8X) x21(%8X) x22(%8X) x23(%8X) x24(%8X)",
    regs_p->x20,
    regs_p->x21,
    regs_p->x22,
    regs_p->x23,
    regs_p->x24
    );
  HYP_LOGN (
    HYP_LOG_ERROR,
    "x25(%8X) x26(%8X) x27(%8X) x28(%8X) x29(%8X)",
    regs_p->x25,
    regs_p->x26,
    regs_p->x27,
    regs_p->x28,
    regs_p->x29
    );
  HYP_LOGN (HYP_LOG_ERROR, "x30(%8X)", regs_p->x30);
  HYP_LOGN (HYP_LOG_ERROR, "ELR_EL1(%8X) SP_EL1(%8X) SPSR_EL1(%8X)", regs_p->elr_el1, regs_p->sp_el1, regs_p->spsr_el1);
  HYP_LOGN (
    HYP_LOG_ERROR,
    "ELR_EL2(%8X) SP_EL2(%8X) SPSR_EL2(%8X) ESR_EL2(%8X) ",
    regs_p->elr_el2,
    regs_p->sp_el2,
    regs_p->spsr_el2,
    regs_p->esr_el2
    );
  HYP_LOGN (HYP_LOG_ERROR, "FAR_EL2(%8X) HPFAR_EL2(%8X) HCR_EL2(%8X)", regs_p->far_el2, regs_p->hpfar_el2, regs_p->hcr_el2);
  HYP_LOGN (HYP_LOG_FATAL, "SDI dump table not ready.");
}

/**
  Number of stage 2 faults logged so far.

  Original: 0x85715c78
**/
uint32
hyp_log_get_s2_fault_counter (
  void
  )
{
  return HYP_DIAG_LOG->s2_fault_counter;
}

/**
  Count a stage 2 fault.

  Original: 0x85715c88
**/
void
increment_s2_fault (
  void
  )
{
  HYP_DIAG_LOG->s2_fault_counter++;
}

/**
  Reserve the next slot of the 256-entry SMC log ring.

  Original: 0x85715ca0
**/
uint32
hyp_smc_log_getindex (
  void
  )
{
  uint32  index;
  uint32  next;

  hyp_mutex_lock ((uint32 *)&hyp_smc_log_lock.lock);
  index = hyp_smc_log_idx;

  if (hyp_smc_log_idx + 1 <= 0xFF) {
    next = hyp_smc_log_idx + 1;
  } else {
    next = 0;
  }

  hyp_smc_log_idx = next;
  hyp_mutex_unlock ((uint32 *)&hyp_smc_log_lock.lock);

  return index;
}

/**
  Copy an SMC's registers into SMC log slot idx.

  Original: 0x85715cec
**/
void
hyp_smc_copy_regs (
  ctx_reg_t           *ctx_p,
  uint32              idx,
  uint64              caller_mode,
  hyp_smc_log_enum_t  log_entry_e
  )
{
  uint16              cpu;
  hyp_smc_log_regs_t  *entry;
  el2_reg_t           func_id;
  el2_reg_t           param_list_id;
  el2_reg_t           param0;
  el2_reg_t           param1;
  el2_reg_t           param3;
  el2_reg_t           session_id;
  el2_reg_t           hyp_client_id;
  el2_reg_t           x9;
  hyp_smc_log_regs_t  *entry32;
  el2_reg_t           x10;
  el2_reg_t           x11;
  el2_reg_t           x12;
  el2_reg_t           x13;
  el2_reg_t           x15;
  el2_reg_t           x16;
  el2_reg_t           x17;
  hyp_smc_log_regs_t  *entry64;
  el2_reg_t           x19;
  el2_reg_t           x20;
  el2_reg_t           x21;
  el2_reg_t           x22;
  el2_reg_t           x23;
  el2_reg_t           x24;
  el2_reg_t           x25;
  el2_reg_t           x26;
  el2_reg_t           x27;
  el2_reg_t           x28;
  el2_reg_t           x29;
  el2_reg_t           x30;

  cpu           = hyp_current_cpu ();
  entry         = &hyp_smc_log[idx];
  func_id       = ctx_p->in.func_id;
  param_list_id = ctx_p->in.param_list_id;
  entry->status = log_entry_e;
  entry->cpuid  = cpu;
  param0        = ctx_p->in.param0;
  param1        = ctx_p->in.param1;
  entry->x0     = func_id;
  entry->x1     = param_list_id;
  entry->x2     = param0;
  entry->x3     = param1;
  param3        = ctx_p->in.param3;
  session_id    = ctx_p->in.session_id;
  hyp_client_id = ctx_p->in.hyp_client_id;
  entry->x4     = ctx_p->in.param2;
  entry->x5     = param3;
  entry->x6     = session_id;
  entry->x7     = hyp_client_id;

  if (caller_mode == 1) {
    x9           = ctx_p->smc32_callee_saved.x9;
    entry32      = &hyp_smc_log[idx];
    x10          = ctx_p->smc32_callee_saved.x10;
    x11          = ctx_p->smc32_callee_saved.x11;
    entry32->x8  = ctx_p->smc32_callee_saved.x8;
    entry32->x9  = x9;
    x12          = ctx_p->smc32_callee_saved.x12;
    x13          = ctx_p->smc32_callee_saved.x13;
    entry32->x10 = x10;
    entry32->x11 = x11;
    entry32->x12 = x12;
    entry32->x13 = x13;
    x15          = ctx_p->smc32_callee_saved.x15;
    x16          = ctx_p->smc32_callee_saved.x16;
    x17          = ctx_p->smc32_callee_saved.x17;
    entry32->x14 = ctx_p->smc32_callee_saved.x14;
    entry32->x15 = x15;
    entry32->x16 = x16;
    entry32->x17 = x17;
  }

  entry64      = &hyp_smc_log[idx];
  x19          = ctx_p->smc64_callee_saved.x19;
  entry64->x18 = ctx_p->smc64_callee_saved.x18;
  x20          = ctx_p->smc64_callee_saved.x20;
  x21          = ctx_p->smc64_callee_saved.x21;
  entry64->x19 = x19;
  x22          = ctx_p->smc64_callee_saved.x22;
  entry64->x20 = x20;
  entry64->x21 = x21;
  x23          = ctx_p->smc64_callee_saved.x23;
  entry64->x22 = x22;
  x24          = ctx_p->smc64_callee_saved.x24;
  x25          = ctx_p->smc64_callee_saved.x25;
  entry64->x23 = x23;
  x26          = ctx_p->smc64_callee_saved.x26;
  entry64->x24 = x24;
  entry64->x25 = x25;
  x27          = ctx_p->smc64_callee_saved.x27;
  entry64->x26 = x26;
  x28          = ctx_p->smc64_callee_saved.x28;
  x29          = ctx_p->smc64_callee_saved.x29;
  x30          = ctx_p->smc64_callee_saved.x30;
  entry64->x27 = x27;
  entry64->x28 = x28;
  entry64->x29 = x29;
  entry64->x30 = x30;
}

/**
  Copy a full register snapshot into a new SMC log slot, with a timestamp.

  Original: 0x85715de4
**/
uint32
hyp_smc_copy_all_regs (
  hyp_smc_log_regs_t  *log_p
  )
{
  uint32              index;
  hyp_smc_log_regs_t  *dst;
  volatile uint32     *counter_high;
  uint32              cpu;

  index = hyp_smc_log_getindex ();
  dst   = &hyp_smc_log[index];
  memscpy (dst, 0x108u, log_p, 0x108u);
  counter_high      = qtimer_counter_high_addr;
  dst->counter_low  = *qtimer_counter_low_addr;
  dst->counter_high = *counter_high;
  cpu               = hyp_current_cpu ();
  dst->cpuid        = cpu;

  return index;
}

/**
  Log an SMC entering the hypervisor.

  Original: 0x85715e60
**/
void
hyp_smc_log_entry (
  hyp_smc_log_regs_t  *log_p,
  uint64              caller_mode
  )
{
  uint32              idx;
  hyp_smc_log_enum_t  status;

  idx = hyp_smc_copy_all_regs (log_p);

  if (caller_mode == 1) {
    status = E_HYP_SMCLOG_32ENT;
  } else {
    status = E_HYP_SMCLOG_64ENT;
  }

  hyp_smc_log[idx].status = status;
}

/**
  Log an SMC returning to EL1.

  Original: 0x85715ea0
**/
void
hyp_smc_log_exit (
  hyp_smc_log_regs_t  *log_p,
  uint64              caller_mode
  )
{
  uint32              idx;
  hyp_smc_log_enum_t  status;

  idx = hyp_smc_copy_all_regs (log_p);

  if (caller_mode == 1) {
    status = E_HYP_SMCLOG_32RTN;
  } else {
    status = E_HYP_SMCLOG_64RTN;
  }

  hyp_smc_log[idx].status = status;
}

/**
  Log a non-interruptible call into TZ.

  Original: 0x85715ee4
**/
void
hyp_smc_log_non_interruptible_smc_entry (
  hyp_smc_log_regs_t  *log_p
  )
{
  hyp_smc_log[hyp_smc_copy_all_regs (log_p)].status = E_HYP_SMCLOG_NBCAL;
}

/**
  Log the return of a non-interruptible call into TZ.

  Original: 0x85715f10
**/
void
hyp_smc_log_non_interruptible_smc_exit (
  hyp_smc_log_regs_t  *log_p
  )
{
  hyp_smc_log[hyp_smc_copy_all_regs (log_p)].status = E_HYP_SMCLOG_NBRTN;
}

/**
  Log an interruptible call into TZ.

  Original: 0x85715f3c
**/
void
hyp_smc_log_interruptible_smc_entry (
  hyp_smc_log_regs_t  *log_p
  )
{
  hyp_smc_log[hyp_smc_copy_all_regs (log_p)].status = E_HYP_SMCLOG_BKCAL;
}

/**
  Log the return of an interruptible call into TZ.

  Original: 0x85715f68
**/
void
hyp_smc_log_interruptible_smc_exit (
  hyp_smc_log_regs_t  *log_p
  )
{
  hyp_smc_log[hyp_smc_copy_all_regs (log_p)].status = E_HYP_SMCLOG_BKRTN;
}

/**
  Log the resume of an interrupted TZ call.

  Original: 0x85715f94
**/
void
hyp_smc_log_interruptible_smc_resume (
  hyp_smc_log_regs_t  *log_p
  )
{
  hyp_smc_log[hyp_smc_copy_all_regs (log_p)].status = E_HYP_SMCLOG_RESUM;
}
