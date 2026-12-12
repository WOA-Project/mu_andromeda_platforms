/** @file
  QHYP port of ssg/securemsm/secdisp/src/cpz_secdisp_hyp.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Code
//

// Original: 0x857397a4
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
  uint32              vMlistcnt;
  cpz_hyp_err_t       result;
  uint64              value;
  uint32              value2;
  bool                acIsVminVmList;
  ACVirtualMachineId  VMList[48];

  vMlistcnt = dstVMlistcnt;
  result    = CPZ_HYP_SECDISP_UNEXPECTED_ERR;
  if (IPAinfo && srcVMlist && dstVMlist) {
    if (dstVMlistcnt > 0x2F) {
      return CPZ_HYP_ERROR;
    }

    if (dstVMlistcnt) {
      value  = 0;
      value2 = 1;
      do {
        VMList[value] = (ACVirtualMachineId)dstVMlist[value].dstVM;
        value         = value2++;
      } while (value < dstVMlistcnt);
    }

    acIsVminVmList = ACIsVminVmList (AC_VM_CP_SECDISP, (ACVirtualMachineId *)srcVMlist, srcVMlistcnt)
                     || ACIsVminVmList (AC_VM_CP_SECDISP, VMList, vMlistcnt);
    if (SMMU_Is_Secure_Display_Active ()) {
      if (acIsVminVmList) {
        return CPZ_HYP_SECDISP_ASSIGN_NOT_ALLOWED;
      }
    } else if ((IPAinfoentrycnt > 1) && acIsVminVmList) {
      return CPZ_HYP_SECDISP_NON_CONTIG_BUFF_ERR;
    }

    return CPZ_HYP_SUCCESS;
  }

  return result;
}
