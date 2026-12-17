/** @file
  PrintLib ASCII formatting for BootShim (AsciiSPrint, AsciiVSPrint).

  Supports the PrintLib syntax BootShim uses: %[-][0][width][l|L] with
  a (ASCII string), s/S (UCS-2 string), c, d/i, u, x/X, p, r (EFI_STATUS)
  and %%. Without l/L, integers are 32-bit, as in MdePkg PrintLib.

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#include <Uefi.h>
#include <Library/PrintLib.h>

typedef struct {
  CHAR8  *Buffer;
  UINTN  Size;            // including the terminator
  UINTN  Length;
} PRINT_OUTPUT;

typedef struct {
  RETURN_STATUS  Status;
  CONST CHAR8    *Name;
} STATUS_NAME;

STATIC CONST STATUS_NAME  mStatusNames[] = {
  { RETURN_SUCCESS,              "Success"              },
  { RETURN_LOAD_ERROR,           "Load Error"           },
  { RETURN_INVALID_PARAMETER,    "Invalid Parameter"    },
  { RETURN_UNSUPPORTED,          "Unsupported"          },
  { RETURN_BAD_BUFFER_SIZE,      "Bad Buffer Size"      },
  { RETURN_BUFFER_TOO_SMALL,     "Buffer Too Small"     },
  { RETURN_NOT_READY,            "Not Ready"            },
  { RETURN_DEVICE_ERROR,         "Device Error"         },
  { RETURN_WRITE_PROTECTED,      "Write Protected"      },
  { RETURN_OUT_OF_RESOURCES,     "Out of Resources"     },
  { RETURN_VOLUME_CORRUPTED,     "Volume Corrupt"       },
  { RETURN_VOLUME_FULL,          "Volume Full"          },
  { RETURN_NO_MEDIA,             "No Media"             },
  { RETURN_MEDIA_CHANGED,        "Media changed"        },
  { RETURN_NOT_FOUND,            "Not Found"            },
  { RETURN_ACCESS_DENIED,        "Access Denied"        },
  { RETURN_NO_RESPONSE,          "No Response"          },
  { RETURN_NO_MAPPING,           "No mapping"           },
  { RETURN_TIMEOUT,              "Time out"             },
  { RETURN_NOT_STARTED,          "Not started"          },
  { RETURN_ALREADY_STARTED,      "Already started"      },
  { RETURN_ABORTED,              "Aborted"              },
  { RETURN_ICMP_ERROR,           "ICMP Error"           },
  { RETURN_TFTP_ERROR,           "TFTP Error"           },
  { RETURN_PROTOCOL_ERROR,       "Protocol Error"       },
  { RETURN_INCOMPATIBLE_VERSION, "Incompatible Version" },
  { RETURN_SECURITY_VIOLATION,   "Security Violation"   },
  { RETURN_CRC_ERROR,            "CRC Error"            },
  { RETURN_END_OF_MEDIA,         "End of Media"         },
  { RETURN_END_OF_FILE,          "End of File"          },
  { RETURN_INVALID_LANGUAGE,     "Invalid Language"     },
  { RETURN_COMPROMISED_DATA,     "Compromised Data"     },
};

STATIC
VOID
PutChar (
  IN OUT PRINT_OUTPUT  *Output,
  IN CHAR8             Character
  )
{
  if (Output->Length + 1 < Output->Size) {
    Output->Buffer[Output->Length++] = Character;
  }
}

STATIC
VOID
PutPadded (
  IN OUT PRINT_OUTPUT  *Output,
  IN CONST CHAR8       *Text,
  IN UINTN             TextLength,
  IN UINTN             Width,
  IN BOOLEAN           LeftAlign,
  IN CHAR8             Pad
  )
{
  UINTN  Index;

  if (!LeftAlign) {
    for (Index = TextLength; Index < Width; Index++) {
      PutChar (Output, Pad);
    }
  }

  for (Index = 0; Index < TextLength; Index++) {
    PutChar (Output, Text[Index]);
  }

  if (LeftAlign) {
    for (Index = TextLength; Index < Width; Index++) {
      PutChar (Output, ' ');
    }
  }
}

/**
  Format Value in Base into the end of Digits; return the first character.
**/
STATIC
CHAR8 *
FormatNumber (
  OUT CHAR8    *DigitsEnd,
  IN  UINT64   Value,
  IN  UINTN    Base,
  IN  BOOLEAN  UpperCase
  )
{
  CONST CHAR8  *Alphabet;
  CHAR8        *Text;

  Alphabet = UpperCase ? "0123456789ABCDEF" : "0123456789abcdef";
  Text     = DigitsEnd;
  do {
    *--Text = Alphabet[Value % Base];
    Value  /= Base;
  } while (Value != 0);

  return Text;
}

UINTN
EFIAPI
AsciiVSPrint (
  OUT CHAR8        *StartOfBuffer,
  IN  UINTN        BufferSize,
  IN  CONST CHAR8  *FormatString,
  IN  VA_LIST      Marker
  )
{
  PRINT_OUTPUT   Output;
  CHAR8          Digits[24];
  CHAR8          *Text;
  CONST CHAR8    *Ascii;
  CONST CHAR16   *Unicode;
  CHAR8          Character;
  UINTN          Width;
  UINTN          Length;
  UINTN          Index;
  BOOLEAN        LeftAlign;
  BOOLEAN        Long;
  BOOLEAN        Negative;
  CHAR8          Pad;
  UINT64         Value;
  INT64          Signed;
  RETURN_STATUS  Status;

  if ((StartOfBuffer == NULL) || (BufferSize == 0) || (FormatString == NULL)) {
    return 0;
  }

  Output.Buffer = StartOfBuffer;
  Output.Size   = BufferSize;
  Output.Length = 0;

  for ( ; *FormatString != '\0'; FormatString++) {
    if (*FormatString != '%') {
      PutChar (&Output, *FormatString);
      continue;
    }

    FormatString++;
    LeftAlign = FALSE;
    Pad       = ' ';
    Width     = 0;
    Long      = FALSE;

    for ( ; ; FormatString++) {
      if (*FormatString == '-') {
        LeftAlign = TRUE;
      } else if (*FormatString == '0') {
        Pad = '0';
      } else if ((*FormatString == ',') || (*FormatString == ' ') || (*FormatString == '+')) {
        // Not used by BootShim: accepted and ignored.
      } else {
        break;
      }
    }

    if (*FormatString == '*') {
      Width = VA_ARG (Marker, UINTN);
      FormatString++;
    } else {
      while ((*FormatString >= '0') && (*FormatString <= '9')) {
        Width = Width * 10 + (UINTN)(*FormatString - '0');
        FormatString++;
      }
    }

    while ((*FormatString == 'l') || (*FormatString == 'L')) {
      Long = TRUE;
      FormatString++;
    }

    Digits[sizeof (Digits) - 1] = '\0';
    switch (*FormatString) {
      case 'a':
        Ascii = VA_ARG (Marker, CONST CHAR8 *);
        if (Ascii == NULL) {
          Ascii = "<null string>";
        }

        for (Length = 0; Ascii[Length] != '\0'; Length++) {
        }

        PutPadded (&Output, Ascii, Length, Width, LeftAlign, ' ');
        break;

      case 's':
      case 'S':
        Unicode = VA_ARG (Marker, CONST CHAR16 *);
        if (Unicode == NULL) {
          Unicode = L"<null string>";
        }

        for (Length = 0; Unicode[Length] != L'\0'; Length++) {
        }

        if (!LeftAlign) {
          for (Index = Length; Index < Width; Index++) {
            PutChar (&Output, ' ');
          }
        }

        for (Index = 0; Index < Length; Index++) {
          PutChar (&Output, (Unicode[Index] < 0x80) ? (CHAR8)Unicode[Index] : '?');
        }

        if (LeftAlign) {
          for (Index = Length; Index < Width; Index++) {
            PutChar (&Output, ' ');
          }
        }

        break;

      case 'c':
        Character = (CHAR8)VA_ARG (Marker, UINTN);
        PutPadded (&Output, &Character, 1, Width, LeftAlign, ' ');
        break;

      case 'd':
      case 'i':
        Signed   = Long ? VA_ARG (Marker, INT64) : (INT64)VA_ARG (Marker, INT32);
        Negative = (Signed < 0);
        Value    = Negative ? (UINT64)0 - (UINT64)Signed : (UINT64)Signed;
        Text     = FormatNumber (&Digits[sizeof (Digits) - 1], Value, 10, FALSE);
        if (Negative) {
          if (Pad == '0') {
            PutChar (&Output, '-');
            Width = (Width != 0) ? Width - 1 : 0;
          } else {
            *--Text = '-';
          }
        }

        PutPadded (&Output, Text, (UINTN)(&Digits[sizeof (Digits) - 1] - Text), Width, LeftAlign, Pad);
        break;

      case 'u':
      case 'x':
      case 'X':
      case 'p':
        if (*FormatString == 'p') {
          Value = (UINT64)(UINTN)VA_ARG (Marker, VOID *);
        } else {
          Value = Long ? VA_ARG (Marker, UINT64) : (UINT64)VA_ARG (Marker, UINT32);
        }

        Text = FormatNumber (
                 &Digits[sizeof (Digits) - 1],
                 Value,
                 (*FormatString == 'u') ? 10 : 16,
                 (BOOLEAN)(*FormatString == 'X')
                 );
        PutPadded (&Output, Text, (UINTN)(&Digits[sizeof (Digits) - 1] - Text), Width, LeftAlign, Pad);
        break;

      case 'r':
        Status = VA_ARG (Marker, RETURN_STATUS);
        Ascii  = NULL;
        for (Index = 0; Index < ARRAY_SIZE (mStatusNames); Index++) {
          if (mStatusNames[Index].Status == Status) {
            Ascii = mStatusNames[Index].Name;
            break;
          }
        }

        if (Ascii != NULL) {
          for (Length = 0; Ascii[Length] != '\0'; Length++) {
          }

          PutPadded (&Output, Ascii, Length, Width, LeftAlign, ' ');
        } else {
          Text = FormatNumber (&Digits[sizeof (Digits) - 1], Status, 16, TRUE);
          PutPadded (&Output, Text, (UINTN)(&Digits[sizeof (Digits) - 1] - Text), Width, LeftAlign, ' ');
        }

        break;

      case '%':
        PutChar (&Output, '%');
        break;

      case '\0':
        FormatString--;
        break;

      default:
        PutChar (&Output, '%');
        PutChar (&Output, *FormatString);
        break;
    }
  }

  Output.Buffer[Output.Length] = '\0';
  return Output.Length;
}

UINTN
EFIAPI
AsciiSPrint (
  OUT CHAR8        *StartOfBuffer,
  IN  UINTN        BufferSize,
  IN  CONST CHAR8  *FormatString,
  ...
  )
{
  VA_LIST  Marker;
  UINTN    Length;

  VA_START (Marker, FormatString);
  Length = AsciiVSPrint (StartOfBuffer, BufferSize, FormatString, Marker);
  VA_END (Marker);
  return Length;
}
