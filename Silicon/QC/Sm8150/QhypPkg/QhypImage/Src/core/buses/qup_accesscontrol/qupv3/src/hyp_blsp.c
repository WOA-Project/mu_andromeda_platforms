/** @file
  QHYP port of core/buses/qup_accesscontrol/qupv3/src/hyp_blsp.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static int
QUPV3_ACIOCommonAssign (
  QUPv3_common_resource_type          *pCommonHw,
  uint32                              *pCommonHwSize,
  QUPv3_se_security_permissions_type  *pQupPerm,
  uint32                              *pQupPermSize
  );

static int
MapAC_to_VMAC (
  int  x
  );

static int
QUPV3_ACIODeviceAssign (
  QUPV3_PERIPHID          periph,
  QUPv3_ACIO_device_type  acio,
  ACVirtualMachineId      *uDestinationVm,
  uint32                  uNumDestinations
  );

//
// Data
//
static int                                  AC_to_VMAC_map[20][2];
extern hyp_syscall_entry_t                  hyp_syscall_entry_hyp_blsp_modify_ownership;
static uint32                               bUseGpioMsmVer;
static uint32                               uTcsrSocHwVerAddr;
static QUPV3_PERIPHID                       qup_periphid_map[32];
static QUPv3_gpii_current_assignments_type  qup_gpii_current_assign[64];
static QUPv3_se_current_assignments_type    qup_se_current_assign[32];
static QUPv3_gpii_current_assignments_type  ssc_qup_gpii_current_assign[16];

/* 0x85756e50 HYP_CODE1 */
static int  AC_to_VMAC_map[20][2] = {
  { 0    },
  { 1, 1 },
  { 2, 3 },
  { 3, 3 },
  { 4, 4 },
  { 5, 5 },
  { 6, 6 },
  { 7, 7 },
  { 8, 8 },
  { 9, 9 },
  { 0xa, 0xa},
  { 0xb, 0xb},
  { 0xc, 0xc},
  { 0xd, 0xd},
  { 0xe, 0xe},
  { 0xf, 0xf},
  { 0x10, 0x10},
  { 0x11, 0x13},
  { 0x12, 0x16}
};

/* 0x85759658 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_blsp_modify_ownership = { .smc_id = 0x2000403, .param_id = 2, .func = hyp_blsp_modify_ownership };

/* 0x858bede4 HYP_ZI */
static uint32  bUseGpioMsmVer;

/* 0x858bede8 HYP_ZI */
static uint32  uTcsrSocHwVerAddr;

/* 0x858bedec HYP_ZI */
static QUPV3_PERIPHID  qup_periphid_map[32];

/* 0x858bee6c HYP_ZI */
static QUPv3_gpii_current_assignments_type  qup_gpii_current_assign[64];

/* 0x858bf06c HYP_ZI */
static QUPv3_se_current_assignments_type  qup_se_current_assign[32];

/* 0x858bf16c HYP_ZI */
static QUPv3_gpii_current_assignments_type  ssc_qup_gpii_current_assign[16];

//
// Data without debug information (types and values recovered from the image)
//
/* 0x858bede0 */
static uint8  qup_ac_is_stubbed; // shares its address with the zero-length debugWhiteList[] (ACStaticConfig.c)

//
// Code
//

// Original: 0x8573af14
int
hyp_blsp_initaccess (
  void
  )
{
  int                                result;
  byte                               *pbVal;
  uint32                             *pdwVal;
  byte                               *ptr;
  byte                               *ptr2;
  byte                               *ptr3;
  byte                               *ptr4;
  byte                               *pCommonHw;
  uint32                             *pCommonHwSize;
  DALResult                          PropertyValue;
  uint32                             value;
  uint32                             value2;
  int64                              value3;
  uint32                             value4;
  int                                value5;
  int                                value6;
  uint32                             periph;
  uint32                             value7;
  uint32                             x;
  uint32                             value8;
  uint32                             value9;
  uint32                             value10;
  uint32                             *ptr5;
  int64                              value11;
  int64                              periph2;
  int                                x2;
  uint32                             uNumDestinations;
  uint32                             value12;
  QUPv3_se_current_assignments_type  *pQupAssign;
  uint32                             value13;
  DALResult                          status;
  byte                               *ptr6;
  byte                               *ptr7;
  int                                value14;
  const char                         **str;
  const char                         *sDeviceName;
  ACVirtualMachineId                 mapACToVMAC;
  uint32                             *ptr8;
  DalPlatformInfoPlatformInfoType    pInfo;
  DALSYSPropertyVar                  pDALPropVar;
  DALSYSPropertyVar                  prop_var;
  DALSYSMemAddr                      hDALProps[2];
  char                               pszDevName[24];
  DALSYSMemAddr                      hDALProps2[2];

  memcpy (pszDevName, "/dev/buses/qupac/xx/yy", sizeof ("/dev/buses/qupac/xx/yy"));
  *(_QWORD *) &pInfo.platform = 0;
  *(_QWORD *) &pInfo.subtype  = 0;
  if (DALSYS_GetDALPropertyHandleStr ("QUPV3_HW_PROP", hDALProps)) {
    qup_ac_is_stubbed = 1;
    return 19;
  }

  result = DALSYS_GetPropertyValue (hDALProps, "is_qupv3_ac_stubbed", 0, &pDALPropVar);
  if (result) {
    qup_ac_is_stubbed = 1;
    PlatformInfo_Init ();
    PlatformInfo_GetPlatformInfo (&pInfo);
    pszDevName[18] = (pInfo.platform % 0xAu) | 0x30;
    pszDevName[21] = (pInfo.subtype % 0xA) | 0x30;
    pszDevName[17] = (pInfo.platform / 0xAu % 0xA) | 0x30;
    pszDevName[20] = (pInfo.subtype / 0xA % 0xA) | 0x30;
    if (DALSYS_GetDALPropertyHandleStrEx (pszDevName, hDALProps, DEVCFG_PROP_INFO_OEM)) {
      pszDevName[19] = 0;
      if (DALSYS_GetDALPropertyHandleStrEx (pszDevName, hDALProps, DEVCFG_PROP_INFO_OEM)) {
        pszDevName[16] = 0;
        if (DALSYS_GetDALPropertyHandleStrEx (pszDevName, hDALProps, DEVCFG_PROP_INFO_OEM)) {
          return 19;
        }
      }
    }

    if (DALSYS_GetPropertyValue (hDALProps, "qupv3_perms", 0, &pDALPropVar)) {
      return 19;
    }

    pbVal = pDALPropVar.Val.pbVal;
    if (DALSYS_GetPropertyValue (hDALProps, "qupv3_perms_size", 0, &pDALPropVar)) {
      return 19;
    }

    pdwVal = pDALPropVar.Val.pdwVal;
    if (DALSYS_GetPropertyValue (hDALProps, "gpii_perms", 0, &pDALPropVar)) {
      return 19;
    }

    ptr = pDALPropVar.Val.pbVal;
    if (DALSYS_GetPropertyValue (hDALProps, "gpii_perms_size", 0, &pDALPropVar)) {
      return 19;
    }

    ptr2 = pDALPropVar.Val.pbVal;
    if (DALSYS_GetDALPropertyHandleStr ("QUPV3_HW_PROP", hDALProps)) {
      return 19;
    }

    if (DALSYS_GetPropertyValue (hDALProps, "qupv3_se_hw", 0, &pDALPropVar)) {
      return 19;
    }

    ptr3 = pDALPropVar.Val.pbVal;
    if (DALSYS_GetPropertyValue (hDALProps, "qupv3_se_hw_size", 0, &pDALPropVar)) {
      return 19;
    }

    ptr4 = pDALPropVar.Val.pbVal;
    if (DALSYS_GetPropertyValue (hDALProps, "qupv3_common_hw", 0, &pDALPropVar)) {
      return 19;
    }

    ptr8      = (uint32 *)ptr2;
    pCommonHw = pDALPropVar.Val.pbVal;
    if (DALSYS_GetPropertyValue (hDALProps, "qupv3_common_hw_size", 0, &pDALPropVar)) {
      return 19;
    }

    pCommonHwSize = pDALPropVar.Val.pdwVal;
    if (!DALSYS_GetPropertyValue (hDALProps, "qupv3_gpio_use_msm_ver", 0, &pDALPropVar) && (pDALPropVar.dwType == 2)) {
      bUseGpioMsmVer = pDALPropVar.Val.dwVal;
      PropertyValue  = DALSYS_GetPropertyValue (hDALProps, "qupv3_tcsr_soc_hw_ver_addr", 0, &pDALPropVar);
      result         = 19;
      if (PropertyValue || (pDALPropVar.dwType != 2)) {
        return result;
      }

      uTcsrSocHwVerAddr = pDALPropVar.Val.dwVal;
    }

    result = 19;
    if (ptr3 && ptr4 && pCommonHw) {
      if (QUPV3_ACIOCommonAssign (
            (QUPv3_common_resource_type *)pCommonHw,
            pCommonHwSize,
            (QUPv3_se_security_permissions_type *)pbVal,
            pdwVal
            ))
      {
        return 119;
      }

      value = *(_DWORD *)ptr4;
      if (*(_DWORD *)ptr4) {
        value2 = 0;
        do {
          value3 = *(uint32 *)&ptr3[32 * value2 + 16];
          if ((uint32)value3 <= 0x1F) {
            qup_periphid_map[value3] = *(QUPV3_PERIPHID *)&ptr3[32 * value2];
            value                    = *(_DWORD *)ptr4;
          }

          ++value2;
        } while (value2 < value);
      }

      value4 = *ptr8;
      if (*ptr8) {
        value5 = 0;
        do {
          value6 = value5;
          periph = *(_DWORD *)&ptr[12 * value5];
          value7 = periph - 32;
          if ((periph >= 0x20) && (value7 <= 0x3F)) {
            x                                   = *(_DWORD *)&ptr[12 * value5 + 4];
            qup_gpii_current_assign[value7].uAC = x;
            prop_var.dwType                     = MapAC_to_VMAC (x);
            if ((uint32)QUPV3_ACIODeviceAssign (periph, QUPV3_ACIO_GPII, (ACVirtualMachineId *)&prop_var, 1)) {
              return 119;
            }

            value4                                    = *ptr8;
            qup_gpii_current_assign[value7].bAssigned = 1;
          }

          value5 = value6 + 1;
        } while (value6 + 1 < value4);
      }

      value9 = *pdwVal;
      if (*pdwVal) {
        value10 = 0;
        do {
          ptr5    = (uint32 *)&pbVal[20 * value10];
          value11 = value10;
          periph2 = *ptr5;
          if ((uint32)periph2 <= 0x1F) {
            x2                           = *(_DWORD *)&pbVal[20 * value10 + 12];
            *(_QWORD *) &prop_var.dwType = 0;
            if (x2 == 19) {
              prop_var.dwType  = MapAC_to_VMAC (3);
              uNumDestinations = 2;
              prop_var.dwLen   = MapAC_to_VMAC (6);
            } else {
              uNumDestinations = 1;
              prop_var.dwType  = MapAC_to_VMAC (x2);
            }

            pQupAssign            = &qup_se_current_assign[periph2];
            pQupAssign->uAC       = x2;
            pQupAssign->bAssigned = 1;
            if (  (uint32)QUPV3_ACIODeviceAssign (periph2, QUPV3_ACIO_SE, (ACVirtualMachineId *)&prop_var, uNumDestinations)
               || (!pbVal[20 * value11 + 17] || (*(_DWORD *)&pbVal[20 * value11 + 8] != 2))
               && (uint32)QUPV3_ACIODeviceAssign (*ptr5, QUPV3_ACIO_SE_SEC, (ACVirtualMachineId *)&prop_var, uNumDestinations))
            {
              return 119;
            }

            value9 = *pdwVal;
          }

          value10 = value11 + 1;
        } while ((int)value11 + 1 < value9);
      }

      result = hyp_ssc_blsp_initaccess ();
      if (!result) {
        if (DALSYS_GetDALPropertyHandleStr ("QUPV3_HW_PROP", hDALProps2)) {
          return 19;
        }

        status = DALSYS_GetPropertyValue (hDALProps2, "qupv3_private_arr", 0, &prop_var);
        result = 0;
        if (!status) {
          ptr6 = prop_var.Val.pbVal;
          if (DALSYS_GetPropertyValue (hDALProps2, "qupv3_private_arr_size", 0, &prop_var)) {
            hyp_log (3u, "qupv3_private_arr found but qupv3_private_arr_size not found.");
          } else {
            ptr7 = prop_var.Val.pbVal;
            if (ptr6 && prop_var.Val.pbVal) {
              if (!*prop_var.Val.pdwVal) {
LABEL_63:
                hyp_log (3u, "QUP Private Resource assignment success !!!");
                return 0;
              }

              value14 = 0;
              while (1) {
                str         = (const char **)&ptr6[16 * value14];
                sDeviceName = *str;
                mapACToVMAC = MapAC_to_VMAC (*((_DWORD *)str + 2));
                if (ACIODeviceAssign (sDeviceName, AC_VM_UNMAPPED, mapACToVMAC)) {
                  break;
                }

                if ((uint32)++ value14 >= *(_DWORD *)ptr7) {
                  goto LABEL_63;
                }
              }

              hyp_log (3u, "IOAssign failed for QUP Private Resource: %s", *str);
              return 119;
            }

            hyp_log (
              3u,
              "NULL pointer access: pPrivateResource = %d, pPrivateResourceSize = %d",
              (_DWORD)ptr6,
              prop_var.Val.dwVal
              );
          }

          return 19;
        }
      }
    }
  }

  return result;
}

/**
  Assign the QUPv3 wrapper ("common") register blocks to the VMs that own at
  least one serial engine behind each wrapper.

  Pass 1 walks the serial-engine permission table and builds, per QUP wrapper,
  a bit mask of the access-control (AC) domains that own one of its SEs:
    - SEs 0..7 and 24..31 go to wrapper 0,
    - SEs 8..15 go to wrapper 1,
    - SEs 16..23 go to wrapper 2.
  Only the AC domains in QUPV3_COMMON_AC_MASK are tracked. For the 24..31
  range (the SSC QUP), an SE that is not loaded by the HLOS also selects the
  VM that receives the secure part of the wrapper.

  Pass 2 assigns, for each wrapper, its non-secure register block to every
  domain in its mask (or to the HLOS alone when the mask is empty), and its
  secure register block to the selected secure VM.

  @param[in] pCommonHw      Array of QUP wrapper descriptors.
  @param[in] pCommonHwSize  Number of entries in pCommonHw.
  @param[in] pQupPerm       Serial-engine permission table.
  @param[in] pQupPermSize   Number of entries in pQupPerm.

  @retval 0    Success.
  @retval 119  An SE index is out of range, or an AC assignment failed.

  Original: 0x8573b50c
**/
int
QUPV3_ACIOCommonAssign (
  QUPv3_common_resource_type          *pCommonHw,
  uint32                              *pCommonHwSize,
  QUPv3_se_security_permissions_type  *pQupPerm,
  uint32                              *pQupPermSize
  )
{
  //
  // AC domains tracked per wrapper: AC 3 (HLOS), AC 5, AC 6 and AC 19.
  //
  #define QUPV3_COMMON_AC_MASK  0x80068u
  #define QUPV3_COMMON_AC_MAX   19u

  //
  // Stock stack frame from sp+0x18 to sp+0x60, viewed two ways. Stock declares
  // destinationInfo[2] (0x30 bytes), then uACBitMask[3], a pad word it never
  // writes, and the stack canary. AC 3, AC 5 and AC 6 together produce three
  // destinations, so the third one lands on uACBitMask, the pad and the low
  // half of the canary. dest[2] reproduces exactly those writes.
  //
  #define QUPV3_FRAME_MASK   12u
  #define QUPV3_FRAME_PAD    15u
  #define QUPV3_FRAME_GUARD  16u
  #define QUPV3_FRAME_WORDS  18u

  union {
    hyp_memprot_dstVM_perm_info_t    dest[3];
    uint32                           word[QUPV3_FRAME_WORDS];
  } frame;

  _Static_assert (sizeof (hyp_memprot_dstVM_perm_info_t) == 0x18, "stock destination size");
  _Static_assert (sizeof (frame) == QUPV3_FRAME_WORDS * sizeof (uint32), "stock frame size");

  ACVirtualMachineId  uSourceVm;
  ACVirtualMachineId  uSecAC;
  ACVirtualMachineId  uDestAC;
  boolean             bSecureSscQupComm;
  uint32              uNumDestinations;
  uint32              uPermCount;
  uint32              uAC;
  uint32              uACBit;
  uint32              periph;
  uint32              uMask;
  uint32              uMask0;
  uint32              uMask1;
  uint32              uMask2;
  uint32              i;
  int                 ret;

  //
  // Stock zeroes destinationInfo and uACBitMask but not the pad word, which
  // keeps stack residue. The model uses 0 for it.
  //
  __builtin_memset (&frame, 0, QUPV3_FRAME_PAD * sizeof (uint32));
  frame.word[QUPV3_FRAME_PAD]       = 0;
  frame.word[QUPV3_FRAME_GUARD]     = (uint32)__stack_chk_guard[0];
  frame.word[QUPV3_FRAME_GUARD + 1] = (uint32)(__stack_chk_guard[0] >> 32);

  uSourceVm         = AC_VM_UNMAPPED;
  uSecAC            = AC_VM_TZ;
  bSecureSscQupComm = 0;

  //
  // Pass 1: collect the owning AC domains of every wrapper. Stock keeps the
  // three masks in registers and stores them to uACBitMask after the loop.
  //
  uMask0     = 0;
  uMask1     = 0;
  uMask2     = 0;
  uPermCount = *pQupPermSize;
  for (i = 0; i < uPermCount; i++) {
    uAC    = pQupPerm[i].uAC;
    uACBit = 1u << uAC;

    if ((uAC > QUPV3_COMMON_AC_MAX) || ((uACBit & QUPV3_COMMON_AC_MASK) == 0)) {
      continue;
    }

    periph = pQupPerm[i].periph;
    if (periph <= 7) {
      uMask0 |= uACBit;
    } else if (periph <= 15) {
      uMask1 |= uACBit;
    } else if (periph <= 23) {
      uMask2 |= uACBit;
    } else if (periph <= 31) {
      uMask0 |= uACBit;

      //
      // SSC QUP SE not loaded by the HLOS: it picks the secure-block owner.
      //
      if (!pQupPerm[i].bLoad) {
        if (uAC == 3) {
          bSecureSscQupComm = 1;
        } else {
          uSecAC = MapAC_to_VMAC (uAC);
        }
      }
    } else {
      frame.word[QUPV3_FRAME_MASK]     = uMask0;
      frame.word[QUPV3_FRAME_MASK + 1] = uMask1;
      frame.word[QUPV3_FRAME_MASK + 2] = uMask2;
      ret                              = 119;
      goto Exit;
    }
  }

  frame.word[QUPV3_FRAME_MASK]     = uMask0;
  frame.word[QUPV3_FRAME_MASK + 1] = uMask1;
  frame.word[QUPV3_FRAME_MASK + 2] = uMask2;

  //
  // Pass 2: assign each wrapper's register blocks. Stock uses the register
  // copy of the first mask and reloads uACBitMask[i] from the frame for every
  // later wrapper, so it sees anything a third destination wrote there.
  //
  ret = 0;
  for (i = 0; i < *pCommonHwSize; i++) {
    if (i == 0) {
      uMask = uMask0;
    } else if (QUPV3_FRAME_MASK + i < QUPV3_FRAME_WORDS) {
      uMask = frame.word[QUPV3_FRAME_MASK + i];
    } else {
      //
      // Past the canary stock reads the caller's saved registers (x28, x27,
      // ...), which this model cannot reproduce. More than six wrappers never
      // occur in a QUPv3 devcfg; 0 assigns the wrapper to the HLOS.
      //
      uMask = 0;
    }

    if ((uMask & 0x80000) != 0) {
      //
      // AC 19 shares the wrapper with AC 3 and AC 6.
      //
      uMask = (uMask & ~(0x80000u | 0x48u)) | 0x48u;
    }

    if (uMask == 0) {
      //
      // No tracked owner: give the wrapper to the HLOS.
      //
      uNumDestinations        = 1;
      frame.dest[0].dstVM     = MapAC_to_VMAC (3);
      frame.dest[0].dstVMperm = 6;
      frame.dest[0].ctx       = 0;
      frame.dest[0].ctxsize   = 0;
    } else {
      uDestAC          = 0;
      uNumDestinations = 0;

      do {
        if ((uMask & 0x08) != 0) {
          uMask  &= ~0x08u;
          uDestAC = 3;
        } else if ((uMask & 0x40) != 0) {
          uMask  &= ~0x40u;
          uDestAC = 6;
        } else {
          if ((uMask & 0x20) != 0) {
            uDestAC = 5;
          }

          uMask &= ~0x20u;
        }

        if (uNumDestinations >= 3) {
          //
          // Only a mask with bits outside AC 3/5/6 gets here (a stale value
          // reloaded from the frame); those bits are never cleared, so stock
          // keeps writing 0x18-byte entries up the stack until the store hits
          // an unmapped page. The EL2 abort handler then parks the CPU.
          //
          for ( ; ;) {
          }
        }

        frame.dest[uNumDestinations].dstVM     = MapAC_to_VMAC (uDestAC);
        frame.dest[uNumDestinations].dstVMperm = 6;
        frame.dest[uNumDestinations].ctx       = 0;
        frame.dest[uNumDestinations].ctxsize   = 0;
        uNumDestinations++;
      } while (uMask);
    }

    if (ACIODeviceAssignMultipleDest (pCommonHw[i].sDeviceName, &uSourceVm, 1u, frame.dest, uNumDestinations)) {
      ret = 119;
      goto Exit;
    }

    if (bSecureSscQupComm == 1) {
      uSecAC = AC_VM_TZ;
    }

    if (ACIODeviceAssign (pCommonHw[i].sSecDeviceName, AC_VM_UNMAPPED, uSecAC)) {
      ret = 119;
      goto Exit;
    }
  }

Exit:
  //
  // Stock canary check. A third destination clears the low half of the
  // canary, so this fails unless that half was already 0. __stack_chk_fail
  // logs and returns, and stock then runs into MapAC_to_VMAC with the link
  // register pointing at MapAC_to_VMAC itself, so it loops there forever.
  //
  if (  (frame.word[QUPV3_FRAME_GUARD] != (uint32)__stack_chk_guard[0])
     || (frame.word[QUPV3_FRAME_GUARD + 1] != (uint32)(__stack_chk_guard[0] >> 32)))
  {
    __stack_chk_fail ();
    for ( ; ;) {
    }
  }

  return ret;

  #undef QUPV3_COMMON_AC_MASK
  #undef QUPV3_COMMON_AC_MAX
  #undef QUPV3_FRAME_MASK
  #undef QUPV3_FRAME_PAD
  #undef QUPV3_FRAME_GUARD
  #undef QUPV3_FRAME_WORDS
}

// Original: 0x8573b798
int
MapAC_to_VMAC (
  int  x
  )
{
  int64  value;
  int    ret;
  int    *i;

  if ((x > 19) || (AC_to_VMAC_map[x][0] != x)) {
    value = -1;
    ret   = -1;
    for (i = AC_to_VMAC_map[0]; *i != x; i += 2) {
      if (++value > 18) {
        return ret;
      }
    }
  }

  return AC_to_VMAC_map[x][1];
}

// Original: 0x8573b804
// Signature as compiled in hyp.elf: the unused uSourceVm parameter was eliminated by the stock compiler.
int
QUPV3_ACIODeviceAssign (
  QUPV3_PERIPHID          periph,
  QUPv3_ACIO_device_type  acio,
  ACVirtualMachineId      *uDestinationVm,
  uint32                  uNumDestinations
  )
{
  char                           *sPtr;
  int                            value;
  char                           byteValue;
  uint32                         value2;
  uint32                         value3;
  char                           byteValue2;
  _BYTE                          *ptr;
  char                           byteValue3;
  _BYTE                          *ptr2;
  char                           byteValue4;
  _DWORD                         *ptr3;
  int                            value4;
  int64                          value5;
  uint64                         *p_ctx;
  int                            value6;
  ACVirtualMachineId             pSourceVmList;
  hyp_memprot_dstVM_perm_info_t  pDestVMlist[2]; // stock: 0x30-byte stack array (IDA split it into pDestVMlist + v23..v25)
  char                           sName[12];

  *(_DWORD *)&sName[8] = 0;
  *(_QWORD *)sName     = 1599100241;
  pSourceVmList        = AC_VM_UNMAPPED;
  sPtr                 = &sName[3];
  __builtin_memset (pDestVMlist, 0, sizeof (pDestVMlist));
  do {
    value = (uint8)*(sPtr - 2);
    ++sPtr;
  } while (value);

  byteValue = 48;
  value2    = periph - 8;
  if (periph >= 8) {
    value3 = periph & 0xFFFFFFF0;
    if ((periph & 0xFFFFFFF0) != 0x20) {
      byteValue = 49;
      if (((periph & 0xFFFFFFF8) != 8) && (value3 != 48)) {
        byteValue = 50;
        if (((periph & 0xFFFFFFF8) != 0x10) && (value3 != 64)) {
          byteValue = 83;
        }
      }
    }
  }

  *(sPtr - 3) = byteValue;
  if (periph <= 7) {
    value2 = periph;
  }

  if (periph > 0xF) {
    value2 = periph - 16;
  }

  if (periph > 0x17) {
    value2 = periph - 24;
  }

  if (periph <= 0x1F) {
    byteValue2 = 83;
  } else {
    value2     = periph - 32;
    byteValue2 = 73;
  }

  if (periph > 0x2F) {
    value2 = periph - 48;
  }

  *(sPtr - 2) = byteValue2;
  if (periph > 0x3F) {
    value2 = periph - 64;
  }

  if (periph > 0x4F) {
    value2 = periph - 80;
  }

  if (value2 < 0xA) {
    --sPtr;
  } else {
    LOBYTE (value2) = value2 - 10;
    *(sPtr - 1)     = 49;
  }

  *sPtr = value2 + 48;
  ptr   = sPtr + 1;
  if (acio == QUPV3_ACIO_SE_SEC) {
    byteValue3 = 83;
  } else {
    if (acio != QUPV3_ACIO_GPII_GSI_SID) {
      goto LABEL_33;
    }

    byteValue3 = 73;
  }

  ptr     = sPtr + 2;
  sPtr[1] = byteValue3;
LABEL_33:
  if ((acio | 1) != 3) {
    goto LABEL_42;
  }

  *ptr = 71;
  ptr2 = ptr + 1;
  if (acio == QUPV3_ACIO_SE_GPIO_L2) {
    byteValue4 = 50;
  } else {
    if (acio != QUPV3_ACIO_SE_GPIO_L0) {
      goto LABEL_39;
    }

    byteValue4 = 48;
  }

  ptr2   = ptr + 2;
  ptr[1] = byteValue4;
LABEL_39:
  if (bUseGpioMsmVer) {
    ptr3    = (_DWORD *)uTcsrSocHwVerAddr;
    *ptr2   = 118;
    value4  = (*ptr3 >> 8) + 48;
    ptr     = ptr2 + 2;
    ptr2[1] = value4;
  } else {
    ptr = ptr2;
  }

LABEL_42:
  *ptr = 0;
  if ((_DWORD)uNumDestinations) {
    value5 = 0;
    p_ctx  = &pDestVMlist[0].ctx;
    do {
      value6 = *uDestinationVm++;
      *p_ctx = 0;
      ++value5;
      *((_DWORD *)p_ctx + 2) = 0;
      *((_DWORD *)p_ctx - 2) = value6;
      *((_DWORD *)p_ctx - 1) = 6;
      p_ctx                 += 3;
    } while (value5 != (uint32)uNumDestinations);
  }

  return ACIODeviceAssignMultipleDest (sName, &pSourceVmList, 1u, pDestVMlist, (uint32)uNumDestinations);
}

// Original: 0x8573ba3c
int
hyp_ssc_blsp_initaccess (
  void
  )
{
  int                                 result;
  DALResult                           PropertyValue;
  byte                                *pbVal;
  byte                                *ptr;
  byte                                *pSscCommonHwSize;
  uint32                              *pdwVal;
  QUPv3_se_security_permissions_type  *pSscQupPerm;
  uint32                              *status;
  byte                                *status2;
  bool                                status3;
  byte                                *ptr2;
  uint32                              value;
  int                                 value2;
  int                                 value3;
  uint32                              periph;
  int64                               value4;
  uint32                              x;
  uint32                              value5;
  uint32                              value6;
  uint32                              value7;
  uint32                              *ptr3;
  int64                               value8;
  int64                               periph2;
  int                                 uAC;
  int                                 mapACToVMAC;
  QUPv3_se_current_assignments_type   *pQupAssign;
  uint32                              value9;
  uint32                              value10;
  int64                               uDestinationVm;
  DalPlatformInfoPlatformInfoType     pInfo;
  DALSYSPropertyVar                   pDALPropVar;
  DALSYSMemAddr                       hDALProps[2];
  char                                pszDevName[24];

  memcpy (pszDevName, "/dev/buses/qupac/xx/yy", sizeof ("/dev/buses/qupac/xx/yy"));
  *(_QWORD *) &pInfo.platform = 0;
  *(_QWORD *) &pInfo.subtype  = 0;
  if (qup_ac_is_stubbed != 1) {
    return 0;
  }

  if (DALSYS_GetDALPropertyHandleStr ("QUPV3_HW_PROP", hDALProps)) {
    return 19;
  }

  PropertyValue = DALSYS_GetPropertyValue (hDALProps, "is_ssc_qup_ac_config_supported", 0, &pDALPropVar);
  result        = 0;
  if (!PropertyValue) {
    result = 0;
    if (pDALPropVar.dwType == 2) {
      if (LOBYTE (pDALPropVar.Val.pbVal)) {
        if (DALSYS_GetPropertyValue (hDALProps, "ssc_qupv3_se_hw", 0, &pDALPropVar)) {
          return 19;
        }

        pbVal = pDALPropVar.Val.pbVal;
        if (DALSYS_GetPropertyValue (hDALProps, "ssc_qupv3_se_hw_size", 0, &pDALPropVar)) {
          return 19;
        }

        ptr = pDALPropVar.Val.pbVal;
        if (DALSYS_GetPropertyValue (hDALProps, "ssc_qupv3_common_hw", 0, &pDALPropVar)) {
          return 19;
        }

        pSscCommonHwSize = pDALPropVar.Val.pbVal;
        if (DALSYS_GetPropertyValue (hDALProps, "ssc_qupv3_common_hw_size", 0, &pDALPropVar)) {
          return 19;
        }

        pdwVal = pDALPropVar.Val.pdwVal;
        if (!DALSYS_GetPropertyValue (hDALProps, "qupv3_gpio_use_msm_ver", 0, &pDALPropVar) && (pDALPropVar.dwType == 2)) {
          bUseGpioMsmVer = pDALPropVar.Val.dwVal;
        }

        result = 19;
        if (pbVal) {
          if (ptr && pSscCommonHwSize && pdwVal) {
            PlatformInfo_Init ();
            PlatformInfo_GetPlatformInfo (&pInfo);
            pszDevName[18] = (pInfo.platform % 0xAu) | 0x30;
            pszDevName[21] = (pInfo.subtype % 0xA) | 0x30;
            pszDevName[17] = (pInfo.platform / 0xAu % 0xA) | 0x30;
            pszDevName[20] = (pInfo.subtype / 0xA % 0xA) | 0x30;
            if (DALSYS_GetDALPropertyHandleStrEx (pszDevName, hDALProps, DEVCFG_PROP_INFO_OEM)) {
              pszDevName[19] = 0;
              if (DALSYS_GetDALPropertyHandleStrEx (pszDevName, hDALProps, DEVCFG_PROP_INFO_OEM)) {
                pszDevName[16] = 0;
                if (DALSYS_GetDALPropertyHandleStrEx (pszDevName, hDALProps, DEVCFG_PROP_INFO_OEM)) {
                  return 19;
                }
              }
            }

            pSscQupPerm = DALSYS_GetPropertyValue (hDALProps, "ssc_qupv3_perms", 0, &pDALPropVar)
               ? 0LL
               : (QUPv3_se_security_permissions_type *)pDALPropVar.Val.pbVal;
            status = DALSYS_GetPropertyValue (hDALProps, "ssc_qupv3_perms_size", 0, &pDALPropVar)
               ? 0LL
               : (uint32 *)pDALPropVar.Val.pbVal;
            status2 = DALSYS_GetPropertyValue (hDALProps, "ssc_gpii_perms", 0, &pDALPropVar) ? 0LL : pDALPropVar.Val.pbVal;
            status3 = DALSYS_GetPropertyValue (hDALProps, "ssc_gpii_perms_size", 0, &pDALPropVar) == 0;
            result  = 0;
            ptr2    = status3 ? pDALPropVar.Val.pbVal : 0LL;
            if (pSscQupPerm && status && status2 && ptr2) {
              if (QUPV3_ACIOCommonAssign ((QUPv3_common_resource_type *)pSscCommonHwSize, pdwVal, pSscQupPerm, status)) {
                return 119;
              }

              value = *(_DWORD *)ptr2;
              if (*(_DWORD *)ptr2) {
                value2 = 0;
                do {
                  value3 = value2;
                  periph = *(_DWORD *)&status2[12 * value2];
                  if ((periph & 0xFFFFFFF0) == 0x50) {
                    value4                                          = periph - 80;
                    x                                               = *(_DWORD *)&status2[12 * value2 + 4];
                    ssc_qup_gpii_current_assign[(uint32)value4].uAC = x;
                    LODWORD (uDestinationVm)                        = MapAC_to_VMAC (x);
                    if ((uint32)QUPV3_ACIODeviceAssign (periph, QUPV3_ACIO_GPII, (ACVirtualMachineId *)&uDestinationVm, 1)) {
                      return 119;
                    }

                    value                                         = *(_DWORD *)ptr2;
                    ssc_qup_gpii_current_assign[value4].bAssigned = 1;
                  }

                  value2 = value3 + 1;
                } while (value3 + 1 < value);
              }

              value6 = *status;
              if (*status) {
                value7 = 0;
                while (1) {
                  ptr3    = (uint32 *)&pSscQupPerm[value7];
                  value8  = value7;
                  periph2 = *ptr3;
                  if ((periph2 & 0xFFFFFFF8) == 0x18) {
                    uAC            = pSscQupPerm[value7].uAC;
                    uDestinationVm = 0;
                    if (uAC != 19) {
                      mapACToVMAC              = MapAC_to_VMAC (uAC);
                      pQupAssign               = &qup_se_current_assign[periph2];
                      LODWORD (uDestinationVm) = mapACToVMAC;
                      pQupAssign->uAC          = uAC;
                      pQupAssign->bAssigned    = 1;
                      if (  (uint32)QUPV3_ACIODeviceAssign (periph2, QUPV3_ACIO_SE, (ACVirtualMachineId *)&uDestinationVm, 1)
                         || (!pSscQupPerm[value8].bLoad || (pSscQupPerm[value8].mode != QUPV3_MODE_GSI))
                         && (uint32)QUPV3_ACIODeviceAssign (*ptr3, QUPV3_ACIO_SE_SEC, (ACVirtualMachineId *)&uDestinationVm, 1))
                      {
                        return 119;
                      }
                    }

                    value6 = *status;
                  }

                  result = 0;
                  value7 = value8 + 1;
                  if ((int)value8 + 1 >= value6) {
                    return result;
                  }
                }
              }

              return 0;
            }
          }
        }
      }
    }
  }

  return result;
}

// Original: 0x8573beac
uint64
hyp_blsp_modify_ownership (
  uint32  qup_id,
  uint32  subsystem_id
  )
{
  int64                                value;
  QUPv3_gpii_current_assignments_type  *qup_gpii_current_assign2;
  int64                                value2;

  if (qup_ac_is_stubbed != 1) {
    return 0;
  }

  if (qup_id > 0x1F) {
    LODWORD (value) = 0;
LABEL_7:
    value                    = (uint32)value;
    value2                   = (uint32)value;
    qup_gpii_current_assign2 = qup_gpii_current_assign;
    goto LABEL_8;
  }

  value = (uint32)qup_periphid_map[qup_id];
  if ((uint32)value > 0x1F) {
    LODWORD (value) = value - 32;
    if ((uint32)value > 0x3F) {
      return 4;
    }

    goto LABEL_7;
  }

  qup_gpii_current_assign2 = (QUPv3_gpii_current_assignments_type *)qup_se_current_assign;
  value2                   = value;
LABEL_8:
  if (qup_gpii_current_assign2[value2].bAssigned && (qup_gpii_current_assign2[value].uAC == subsystem_id)) {
    return 0;
  }

  return 4;
}

// Original: 0x8573bf34
void
hyp_blsp_handle_ssr (
  ClockProcessorType  eProcessorType
  )
{
  uint32      smc_param_id;
  const char  *fmt;

  hyp_log (3u, "hyp_blsp_handle_ssr() Entry. SSR Processor id: %d", eProcessorType);
  smc_param_id = hyp_create_smc_param_id (1u, 0);
  if (hyp_make_smc (0x2000405u, smc_param_id, 0x7FFFFFFFu, 1u, 1u, (uint32)eProcessorType)) {
    fmt = "hyp_blsp_handle_ssr() HYP SCM call to TZ FAILED";
  } else {
    fmt = "hyp_blsp_handle_ssr() HYP SCM call to TZ SUCCESS";
  }

  hyp_log (3u, fmt);
}
