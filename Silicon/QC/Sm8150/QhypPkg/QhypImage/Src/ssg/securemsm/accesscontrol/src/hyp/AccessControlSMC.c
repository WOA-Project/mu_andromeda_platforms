/** @file
  QHYP port of ssg/securemsm/accesscontrol/src/hyp/AccessControlSMC.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static err_ret_t
mapBuffersToHyp (
  const hyp_memprot_ipa_info_t         *IPAinfo,
  uint32                               IPAinfolistsize,
  hyp_memprot_ipa_info_t               **IPAinfo_hyp,
  const uint32                         *sourceVMlist,
  uint32                               srcVMlistsize,
  uint32                               **srcVMlist_hyp,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               dstVMlistsize,
  hyp_memprot_dstVM_perm_info_t        **destVMlist_hyp
  );

static err_ret_t
unmapBuffersFromHyp (
  const hyp_memprot_ipa_info_t         *IPAinfo,
  uint32                               IPAinfolistsize,
  hyp_memprot_ipa_info_t               **IPAinfo_hyp,
  const uint32                         *sourceVMlist,
  uint32                               srcVMlistsize,
  uint32                               **srcVMlist_hyp,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               dstVMlistsize,
  hyp_memprot_dstVM_perm_info_t        **destVMlist_hyp
  );

//
// Data
//
extern hyp_syscall_entry_t  hyp_syscall_entry_hyp_assign;
extern hyp_syscall_entry_t  hyp_syscall_entry_ACAllowAccessToSmmuProtectedRegions;

/* 0x85759520 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_assign = { .smc_id = 0x2000c16, .param_id = 0x1117, .flags = 0x80000000, .func = hyp_assign };

/* 0x85759538 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_ACAllowAccessToSmmuProtectedRegions = {
  .smc_id   = 0x2000c1a,
  .param_id = 0x115,
  .flags    = 0x80000000,
  .func     = ACAllowAccessToSmmuProtectedRegions
};

//
// Code
//

// Original: 0x85722a84
void
copyBuffersToHyp (
  const hyp_memprot_ipa_info_t         *IPAinfo,
  uint32                               IPAinfolistsize,
  hyp_memprot_ipa_info_t               **IPAinfo_hyp,
  const uint32                         *sourceVMlist,
  uint32                               srcVMlistsize,
  uint32                               **srcVMlist_hyp,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               dstVMlistsize,
  hyp_memprot_dstVM_perm_info_t        **destVMlist_hyp
  )
{
  uint32  value;
  int64   value2;
  uint64  *p_IPAsize;
  uint64  *ptr;
  char    byteValue;
  char    byteValue2;
  char    byteValue3;
  char    byteValue4;
  char    byteValue5;
  char    byteValue6;
  char    byteValue7;
  uint64  *ptr2;
  char    *str;
  char    byteValue8;
  char    byteValue9;
  char    byteValue10;
  char    byteValue11;
  char    byteValue12;
  char    byteValue13;
  char    byteValue14;
  uint64  *ptr3;
  char    *str2;
  _DWORD  *ptr4;
  int64   value3;
  int     value4;
  uint64  value5;
  uint64  *p_ctx;
  int64   value6;
  int     value7;
  int     value8;
  uint64  value9;
  int     value10;

  value = IPAinfolistsize >> 4;
  if (IPAinfolistsize >> 4) {
    value2    = 0;
    p_IPAsize = &IPAinfo->IPAsize;
    ptr       = &(*IPAinfo_hyp)->IPAsize;
    do {
      ++value2;
      byteValue            = *((_BYTE *)p_IPAsize - 8);
      byteValue2           = *((_BYTE *)p_IPAsize - 6);
      byteValue3           = *((_BYTE *)p_IPAsize - 5);
      byteValue4           = *((_BYTE *)p_IPAsize - 7);
      byteValue5           = *((_BYTE *)p_IPAsize - 4);
      byteValue6           = *((_BYTE *)p_IPAsize - 2);
      byteValue7           = *((_BYTE *)p_IPAsize - 1);
      *((_BYTE *)ptr - 3)  = *((_BYTE *)p_IPAsize - 3);
      *((_BYTE *)ptr - 7)  = byteValue4;
      *((_BYTE *)ptr - 8)  = byteValue;
      ptr2                 = ptr - 1;
      *((_BYTE *)ptr2 + 3) = byteValue3;
      *((_BYTE *)ptr2 + 2) = byteValue2;
      *((_BYTE *)ptr2 + 4) = byteValue5;
      str                  = (char *)ptr - 4;
      str[3]               = byteValue7;
      str[2]               = byteValue6;
      byteValue8           = *((_BYTE *)p_IPAsize + 5);
      byteValue9           = *(_BYTE *)p_IPAsize;
      byteValue10          = *((_BYTE *)p_IPAsize + 3);
      LOBYTE (str)         = *((_BYTE *)p_IPAsize + 2);
      byteValue11          = *((_BYTE *)p_IPAsize + 4);
      byteValue12          = *((_BYTE *)p_IPAsize + 6);
      byteValue13          = *((_BYTE *)p_IPAsize + 7);
      byteValue14          = *((_BYTE *)p_IPAsize + 1);
      p_IPAsize           += 2;
      *((_BYTE *)ptr + 5)  = byteValue8;
      *((_BYTE *)ptr + 3)  = byteValue10;
      *((_BYTE *)ptr + 2)  = (_BYTE)str;
      ptr3                 = ptr + 2;
      *((_BYTE *)ptr + 1)  = byteValue14;
      *(_BYTE *)ptr        = byteValue9;
      *((_BYTE *)ptr + 4)  = byteValue11;
      str2                 = (char *)ptr + 4;
      str2[3]              = byteValue13;
      str2[2]              = byteValue12;
      ptr                  = ptr3;
    } while (value2 != value);
  }

  if (srcVMlistsize >> 2) {
    ptr4   = *srcVMlist_hyp;
    value3 = 0;
    do {
      value4 = *sourceVMlist++;
      ++value3;
      *ptr4++ = value4;
    } while (value3 != srcVMlistsize >> 2);
  }

  if (dstVMlistsize >= 0x18) {
    value5 = 0;
    p_ctx  = &destVMlist->ctx;
    value6 = *destVMlist_hyp + 8LL;
    do {
      value7 = *((_DWORD *)p_ctx - 2);
      value8 = *((_DWORD *)p_ctx - 1);
      value9 = *p_ctx;
      ++value5;
      value10                 = *((_DWORD *)p_ctx + 2);
      p_ctx                  += 3;
      *(_DWORD *)(value6 - 8) = value7;
      *(_DWORD *)(value6 - 4) = value8;
      *(_QWORD *)value6       = value9;
      *(_DWORD *)(value6 + 8) = value10;
      value6                 += 24;
    } while (value5 < dstVMlistsize / 0x18uLL);
  }
}

// Original: 0x85722bfc
uint64
hyp_assign (
  const hyp_memprot_ipa_info_t         *IPAinfo,
  uint32                               IPAinfolistsize,
  const uint32                         *sourceVMlist,
  uint32                               srcVMlistsize,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               dstVMlistsize,
  uint64                               spare,
  hyp_smc_rsp_t                        *rsp
  )
{
  int                            value;
  int                            acRemapCPZVmList;
  int64                          value2;
  int                            ret_status;
  uint32                         srcVMlistcnt;
  uint32                         *VMlist;
  uint32                         value3;
  int                            value4;
  hyp_memprot_dstVM_perm_info_t  *dstVMlist2;
  uint32                         value5;
  hyp_memprot_dstVM_perm_info_t  *IPAinfo_hyp;
  uint64                         value6;
  hyp_memprot_dstVM_perm_info_t  *destVMlist_hyp;
  uint32                         uNumMappings;
  int64                          value7;
  uint32                         value8;
  bool                           flag;
  int64                          value9;
  uint32                         *srcVMlist_hyp;
  uint32                         value10;
  uint8                          *ptr;
  uint32                         dstVMlistcnt;
  hyp_memprot_dstVM_perm_info_t  *dstVMlist;
  uint32                         *srcVMlist;
  void                           *pmem;

  srcVMlist = 0;
  pmem      = 0;
  dstVMlist = 0;
  if (!rsp) {
    return -2;
  }

  value = 268435462;
  if (!spare) {
    if (!IPAinfo) {
      acRemapCPZVmList = 268435458;
      goto LABEL_4;
    }

    if (!IPAinfolistsize) {
      acRemapCPZVmList = 268435460;
      goto LABEL_4;
    }

    if ((IPAinfolistsize & 0xF) != 0) {
      acRemapCPZVmList = 268435461;
      goto LABEL_4;
    }

    if ((IPAinfolistsize <= 0x2000F) && !__CFADD__ (IPAinfolistsize, IPAinfo)) {
      if (!sourceVMlist) {
        goto LABEL_42;
      }

      if (!srcVMlistsize) {
        acRemapCPZVmList = 268435467;
        goto LABEL_4;
      }

      if (srcVMlistsize < 4) {
        acRemapCPZVmList = 268435469;
        goto LABEL_4;
      }

      if (__CFADD__ (sourceVMlist, srcVMlistsize)) {
        acRemapCPZVmList = 268435470;
        goto LABEL_4;
      }

      if (srcVMlistsize > 0x17F) {
        acRemapCPZVmList = 268435478;
        goto LABEL_4;
      }

      value = 536870922;
      if (destVMlist) {
        if (!dstVMlistsize) {
          acRemapCPZVmList = 536870923;
          goto LABEL_4;
        }

        acRemapCPZVmList = 536870925;
        value2           = 0xFFFFFFFE00000000LL;
        if ((dstVMlistsize < 0x18) || dstVMlistsize % 0x18) {
          goto LABEL_5;
        }

        dstVMlistcnt = dstVMlistsize / 0x18;
        if (dstVMlistsize > 0x47F) {
          acRemapCPZVmList = 536870933;
          goto LABEL_4;
        }

        if (!__CFADD__ (dstVMlistsize, destVMlist)) {
          ret_status = mapBuffersToHyp (
                         IPAinfo,
                         IPAinfolistsize,
                         (hyp_memprot_ipa_info_t **)&pmem,
                         sourceVMlist,
                         srcVMlistsize,
                         &srcVMlist,
                         destVMlist,
                         dstVMlistsize,
                         (void **)&dstVMlist
                         );
          if (  ret_status
             || (copyBuffersToHyp (
                   IPAinfo,
                   IPAinfolistsize,
                   (hyp_memprot_ipa_info_t **)&pmem,
                   sourceVMlist,
                   srcVMlistsize,
                   &srcVMlist,
                   destVMlist,
                   dstVMlistsize,
                   &dstVMlist
                   ),
                 ((ret_status = unmapBuffersFromHyp (
                                  IPAinfo,
                                  IPAinfolistsize,
                                  (hyp_memprot_ipa_info_t **)&pmem,
                                  sourceVMlist,
                                  srcVMlistsize,
                                  &srcVMlist,
                                  destVMlist,
                                  dstVMlistsize,
                                  (void **)&dstVMlist
                                  )) != 0)))
          {
            acRemapCPZVmList = ret_status + 0x10000000;
          } else if (qhee_hyp_assign_pre_validation (
                       (const hyp_memprot_ipa_info_t *)pmem,
                       IPAinfolistsize,
                       srcVMlist,
                       srcVMlistsize,
                       dstVMlist,
                       dstVMlistsize
                       ))
          {
            acRemapCPZVmList = 268435480;
          } else {
            srcVMlistcnt = srcVMlistsize >> 2;
            if (bSHMBridgeHypEnabled) {
              VMlist = srcVMlist;
              value3 = 0;
              while (*VMlist != 1) {
                ++value3;
                ++VMlist;
                if (value3 >= srcVMlistcnt) {
                  value4 = 0;
                  goto LABEL_55;
                }
              }

              value4 = 268435479;
LABEL_55:
              dstVMlist2  = dstVMlist;
              value5      = 0;
              IPAinfo_hyp = dstVMlist;
              do {
                if (IPAinfo_hyp->dstVM == 1) {
                  value4 = 268435479;
                  goto LABEL_87;
                }

                ++value5;
                ++IPAinfo_hyp;
              } while (value5 < dstVMlistcnt);

              if (!value4) {
                goto LABEL_59;
              }

LABEL_87:
              acRemapCPZVmList = value4 + 0x10000000;
            } else {
              dstVMlist2 = dstVMlist;
LABEL_59:
              value6         = 0;
              destVMlist_hyp = dstVMlist2;
              uNumMappings   = IPAinfolistsize >> 4;
              do {
                if ((destVMlist_hyp->dstVM <= 0x2A) && (((1LL << destVMlist_hyp->dstVM) & 0x60020062F00LL) != 0)) {
                  srcVMlist_hyp = srcVMlist;
                  goto LABEL_75;
                }

                ++value6;
                ++destVMlist_hyp;
              } while (value6 < dstVMlistcnt);

              if (!srcVMlistcnt) {
                goto LABEL_77;
              }

              srcVMlist_hyp = srcVMlist;
              value7        = 0;
              while (1) {
                value8 = srcVMlist[value7];
                flag   = value8 > 0x2A;
                value9 = (1LL << value8) & 0x60020062F00LL;
                if (!flag && (value9 != 0)) {
                  break;
                }

                if (++value7 >= (uint64)srcVMlistcnt) {
                  goto LABEL_77;
                }
              }

LABEL_75:
              acRemapCPZVmList = ACRemapCPZVmList (srcVMlist_hyp, srcVMlistcnt, dstVMlist2, dstVMlistcnt);
              if (acRemapCPZVmList) {
                goto LABEL_4;
              }

              acRemapCPZVmList = cpz_secdisp_validate (
                                   (const hyp_memprot_ipa_info_t *)pmem,
                                   uNumMappings,
                                   srcVMlist,
                                   srcVMlistcnt,
                                   dstVMlist,
                                   dstVMlistcnt
                                   );
              if (acRemapCPZVmList) {
                goto LABEL_4;
              }

LABEL_77:
              if (!uNumMappings) {
LABEL_84:
                acRemapCPZVmList = ACMapMemoryRange (dstVMlist, dstVMlistcnt, srcVMlist, srcVMlistcnt, (hyp_memprot_ipa_info_t *)pmem, uNumMappings);
                if (acRemapCPZVmList) {
                  goto LABEL_4;
                }

                value2 = 0;
                goto LABEL_5;
              }

              value10          = 0;
              ptr              = (uint8 *)pmem + 8;
              acRemapCPZVmList = 11;
              while (1) {
                if (!(*(ptr - 8)
                      | (uint16)(*(ptr - 7) << 8)
                      | ((uint16)(*(ptr - 6) | (*(ptr - 5) << 8)) << 16)
                      | ((uint64)((uint16)(*(ptr - 4) | (*(ptr - 3) << 8))
                                  | ((uint16)(*(ptr - 2) | (*(ptr - 1) << 8)) << 16)) << 32)))
                {
                  acRemapCPZVmList = 7;
                  goto LABEL_4;
                }

                if (((*(ptr - 8)
                      | (uint16)(*(ptr - 7) << 8)
                      | ((uint16)(*(ptr - 6) | (*(ptr - 5) << 8)) << 16))
                     & 0xFFFLL) != 0)
                {
                  goto LABEL_4;
                }

                if (!(*ptr
                      | (uint16)(ptr[1] << 8)
                      | ((uint16)(ptr[2] | (ptr[3] << 8)) << 16)
                      | ((uint64)((uint16)(ptr[4] | (ptr[5] << 8))
                                  | ((uint16)(ptr[6] | (ptr[7] << 8)) << 16)) << 32)))
                {
                  value2           = 0xFFFFFFFE00000000LL;
                  acRemapCPZVmList = 13;
                  goto LABEL_5;
                }

                if (((*ptr | (uint16)(ptr[1] << 8) | ((uint16)(ptr[2] | (ptr[3] << 8)) << 16))
                     & 0xFFFLL) != 0)
                {
                  break;
                }

                ++value10;
                ptr += 16;
                if (value10 >= uNumMappings) {
                  goto LABEL_84;
                }
              }

              acRemapCPZVmList = 12;
            }
          }

          goto LABEL_4;
        }

LABEL_42:
        acRemapCPZVmList = value + 4;
        goto LABEL_4;
      }
    }

    value2           = 0xFFFFFFFE00000000LL;
    acRemapCPZVmList = value;
    goto LABEL_5;
  }

  acRemapCPZVmList = 268435457;
LABEL_4:
  value2 = 0xFFFFFFFE00000000LL;
LABEL_5:
  if (pmem) {
    hyp_free (pmem);
  }

  if (srcVMlist) {
    hyp_free (srcVMlist);
  }

  if (dstVMlist) {
    hyp_free (dstVMlist);
  }

  rsp->data[1] = 0;
  rsp->data[2] = 0;
  rsp->data[0] = acRemapCPZVmList;
  return value2 >> 32;
}

// Original: 0x857230f0
err_ret_t
mapBuffersToHyp (
  const hyp_memprot_ipa_info_t         *IPAinfo,
  uint32                               IPAinfolistsize,
  hyp_memprot_ipa_info_t               **IPAinfo_hyp,
  const uint32                         *sourceVMlist,
  uint32                               srcVMlistsize,
  uint32                               **srcVMlist_hyp,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               dstVMlistsize,
  hyp_memprot_dstVM_perm_info_t        **destVMlist_hyp
  )
{
  uint32                  ret;
  uint64_t                size2;
  hyp_memprot_ipa_info_t  *pmem;
  uint32                  *buffer;
  void                    *buffer2;
  IxErrnoType             status;
  IxErrnoType             status2;
  IxErrnoType             status3;
  boolean                 isHyp[4];
  VMMapAttr_t             pMapAttrvar;

  ret      = 268435457;
  isHyp[0] = 0;
  if (  !IPAinfo_hyp
     || (size2 = IPAinfolistsize, pmem = (hyp_memprot_ipa_info_t *)hyp_malloc (IPAinfolistsize), ((*IPAinfo_hyp = pmem) == 0)))
  {
    ret = 268435463;
    if (srcVMlist_hyp) {
      goto LABEL_18;
    }

    goto LABEL_20;
  }

  if (!srcVMlist_hyp) {
    ret = 268435468;
    goto LABEL_17;
  }

  buffer         = (uint32 *)hyp_malloc (srcVMlistsize);
  *srcVMlist_hyp = buffer;
  if (!buffer || dstVMlistsize && (buffer2 = hyp_malloc (dstVMlistsize), ((*destVMlist_hyp = buffer2) == 0))) {
    ret = 268435471;
    goto LABEL_16;
  }

  status = isHypMemory ((uint64_t)IPAinfo, size2, isHyp);
  if (status || (isHyp[0] == 1)) {
    hyp_log (
      3u,
      "HLOS attempted to pass Hypervisor memory as IPAinfo ptr - EC: %d isHypMem: %d",
      (uint32)status,
      isHyp[0]
      );
    goto LABEL_16;
  }

  pMapAttrvar.size                   = size2;
  pMapAttrvar.inputAddr              = (uint64_t)IPAinfo;
  pMapAttrvar.outputAddr             = (uint64_t)IPAinfo;
  *(_QWORD *) &pMapAttrvar.perm      = 0x300000006LL;
  *(_QWORD *) &pMapAttrvar.cacheAttr = 0x10000000FLL;
  if (VMMapExt (AC_VM_HYP, &pMapAttrvar)) {
    ret = 268435464;
    goto LABEL_16;
  }

  status2 = isHypMemory ((uint64_t)sourceVMlist, srcVMlistsize, isHyp);
  if (status2 || (isHyp[0] == 1)) {
    hyp_log (
      3u,
      "HLOS attempted to pass Hypervisor memory as sourceVMlist ptr - EC: %d isHypMem: %d",
      (uint32)status2,
      isHyp[0]
      );
  } else {
    pMapAttrvar.size                   = srcVMlistsize;
    pMapAttrvar.inputAddr              = (uint64_t)sourceVMlist;
    pMapAttrvar.outputAddr             = (uint64_t)sourceVMlist;
    *(_QWORD *) &pMapAttrvar.perm      = 0x300000006LL;
    *(_QWORD *) &pMapAttrvar.cacheAttr = 0x10000000FLL;
    if (VMMapExt (AC_VM_HYP, &pMapAttrvar)) {
LABEL_27:
      ret = 268435472;
      goto LABEL_16;
    }

    if (!dstVMlistsize) {
LABEL_34:
      cache_d_inval_region ((v_addr_t)sourceVMlist, srcVMlistsize);
      cache_d_inval_region ((v_addr_t)IPAinfo, size2);
      return 0;
    }

    status3 = isHypMemory ((uint64_t)destVMlist, dstVMlistsize, isHyp);
    if ((status3 == E_SUCCESS) && (isHyp[0] != 1)) {
      pMapAttrvar.outputAddr             = (uint64_t)destVMlist;
      *(_QWORD *) &pMapAttrvar.perm      = 0x300000006LL;
      pMapAttrvar.size                   = dstVMlistsize;
      pMapAttrvar.inputAddr              = (uint64_t)destVMlist;
      *(_QWORD *) &pMapAttrvar.cacheAttr = 0x10000000FLL;
      if (VMMapExt (AC_VM_HYP, &pMapAttrvar)) {
        goto LABEL_27;
      }

      cache_d_inval_region ((v_addr_t)destVMlist, dstVMlistsize);
      goto LABEL_34;
    }

    hyp_log (
      3u,
      "HLOS attempted to pass Hypervisor memory as destVMlist ptr - EC: %d isHypMem: %d",
      (uint32)status3,
      isHyp[0]
      );
  }

LABEL_16:
  pmem = *IPAinfo_hyp;
  if (!*IPAinfo_hyp) {
    goto LABEL_18;
  }

LABEL_17:
  hyp_free (pmem);
  if (srcVMlist_hyp) {
LABEL_18:
    if (*srcVMlist_hyp) {
      hyp_free (*srcVMlist_hyp);
    }
  }

LABEL_20:
  if (destVMlist_hyp && *destVMlist_hyp) {
    hyp_free (*destVMlist_hyp);
  }

  return ret;
}

// Original: 0x8572336c
err_ret_t
unmapBuffersFromHyp (
  const hyp_memprot_ipa_info_t         *IPAinfo,
  uint32                               IPAinfolistsize,
  hyp_memprot_ipa_info_t               **IPAinfo_hyp,
  const uint32                         *sourceVMlist,
  uint32                               srcVMlistsize,
  uint32                               **srcVMlist_hyp,
  const hyp_memprot_dstVM_perm_info_t  *destVMlist,
  uint32                               dstVMlistsize,
  hyp_memprot_dstVM_perm_info_t        **destVMlist_hyp
  )
{
  uint32  ret;

  ret = 268435473;
  if (VMUnmap (AC_VM_HYP, (uint64_t)IPAinfo, IPAinfolistsize)) {
    ret = 268435465;
  } else if (  (VMUnmap (AC_VM_HYP, (uint64_t)sourceVMlist, srcVMlistsize) == E_SUCCESS)
            && (!dstVMlistsize || (VMUnmap (AC_VM_HYP, (uint64_t)destVMlist, dstVMlistsize) == E_SUCCESS)))
  {
    return 0;
  }

  if (IPAinfo_hyp && *IPAinfo_hyp) {
    hyp_free (*IPAinfo_hyp);
  }

  if (srcVMlist_hyp && *srcVMlist_hyp) {
    hyp_free (*srcVMlist_hyp);
  }

  if (destVMlist_hyp && *destVMlist_hyp) {
    hyp_free (*destVMlist_hyp);
  }

  return ret;
}

/**
  Read an IPA list entry; the list is copied from HLOS and may be unaligned.
**/
static
void
ACReadIpaInfo (
  const hyp_memprot_ipa_info_t  *list,
  uint32                        index,
  uint64                        *addr,
  uint64                        *size
  )
{
  hyp_memprot_ipa_info_t  entry;

  memcpy (&entry, &list[index], sizeof (entry));
  *addr = entry.IPAaddr;
  *size = entry.IPAsize;
}

/**
  Open SMMU-protected ranges up to the given VMs on non-secure devices.

  Every IPA range must lie inside one of the debugWhiteList regions. The
  ranges are then mapped RW into the stage-2 table of each source VM, as
  device memory when they fall in a device region.

  Original: 0x85723448
**/
uint64
ACAllowAccessToSmmuProtectedRegions (
  const uint32                  *VMlist,
  uint32                        VMlistsize,
  const hyp_memprot_ipa_info_t  *IPAinfo,
  uint32                        IPAinfolistsize,
  uint64                        spare,
  hyp_smc_rsp_t                 *rsp
  )
{
  int                     status;
  int                     map_status;
  bool32                  ns;
  uint32                  *srcVMlist_hyp;
  hyp_memprot_ipa_info_t  *ipa_list;
  uint32                  num_vms;
  uint32                  num_ipas;
  uint32                  vm_idx;
  uint32                  ipa_idx;
  uint32                  wl_idx;
  uint32                  range_check;
  uint32                  mem_type;
  boolean                 found;
  uint64                  addr;
  uint64                  size;
  VMMapAttr_t             map_attr;

  srcVMlist_hyp = NULL;
  ipa_list      = NULL;
  range_check   = 0xFF;

  if (ACSmmuIsDeviceNonSecure (&ns)) {
    hyp_log (3u, "Cannot determine device is secure or non-secure");
    status = AC_ERR_INCORRECT_DEVICE;
    goto Exit;
  }

  if (!ns) {
    hyp_log (3u, "Cannot use this feature on secure devices");
    status = AC_ERR_ITS_A_SECURE_DEVICE;
    goto Exit;
  }

  //
  // validate_IPAlist
  //
  if (!IPAinfo) {
    status = 0x10000002;
  } else if (!IPAinfolistsize) {
    status = 0x10000004;
  } else if ((IPAinfolistsize & 0xF) != 0) {
    status = 0x10000005;
  } else if ((IPAinfolistsize > 0x2000F) || ((uint64)IPAinfo + IPAinfolistsize < (uint64)IPAinfo)) {
    status = 0x10000006;
  } else {
    status = 0;
  }

  if (status) {
    hyp_log (3u, "validate_IPAlist failed");
    goto Exit;
  }

  //
  // validate_VMlist
  //
  if (!VMlist) {
    status = 0x1000000A;
  } else if (!VMlistsize) {
    status = 0x1000000B;
  } else if (VMlistsize < 4) {
    status = 0x1000000D;
  } else if ((uint64)VMlist + VMlistsize < (uint64)VMlist) {
    status = 0x1000000E;
  } else if (VMlistsize >= 0x180) {
    status = 0x10000016;
  }

  if (status) {
    hyp_log (3u, "validate_VMlist src failed");
    goto Exit;
  }

  status = mapBuffersToHyp (IPAinfo, IPAinfolistsize, &ipa_list, VMlist, VMlistsize, &srcVMlist_hyp, 0, 0, 0);
  if (status) {
    status += 0x10000000;
    hyp_log (3u, "mapAndCopyIPAList failed");
    goto Exit;
  }

  copyBuffersToHyp (IPAinfo, IPAinfolistsize, &ipa_list, VMlist, VMlistsize, &srcVMlist_hyp, 0, 0, 0);
  status = unmapBuffersFromHyp (IPAinfo, IPAinfolistsize, &ipa_list, VMlist, VMlistsize, &srcVMlist_hyp, 0, 0, 0);
  if (status) {
    status += 0x10000000;
    hyp_log (3u, "mapAndCopyDestVMList failed");
    goto Exit;
  }

  num_vms = VMlistsize >> 2;
  for (vm_idx = 0; vm_idx < num_vms; vm_idx++) {
    if (srcVMlist_hyp[vm_idx] >= AC_VM_LAST) {
      hyp_log (3u, "Invalid Source");
      status = AC_ERR_INCORRECT_VM;
      goto Exit;
    }
  }

  //
  // Every IPA range must be covered by a whitelist region. range_check keeps
  // its last value between ranges, as in stock.
  //
  num_ipas = IPAinfolistsize >> 4;
  found    = FALSE;
  for (ipa_idx = 0; ipa_idx < num_ipas; ipa_idx++) {
    ACReadIpaInfo (ipa_list, ipa_idx, &addr, &size);

    found = FALSE;
    for (wl_idx = 0; wl_idx < uDebugWhiteListCount; wl_idx++) {
      if (ACIsWithinRange (
            addr,
            size,
            debugWhiteList[wl_idx].uMemoryStart,
            debugWhiteList[wl_idx].uMemorySize,
            &range_check
            ))
      {
        hyp_log (3u, "ACIsWithinRange failed");
        status = AC_ERR_API_FAILED;
        break;
      }

      if (range_check == 0) {
        found = TRUE;
      }
    }

    if (!found) {
      break;
    }
  }

  if (status) {
    goto Exit;
  }

  if (!found) {
    hyp_log (3u, "Not Allowed to open up the given ranges");
    status = AC_ERR_NOT_IN_WHITELIST;
    goto Exit;
  }

  //
  // Map every range into every source VM. A range check failure or an
  // invalid range abandons the current VM and moves on to the next one;
  // only the outcome for the last VM is reported, as in stock.
  // ACIsDeviceMemoryRange only reports types 0, 1 and 2, so cacheAttr is
  // always set before VMMap.
  //
  map_status = 0;
  for (vm_idx = 0; vm_idx < num_vms; vm_idx++) {
    for (ipa_idx = 0; ipa_idx < num_ipas; ipa_idx++) {
      ACReadIpaInfo (ipa_list, ipa_idx, &addr, &size);
      map_attr.size       = size;
      map_attr.inputAddr  = addr;
      map_attr.outputAddr = addr;
      map_attr.perm       = VM_PERM_RW;
      map_attr.shareAttr  = VM_SHARE_NONE;

      map_status = ACIsDeviceMemoryRange (addr, size, &mem_type);
      if (map_status) {
        break;
      }

      if (mem_type == 0) {
        map_attr.cacheAttr = VM_CACHE_DEVICE_nGnRE;
      } else if (mem_type == 1) {
        map_attr.cacheAttr = VM_CACHE_OUTER_WB_INNER_WB;
      } else if (mem_type == 2) {
        map_status = AC_ERR_OVERLAPPING_MEMORY;
        break;
      }

      VMMap (srcVMlist_hyp[vm_idx], &map_attr);
    }
  }

  status = map_status;

Exit:
  if (rsp) {
    rsp->data[1] = 0;
    rsp->data[2] = 0;
    rsp->data[0] = status;
  }

  if (ipa_list) {
    hyp_free (ipa_list);
  }

  if (srcVMlist_hyp) {
    hyp_free (srcVMlist_hyp);
  }

  return status ? -2 : 0;
}
