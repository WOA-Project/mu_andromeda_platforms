/** @file
  QHYP port of core/buses/qup_accesscontrol/qupv3/src/hyp_blsp.c (SC8180X hyp.elf, TZ.XF.5.7).

  QUPv3 access control: assigns the serial engines (SE), GPII channels and
  wrapper register blocks described in devcfg to their owning VMs, and lets
  TZ query the current owner of a QUP.

  The SDM855 build follows the SM8150 TZ.XF.5.2-577283 hyp.elf, which drops
  the shared AC 19 owner, the "is_qupv3_ac_stubbed" switch, the private
  resources, the SSC GPII ownership records and the SSR notification.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local definitions
//

#define DAL_SUCCESS  0

#define DALPROP_ATTR_TYPE_UINT32  0x02

/* Return codes of the QUPv3 access-control entry points */
#define QUPV3_AC_SUCCESS        0
#define QUPV3_AC_ERR_DEVCFG     19
#define QUPV3_AC_ERR_ASSIGN     119
#define QUPV3_AC_ERR_NOT_OWNER  4

#if QHYP_SDM855
#define QUPV3_AC_MAP_SIZE  19
#else
#define QUPV3_AC_VM_SHARED   19/* AC id owned jointly by AC 3 and AC 6 */
#define QUPV3_AC_HLOS        3
#define QUPV3_AC_SHARED_2ND  6
#define QUPV3_AC_MAP_SIZE    20
#endif

/* Peripheral id ranges (QUPV3_PERIPHID) */
#define QUPV3_SE_LAST         0x1Fu /* SEs 0..31, 24..31 are the SSC QUP */
#define QUPV3_GPII_FIRST      0x20u
#define QUPV3_GPII_COUNT      64u
#define QUPV3_SSC_SE_FIRST    0x18u
#define QUPV3_SSC_GPII_FIRST  0x50u

#define QUPV3_ACIO_PERM_RW  6

#if !QHYP_SDM855
#define TZ_QUP_SSR_SMC_ID  0x02000405u
#endif

//
// Data
//
/* 0x85756e50 HYP_CODE1 (SM8150: 0x8575f330): AC id -> VM id */
static int  AC_to_VMAC_map[QUPV3_AC_MAP_SIZE][2] = {
  { 0,    0    },
  { 1,    1    },
  { 2,    3    },
  { 3,    3    },
  { 4,    4    },
  { 5,    5    },
  { 6,    6    },
  { 7,    7    },
  { 8,    8    },
  { 9,    9    },
  { 0xa,  0xa  },
  { 0xb,  0xb  },
  { 0xc,  0xc  },
  { 0xd,  0xd  },
  { 0xe,  0xe  },
  { 0xf,  0xf  },
  { 0x10, 0x10 },
  { 0x11, 0x13 },
  { 0x12, 0x16 }
};

/* 0x85759658 HYP_CODE2 */
hyp_syscall_entry_t  hyp_syscall_entry_hyp_blsp_modify_ownership = { .smc_id = 0x2000403, .param_id = 2, .func = hyp_blsp_modify_ownership };

#if !QHYP_SDM855

/*
  0x858bede0 HYP_ZI. As in stock, set to 1 when QUPv3 access control is
  active (the "is_qupv3_ac_stubbed" property is absent), despite its name.
  Shares its address with the zero-length debugWhiteList[] (ACStaticConfig.c).
*/
static boolean  qup_ac_is_stubbed;

#endif

/* 0x858bede4 HYP_ZI (SM8150: 0x858bc6b0) */
static uint32  bUseGpioMsmVer;

/* 0x858bede8 HYP_ZI (SM8150: 0x858bc6b4) */
static uint32  uTcsrSocHwVerAddr;

/* 0x858bedec HYP_ZI (SM8150: 0x858bc6b8): QUP index -> peripheral id */
static QUPV3_PERIPHID  qup_periphid_map[32];

/* 0x858bee6c HYP_ZI (SM8150: 0x858bc738) */
static QUPv3_gpii_current_assignments_type  qup_gpii_current_assign[64];

/* 0x858bf06c HYP_ZI (SM8150: 0x858bc938) */
static QUPv3_se_current_assignments_type  qup_se_current_assign[32];

#if !QHYP_SDM855
/* 0x858bf16c HYP_ZI */
static QUPv3_gpii_current_assignments_type  ssc_qup_gpii_current_assign[16];
#endif

//
// Code
//

/**
  Maps an AC id to its VM id.

  As in stock, the fallback search returns the entry indexed by x, not the
  matching entry.

  Original: 0x8573b798 (SM8150: 0x85743568)
**/
static int
MapAC_to_VMAC (
  int  x
  )
{
  int  i;

  if ((x < QUPV3_AC_MAP_SIZE) && (AC_to_VMAC_map[x][0] == x)) {
    return AC_to_VMAC_map[x][1];
  }

  for (i = 0; i < QUPV3_AC_MAP_SIZE; i++) {
    if (AC_to_VMAC_map[i][0] == x) {
      return AC_to_VMAC_map[x][1];
    }
  }

  return -1;
}

/**
  Returns the SoC major version from TCSR_SOC_HW_VERSION.

  Inlined into QUPV3_ACIODeviceAssign in stock (no symbol).
**/
static inline __attribute__ ((always_inline))
uint8
hyp_blsp_get_chip_ver (
  void
  )
{
  return (uint8)(*(volatile uint32 *)(uintptr_t)uTcsrSocHwVerAddr >> 8);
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

  SDM855 does not track AC 19, and as in stock assigns the non-secure block
  of a wrapper with an empty mask to no VM at all (SM8150: 0x85743138).

  @param[in] pCommonHw      Array of QUP wrapper descriptors.
  @param[in] pCommonHwSize  Number of entries in pCommonHw.
  @param[in] pQupPerm       Serial-engine permission table.
  @param[in] pQupPermSize   Number of entries in pQupPerm.

  @retval 0    Success.
  @retval 119  An SE index is out of range, or an AC assignment failed.

  Original: 0x8573b50c (SM8150: 0x85743138)
**/
static int
QUPV3_ACIOCommonAssign (
  QUPv3_common_resource_type          *pCommonHw,
  uint32                              *pCommonHwSize,
  QUPv3_se_security_permissions_type  *pQupPerm,
  uint32                              *pQupPermSize
  )
{
  //
  // AC domains tracked per wrapper: AC 3 (HLOS), AC 5, AC 6 and, except on
  // SDM855, AC 19.
  //
 #if QHYP_SDM855
  #define QUPV3_COMMON_AC_MASK  0x68u
  #define QUPV3_COMMON_AC_MAX   6u
 #else
  #define QUPV3_COMMON_AC_MASK  0x80068u
  #define QUPV3_COMMON_AC_MAX   19u
 #endif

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

 #if !QHYP_SDM855
    if ((uMask & 0x80000) != 0) {
      //
      // AC 19 shares the wrapper with AC 3 and AC 6.
      //
      uMask = (uMask & ~(0x80000u | 0x48u)) | 0x48u;
    }

 #endif

    if (uMask == 0) {
 #if QHYP_SDM855
      //
      // As in stock, no tracked owner means no destination.
      //
      uNumDestinations = 0;
 #else
      //
      // No tracked owner: give the wrapper to the HLOS.
      //
      uNumDestinations        = 1;
      frame.dest[0].dstVM     = MapAC_to_VMAC (3);
      frame.dest[0].dstVMperm = 6;
      frame.dest[0].ctx       = 0;
      frame.dest[0].ctxsize   = 0;
 #endif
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

/**
  Builds the AC device name of a QUP resource ("QUP_<w><S|I><n>[S|I][G<0|2>[v<ver>]]")
  and assigns it to the destination VMs. SDM855 takes a single destination,
  always moved from AC_VM_UNMAPPED.

  Original: 0x8573b804 (SM8150: 0x8574338c)
**/
static int
QUPV3_ACIODeviceAssign (
  QUPV3_PERIPHID          periph,
  QUPv3_ACIO_device_type  acio,
#if QHYP_SDM855
  ACVirtualMachineId      uDestinationVm
#else
  ACVirtualMachineId  uSourceVm,
  ACVirtualMachineId  *uDestinationVm,
  uint32              uNumDestinations
#endif
  )
{
  char  sName[12] = "QUP_";

 #if !QHYP_SDM855
  hyp_memprot_dstVM_perm_info_t  destinationInfo[2] = { 0 };
  uint32                         uDestIdx;
 #endif
  uint32  idx;
  char    *sPtr;

  sPtr = sName;
  while (*sPtr != '\0') {
    sPtr++;
  }

  //
  // QUP wrapper: 0, 1, 2 or S (SSC).
  //
  if ((periph < 8u) || ((periph & ~0xFu) == 0x20)) {
    *sPtr = '0';
  } else if (((periph & ~0x7u) == 8) || ((periph & ~0xFu) == 0x30)) {
    *sPtr = '1';
  } else if (((periph & ~0x7u) == 0x10) || ((periph & ~0xFu) == 0x40)) {
    *sPtr = '2';
  } else {
    *sPtr = 'S';
  }

  sPtr++;

  //
  // Serial engine or GPII, and its index within the wrapper.
  //
  *sPtr++ = (periph > QUPV3_SE_LAST) ? 'I' : 'S';

  if (periph > 0x4Fu) {
    idx = periph - 0x50u;
  } else if (periph > 0x3Fu) {
    idx = periph - 0x40;
  } else if (periph > 0x2Fu) {
    idx = periph - 0x30;
  } else if (periph > 0x1Fu) {
    idx = periph - 0x20;
  } else if (periph > 0x17u) {
    idx = periph - 0x18;
  } else if (periph > 0xFu) {
    idx = periph - 0x10;
  } else if (periph > 7u) {
    idx = periph - 8;
  } else {
    idx = periph;
  }

  if (idx >= 10) {
    *sPtr++ = '1';
    idx    -= 10;
  }

  *sPtr++ = (char)('0' + idx);

  if (acio == QUPV3_ACIO_SE_SEC) {
    *sPtr++ = 'S';
  } else if (acio == QUPV3_ACIO_GPII_GSI_SID) {
    *sPtr++ = 'I';
  }

  if ((acio == QUPV3_ACIO_SE_GPIO_L0) || (acio == QUPV3_ACIO_SE_GPIO_L2)) {
    *sPtr++ = 'G';
    if (acio == QUPV3_ACIO_SE_GPIO_L2) {
      *sPtr++ = '2';
    } else if (acio == QUPV3_ACIO_SE_GPIO_L0) {
      *sPtr++ = '0';
    }

    if (bUseGpioMsmVer) {
      *sPtr++ = 'v';
      *sPtr++ = (char)('0' + hyp_blsp_get_chip_ver ());
    }
  }

  *sPtr = '\0';

 #if QHYP_SDM855
  return ACIODeviceAssign (sName, AC_VM_UNMAPPED, uDestinationVm);
 #else
  for (uDestIdx = 0; uDestIdx < uNumDestinations; uDestIdx++) {
    destinationInfo[uDestIdx].dstVM     = uDestinationVm[uDestIdx];
    destinationInfo[uDestIdx].dstVMperm = QUPV3_ACIO_PERM_RW;
    destinationInfo[uDestIdx].ctx       = 0;
    destinationInfo[uDestIdx].ctxsize   = 0;
  }

  return ACIODeviceAssignMultipleDest (sName, &uSourceVm, 1, destinationInfo, uNumDestinations);
 #endif
}

#if !QHYP_SDM855

/**
  Assigns the private QUP resources listed in devcfg ("qupv3_private_arr").

  Inlined into hyp_blsp_initaccess in stock (no symbol).
**/
static inline __attribute__ ((always_inline))
int
hyp_blsp_private_resource_config (
  void
  )
{
  DevCfgMemAddr            hProp[2];
  DALSYSPropertyVar        prop_var;
  QUPv3_private_resources  *pPrivateResource;
  uint32                   *pPrivateResourceSize;
  uint32                   i;

  if (DALSYS_GetDALPropertyHandleStr ("QUPV3_HW_PROP", hProp) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  //
  // No private resources is not an error.
  //
  if (DALSYS_GetPropertyValue (hProp, "qupv3_private_arr", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_SUCCESS;
  }

  pPrivateResource = (QUPv3_private_resources *)prop_var.Val.pStruct;

  if (DALSYS_GetPropertyValue (hProp, "qupv3_private_arr_size", 0, &prop_var) != DAL_SUCCESS) {
    HYP_LOGN (HYP_LOG_ERROR, "qupv3_private_arr found but qupv3_private_arr_size not found.");
    return QUPV3_AC_ERR_DEVCFG;
  }

  pPrivateResourceSize = prop_var.Val.pdwVal;

  if ((pPrivateResource == NULL) || (pPrivateResourceSize == NULL)) {
    HYP_LOGN (
      HYP_LOG_ERROR,
      "NULL pointer access: pPrivateResource = %d, pPrivateResourceSize = %d",
      (uint32)(uintptr_t)pPrivateResource,
      (uint32)(uintptr_t)pPrivateResourceSize
      );
    return QUPV3_AC_ERR_DEVCFG;
  }

  for (i = 0; i < *pPrivateResourceSize; i++) {
    if (ACIODeviceAssign (pPrivateResource[i].sResourceName, AC_VM_UNMAPPED, MapAC_to_VMAC (pPrivateResource[i].ResourceOwner))) {
      HYP_LOGN (HYP_LOG_ERROR, "IOAssign failed for QUP Private Resource: %s", pPrivateResource[i].sResourceName);
      return QUPV3_AC_ERR_ASSIGN;
    }
  }

  HYP_LOGN (HYP_LOG_ERROR, "QUP Private Resource assignment success !!!");

  return QUPV3_AC_SUCCESS;
}

#endif

/**
  Assigns every QUPv3 resource described in devcfg.

  Original: 0x8573af14 (SM8150: 0x85742cb8)
**/
int
hyp_blsp_initaccess (
  void
  )
{
  char           qup_dev_name_str[23];
  DevCfgMemAddr  hProp[2];

 #if !QHYP_SDM855
  int  result;
 #endif
  DALSYSPropertyVar                     prop_var;
  DalPlatformInfoPlatformInfoType       plat = { 0 };
  QUPv3_se_security_permissions_type    *pQupPerm;
  uint32                                *pQupPermSize;
  QUPv3_gpii_security_permissions_type  *pGpiiPerm;
  uint32                                *pGpiiPermSize;
  QUPv3_se_resource_type                *pSeHw;
  uint32                                *pSeHwSize;
  QUPv3_common_resource_type            *pCommonHw;
  uint32                                *pCommonHwSize;
  uint32                                i;

  memcpy (qup_dev_name_str, "/dev/buses/qupac/xx/yy", sizeof (qup_dev_name_str));

 #if !QHYP_SDM855
  if (DALSYS_GetDALPropertyHandleStr ("QUPV3_HW_PROP", hProp) != DAL_SUCCESS) {
    qup_ac_is_stubbed = TRUE;
    return QUPV3_AC_ERR_DEVCFG;
  }

  if (DALSYS_GetPropertyValue (hProp, "is_qupv3_ac_stubbed", 0, &prop_var) == DAL_SUCCESS) {
    return QUPV3_AC_SUCCESS;
  }

  qup_ac_is_stubbed = TRUE;

 #endif
  PlatformInfo_Init ();
  PlatformInfo_GetPlatformInfo (&plat);
  qup_dev_name_str[17] = (char)('0' + (plat.platform / 10) % 10);
  qup_dev_name_str[18] = (char)('0' + plat.platform % 10);
  qup_dev_name_str[20] = (char)('0' + (plat.subtype / 10) % 10);
  qup_dev_name_str[21] = (char)('0' + plat.subtype % 10);

  //
  // Most specific OEM node first: platform/subtype, then platform, then base.
  //
  if (DALSYS_GetDALPropertyHandleStrEx (qup_dev_name_str, hProp, DEVCFG_PROP_INFO_OEM) != DAL_SUCCESS) {
    qup_dev_name_str[19] = '\0';
    if (DALSYS_GetDALPropertyHandleStrEx (qup_dev_name_str, hProp, DEVCFG_PROP_INFO_OEM) != DAL_SUCCESS) {
      qup_dev_name_str[16] = '\0';
      if (DALSYS_GetDALPropertyHandleStrEx (qup_dev_name_str, hProp, DEVCFG_PROP_INFO_OEM) != DAL_SUCCESS) {
        return QUPV3_AC_ERR_DEVCFG;
      }
    }
  }

  if (DALSYS_GetPropertyValue (hProp, "qupv3_perms", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  pQupPerm = (QUPv3_se_security_permissions_type *)prop_var.Val.pStruct;

  if (DALSYS_GetPropertyValue (hProp, "qupv3_perms_size", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  pQupPermSize = prop_var.Val.pdwVal;

  if (DALSYS_GetPropertyValue (hProp, "gpii_perms", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  pGpiiPerm = (QUPv3_gpii_security_permissions_type *)prop_var.Val.pStruct;

  if (DALSYS_GetPropertyValue (hProp, "gpii_perms_size", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  pGpiiPermSize = prop_var.Val.pdwVal;

  //
  // The hardware description lives in the base node.
  //
  if (DALSYS_GetDALPropertyHandleStr ("QUPV3_HW_PROP", hProp) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  if (DALSYS_GetPropertyValue (hProp, "qupv3_se_hw", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  pSeHw = (QUPv3_se_resource_type *)prop_var.Val.pStruct;

  if (DALSYS_GetPropertyValue (hProp, "qupv3_se_hw_size", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  pSeHwSize = prop_var.Val.pdwVal;

  if (DALSYS_GetPropertyValue (hProp, "qupv3_common_hw", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  pCommonHw = (QUPv3_common_resource_type *)prop_var.Val.pStruct;

  if (DALSYS_GetPropertyValue (hProp, "qupv3_common_hw_size", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  pCommonHwSize = prop_var.Val.pdwVal;

  //
  // Optional: GPIO names carry the SoC version.
  //
  if ((DALSYS_GetPropertyValue (hProp, "qupv3_gpio_use_msm_ver", 0, &prop_var) == DAL_SUCCESS) &&
      (prop_var.dwType == DALPROP_ATTR_TYPE_UINT32))
  {
    bUseGpioMsmVer = prop_var.Val.dwVal;

    if ((DALSYS_GetPropertyValue (hProp, "qupv3_tcsr_soc_hw_ver_addr", 0, &prop_var) != DAL_SUCCESS) ||
        (prop_var.dwType != DALPROP_ATTR_TYPE_UINT32))
    {
      return QUPV3_AC_ERR_DEVCFG;
    }

    uTcsrSocHwVerAddr = prop_var.Val.dwVal;
  }

  if ((pSeHw == NULL) || (pSeHwSize == NULL) || (pCommonHw == NULL)) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  if (QUPV3_ACIOCommonAssign (pCommonHw, pCommonHwSize, pQupPerm, pQupPermSize)) {
    return QUPV3_AC_ERR_ASSIGN;
  }

  for (i = 0; i < *pSeHwSize; i++) {
    if (pSeHw[i].uQupIdx <= QUPV3_SE_LAST) {
      qup_periphid_map[pSeHw[i].uQupIdx] = pSeHw[i].periph;
    }
  }

  for (i = 0; i < *pGpiiPermSize; i++) {
    if ((pGpiiPerm[i].periph >= QUPV3_GPII_FIRST) && (pGpiiPerm[i].periph - QUPV3_GPII_FIRST < QUPV3_GPII_COUNT)) {
      ACVirtualMachineId                   uAC;
      QUPv3_gpii_current_assignments_type  *pCurAssign;

      pCurAssign      = &qup_gpii_current_assign[pGpiiPerm[i].periph - QUPV3_GPII_FIRST];
      pCurAssign->uAC = pGpiiPerm[i].uAC;
      uAC             = MapAC_to_VMAC (pGpiiPerm[i].uAC);
 #if QHYP_SDM855
      if (QUPV3_ACIODeviceAssign (pGpiiPerm[i].periph, QUPV3_ACIO_GPII, uAC)) {
 #else
      if (QUPV3_ACIODeviceAssign (pGpiiPerm[i].periph, QUPV3_ACIO_GPII, AC_VM_UNMAPPED, &uAC, 1)) {
 #endif
        return QUPV3_AC_ERR_ASSIGN;
      }

      pCurAssign->bAssigned = TRUE;
    }
  }

  for (i = 0; i < *pQupPermSize; i++) {
 #if QHYP_SDM855
    if (pQupPerm[i].periph <= QUPV3_SE_LAST) {
      ACVirtualMachineId                 uAC;
      QUPv3_se_current_assignments_type  *pQupAssign;

      uAC                   = MapAC_to_VMAC (pQupPerm[i].uAC);
      pQupAssign            = &qup_se_current_assign[pQupPerm[i].periph];
      pQupAssign->uAC       = pQupPerm[i].uAC;
      pQupAssign->bAssigned = TRUE;

      if (QUPV3_ACIODeviceAssign (pQupPerm[i].periph, QUPV3_ACIO_SE, uAC)) {
        return QUPV3_AC_ERR_ASSIGN;
      }

      //
      // The secure part of the SE goes along unless HLOS loads it in GSI mode.
      //
      if (!pQupPerm[i].bLoad || (pQupPerm[i].mode != QUPV3_MODE_GSI)) {
        if (QUPV3_ACIODeviceAssign (pQupPerm[i].periph, QUPV3_ACIO_SE_SEC, uAC)) {
          return QUPV3_AC_ERR_ASSIGN;
        }
      }
    }

 #else
    if (pQupPerm[i].periph <= QUPV3_SE_LAST) {
      uint32                             uNumDestinations;
      QUPv3_se_current_assignments_type  *pQupAssign;
      ACVirtualMachineId                 uAC[2] = { 0 };

      if (pQupPerm[i].uAC == QUPV3_AC_VM_SHARED) {
        uAC[0]           = MapAC_to_VMAC (QUPV3_AC_HLOS);
        uAC[1]           = MapAC_to_VMAC (QUPV3_AC_SHARED_2ND);
        uNumDestinations = 2;
      } else {
        uAC[0]           = MapAC_to_VMAC (pQupPerm[i].uAC);
        uNumDestinations = 1;
      }

      pQupAssign            = &qup_se_current_assign[pQupPerm[i].periph];
      pQupAssign->uAC       = pQupPerm[i].uAC;
      pQupAssign->bAssigned = TRUE;

      if (QUPV3_ACIODeviceAssign (pQupPerm[i].periph, QUPV3_ACIO_SE, AC_VM_UNMAPPED, uAC, uNumDestinations)) {
        return QUPV3_AC_ERR_ASSIGN;
      }

      //
      // The secure part of the SE goes along unless HLOS loads it in GSI mode.
      //
      if (!pQupPerm[i].bLoad || (pQupPerm[i].mode != QUPV3_MODE_GSI)) {
        if (QUPV3_ACIODeviceAssign (pQupPerm[i].periph, QUPV3_ACIO_SE_SEC, AC_VM_UNMAPPED, uAC, uNumDestinations)) {
          return QUPV3_AC_ERR_ASSIGN;
        }
      }
    }

 #endif
  }

 #if QHYP_SDM855
  return hyp_ssc_blsp_initaccess ();
 #else
  result = hyp_ssc_blsp_initaccess ();
  if (result != QUPV3_AC_SUCCESS) {
    return result;
  }

  return hyp_blsp_private_resource_config ();
 #endif
}

/**
  Assigns the SSC QUP resources described in devcfg.

  Original: 0x8573ba3c (SM8150: 0x857435d4)
**/
int
hyp_ssc_blsp_initaccess (
  void
  )
{
  char                                  qup_dev_name_str[23];
  DevCfgMemAddr                         hProp[2];
  boolean                               is_ssc_qup_ac_config_supported = FALSE;
  DALSYSPropertyVar                     prop_var;
  QUPv3_se_resource_type                *pSscSeHw;
  uint32                                *pSscSeHwSize;
  QUPv3_common_resource_type            *pSscCommonHw;
  uint32                                *pSscCommonHwSize;
  DalPlatformInfoPlatformInfoType       plat              = { 0 };
  QUPv3_gpii_security_permissions_type  *pSscGpiiPerm     = NULL;
  QUPv3_se_security_permissions_type    *pSscQupPerm      = NULL;
  uint32                                *pSscQupPermSize  = NULL;
  uint32                                *pSscGpiiPermSize = NULL;
  uint32                                i;

  memcpy (qup_dev_name_str, "/dev/buses/qupac/xx/yy", sizeof (qup_dev_name_str));

 #if !QHYP_SDM855
  if (qup_ac_is_stubbed != TRUE) {
    return QUPV3_AC_SUCCESS;
  }

 #endif
  if (DALSYS_GetDALPropertyHandleStr ("QUPV3_HW_PROP", hProp) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  if (DALSYS_GetPropertyValue (hProp, "is_ssc_qup_ac_config_supported", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_SUCCESS;
  }

  if (prop_var.dwType == DALPROP_ATTR_TYPE_UINT32) {
    is_ssc_qup_ac_config_supported = (boolean)prop_var.Val.dwVal;
  }

  if (!is_ssc_qup_ac_config_supported) {
    return QUPV3_AC_SUCCESS;
  }

  if (DALSYS_GetPropertyValue (hProp, "ssc_qupv3_se_hw", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  pSscSeHw = (QUPv3_se_resource_type *)prop_var.Val.pStruct;

  if (DALSYS_GetPropertyValue (hProp, "ssc_qupv3_se_hw_size", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  pSscSeHwSize = prop_var.Val.pdwVal;

  if (DALSYS_GetPropertyValue (hProp, "ssc_qupv3_common_hw", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  pSscCommonHw = (QUPv3_common_resource_type *)prop_var.Val.pStruct;

  if (DALSYS_GetPropertyValue (hProp, "ssc_qupv3_common_hw_size", 0, &prop_var) != DAL_SUCCESS) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  pSscCommonHwSize = prop_var.Val.pdwVal;

  if ((DALSYS_GetPropertyValue (hProp, "qupv3_gpio_use_msm_ver", 0, &prop_var) == DAL_SUCCESS) &&
      (prop_var.dwType == DALPROP_ATTR_TYPE_UINT32))
  {
    bUseGpioMsmVer = prop_var.Val.dwVal;
  }

  if ((pSscSeHw == NULL) || (pSscSeHwSize == NULL) || (pSscCommonHw == NULL) || (pSscCommonHwSize == NULL)) {
    return QUPV3_AC_ERR_DEVCFG;
  }

  PlatformInfo_Init ();
  PlatformInfo_GetPlatformInfo (&plat);
  qup_dev_name_str[17] = (char)('0' + (plat.platform / 10) % 10);
  qup_dev_name_str[18] = (char)('0' + plat.platform % 10);
  qup_dev_name_str[20] = (char)('0' + (plat.subtype / 10) % 10);
  qup_dev_name_str[21] = (char)('0' + plat.subtype % 10);

  //
  // Most specific OEM node first: platform/subtype, then platform, then base.
  //
  if (DALSYS_GetDALPropertyHandleStrEx (qup_dev_name_str, hProp, DEVCFG_PROP_INFO_OEM) != DAL_SUCCESS) {
    qup_dev_name_str[19] = '\0';
    if (DALSYS_GetDALPropertyHandleStrEx (qup_dev_name_str, hProp, DEVCFG_PROP_INFO_OEM) != DAL_SUCCESS) {
      qup_dev_name_str[16] = '\0';
      if (DALSYS_GetDALPropertyHandleStrEx (qup_dev_name_str, hProp, DEVCFG_PROP_INFO_OEM) != DAL_SUCCESS) {
        return QUPV3_AC_ERR_DEVCFG;
      }
    }
  }

  if (DALSYS_GetPropertyValue (hProp, "ssc_qupv3_perms", 0, &prop_var) == DAL_SUCCESS) {
    pSscQupPerm = (QUPv3_se_security_permissions_type *)prop_var.Val.pStruct;
  }

  if (DALSYS_GetPropertyValue (hProp, "ssc_qupv3_perms_size", 0, &prop_var) == DAL_SUCCESS) {
    pSscQupPermSize = prop_var.Val.pdwVal;
  }

  if (DALSYS_GetPropertyValue (hProp, "ssc_gpii_perms", 0, &prop_var) == DAL_SUCCESS) {
    pSscGpiiPerm = (QUPv3_gpii_security_permissions_type *)prop_var.Val.pStruct;
  }

  if (DALSYS_GetPropertyValue (hProp, "ssc_gpii_perms_size", 0, &prop_var) == DAL_SUCCESS) {
    pSscGpiiPermSize = prop_var.Val.pdwVal;
  }

  //
  // As in stock, missing SSC permission tables are not an error.
  //
  if ((pSscQupPerm == NULL) || (pSscQupPermSize == NULL) || (pSscGpiiPerm == NULL) || (pSscGpiiPermSize == NULL)) {
    return QUPV3_AC_SUCCESS;
  }

  if (QUPV3_ACIOCommonAssign (pSscCommonHw, pSscCommonHwSize, pSscQupPerm, pSscQupPermSize)) {
    return QUPV3_AC_ERR_ASSIGN;
  }

  for (i = 0; i < *pSscGpiiPermSize; i++) {
    if ((pSscGpiiPerm[i].periph & ~0xFu) == QUPV3_SSC_GPII_FIRST) {
 #if QHYP_SDM855
      //
      // As in stock, SDM855 does not record the SSC GPII owners.
      //
      if (QUPV3_ACIODeviceAssign (pSscGpiiPerm[i].periph, QUPV3_ACIO_GPII, MapAC_to_VMAC (pSscGpiiPerm[i].uAC))) {
        return QUPV3_AC_ERR_ASSIGN;
      }

 #else
      ACVirtualMachineId                   uAC;
      QUPv3_gpii_current_assignments_type  *pCurAssign;

      pCurAssign      = &ssc_qup_gpii_current_assign[pSscGpiiPerm[i].periph - QUPV3_SSC_GPII_FIRST];
      pCurAssign->uAC = pSscGpiiPerm[i].uAC;
      uAC             = MapAC_to_VMAC (pSscGpiiPerm[i].uAC);
      if (QUPV3_ACIODeviceAssign (pSscGpiiPerm[i].periph, QUPV3_ACIO_GPII, AC_VM_UNMAPPED, &uAC, 1)) {
        return QUPV3_AC_ERR_ASSIGN;
      }

      pCurAssign->bAssigned = TRUE;
 #endif
    }
  }

  for (i = 0; i < *pSscQupPermSize; i++) {
 #if QHYP_SDM855
    if ((pSscQupPerm[i].periph & ~0x7u) == QUPV3_SSC_SE_FIRST) {
      ACVirtualMachineId                 uAC;
      QUPv3_se_current_assignments_type  *pQupAssign;

      uAC                   = MapAC_to_VMAC (pSscQupPerm[i].uAC);
      pQupAssign            = &qup_se_current_assign[pSscQupPerm[i].periph];
      pQupAssign->uAC       = pSscQupPerm[i].uAC;
      pQupAssign->bAssigned = TRUE;

      if (QUPV3_ACIODeviceAssign (pSscQupPerm[i].periph, QUPV3_ACIO_SE, uAC)) {
        return QUPV3_AC_ERR_ASSIGN;
      }

      if (!pSscQupPerm[i].bLoad || (pSscQupPerm[i].mode != QUPV3_MODE_GSI)) {
        if (QUPV3_ACIODeviceAssign (pSscQupPerm[i].periph, QUPV3_ACIO_SE_SEC, uAC)) {
          return QUPV3_AC_ERR_ASSIGN;
        }
      }
    }

 #else
    if ((pSscQupPerm[i].periph & ~0x7u) == QUPV3_SSC_SE_FIRST) {
      uint32                             uNumDestinations;
      QUPv3_se_current_assignments_type  *pQupAssign;
      ACVirtualMachineId                 uAC[2] = { 0 };

      //
      // As in stock, a shared (AC 19) SSC SE is left unassigned.
      //
      if (pSscQupPerm[i].uAC != QUPV3_AC_VM_SHARED) {
        uAC[0]           = MapAC_to_VMAC (pSscQupPerm[i].uAC);
        uNumDestinations = 1;

        pQupAssign            = &qup_se_current_assign[pSscQupPerm[i].periph];
        pQupAssign->uAC       = pSscQupPerm[i].uAC;
        pQupAssign->bAssigned = TRUE;

        if (QUPV3_ACIODeviceAssign (pSscQupPerm[i].periph, QUPV3_ACIO_SE, AC_VM_UNMAPPED, uAC, uNumDestinations)) {
          return QUPV3_AC_ERR_ASSIGN;
        }

        if (!pSscQupPerm[i].bLoad || (pSscQupPerm[i].mode != QUPV3_MODE_GSI)) {
          if (QUPV3_ACIODeviceAssign (pSscQupPerm[i].periph, QUPV3_ACIO_SE_SEC, AC_VM_UNMAPPED, uAC, uNumDestinations)) {
            return QUPV3_AC_ERR_ASSIGN;
          }
        }
      }
    }

 #endif
  }

  return QUPV3_AC_SUCCESS;
}

/**
  TZ query: returns 0 when subsystem_id currently owns the QUP.

  Original: 0x8573beac (SM8150: 0x85743a08)
**/
uint64
hyp_blsp_modify_ownership (
  uint32  qup_id,
  uint32  subsystem_id
  )
{
  QUPV3_PERIPHID  blsp_periph_num;

 #if !QHYP_SDM855
  if (qup_ac_is_stubbed != TRUE) {
    return QUPV3_AC_SUCCESS;
  }

 #endif

  //
  // As in stock, an out-of-range qup_id checks GPII 0 (stock reads an
  // uninitialised peripheral id there, which its compiler folded to this).
  //
  blsp_periph_num = (QUPV3_PERIPHID)QUPV3_GPII_FIRST;

  if (qup_id <= QUPV3_SE_LAST) {
    blsp_periph_num = qup_periphid_map[qup_id];
  }

  if (blsp_periph_num <= QUPV3_SE_LAST) {
    if (qup_se_current_assign[blsp_periph_num].bAssigned && (qup_se_current_assign[blsp_periph_num].uAC == subsystem_id)) {
      return QUPV3_AC_SUCCESS;
    }

    return QUPV3_AC_ERR_NOT_OWNER;
  }

  if (blsp_periph_num - QUPV3_GPII_FIRST >= QUPV3_GPII_COUNT) {
    return QUPV3_AC_ERR_NOT_OWNER;
  }

  if (  qup_gpii_current_assign[blsp_periph_num - QUPV3_GPII_FIRST].bAssigned
     && (qup_gpii_current_assign[blsp_periph_num - QUPV3_GPII_FIRST].uAC == subsystem_id))
  {
    return QUPV3_AC_SUCCESS;
  }

  return QUPV3_AC_ERR_NOT_OWNER;
}

/* Not in the SDM855 build. */
#if !QHYP_SDM855

/**
  Tells TZ that a subsystem restarted so it can reclaim its QUPs.

  Original: 0x8573bf34
**/
void
hyp_blsp_handle_ssr (
  ClockProcessorType  eProcessorType
  )
{
  HYP_LOGN (HYP_LOG_ERROR, "hyp_blsp_handle_ssr() Entry. SSR Processor id: %d", eProcessorType);

  if (hyp_make_smc (TZ_QUP_SSR_SMC_ID, hyp_create_smc_param_id (1, 0), 0x7FFFFFFF, 1, 1, (uint32)eProcessorType)) {
    hyp_log (HYP_LOG_ERROR, "hyp_blsp_handle_ssr() HYP SCM call to TZ FAILED");
  } else {
    hyp_log (HYP_LOG_ERROR, "hyp_blsp_handle_ssr() HYP SCM call to TZ SUCCESS");
  }
}

#endif
