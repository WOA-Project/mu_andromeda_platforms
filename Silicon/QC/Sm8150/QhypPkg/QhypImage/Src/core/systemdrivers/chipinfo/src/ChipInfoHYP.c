/** @file
  QHYP port of core/systemdrivers/chipinfo/src/ChipInfoHYP.c (SC8180X hyp.elf, TZ.XF.5.7).

  ChipInfo OS layer for the hypervisor: SMEM socinfo access and small helpers.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  Locate the SoC information (SMEM_HW_SW_BUILD_ID) in shared memory.

  @return The SoC information, or NULL if it is missing.

  Original: 0x857318f0
**/
DalPlatformInfoSMemType *
ChipInfo_GetSocInfo (
  void
  )
{
  uint32                   nSize;
  DalPlatformInfoSMemType  *pSMem;

  pSMem = (DalPlatformInfoSMemType *)smem_get_addr (SMEM_HW_SW_BUILD_ID, &nSize);
  if ((nSize == 0) || (pSMem == NULL)) {
    return NULL;
  }

  return pSMem;
}

/**
  Unmaps SMEM after chip info has been read; SMEM stays mapped here.

  Original: 0x85731948
**/
void
ChipInfo_UnmapSMem (
  void
  )
{
}

/**
  Allocate from the hypervisor heap.

  Original: 0x8573194c
**/
void *
ChipInfo_malloc (
  uint32  nSize
  )
{
  return hyp_malloc (nSize);
}

/**
  Bounded copy.

  @return pDest, or NULL if an argument is NULL or empty or nothing was
          copied.

  Original: 0x85731954
**/
void *
ChipInfo_memcpy (
  void        *pDest,
  uint32      nDestLen,
  const void  *pSrc,
  uint32      nSrcLen
  )
{
  size_t  nCopied;

  if ((pDest == NULL) || (nDestLen == 0) || (pSrc == NULL) || (nSrcLen == 0)) {
    return NULL;
  }

  nCopied = memscpy (pDest, nDestLen, pSrc, nSrcLen);
  if (nCopied == 0) {
    return NULL;
  }

  return pDest;
}

/**
  Bounded string copy.

  @return szDest, or NULL if an argument is NULL or nDestLen is 0.

  Original: 0x857319a4
**/
char *
ChipInfo_strcpy (
  char        *szDest,
  const char  *szSrc,
  uint32      nDestLen
  )
{
  if ((szDest == NULL) || (szSrc == NULL) || (nDestLen == 0)) {
    return NULL;
  }

  strlcpy (szDest, (uint8 *)szSrc, nDestLen);

  return szDest;
}
