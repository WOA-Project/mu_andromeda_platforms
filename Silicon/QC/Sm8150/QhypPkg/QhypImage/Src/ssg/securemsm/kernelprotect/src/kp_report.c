/** @file
  QHYP port of ssg/securemsm/kernelprotect/src/kp_report.c (SM8150 hyp.elf, TZ.XF.5.2-577283).

  EL2 incident report regions: one shared with QSEE (header, debug counters,
  MP hash, reports) and one shared with the HLOS (header, reports).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

/* Only part of the SDM855 build. */
#if QHYP_SDM855

//
// Local definitions
//

#define KP_REPORT_VERSION_HLOS  0x01000110u
#define KP_REPORT_VERSION_QSEE  0x01000111u
#define KP_MPGEN_INTERFACE_VER  0x3001eu

/* el2_actor_report_t.report_type of a report that goes out */
#define KP_REPORT_TYPE_INCIDENT  1

//
// Data
//
/* 0x85783e80 HYP_RW */
EL2ReportRegionInfoType  gEL2ReportForHLOS;

/* 0x85784000 HYP_RW */
EL2ReportRegionInfoType  gEL2ReportForQSEE;

//
// Code
//

/**
  Lay a report region out over [base_address, base_address + region_size).
  The QSEE region carries the debug counters and the MP hash after its
  header; the reports follow.

  Original: 0x8573d064
**/
void
kp_populate_report_region_struct (
  uintptr_t                base_address,
  size_t                   region_size,
  EL2ReportRegionInfoType  *report_region_info
  )
{
  uintptr_t           buffer;
  el2_actor_report_t  *report;

  report_region_info->reportHeaderPtr = (el2_report_header_t *)base_address;

  if (report_region_info == &gEL2ReportForHLOS) {
    gEL2ReportForHLOS.debugInfoPtr = NULL;
    report_region_info->MPHashPtr  = NULL;
    buffer                         = base_address + sizeof (el2_report_header_t);
  } else if (report_region_info == &gEL2ReportForQSEE) {
    gEL2ReportForQSEE.debugInfoPtr = (el2_report_debug_info_t *)(base_address + sizeof (el2_report_header_t));
    report_region_info->MPHashPtr  = (el2_report_mp_hash_t *)(base_address + sizeof (el2_report_header_t) + sizeof (el2_report_debug_info_t));
    buffer                         = base_address + sizeof (el2_report_header_t) + sizeof (el2_report_debug_info_t) + sizeof (el2_report_mp_hash_t);
  } else {
    HYP_LOGN (HYP_LOG_ERROR, "Report Region is corrupted");
    return;
  }

  report_region_info->reportBufferStartAddress = buffer;
  report_region_info->reportBufferEndAddress   = base_address + region_size;
  report_region_info->reportWritePtr           = (el2_actor_report_t *)buffer;
  report_region_info->reportReadPtr            = (el2_actor_report_t *)buffer;
  /* As in stock: the write sequence starts at the region end address. */
  report_region_info->writeSequenceNumber = base_address + region_size;

  report                      = (el2_actor_report_t *)buffer;
  report->mpgen_interface_ver = KP_MPGEN_INTERFACE_VER;
  report->num_incidents       = 0;
  report->protection_enabled  = gEL2ProtectionEnabled;
}

/**
  Fill in the report header of a laid out region and mark it ready.

  Original: 0x8573d110
**/
void
kp_populate_report_header (
  EL2ReportRegionInfoType  *report_region_info
  )
{
  el2_report_header_t  *header;

  header = report_region_info->reportHeaderPtr;
  if (header == NULL) {
    return;
  }

  if (report_region_info == &gEL2ReportForHLOS) {
    header->reportVersion = KP_REPORT_VERSION_HLOS;
  } else if (report_region_info == &gEL2ReportForQSEE) {
    header->reportVersion = KP_REPORT_VERSION_QSEE;
    memset (gEL2ReportForQSEE.debugInfoPtr, 0, sizeof (el2_report_debug_info_t));
  } else {
    HYP_LOGN (HYP_LOG_ERROR, "Report Region is corrupted");
    return;
  }

  header                    = report_region_info->reportHeaderPtr;
  header->numIncidents      = 0;
  header->protectionEnabled = gEL2ProtectionEnabled;

  hyp_mutex_init (&report_region_info->reportMutex);
  hyp_mutex_lock (&report_region_info->reportMutex);
  report_region_info->reportRegionReady = TRUE;
  hyp_mutex_unlock (&report_region_info->reportMutex);
}

/**
  Mark a report region ready (or not) for reports.

  Original: 0x8573d1e4
**/
void
kp_set_reportRegionReady (
  EL2ReportRegionInfoType  *report_region_info,
  boolean                  report_region_ready
  )
{
  hyp_mutex_lock (&report_region_info->reportMutex);
  report_region_info->reportRegionReady = (report_region_ready != FALSE);
  hyp_mutex_unlock (&report_region_info->reportMutex);
}

/**
  Count a permission fault in the QSEE debug counters.

  Original: 0x8573d228
**/
void
kp_report_pf_counter (
  PFCounters_t  counterType
  )
{
  if (gEL2ReportForQSEE.debugInfoPtr == NULL) {
    HYP_LOGN (HYP_LOG_ERROR, "Report Header is not set.");
    return;
  }

  gEL2ReportForQSEE.debugInfoPtr->PFCounters[counterType]++;
}

/**
  Refresh the protection state in a region's header and current report.

  Original: 0x8573d274
**/
void
kp_update_report_header (
  EL2ReportRegionInfoType  *report_region_info
  )
{
  if (report_region_info->reportHeaderPtr != NULL) {
    report_region_info->reportHeaderPtr->protectionEnabled = gEL2ProtectionEnabled;
  }

  if (report_region_info->reportWritePtr != NULL) {
    report_region_info->reportWritePtr->protection_enabled = gEL2ProtectionEnabled;
  }
}

/**
  Write an incident report to the QSEE region, with the actor data after it.

  Original: 0x8573d2a0
**/
void
kp_write_report_to_qsee (
  EL2ReportRegionInfoType  *report_region_info,
  el2_actor_report_t       *report
  )
{
  el2_actor_report_t  *out;
  uint64_t            num_incidents;

  hyp_mutex_lock (&report_region_info->reportMutex);

  if (report_region_info->reportRegionReady && (report->report_type == KP_REPORT_TYPE_INCIDENT)) {
    out           = report_region_info->reportWritePtr;
    num_incidents = out->num_incidents;
    memory_barrier ();

    memscpy (out, sizeof (el2_actor_report_t), report, sizeof (el2_actor_report_t));
    out->timestamp           = 0;
    out->mpgen_interface_ver = KP_MPGEN_INTERFACE_VER;
    out->num_incidents       = num_incidents + 1;
    out->protection_enabled  = gEL2ProtectionEnabled;
    out->actor_count         = kp_get_incident_actor_data (
                                 kp_get_incident_actor (),
                                 (el2_actor_data_t *)(report_region_info->reportBufferStartAddress + sizeof (el2_actor_report_t)),
                                 report_region_info->reportBufferEndAddress - report_region_info->reportBufferStartAddress - sizeof (el2_actor_report_t)
                                 );
    HYP_LOGN (HYP_LOG_DEBUG, "KP: EL2 data fault detected. Asset Name: %s, Actor Count: %u", out->asset_name, out->actor_count);

    report_region_info->reportHeaderPtr->numIncidents++;
    memory_barrier ();
  }

  hyp_mutex_unlock (&report_region_info->reportMutex);
}

/**
  Write an incident report to the HLOS region, with the actor data after it.

  Original: 0x8573d3a4
**/
void
kp_write_report_to_hlos (
  EL2ReportRegionInfoType  *report_region_info,
  el2_actor_report_t       *report
  )
{
  el2_actor_report_t  *out;
  uint64_t            num_incidents;

  hyp_mutex_lock (&report_region_info->reportMutex);

  if (report_region_info->reportRegionReady && (report->report_type == KP_REPORT_TYPE_INCIDENT)) {
    out           = report_region_info->reportWritePtr;
    num_incidents = out->num_incidents;
    memory_barrier ();

    report_region_info->reportHeaderPtr->numIncidents++;
    memscpy (out, sizeof (el2_actor_report_t), report, sizeof (el2_actor_report_t));
    out->timestamp           = 0;
    out->mpgen_interface_ver = KP_MPGEN_INTERFACE_VER;
    out->num_incidents       = num_incidents + 1;
    out->protection_enabled  = gEL2ProtectionEnabled;
    out->actor_count         = kp_get_incident_actor_data (
                                 kp_get_incident_actor (),
                                 (el2_actor_data_t *)(report_region_info->reportBufferStartAddress + sizeof (el2_actor_report_t)),
                                 report_region_info->reportBufferEndAddress - report_region_info->reportBufferStartAddress - sizeof (el2_actor_report_t)
                                 );
    memory_barrier ();
  }

  hyp_mutex_unlock (&report_region_info->reportMutex);
}

/**
  Write an incident report to the HLOS or the QSEE region.

  Original: 0x8573d474
**/
void
kp_write_report (
  EL2ReportRegionInfoType  *report_region_info,
  el2_actor_report_t       *report
  )
{
  if (report_region_info == &gEL2ReportForHLOS) {
    kp_write_report_to_hlos (&gEL2ReportForHLOS, report);
  } else if (report_region_info == &gEL2ReportForQSEE) {
    kp_write_report_to_qsee (&gEL2ReportForQSEE, report);
  }
}

#endif
