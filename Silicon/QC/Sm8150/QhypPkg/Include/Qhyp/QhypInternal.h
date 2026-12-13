/** @file
  Common include for every QHYP source file.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QHYP_INTERNAL_H_
#define QHYP_INTERNAL_H_

#include <Base.h>
#include <Qhyp/QhypCompat.h>
#include <Qhyp/QhypLayout.h>
#include <Qhyp/QhypTypes.h>
#include <Qhyp/QhypProtos.h>
#include <Qhyp/QhypGlobals.h>
#include <Qhyp/QhypAsm.h>
#include <Qhyp/QhypLibc.h>
#include <Library/QhypTargetLib.h>

//
// hyp_log priorities (TZ message levels). Every level goes to the DIAG log;
// HYP_LOG_FATAL then triggers the secure watchdog and hangs the CPU.
//
#define HYP_LOG_LOW    0u
#define HYP_LOG_MED    1u
#define HYP_LOG_HIGH   2u
#define HYP_LOG_ERROR  3u
#define HYP_LOG_FATAL  4u
#define HYP_LOG_DEBUG  5u

#endif
