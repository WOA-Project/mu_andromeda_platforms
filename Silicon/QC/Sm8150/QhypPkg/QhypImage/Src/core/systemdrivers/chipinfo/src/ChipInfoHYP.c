/** @file
  QHYP port of core/systemdrivers/chipinfo/src/ChipInfoHYP.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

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

// Original: 0x857318f0
DalPlatformInfoSMemType *
ChipInfo_GetSocInfo (
  void
  )
{
  DalPlatformInfoSMemType  *result;
  bool                     flag;
  uint32                   buf_size;

  result = (DalPlatformInfoSMemType *)smem_get_addr (SMEM_HW_SW_BUILD_ID, &buf_size);
  if (buf_size) {
    flag = result == 0;
  } else {
    flag = 1;
  }

  if (flag) {
    return 0;
  }

  return result;
}

// Original: 0x8573194c
void *
ChipInfo_malloc (
  uint32  nSize
  )
{
  return hyp_malloc (nSize);
}

// Original: 0x85731954
void *
ChipInfo_memcpy (
  void        *pDest,
  uint32      nDestLen,
  const void  *pSrc,
  uint32      nSrcLen
  )
{
  void    *result;
  size_t  nCopied;

  result = 0;
  if (pDest && nDestLen && pSrc && nSrcLen) {
    nCopied = memscpy (pDest, nDestLen, pSrc, nSrcLen);
    result  = pDest;
    if (!nCopied) {
      return 0;
    }
  }

  return result;
}

// Original: 0x857319a4
char *
ChipInfo_strcpy (
  char        *szDest,
  const char  *szSrc,
  uint32      nDestLen
  )
{
  char  *result;

  result = 0;
  if (szDest && szSrc) {
    if (nDestLen) {
      strlcpy (szDest, (uint8 *)szSrc, nDestLen);
      return szDest;
    }
  }

  return result;
}
