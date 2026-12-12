/** @file
  QHYP port of core/dal/framework/sys/src/DALModEnv.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Data
//
static DALEventObject  commonObject;

/* 0x858bf218 HYP_ZI */
static DALEventObject  commonObject;

//
// Data without debug information (types and values recovered from the image)
//
/* 0x858bf214 */
char  modHasInit;

//
// Code
//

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

// Original: 0x8573c530
void
DALSYS_InitMod (
  DALSYSConfig  *pCfg
  )
{
  if ((modHasInit & 1) == 0) {
    DALDeviceFwk_Init ();
    modHasInit = 1;
  }
}

// Original: 0x8573c564
DALResult
DALSYS_DestroyObject (
  DALSYSObjHandle  hObj
  )
{
  return 0;
}

// Original: 0x8573c56c
DALResult
DALSYS_CopyObject (
  DALSYSObjHandle  hObjOrig,
  DALSYSObjHandle  *phObjCopy
  )
{
  return -1;
}

// Original: 0x8573c574
DALResult
DALSYS_RegisterWorkLoop (
  uint32                dwPriority,
  uint32                dwMaxNumEvents,
  DALSYSWorkLoopHandle  *phWorkLoop,
  DALSYSWorkLoopObj     *pWorkLoopObj
  )
{
  return -1;
}

// Original: 0x8573c57c
DALResult
DALSYS_AddEventToWorkLoop (
  DALSYSWorkLoopHandle   hWorkLoop,
  DALSYSWorkLoopExecute  pfnWorkLoopExecute,
  void                   *pArg,
  DALSYSEventHandle      hEvent,
  DALSYSSyncHandle       hSync
  )
{
  return -1;
}

// Original: 0x8573c584
DALResult
DALSYS_DeleteEventFromWorkLoop (
  DALSYSWorkLoopHandle  hWorkLoop,
  DALSYSEventHandle     hEvent
  )
{
  return -1;
}

// Original: 0x8573c58c
DALResult
DALSYS_EventCreate (
  uint32             dwEvtAttrib,
  DALSYSEventHandle  *phEvent,
  DALSYSEventObj     *pEventObj
  )
{
  char       byteValue;
  DALResult  result;

  byteValue = dwEvtAttrib;
  result    = -1;
  if (((byteValue & 0x20) != 0) && phEvent) {
    if (pEventObj) {
      *phEvent                        = pEventObj;
      LODWORD (pEventObj->_bSpace[0]) = 33;
      return 0;
    }
  }

  return result;
}

// Original: 0x8573c5b4
DALResult
DALSYS_EventCtrlEx (
  DALSYSEventHandle  hEvent,
  uint32             dwCtrl,
  uint32             dwParam,
  void               *pPayload,
  uint32             dwPayloadSize
  )
{
  uint64  pEventObj;

  void  (*value)(
    _QWORD,
    _QWORD,
    void *,
    _QWORD
    );

  pEventObj = (uint64)hEvent & 0xFFFFFFFFFFFFFFFELL;
  if (((uint64)hEvent & 0xFFFFFFFFFFFFFFFELL) == 0) {
    return -1;
  }

  if (dwCtrl == 256) {
    if ((*(_BYTE *)pEventObj & 0x20) != 0) {
      value = *(void (* *)(_QWORD, _QWORD, void *, _QWORD))(pEventObj + 16);
      if (value) {
        value (*(_QWORD *)(pEventObj + 24), dwParam, pPayload, dwPayloadSize);
        return 0;
      }
    }

    return -1;
  }

  return 0;
}

// Original: 0x8573c60c
DALResult
DALSYS_EventWait (
  DALSYSEventHandle  hEvent
  )
{
  return -1;
}

// Original: 0x8573c614
DALResult
DALSYS_EventMultipleWait (
  DALSYSEventHandle  *phEvent,
  int                nEvents,
  uint32             dwTimeoutUs,
  uint32             *pdwEventIdx
  )
{
  return -1;
}

// Original: 0x8573c61c
DALResult
DALSYS_SetupCallbackEvent (
  DALSYSEventHandle      hEvent,
  DALSYSCallbackFunc     cbFunc,
  DALSYSCallbackFuncCtx  cbFuncCtx
  )
{
  uint64  pEventObj;

  pEventObj = (uint64)hEvent & 0xFFFFFFFFFFFFFFFELL;
  if ((((uint64)hEvent & 0xFFFFFFFFFFFFFFFELL) == 0) || ((*(_BYTE *)pEventObj & 0x20) == 0)) {
    return -1;
  }

  *(_QWORD *)(pEventObj + 16) = cbFunc;
  *(_QWORD *)(pEventObj + 24) = cbFuncCtx;
  return 0;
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

// Original: 0x8573c640
DALResult
DALSYS_SyncCreate (
  uint32            dwAttribs,
  DALSYSSyncHandle  *phSync,
  DALSYSSyncObj     *pSyncObj
  )
{
  DALSYSSyncObj  *dalsysSyncObj;

  dalsysSyncObj = (DALSYSSyncObj *)&commonObject;
  if (pSyncObj) {
    dalsysSyncObj = pSyncObj;
  }

  *phSync = dalsysSyncObj;
  return 0;
}

// Original: 0x8573c668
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
