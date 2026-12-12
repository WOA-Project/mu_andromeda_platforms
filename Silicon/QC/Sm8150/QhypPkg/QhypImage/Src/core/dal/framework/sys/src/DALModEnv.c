/** @file
  QHYP port of core/dal/framework/sys/src/DALModEnv.c (SC8180X hyp.elf, TZ.XF.5.7).

  Minimal DALSYS environment: only callback events are supported, sync
  objects are no-ops (DAL runs single-threaded), work loops do not exist.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//
#define DAL_SUCCESS  0
#define DAL_ERROR    (-1)

#define DALSYSCMN_EVENT_OBJECT_ID         0x01u
#define DALSYS_EVENT_ATTR_CALLBACK_EVENT  0x20u
#define DALSYS_EVENT_CTRL_TRIGGER         0x100u

#define DALSYSCMN_HANDLE_TO_OBJECT(h)  ((_DALSYSEventObj *)((uintptr_t)(h) & ~(uintptr_t)1))

//
// Data
//
static int             modHasInit;
static DALEventObject  commonObject;

/* 0x858bf214 HYP_ZI */
static int  modHasInit;

/* 0x858bf218 HYP_ZI */
static DALEventObject  commonObject;

//
// Code
//

/**
  Initializes the DAL module environment (once).

  Original: 0x8573c530
**/
void
DALSYS_InitMod (
  DALSYSConfig  *pCfg
  )
{
  if (!modHasInit) {
    DALDeviceFwk_Init ();
    modHasInit = 1;
  }
}

/**
  De-initializes the DAL module environment.

  Original: 0x8573c560
**/
void
DALSYS_DeInitMod (
  void
  )
{
  DALDeviceFwk_DeInit ();
}

/**
  Destroys a DALSYS object; objects are caller-owned, nothing to do.

  Original: 0x8573c564
**/
DALResult
DALSYS_DestroyObject (
  DALSYSObjHandle  hObj
  )
{
  return DAL_SUCCESS;
}

/**
  Not supported.

  Original: 0x8573c56c
**/
DALResult
DALSYS_CopyObject (
  DALSYSObjHandle  hObjOrig,
  DALSYSObjHandle  *phObjCopy
  )
{
  return DAL_ERROR;
}

/**
  Not supported.

  Original: 0x8573c574
**/
DALResult
DALSYS_RegisterWorkLoop (
  uint32                dwPriority,
  uint32                dwMaxNumEvents,
  DALSYSWorkLoopHandle  *phWorkLoop,
  DALSYSWorkLoopObj     *pWorkLoopObj
  )
{
  return DAL_ERROR;
}

/**
  Not supported.

  Original: 0x8573c57c
**/
DALResult
DALSYS_AddEventToWorkLoop (
  DALSYSWorkLoopHandle   hWorkLoop,
  DALSYSWorkLoopExecute  pfnWorkLoopExecute,
  void                   *pArg,
  DALSYSEventHandle      hEvent,
  DALSYSSyncHandle       hSync
  )
{
  return DAL_ERROR;
}

/**
  Not supported.

  Original: 0x8573c584
**/
DALResult
DALSYS_DeleteEventFromWorkLoop (
  DALSYSWorkLoopHandle  hWorkLoop,
  DALSYSEventHandle     hEvent
  )
{
  return DAL_ERROR;
}

/**
  Creates an event in the caller-provided pEventObj. Only callback events
  are supported.

  Original: 0x8573c58c
**/
DALResult
DALSYS_EventCreate (
  uint32             dwEvtAttrib,
  DALSYSEventHandle  *phEvent,
  DALSYSEventObj     *pEventObj
  )
{
  _DALSYSEventObj  *_pEventObj = (_DALSYSEventObj *)pEventObj;

  if (((dwEvtAttrib & DALSYS_EVENT_ATTR_CALLBACK_EVENT) == 0) || (phEvent == NULL) || (_pEventObj == NULL)) {
    return DAL_ERROR;
  }

  _pEventObj->dwObjInfo = DALSYSCMN_EVENT_OBJECT_ID | DALSYS_EVENT_ATTR_CALLBACK_EVENT;
  *phEvent              = _pEventObj;

  return DAL_SUCCESS;
}

/**
  Controls an event. Triggering a callback event invokes its callback;
  every other control is accepted and ignored.

  Original: 0x8573c5b4
**/
DALResult
DALSYS_EventCtrlEx (
  DALSYSEventHandle  hEvent,
  uint32             dwCtrl,
  uint32             dwParam,
  void               *pPayload,
  uint32             dwPayloadSize
  )
{
  DALResult        nErr = DAL_SUCCESS;
  _DALSYSEventObj  *pEventObj;

  pEventObj = DALSYSCMN_HANDLE_TO_OBJECT (hEvent);
  if (pEventObj == NULL) {
    return DAL_ERROR;
  }

  if (dwCtrl == DALSYS_EVENT_CTRL_TRIGGER) {
    if (((pEventObj->dwObjInfo & DALSYS_EVENT_ATTR_CALLBACK_EVENT) != 0) && (pEventObj->cbFunc != NULL)) {
      pEventObj->cbFunc (pEventObj->cbFuncCtx, dwParam, pPayload, dwPayloadSize);
    } else {
      nErr = DAL_ERROR;
    }
  }

  return nErr;
}

/**
  Not supported.

  Original: 0x8573c60c
**/
DALResult
DALSYS_EventWait (
  DALSYSEventHandle  hEvent
  )
{
  return DAL_ERROR;
}

/**
  Not supported.

  Original: 0x8573c614
**/
DALResult
DALSYS_EventMultipleWait (
  DALSYSEventHandle  *phEvent,
  int                nEvents,
  uint32             dwTimeoutUs,
  uint32             *pdwEventIdx
  )
{
  return DAL_ERROR;
}

/**
  Sets the callback of a callback event.

  Original: 0x8573c61c
**/
DALResult
DALSYS_SetupCallbackEvent (
  DALSYSEventHandle      hEvent,
  DALSYSCallbackFunc     cbFunc,
  DALSYSCallbackFuncCtx  cbFuncCtx
  )
{
  _DALSYSEventObj  *pEventObj;

  pEventObj = DALSYSCMN_HANDLE_TO_OBJECT (hEvent);
  if ((pEventObj == NULL) || ((pEventObj->dwObjInfo & DALSYS_EVENT_ATTR_CALLBACK_EVENT) == 0)) {
    return DAL_ERROR;
  }

  pEventObj->cbFunc    = cbFunc;
  pEventObj->cbFuncCtx = cbFuncCtx;

  return DAL_SUCCESS;
}

/**
  Creates a sync object: pSyncObj if given, else the shared commonObject.

  Original: 0x8573c640
**/
DALResult
DALSYS_SyncCreate (
  uint32            dwAttribs,
  DALSYSSyncHandle  *phSync,
  DALSYSSyncObj     *pSyncObj
  )
{
  if (pSyncObj == NULL) {
    *phSync = (DALSYSSyncHandle)&commonObject;
  } else {
    *phSync = (DALSYSSyncHandle)pSyncObj;
  }

  return DAL_SUCCESS;
}

/**
  Enters a DAL sync object; DAL runs single-threaded here.

  Original: 0x8573c65c
**/
void
DALSYS_SyncEnter (
  DALSYSSyncHandle  hSync
  )
{
}

/**
  Leaves a DAL sync object; DAL runs single-threaded here.

  Original: 0x8573c660
**/
void
DALSYS_SyncLeave (
  DALSYSSyncHandle  hSync
  )
{
}

/**
  Busy-waits pause_time_us microseconds.

  Original: 0x8573c664
**/
void
DALSYS_BusyWait (
  uint32  pause_time_us
  )
{
  busywait (pause_time_us);
}

/**
  DAL event logging; discarded.

  Original: 0x8573c668
**/
void
DALSYS_LogEvent (
  DALDEVICEID  DeviceId,
  uint32       dwLogEventType,
  const char   *pszFmt,
  ...
  )
{
}

/**
  Attaches the system handle to a DAL device; unused here.

  Original: 0x8573c680
**/
void
DALSYS_InitSystemHandle (
  DalDeviceHandle  *hDalDevice
  )
{
}
