/** @file
  QHYP port of core/dal/framework/src/DALGlbCtxt.c (SC8180X hyp.elf, TZ.XF.5.7).

  DAL global contexts: named blocks shared between processors in the
  SMEM_DAL_AREA, allocated from a page-aligned 4 KB area that starts with
  the "dalspinlock" header. Access is serialised by a local sync object and
  a TCSR hardware mutex (GlbCtxtHWMutexNumber in the DAL properties).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

#define DAL_SUCCESS                       0
#define DAL_ERROR                         (-1)

#define DALSYS_SYNC_ATTR_RESOURCE         0x10
#define DALSYS_EVENT_ATTR_TIMEOUT_EVENT   0x40

#define DALSYS_LOGEVENT_FATAL_ERROR       1
#define DALSYS_LOGEVENT_ERROR             2

//
// SMEM_DAL_AREA allocation, and the page-aligned context area in it.
//
#define DALGLB_SMEM_SIZE                  0x2000
#define DALGLB_CTXT_AREA_SIZE             0x1000
#define DALGLB_PAGE_MASK                  0xFFF

#define DALGLB_SPINLOCK_NAME              "dalspinlock"

#define DALGLB_MIN(a, b)                  (((a) < (b)) ? (a) : (b))

//
// TCSR hardware mutex: writing the processor ID takes it if it is free.
//
#define HWIO_TCSR_MUTEX_REG_n_ADDR(n)     (0x01F40000u + ((n) << 12))
#define HWIO_TCSR_MUTEX_REG_n_BMSK        0xFF
#define HWIO_TCSR_MUTEX_REG_n_IN(n)       (*(volatile uint32 *)(uintptr_t)HWIO_TCSR_MUTEX_REG_n_ADDR (n))
#define HWIO_TCSR_MUTEX_REG_n_OUT(n, v)   (*(volatile uint32 *)(uintptr_t)HWIO_TCSR_MUTEX_REG_n_ADDR (n) = (v))

#define DALGLB_HWMUTEX_PID                8
#define DALGLB_HWMUTEX_UNLOCKED           0
#define DALGLB_HWMUTEX_MAX_RETRIES        500
#define DALGLB_HWMUTEX_YIELD_US           1000

//
// Local functions
//
static DALResult
GlbCtxtLock (
  void
  );

static DALGLB_HEADER *
_FindOrAllocHeader (
  const char  *name,
  uint32      size_req
  );

static DALResult
InterProcHWSpinLock (
  void
  );

//
// Data
//

//
// Set by InterProcSpinInit; stock folds the calls through them into
// direct calls (stored once, so no symbols).
//
static DALResult (*InterProcSpinLock)(void);
static void (*InterProcSpinUnLock)(void);

/* 0x858bf1f0 HYP_ZI */
static DALSYSSyncHandle  hGlbCtxtSync;

/* 0x858bf1f8 HYP_ZI (shrunk to a byte in stock) */
static int  GlbCtxtIsInit;

/* 0x858bf200 HYP_ZI */
static DALSYSEventHandle  hTimeoutEvent;

/* 0x858bf208 HYP_ZI */
static DALGLB_HEADER  *g_shared_token_hdr;

/* 0x858bf210 HYP_ZI */
static uint32  HWMutexId;

//
// Code
//

/**
  Inlined into DALGLBCTXT_Init in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) uint32
_AllocGlbCtxtMem (
  void
  )
{
  return (uint32)(uintptr_t)smem_alloc (SMEM_DAL_AREA, DALGLB_SMEM_SIZE);
}

/**
  Wait for the timeout event for up to times microseconds.
  Inlined into InterProcHWSpinLock in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
_LockYield (
  int  times
  )
{
  DALSYSEventHandle  hEvent[1];
  uint32             dwIdx;

  dwIdx     = 0;
  hEvent[0] = hTimeoutEvent;
  DALSYS_EventMultipleWait (hEvent, 1, times, &dwIdx);
}

/**
  Initialise a context header.
  Inlined into DALGLBCTXT_Init and DALGLBCTXT_AllocCtxt in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
_PopulateLockHdr (
  DALGLB_HEADER  *lock_hdr,
  uint32         size,
  const char     *name
  )
{
  lock_hdr->size = size;
  __builtin_memset (lock_hdr->name, 0, sizeof (lock_hdr->name));
  strlcpy (lock_hdr->name, name, sizeof (lock_hdr->name));
  lock_hdr->lock.lock    = 0;
  lock_hdr->lock.version = 0;
}

/**
  Release the TCSR hardware mutex.
  Inlined into its callers in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
InterProcHWSpinUnLock (
  void
  )
{
  HWIO_TCSR_MUTEX_REG_n_OUT (HWMutexId, DALGLB_HWMUTEX_UNLOCKED);
}

/**
  Take the TCSR hardware mutex, yielding 1 ms between attempts. As in
  stock, it is tried 502 times before giving up.

  Original: 0x8573c43c
**/
static DALResult
InterProcHWSpinLock (
  void
  )
{
  int  waitTime;

  waitTime = -1;

  while ((HWIO_TCSR_MUTEX_REG_n_OUT (HWMutexId, DALGLB_HWMUTEX_PID),
          ((HWIO_TCSR_MUTEX_REG_n_IN (HWMutexId) & HWIO_TCSR_MUTEX_REG_n_BMSK) != DALGLB_HWMUTEX_PID)))
  {
    if (++waitTime > DALGLB_HWMUTEX_MAX_RETRIES) {
      return DAL_ERROR;
    }

    _LockYield (DALGLB_HWMUTEX_YIELD_US);
  }

  return DAL_SUCCESS;
}

/**
  Read the hardware mutex number and select the hardware spinlock.
  Inlined into DALGLBCTXT_Init in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
InterProcSpinInit (
  void
  )
{
  DevCfgMemAddr      hProp[2];
  DALResult          ret;
  DALSYSPropertyVar  glbCtxtProp;

  ret = DALSYS_GetDALPropertyHandle (0, hProp);
  if (ret != DAL_SUCCESS) {
    DALSYS_LogEvent (0, DALSYS_LOGEVENT_FATAL_ERROR, "Failed to get prop handle");
  } else {
    ret = DALSYS_GetPropertyValue (hProp, "GlbCtxtHWMutexNumber", 0, &glbCtxtProp);
    if (ret != DAL_SUCCESS) {
      DALSYS_LogEvent (0, DALSYS_LOGEVENT_FATAL_ERROR, "Failed to get GlbCtxtHWMutexNumber");
    } else {
      HWMutexId = glbCtxtProp.Val.dwVal;
    }
  }

  InterProcSpinLock   = InterProcHWSpinLock;
  InterProcSpinUnLock = InterProcHWSpinUnLock;
}

/**
  Set up the global context area: allocate it in SMEM, read the hardware
  mutex number and create the "dalspinlock" header if no processor has
  yet.

  Original: 0x8573bfb0
**/
DALResult
DALGLBCTXT_Init (
  void
  )
{
  UINTN          DALSmemBaseAddr;
  DALResult      ret;
  DALGLB_HEADER  *glb_hdr;

  DALSYS_SyncCreate (DALSYS_SYNC_ATTR_RESOURCE, &hGlbCtxtSync, NULL);

  DALSYS_SyncEnter (hGlbCtxtSync);

  if (GlbCtxtIsInit) {
    ret = DAL_SUCCESS;
    goto exit;
  }

  DALSmemBaseAddr = _AllocGlbCtxtMem ();
  if (DALSmemBaseAddr == 0) {
    ret = DAL_ERROR;
    goto exit;
  }

  if (hTimeoutEvent == NULL) {
    DALSYS_EventCreate (DALSYS_EVENT_ATTR_TIMEOUT_EVENT, &hTimeoutEvent, NULL);
  }

  //
  // The first word holds the offset of the page-aligned context area.
  //
  if ((DALSmemBaseAddr & DALGLB_PAGE_MASK) != 0) {
    *(uint32 *)DALSmemBaseAddr = ((DALSmemBaseAddr + DALGLB_CTXT_AREA_SIZE) & 0xFFFFF000) -
                                 DALSmemBaseAddr;
  }

  if (g_shared_token_hdr == NULL) {
    g_shared_token_hdr = (DALGLB_HEADER *)(DALSmemBaseAddr + *(uint32 *)DALSmemBaseAddr);
  }

  InterProcSpinInit ();

  if (InterProcSpinLock () == DAL_SUCCESS) {
    glb_hdr = g_shared_token_hdr;
    if (memcmp (glb_hdr->name, DALGLB_SPINLOCK_NAME, sizeof (DALGLB_SPINLOCK_NAME) - 1) != 0) {
      memset (&glb_hdr->lock, 0, DALGLB_CTXT_AREA_SIZE - offsetof (DALGLB_HEADER, lock));
      _PopulateLockHdr (glb_hdr, sizeof (DALGLB_HEADER), DALGLB_SPINLOCK_NAME);
    }

    InterProcSpinUnLock ();
    GlbCtxtIsInit = 1;
    ret           = DAL_SUCCESS;
  } else {
    DALSYS_LogEvent (
      0,
      DALSYS_LOGEVENT_ERROR,
      "failed- lock:0x%x",
      g_shared_token_hdr->lock.lock
      );
    ret = DAL_ERROR;
  }

exit:
  DALSYS_SyncLeave (hGlbCtxtSync);
  return ret;
}

/**
  Take the local sync object and the hardware mutex.

  Original: 0x8573c2b0
**/
static DALResult
GlbCtxtLock (
  void
  )
{
  DALResult  ret;

  DALSYS_SyncEnter (hGlbCtxtSync);

  ret = InterProcSpinLock ();
  if (ret != DAL_SUCCESS) {
    DALSYS_SyncLeave (hGlbCtxtSync);
  }

  return ret;
}

/**
  Inlined into its callers in stock (no symbol).
**/
static inline __attribute__ ((always_inline)) void
GlbCtxtUnLock (
  void
  )
{
  InterProcSpinUnLock ();
  DALSYS_SyncLeave (hGlbCtxtSync);
}

/**
  With a name, the context of that name (first 11 characters at most).
  Without, the end of the used area if size_req bytes are free there.

  Original: 0x8573c2ec
**/
static DALGLB_HEADER *
_FindOrAllocHeader (
  const char  *name,
  uint32      size_req
  )
{
  uint32         size_avail;
  DALGLB_HEADER  *glb_hdr;

  size_avail = DALGLB_CTXT_AREA_SIZE;
  glb_hdr    = g_shared_token_hdr;

  if (glb_hdr == NULL) {
    return glb_hdr;
  }

  while ((size_avail != 0) && (glb_hdr->size != 0)) {
    if ((name != NULL) &&
        (memcmp (glb_hdr->name, name, DALGLB_MIN (strlen (name), sizeof (glb_hdr->name) - 1)) == 0))
    {
      return glb_hdr;
    }

    size_avail -= glb_hdr->size;
    glb_hdr     = (DALGLB_HEADER *)((UINTN)glb_hdr + glb_hdr->size);
  }

  if ((size_avail < size_req) || (name != NULL)) {
    glb_hdr = NULL;
  }

  return glb_hdr;
}

/**
  Find the global context called name, or allocate size_req bytes (rounded
  up to 16) for it. lock_type is unused.

  Original: 0x8573c1a4
**/
DALResult
DALGLBCTXT_AllocCtxt (
  const char  *name,
  uint32      size_req,
  uint32      lock_type,
  void        **ctxt
  )
{
  DALResult      ret;
  DALGLB_HEADER  *_hdr;

  if (!GlbCtxtIsInit) {
    if (DALGLBCTXT_Init () != DAL_SUCCESS) {
      return DAL_ERROR;
    }
  }

  if ((size_req & 0xF) != 0) {
    size_req = (size_req + 16) & 0xFFFFFFF0;
  }

  if (GlbCtxtLock () == DAL_SUCCESS) {
    _hdr = _FindOrAllocHeader (name, 0);
    if (_hdr == NULL) {
      _hdr = _FindOrAllocHeader (NULL, size_req);
      if (_hdr != NULL) {
        _PopulateLockHdr (_hdr, size_req, name);
      }
    }

    if (_hdr == NULL) {
      ret = DAL_ERROR;
    } else {
      if (ctxt != NULL) {
        *ctxt = _hdr;
      }

      ret = DAL_SUCCESS;
    }

    GlbCtxtUnLock ();
  } else {
    DALSYS_LogEvent (
      0,
      DALSYS_LOGEVENT_ERROR,
      "failed- lock:0x%x",
      g_shared_token_hdr->lock.lock
      );
    ret = DAL_ERROR;
  }

  return ret;
}

/**
  Find the global context called name.

  Original: 0x8573c398
**/
DALResult
DALGLBCTXT_FindCtxt (
  const char  *name,
  void        **ctxt
  )
{
  DALGLB_HEADER  *_hdr;

  if (!GlbCtxtIsInit) {
    if (DALGLBCTXT_Init () != DAL_SUCCESS) {
      return DAL_ERROR;
    }
  }

  if (GlbCtxtLock () == DAL_SUCCESS) {
    _hdr = _FindOrAllocHeader (name, 0);
    if (ctxt != NULL) {
      *ctxt = _hdr;
    }

    GlbCtxtUnLock ();

    return (_hdr != NULL) ? DAL_SUCCESS : DAL_ERROR;
  } else {
    DALSYS_LogEvent (
      0,
      DALSYS_LOGEVENT_ERROR,
      "failed- lock:0x%x",
      g_shared_token_hdr->lock.lock
      );
  }

  return DAL_ERROR;
}
