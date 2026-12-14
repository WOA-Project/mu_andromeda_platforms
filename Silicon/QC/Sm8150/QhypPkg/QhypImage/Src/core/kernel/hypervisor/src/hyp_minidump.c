/** @file
  QHYP port of core/kernel/hypervisor/src/hyp_minidump.c (SC8180X hyp.elf,
  TZ.XF.5.7: data only; SM8150 hyp.elf, TZ.XF.5.2-577283: the hypervisor log is
  registered as a minidump region).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#if QHYP_SDM855

//
// Local definitions
//

/* SMEM item of the global minidump table of contents */
#define MD_SMEM_ID        602
#define MD_SMEM_TOC_SIZE  0x130u

/* md_global_toc_type: table initialised by the bootloader, revision 1 */
#define MD_TOC_INIT  1u
#define MD_REVISION  1u

/* md_ss_toc_type values */
#define MD_SS_TOC_INIT    0xDEEDDEEDu
#define MD_SS_ENABLED     0x454E424Cu     /* "ENBL" */
#define MD_SS_ENCR_START  0x53545254u     /* "STRT" */
#define MD_SS_ENCR_REQ    0x00594553u     /* "YES" */

/* md_ss_region.md_valid */
#define MD_REGION_VALID  0x56414C49u      /* "VALI" */

//
// Data
//
/* 0x85777180 HYP_RW */
md_hyp_info_type  g_hyp_md_info;

/* 0x85777198 HYP_RW */
md_ss_region  mdssreg[1];

//
// Code
//

/**
  Point g_hyp_md_info at the hypervisor minidump region list and return it.
  Not called anywhere in stock.

  Original: 0x85718ca0
**/
md_ss_region *
get_qhee_md_regions (
  void
  )
{
  g_hyp_md_info.md_regions = &mdssreg;
  return mdssreg;
}

/**
  Return the global minidump table of contents from SMEM, caching it once it
  is seen initialised (revision 1).

  Original: 0x85718cb8
**/
md_global_toc_type *
hyp_md_get_global_mdtoc_addr (
  void
  )
{
  uint32              size;
  md_global_toc_type  *toc;

  size = MD_SMEM_TOC_SIZE;
  toc  = (md_global_toc_type *)smem_get_addr ((smem_mem_type)MD_SMEM_ID, &size);

  if (g_hyp_md_info.global_toc != NULL) {
    return g_hyp_md_info.global_toc;
  }

  if (toc == NULL) {
    HYP_LOGN (HYP_LOG_ERROR, "MINIDUMP_SMEM_AREA_NULL");
    return NULL;
  }

  if ((toc->md_toc_init != MD_TOC_INIT) || (toc->md_revision != MD_REVISION)) {
    return NULL;
  }

  g_hyp_md_info.global_toc = toc;

  return toc;
}

/**
  Return the table of contents of subsystem ss, or NULL.

  Original: 0x85718d68
**/
md_ss_toc_type *
hyp_md_get_subsystem_toc (
  md_subsys_type  ss
  )
{
  md_global_toc_type  *toc;

  if ((uint32)ss > MD_SS_SP) {
    return NULL;
  }

  toc = hyp_md_get_global_mdtoc_addr ();

  return (toc != NULL) ? &toc->md_ss_toc[ss] : NULL;
}

/**
  Set up the table of contents of subsystem ss. Only the hypervisor entry is
  written: enabled, encryption requested, with the region list in mdssreg.

  Original: 0x85718dac
**/
boolean
hyp_md_init_subsystem_toc (
  md_subsys_type  ss
  )
{
  md_ss_toc_type  *ss_toc;

  if ((uint32)ss > MD_SS_SP) {
    return FALSE;
  }

  ss_toc = hyp_md_get_subsystem_toc (ss);
  if (ss_toc == NULL) {
    return FALSE;
  }

  if (ss == MD_SS_QHEE) {
    ss_toc->md_ss_toc_init      = MD_SS_TOC_INIT;
    ss_toc->md_ss_enable_status = MD_SS_ENABLED;
    ss_toc->encryption_status   = MD_SS_ENCR_START;
    ss_toc->encryption_required = MD_SS_ENCR_REQ;

    g_hyp_md_info.md_regions           = &mdssreg;
    ss_toc->md_ss_smem_regions_baseptr = (uint64)(uintptr_t)mdssreg;
    ss_toc->ss_region_count            = 0;
  }

  return TRUE;
}

/**
  Append a region to the hypervisor minidump region list.

  @return 0, or -1 when minidump is not initialised.

  Original: 0x85718e3c
**/
int
hyp_add_minidump_region (
  char    *rg_name,
  uintnt  rg_base_addr,
  uintnt  rg_size
  )
{
  /* 0x858a5090 HYP_ZI */
  static uint32       seq_num;
  md_global_toc_type  *toc;
  md_ss_toc_type      *ss_toc;
  md_ss_region        *region;

  if (!g_hyp_md_info.md_init_status) {
    return -1;
  }

  toc = hyp_md_get_global_mdtoc_addr ();
  if (toc == NULL) {
    return -1;
  }

  ss_toc = &toc->md_ss_toc[MD_SS_QHEE];
  region = &((md_ss_region *)(uintptr_t)ss_toc->md_ss_smem_regions_baseptr)[ss_toc->ss_region_count];

  region->Seq_num             = seq_num;
  region->md_valid            = MD_REGION_VALID;
  region->region_base_address = rg_base_addr;
  region->region_size         = rg_size;
  memcpy (region->region_name, rg_name, sizeof (region->region_name));

  ss_toc->ss_region_count++;
  seq_num++;

  return 0;
}

/**
  Register the hypervisor log area with minidump.

  @return 0, or -1 on failure.

  Original: 0x85718ee4
**/
int
hyp_mini_dump_init (
  void
  )
{
  if (hyp_md_get_global_mdtoc_addr () == NULL) {
    HYP_LOGN (HYP_LOG_ERROR, "Minidump smem Area is not set");
    return -1;
  }

  if (!hyp_md_init_subsystem_toc (MD_SS_QHEE)) {
    HYP_LOGN (HYP_LOG_ERROR, "Subsystem TOC initialization failed");
    return -1;
  }

  g_hyp_md_info.md_init_status = 1;

  if (hyp_add_minidump_region ("HYP_DIAG", (uintnt)(uintptr_t)hyp_log_area, QHYP_LOG_AREA_SIZE) != 0) {
    HYP_LOGN (HYP_LOG_ERROR, "Adding minidump region failed");
    return -1;
  }

  return 0;
}

#else

/* No address: declared in the stock debug info, not placed in the image. */
static uint32  hyp_add_minidump_region_seq_num;

/* No address: declared in the stock debug info, not placed in the image. */
md_hyp_info_type  g_hyp_md_info;

/* No address: declared in the stock debug info, not placed in the image. */
md_ss_region  mdssreg[1];

#endif
