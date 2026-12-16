/** @file
  QHYP port of ssg/securemsm/secdisp/src/cpz_secdisp_hyp.c (SC8180X hyp.elf, TZ.XF.5.7).

  Secure display checks for hyp memory protection (assign) requests.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

/**
  Validates an assign request that involves the secure display VM.

  While secure display is active, no buffer may be assigned to or from
  AC_VM_CP_SECDISP (SDM855: no buffer may be assigned to it; assigning
  away from it is allowed). Otherwise, secure display buffers must be
  contiguous (a single IPA range).

  Original: 0x857397a4 (SM8150: 0x85740f30)
**/
cpz_hyp_err_t
cpz_secdisp_validate (
  const hyp_memprot_ipa_info_t   *IPAinfo,
  uint32                         IPAinfoentrycnt,
  uint32                         *srcVMlist,
  uint32                         srcVMlistcnt,
  hyp_memprot_dstVM_perm_info_t  *dstVMlist,
  uint64                         dstVMlistcnt
  )
{
  ACVirtualMachineId  destinationVMList[AC_VM_LAST];
  bool32              bIsSecDisplayUseCase = FALSE;
  uint32              i;

  if ((IPAinfo == NULL) || (srcVMlist == NULL) || (dstVMlist == NULL)) {
    return CPZ_HYP_SECDISP_UNEXPECTED_ERR;
  }

  if (dstVMlistcnt >= AC_VM_LAST) {
    return CPZ_HYP_ERROR;
  }

  for (i = 0; i < dstVMlistcnt; i++) {
    destinationVMList[i] = (ACVirtualMachineId)dstVMlist[i].dstVM;
  }

  if (ACIsVminVmList (AC_VM_CP_SECDISP, (ACVirtualMachineId *)srcVMlist, srcVMlistcnt) ||
      ACIsVminVmList (AC_VM_CP_SECDISP, destinationVMList, (uint32)dstVMlistcnt))
  {
    bIsSecDisplayUseCase = TRUE;
  }

  if (SMMU_Is_Secure_Display_Active ()) {
    if (  bIsSecDisplayUseCase
 #if QHYP_SDM855
       && ACIsVminVmList (AC_VM_CP_SECDISP, destinationVMList, (uint32)dstVMlistcnt)
 #endif
          )
    {
      return CPZ_HYP_SECDISP_ASSIGN_NOT_ALLOWED;
    }
  } else if (bIsSecDisplayUseCase && (IPAinfoentrycnt > 1)) {
    return CPZ_HYP_SECDISP_NON_CONTIG_BUFF_ERR;
  }

  return CPZ_HYP_SUCCESS;
}
