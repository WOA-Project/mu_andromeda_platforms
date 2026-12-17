/** @file
  BootShim boot menu with a read-only UFS file browser.
  SPDX-License-Identifier: MIT
**/
#include <PiPei.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/ShimBootMenuLib.h>
#include "MenuDisplay.h"
#include "Menu.h"
#include "UfsBrowser.h"
#include <Library/PrintLib.h>

STATIC CHAR16 mPath[32U * 256U + 257U];
STATIC VOID   *mSavedFramebuffer;
STATIC UINTN  mSavedFramebufferSize;

STATIC
EFI_STATUS
ShowMessage (
  IN CONST CHAR8  *Message
  )
{
  CONST CHAR8  *Back[1];
  UINTN        Selection;

  Back[0]   = "Back to boot menu";
  Selection = 0;
  return ShimMenuShow (Message, Back, 1, &Selection);
}

STATIC
EFI_STATUS
RunBootMenu (
  IN  BOOLEAN           AndroidAvailable,
  OUT SHIM_BOOT_TARGET  *Target
  )
{
  CONST CHAR8 *Entries[3];
  CHAR8 Title[256];
  UINTN Selection;
  UINTN PathChars;
  UINTN Index;
  UINTN Position;
  UINT8 Lun;
  UINT32 Partition;
  EFI_STATUS Status;

  Entries[0] = "Continue to Windows";
  Entries[1] = "Continue to Android";
  Entries[2] = "UFS Browser";

  *Target   = ShimBootTargetUefi;
  Selection = 0;
  while (TRUE) {
    Status = ShimMenuShow ("Boot menu", Entries, 3, &Selection);
    if (EFI_ERROR (Status)) {
      return Status;
    }

    switch (Selection)
    {
      // Windows: UEFI
      case 0:
        *Target = ShimBootTargetUefi;
        return EFI_SUCCESS;

      // Android: the kernel appended to FD.SHIM (dual boot)
      case 1:
        if (AndroidAvailable) {
          *Target = ShimBootTargetAndroid;
          return EFI_SUCCESS;
        }

        Status = ShowMessage ("No Android kernel is appended to this firmware");
        if (EFI_ERROR (Status)) {
          return Status;
        }

        break;

      // UFS Browser
      case 2:
        PathChars = sizeof (mPath) / sizeof (mPath[0]);
        Status = ShimUfsBrowse (&Lun, &Partition, &PathChars, mPath);
        if (Status == EFI_ABORTED) {
          break;
        }

        if (EFI_ERROR (Status)) {
          DEBUG ((DEBUG_ERROR, "BootMenu: UFS browser failed: %r\n", Status));
          AsciiSPrint (Title, sizeof (Title), "UFS browser failed: %r", Status);
          Status = ShowMessage (Title);
          if (EFI_ERROR (Status)) {
            return Status;
          }

          break;
        }

        DEBUG ((DEBUG_INFO, "BootMenu: selected LUN %u partition %u: %s\n", Lun, Partition, mPath));
        AsciiSPrint (Title, sizeof (Title), "Selected (not executed): ");
        Position = AsciiStrLen (Title);
        for (Index = 0; (mPath[Index] != 0) && (Position + 1 < sizeof (Title)); Index++) {
          Title[Position++] = ((mPath[Index] >= 32) && (mPath[Index] <= 126)) ? (CHAR8)mPath[Index] : '?';
        }

        Title[Position] = 0;
        Status = ShowMessage (Title);
        if (EFI_ERROR (Status)) {
          return Status;
        }

        break;
    }
  }
}

EFI_STATUS
EFIAPI
ShimBootMenuShow (
  IN  BOOLEAN           AndroidAvailable,
  OUT SHIM_BOOT_TARGET  *Target
  )
{
  SHIM_MENU_SURFACE Surface;
  EFI_STATUS          Status;
  UINTN               Size;

  if (Target == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  *Target = ShimBootTargetUefi;

  Status = ShimMenuDisplayGetSurface (&Surface);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  if ((Surface.Pixels == NULL) || 
      (Surface.Height == 0) || 
      (Surface.Stride < Surface.Width) || 
      (Surface.Stride > MAX_UINTN / Surface.Height / sizeof (UINT32))) {
    return EFI_UNSUPPORTED;
  }

  Size = Surface.Stride * Surface.Height * sizeof (UINT32);
  if ((Size == 0) || 
      (Size > MAX_UINTN - EFI_PAGE_MASK) || 
      ((UINTN)Surface.Pixels > MAX_UINTN - Size)) {
    return EFI_UNSUPPORTED;
  }

  // Back up the framebuffer content from before the menu
  {
    if (mSavedFramebuffer == NULL) {
      mSavedFramebuffer = AllocatePages (EFI_SIZE_TO_PAGES (Size));
      if (mSavedFramebuffer == NULL) {
        DEBUG ((DEBUG_ERROR, "BootMenu: cannot preserve the menu framebuffer\n"));
        return EFI_OUT_OF_RESOURCES;
      }

      mSavedFramebufferSize = Size;
    } else if (Size > mSavedFramebufferSize) {
      DEBUG ((DEBUG_ERROR, "BootMenu: menu framebuffer grew beyond its saved buffer\n"));
      return EFI_BAD_BUFFER_SIZE;
    }

    CopyMem (mSavedFramebuffer, Surface.Pixels, Size);
  }

  // Run the Menu
  Status = RunBootMenu (AndroidAvailable, Target);

  // Restore the framebuffer content from before the menu
  CopyMem (Surface.Pixels, mSavedFramebuffer, Size);
  ShimMenuDisplayFlush (&Surface);

  return Status;
}
