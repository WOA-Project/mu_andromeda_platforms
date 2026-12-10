/** @file
  Shared definitions for the runtime boot configuration HOB.
**/

#ifndef ANDROMEDA_BOOT_CONFIG_H_
#define ANDROMEDA_BOOT_CONFIG_H_

#include <Uefi.h>

#define ANDROMEDA_BOOT_CONFIG_MAX_SIZE                  0xFFFF
#define ANDROMEDA_BOOT_CONFIG_UEFI_SECTION              "AndromedaUefi"
#define ANDROMEDA_BOOT_CONFIG_CONFIG_PARAMETERS_SECTION "ConfigParameters"
#define ANDROMEDA_BOOT_CONFIG_SECURE_BOOT_ENABLED_KEY  "SecureBootEnabled"

//
// Layout of the boot configuration HOB data. HOB lengths are rounded up to an
// 8-byte multiple by the HOB producer libraries, so GET_GUID_HOB_DATA_SIZE()
// may report up to 7 bytes of trailing padding. The exact configuration size
// is therefore recorded ahead of the configuration text.
//
typedef struct {
  UINT64  Size;
  // CHAR8 Data[Size]; configuration text follows the header.
} ANDROMEDA_BOOT_CONFIG_HOB_HEADER;

extern EFI_GUID  gAndromedaBootConfigHobGuid;

#endif
