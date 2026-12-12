/** @file
  QHYP port of core/mproc/smem/src/smem_ac.c (SC8180X hyp.elf, TZ.XF.5.7).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Qhyp/QhypInternal.h>

//
// Local functions
//
static uint64
smem_ac_add64 (
  uint64  a,
  uint64  b
  );

//
// Data
//
static int  smem_ac_ssr_smem_dump_allow_ssr_smem_dump_allow;

/* 0x857717e0 HYP_RW */
static int  smem_ac_ssr_smem_dump_allow_ssr_smem_dump_allow = -1;

/* 0x858be830 HYP_ZI */
boolean  smem_init_partitions_completed;

//
// Code
//

// Original: 0x8572e44c
void
smem_init_partitions (
  void
  )
{
  uint8               *smem_base_addr;
  uint8               *smem_phys_base_addr;
  int64               smem_size;
  uint32              value;
  int64               value2;
  int64               value3;
  int64               value4;
  int64               value5;
  int64               value6;
  uint32              *ptr2;
  int                 value7;
  int                 value8;
  int64               value9;
  int64               value10;
  int                 dump_allow_mask;
  int                 smc;
  uint64              b;
  int64               host;
  uint32              num_dests;
  _DWORD              *ptr3;
  int                 value11;
  int                 value12;
  ACVirtualMachineId  src_list;
  int64               value13;
  ACVirtualMachineId  *acVirtualMachineId;
  int                 vm_map_attr;
  int64               value14;
  int64               value15;
  uint64              uSize2;
  ACMapAddrType       pMappings;
  ACVirtualMachineId  pSourceVmList;
  _DWORD              ptr[11];
  _OWORD              pMapAttrvar[22];

  smem_init ();
  *((_QWORD *)&pMapAttrvar[1] + 1) = 0x300000004LL;
  *(_QWORD *)&pMapAttrvar[2]       = 5;
  smem_base_addr                   = smem_info.smem_base_addr;
  smem_phys_base_addr              = smem_info.smem_phys_base_addr;
  smem_size                        = smem_info.smem_size;
  *((_QWORD *)&pMapAttrvar[0] + 1) = &smem_info.smem_phys_base_addr[smem_info.smem_size - 4096];
  *(_QWORD *)&pMapAttrvar[1]       = *((_QWORD *)&pMapAttrvar[0] + 1);
  *(_QWORD *)&pMapAttrvar[0]       = 4096;
  if (VMMap (AC_VM_HYP, (const VMMapAttr_t *)pMapAttrvar)) {
    hyp_log (4u, "Hypervisor could not map TOC, smem_size=%d.", smem_size);
    return;
  }

  if (!*(_DWORD *)&smem_base_addr[smem_size - 4088]) {
    goto LABEL_39;
  }

  value   = 0;
  value2  = (int64)&smem_base_addr[smem_size - 4064];
  value14 = value2;
  value15 = (int64)&smem_base_addr[smem_size - 4096];
  do {
    value3 = value2 + 48LL * value;
    value4 = value;
    value5 = *(uint16 *)(value3 + 12);
    value6 = *(uint16 *)(value3 + 14);
    secure_memset (ptr, 0, 0x2Cu);
    value7 = *(_DWORD *)(value3 + 4);
    ptr2   = (uint32 *)(value3 + 4);
    if (value7) {
      value8 = *(_DWORD *)(value2 + 48 * value4 + 8) & 3;
      if ((((uint32)value6 & (uint32)value5) == 0xFFFF) || ((_DWORD)value5 == 65534) && ((_DWORD)value6 == 65534)) {
        value9 = 0;
        do {
          do {
            value10 = value9;
            value9  = 8;
          } while (value10 == 7);

          value9       = value10 + 1;
          ptr[value10] = value8;
        } while (value10 != 10);
      } else if (((uint32)value5 <= 0xA) && ((uint32)value6 <= 0xA)) {
        if ((ptr[value5] = value8, ptr[value6] = value8, ((_DWORD)value5 == 1)) && ((_DWORD)value6 == 8) || ((_DWORD)value5 == 8) && ((_DWORD)value6 == 1)) {
          ptr[7] = value8;
        }
      }

      dump_allow_mask = smem_ac_ssr_smem_dump_allow_ssr_smem_dump_allow;
      if (smem_ac_ssr_smem_dump_allow_ssr_smem_dump_allow == -1) {
        smc             = hyp_make_smc (0x2000604u, 0x80000000, 0x7FFFFFFFu, 1u, 0, pMapAttrvar);
        dump_allow_mask = pMapAttrvar[0] & 5;
        if (smc) {
          dump_allow_mask = 0;
        }

        smem_ac_ssr_smem_dump_allow_ssr_smem_dump_allow = dump_allow_mask;
      }

      if ((dump_allow_mask >= 1) && !ptr[0]) {
        ptr[0] = 1;
      }
    }

    b      = *(uint32 *)(value2 + 48 * value4);
    uSize2 = *ptr2;
    memset (pMapAttrvar, 0, sizeof (pMapAttrvar));
    host = 0;
    memset (&pMappings, 0, sizeof (pMappings));
    num_dests     = 0;
    ptr3          = ptr;
    pSourceVmList = AC_VM_HLOS;
    do {
      if (*ptr3 && smem_ac_host_to_vm_get ((smem_host_type)host)) {
        value11 = *ptr3 & 1;
        value12 = 4 * value11;
        if ((*ptr3 & 2) != 0) {
          value12 |= 2u;
LABEL_33:
          src_list                            = smem_ac_host_to_vm_get ((smem_host_type)host);
          value13                             = num_dests++;
          acVirtualMachineId                  = (ACVirtualMachineId *)&pMapAttrvar[2 * value13];
          *acVirtualMachineId                 = src_list;
          *((_DWORD *)acVirtualMachineId + 1) = value12;
          *((_DWORD *)acVirtualMachineId + 2) = 3;
          *((_DWORD *)acVirtualMachineId + 3) = 5;
          goto LABEL_34;
        }

        if (value11) {
          goto LABEL_33;
        }
      }

LABEL_34:
      ++host;
      ++ptr3;
    } while (host != 11);

    if (num_dests) {
      pMappings.uInputAddr  = smem_ac_add64 ((uint64)smem_phys_base_addr, b);
      pMappings.uOutputAddr = smem_ac_add64 ((uint64)smem_phys_base_addr, b);
      pMappings.uSize       = uSize2;
      vm_map_attr           = ACMapMemoryRangeExt ((ACDestinationVmAndMemAttrType *)pMapAttrvar, num_dests, &pSourceVmList, 1u, &pMappings, 1u);
      if (vm_map_attr) {
        hyp_log (4u, "HYP Permissions assign failed with err=%d", vm_map_attr);
      }
    }

    value2 = value14;
    value  = value4 + 1;
  } while ((uint32)(value4 + 1) < *(_DWORD *)(value15 + 8));

LABEL_39:
  smem_init_partitions_completed = 1;
}

// Original: 0x8572e79c
uint64
smem_ac_add64 (
  uint64  a,
  uint64  b
  )
{
  if (~b < a) {
    hyp_log (4u, "Integer overflow while doing addition(0x%08X%08X, 0x%08X%08X).", HIDWORD (a), a, HIDWORD (b), b);
  }

  return b + a;
}
