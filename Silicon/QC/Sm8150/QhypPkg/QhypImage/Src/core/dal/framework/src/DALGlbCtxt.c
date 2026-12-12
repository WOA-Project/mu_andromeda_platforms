/** @file
  QHYP port of core/dal/framework/src/DALGlbCtxt.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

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
static DALSYSSyncHandle   hGlbCtxtSync;
static DALSYSEventHandle  hTimeoutEvent;
static DALGLB_HEADER      *g_shared_token_hdr;
static uint32             HWMutexId;

/* 0x858bf1f0 HYP_ZI */
static DALSYSSyncHandle  hGlbCtxtSync;

/* 0x858bf200 HYP_ZI */
static DALSYSEventHandle  hTimeoutEvent;

/* 0x858bf208 HYP_ZI */
static DALGLB_HEADER  *g_shared_token_hdr;

/* 0x858bf210 HYP_ZI */
static uint32  HWMutexId;

//
// Data without debug information (types and values recovered from the image)
//
/* 0x858bf1f8 */
char  GlbCtxtIsInit;

//
// Code
//

// Original: 0x8573bfb0
DALResult
DALGLBCTXT_Init (
  void
  )
{
  DALResult          ret;
  uint32             smemAlloc;
  uint32             value;
  _DWORD             *ptr;
  DALResult          ret2;
  DALGLB_HEADER      *glb_hdr;
  DALSYSPropertyVar  pDALPropVar;
  DALSYSMemAddr      hDALProps[2];

  DALSYS_SyncCreate (0x10u, &hGlbCtxtSync, 0);
  DALSYS_SyncEnter (hGlbCtxtSync);
  if ((GlbCtxtIsInit & 1) != 0) {
    ret = 0;
    goto LABEL_20;
  }

  smemAlloc = (uint32)smem_alloc (SMEM_DAL_AREA, 0x2000u);
  value     = smemAlloc;
  if (!smemAlloc) {
LABEL_16:
    ret = -1;
    goto LABEL_20;
  }

  ptr = (_DWORD *)smemAlloc;
  if (!hTimeoutEvent) {
    DALSYS_EventCreate (0x40u, &hTimeoutEvent, 0);
  }

  if ((value & 0xFFF) != 0) {
    *ptr = ((value + 4096) & 0xFFFFF000) - value;
  }

  if (!g_shared_token_hdr) {
    g_shared_token_hdr = (DALGLB_HEADER *)((char *)ptr + (uint32)*ptr);
  }

  if (DALSYS_GetDALPropertyHandle (0, hDALProps)) {
    DALSYS_LogEvent (0, 1u, "Failed to get prop handle");
  } else if (DALSYS_GetPropertyValue (hDALProps, "GlbCtxtHWMutexNumber", 0, &pDALPropVar)) {
    DALSYS_LogEvent (0, 1u, "Failed to get GlbCtxtHWMutexNumber");
  } else {
    HWMutexId = pDALPropVar.Val.dwVal;
  }

  ret2    = InterProcHWSpinLock ();
  glb_hdr = g_shared_token_hdr;
  if (ret2) {
    DALSYS_LogEvent (0, 2u, "failed- lock:0x%x", g_shared_token_hdr->lock.lock);
    goto LABEL_16;
  }

  if ((uint32)memcmp ((uint8 *)g_shared_token_hdr->name, "dalspinlock", 11)) {
    memset (&glb_hdr->lock, 0, 0xFF0u);
    *(_DWORD *)glb_hdr->name     = 0;
    glb_hdr->size                = 32;
    *(_DWORD *)&glb_hdr->name[4] = 0;
    *(_DWORD *)&glb_hdr->name[8] = 0;
    strlcpy (glb_hdr->name, "dalspinlock", 12);
    glb_hdr->lock.lock    = 0;
    glb_hdr->lock.version = 0;
  }

  ret                                       = 0;
  *(_DWORD *)((HWMutexId << 12) + 32768000) = 0;
  GlbCtxtIsInit                             = 1;
LABEL_20:
  DALSYS_SyncLeave (hGlbCtxtSync);
  return ret;
}

// Original: 0x8573c1a4
DALResult
DALGLBCTXT_AllocCtxt (
  const char  *name,
  uint32      size_req,
  uint32      lock_type,
  void        **ctxt
  )
{
  DALResult      ret;
  DALGLB_HEADER  *find_or_alloc_header;
  DALGLB_HEADER  *find_or_alloc_header2;

  if (((GlbCtxtIsInit & 1) == 0) && DALGLBCTXT_Init ()) {
    return -1;
  }

  if ((size_req & 0xF) != 0) {
    size_req = (size_req + 16) & 0xFFFFFFF0;
  }

  if (!GlbCtxtLock ()) {
    find_or_alloc_header = _FindOrAllocHeader (name, 0);
    if (find_or_alloc_header) {
      if (ctxt) {
LABEL_10:
        ret   = 0;
        *ctxt = find_or_alloc_header;
LABEL_15:
        *(_DWORD *)((HWMutexId << 12) + 32768000) = 0;
        DALSYS_SyncLeave (hGlbCtxtSync);
        return ret;
      }
    } else {
      find_or_alloc_header2 = _FindOrAllocHeader (0, size_req);
      find_or_alloc_header  = find_or_alloc_header2;
      if (!find_or_alloc_header2) {
        ret = -1;
        goto LABEL_15;
      }

      *(_DWORD *)find_or_alloc_header2->name     = 0;
      find_or_alloc_header2->size                = size_req;
      *(_DWORD *)&find_or_alloc_header2->name[4] = 0;
      *(_DWORD *)&find_or_alloc_header2->name[8] = 0;
      strlcpy (find_or_alloc_header2->name, (uint8 *)name, 12);
      find_or_alloc_header->lock.lock    = 0;
      find_or_alloc_header->lock.version = 0;
      if (ctxt) {
        goto LABEL_10;
      }
    }

    ret = 0;
    goto LABEL_15;
  }

  DALSYS_LogEvent (0, 2u, "failed- lock:0x%x", g_shared_token_hdr->lock.lock);
  return -1;
}

// Original: 0x8573c2b0
DALResult
GlbCtxtLock (
  void
  )
{
  DALResult  status;

  DALSYS_SyncEnter (hGlbCtxtSync);
  status = InterProcHWSpinLock ();
  if (status) {
    DALSYS_SyncLeave (hGlbCtxtSync);
  }

  return status;
}

// Original: 0x8573c2ec
DALGLB_HEADER *
_FindOrAllocHeader (
  const char  *name,
  uint32      size_req
  )
{
  DALGLB_HEADER  *g_shared_token_hdr2;
  uint32         size;
  uint32         size_avail;
  uint64         length;
  int64          n;

  g_shared_token_hdr2 = g_shared_token_hdr;
  if (!g_shared_token_hdr) {
    return g_shared_token_hdr2;
  }

  size = g_shared_token_hdr->size;
  if (g_shared_token_hdr->size) {
    size_avail = 4096;
    while (1) {
      if (name) {
        length = strlen ((int64)name);
        n      = length >= 0xB ? 11LL : length;
        if (!(uint32)memcmp ((uint8 *)g_shared_token_hdr2->name, (uint8 *)name, n)) {
          return g_shared_token_hdr2;
        }
      }

      size_avail         -= size;
      g_shared_token_hdr2 = (DALGLB_HEADER *)((char *)g_shared_token_hdr2 + size);
      if (size_avail) {
        size = g_shared_token_hdr2->size;
        if (g_shared_token_hdr2->size) {
          continue;
        }
      }

      goto LABEL_14;
    }
  }

  size_avail = 4096;
LABEL_14:
  if ((size_avail >= size_req) && (name == 0)) {
    return g_shared_token_hdr2;
  } else {
    return 0;
  }
}

// Original: 0x8573c398
DALResult
DALGLBCTXT_FindCtxt (
  const char  *name,
  void        **ctxt
  )
{
  DALGLB_HEADER  *findOrAllocHeader;
  DALGLB_HEADER  *dalglbHEADER;

  if (((GlbCtxtIsInit & 1) == 0) && DALGLBCTXT_Init ()) {
    return -1;
  }

  if (GlbCtxtLock ()) {
    DALSYS_LogEvent (0, 2u, "failed- lock:0x%x", g_shared_token_hdr->lock.lock);
    return -1;
  }

  findOrAllocHeader = _FindOrAllocHeader (name, 0);
  dalglbHEADER      = findOrAllocHeader;
  if (ctxt) {
    *ctxt = findOrAllocHeader;
  }

  *(_DWORD *)((HWMutexId << 12) + 32768000) = 0;
  DALSYS_SyncLeave (hGlbCtxtSync);
  if (dalglbHEADER) {
    return 0;
  } else {
    return -1;
  }
}

// Original: 0x8573c43c
DALResult
InterProcHWSpinLock (
  void
  )
{
  DALResult          ret;
  int                value;
  uint32             pdwEventIdx;
  DALSYSEventHandle  phEvent;

  *(_DWORD *)((HWMutexId << 12) + 32768000) = 8;
  if ((uint8)*(_DWORD *)((HWMutexId << 12) + 32768000) == 8) {
    return 0;
  }

  ret   = -1;
  value = -1;
  while (++value <= 500) {
    pdwEventIdx = 0;
    phEvent     = hTimeoutEvent;
    DALSYS_EventMultipleWait (&phEvent, 1, 0x3E8u, &pdwEventIdx);
    *(_DWORD *)((HWMutexId << 12) + 32768000) = 8;
    if ((uint8)*(_DWORD *)((HWMutexId << 12) + 32768000) == 8) {
      return 0;
    }
  }

  return ret;
}
