/** @file

  Append-only, CRC protected log stored in the PStore region.

  Layout of the PStore region:
    [PSTORE_LOG_HEADER copy 0][copy 1][copy 2], PSTORE_LOG_HEADER_STRIDE apart
    [padding up to PSTORE_LOG_DATA_OFFSET]
    [data copy 0][data copy 1][data copy 2], DataCapacity bytes each

  The log is a ring of DataCapacity logical bytes. Each logical byte is stored
  once in every data copy, and the header is stored once in every header copy.
  A reader takes a bitwise majority vote across the copies, so a bit flipped in
  one copy is repaired. CRCs then validate the voted header and each record.

  The logical data holds a sequence of records:
    [PSTORE_LOG_RECORD_HEADER][Length bytes of payload]

  A record whose Flags has PSTORE_RECORD_FLAG_WRAP set (or fewer bytes than a
  record header left at the end of the data area) means the writer continued
  at offset 0. When the wrapped flag is set, the oldest data starts at
  WriteOffset; otherwise it starts at 0. Readers stop at WriteOffset (wrapped)
  or at the end of valid data (not wrapped), and stop at any record whose CRC
  does not match.

  Copyright (c) 2024, DuoWoA authors

  SPDX-License-Identifier: MIT

**/

#ifndef ANDROMEDA_PSTORE_LOG_H_
#define ANDROMEDA_PSTORE_LOG_H_

#include <Base.h>
#include <Library/CacheMaintenanceLib.h>
#include <Library/PlatformHwioLib.h>

#define PSTORE_LOG_MAGIC          SIGNATURE_32('A', 'L', 'O', 'G')
#define PSTORE_LOG_VERSION        1
#define PSTORE_LOG_FLAG_WRAPPED   BIT0
#define PSTORE_RECORD_FLAG_WRAP   BIT0
#define PSTORE_RECORD_MAX_PAYLOAD 0x100
#define PSTORE_LOG_COPIES         3
#define PSTORE_LOG_HEADER_STRIDE  0x40
#define PSTORE_LOG_DATA_OFFSET    0x1000

typedef struct {
  UINT32 Magic;
  UINT32 Version;
  UINT64 DataCapacity;
  UINT64 WriteOffset;
  UINT32 NextSequence;
  UINT32 Flags;
  UINT32 Reserved;
  UINT32 HeaderCrc;
} PSTORE_LOG_HEADER;

typedef struct {
  UINT16 Length;
  UINT16 Flags;
  UINT32 Sequence;
  UINT32 Crc;
} PSTORE_LOG_RECORD_HEADER;

static inline UINT32
PStoreLogCrc32 (IN UINT32 Crc, IN CONST UINT8 *Data, IN UINTN Size)
{
  Crc = ~Crc;
  while (Size-- != 0) {
    Crc ^= *Data++;
    for (UINTN Bit = 0; Bit < 8; Bit++) {
      Crc = (Crc & 1) ? (Crc >> 1) ^ 0xEDB88320U : (Crc >> 1);
    }
  }

  return ~Crc;
}

static inline UINT64
PStoreLogDataCapacity (IN UINT64 RegionLength)
{
  return ((RegionLength - PSTORE_LOG_DATA_OFFSET) / PSTORE_LOG_COPIES) & ~(UINT64)0xF;
}

static inline UINT8
PStoreLogMajority (IN UINT8 A, IN UINT8 B, IN UINT8 C)
{
  return (A & B) | (A & C) | (B & C);
}

static inline VOID
PStoreLogCopyBytes (OUT UINT8 *Dst, IN CONST UINT8 *Src, IN UINTN Size)
{
  for (UINTN i = 0; i < Size; i++) {
    Dst[i] = Src[i];
  }
}

static inline VOID
PStoreLogCommitHeader (IN UINT8 *Base, IN PSTORE_LOG_HEADER *Header)
{
  Header->HeaderCrc = PStoreLogCrc32 (0, (CONST UINT8 *)Header, OFFSET_OF (PSTORE_LOG_HEADER, HeaderCrc));

  for (UINTN Copy = 0; Copy < PSTORE_LOG_COPIES; Copy++) {
    UINT8 *Dst = Base + Copy * PSTORE_LOG_HEADER_STRIDE;
    PStoreLogCopyBytes (Dst, (CONST UINT8 *)Header, sizeof (PSTORE_LOG_HEADER));
    WriteBackInvalidateDataCacheRange (Dst, sizeof (PSTORE_LOG_HEADER));
  }
}

static inline BOOLEAN
PStoreLogHeaderIsValid (IN CONST PSTORE_LOG_HEADER *Header, IN UINT64 Capacity)
{
  return (Header->Magic == PSTORE_LOG_MAGIC) &&
         (Header->Version == PSTORE_LOG_VERSION) &&
         (Header->DataCapacity == Capacity) &&
         (Header->WriteOffset < Capacity) &&
         (Header->HeaderCrc == PStoreLogCrc32 (0, (CONST UINT8 *)Header, OFFSET_OF (PSTORE_LOG_HEADER, HeaderCrc)));
}

static inline VOID
PStoreLogReset (IN ARM_MEMORY_REGION_DESCRIPTOR_EX *Region, OUT PSTORE_LOG_HEADER *Header)
{
  Header->Magic        = PSTORE_LOG_MAGIC;
  Header->Version      = PSTORE_LOG_VERSION;
  Header->DataCapacity = PStoreLogDataCapacity (Region->Length);
  Header->WriteOffset  = 0;
  Header->NextSequence = 1;
  Header->Flags        = 0;
  Header->Reserved     = 0;
  PStoreLogCommitHeader ((UINT8 *)(UINTN)Region->Address, Header);
}

/**
  Loads the log header into Header. The header copies are majority voted, and
  the voted header is used when it is valid. Otherwise the first valid copy is
  used. When no copy is valid, the log is reset. Existing log contents are kept
  otherwise.
**/
static inline VOID
PStoreLogAttach (IN ARM_MEMORY_REGION_DESCRIPTOR_EX *Region, OUT PSTORE_LOG_HEADER *Header)
{
  UINT8 *Base     = (UINT8 *)(UINTN)Region->Address;
  UINT64 Capacity = PStoreLogDataCapacity (Region->Length);
  UINT8 *Voted    = (UINT8 *)Header;

  for (UINTN i = 0; i < sizeof (PSTORE_LOG_HEADER); i++) {
    Voted[i] = PStoreLogMajority (
                 Base[i],
                 Base[PSTORE_LOG_HEADER_STRIDE + i],
                 Base[2 * PSTORE_LOG_HEADER_STRIDE + i]
                 );
  }

  if (PStoreLogHeaderIsValid (Header, Capacity)) {
    PStoreLogCommitHeader (Base, Header);
    return;
  }

  for (UINTN Copy = 0; Copy < PSTORE_LOG_COPIES; Copy++) {
    PStoreLogCopyBytes (Voted, Base + Copy * PSTORE_LOG_HEADER_STRIDE, sizeof (PSTORE_LOG_HEADER));
    if (PStoreLogHeaderIsValid (Header, Capacity)) {
      PStoreLogCommitHeader (Base, Header);
      return;
    }
  }

  PStoreLogReset (Region, Header);
}

static inline VOID
PStoreLogWriteBytes (IN UINT8 *Base, IN UINT64 Capacity, IN UINT64 Offset, IN CONST UINT8 *Src, IN UINTN Size)
{
  for (UINTN Copy = 0; Copy < PSTORE_LOG_COPIES; Copy++) {
    UINT8 *Dst = Base + PSTORE_LOG_DATA_OFFSET + Copy * Capacity + Offset;
    PStoreLogCopyBytes (Dst, Src, Size);
    WriteBackInvalidateDataCacheRange (Dst, Size);
  }
}

static inline VOID
PStoreLogWriteRecord (
  IN UINT8  *Base,
  IN UINT64 Capacity,
  IN UINT64 Offset,
  IN UINT32 Sequence,
  IN UINT16 Flags,
  IN CONST UINT8 *Payload,
  IN UINT16 Length
  )
{
  UINT8                    Buffer[sizeof (PSTORE_LOG_RECORD_HEADER) + PSTORE_RECORD_MAX_PAYLOAD];
  PSTORE_LOG_RECORD_HEADER *Record = (PSTORE_LOG_RECORD_HEADER *)Buffer;
  UINT8                    *Data   = Buffer + sizeof (PSTORE_LOG_RECORD_HEADER);

  PStoreLogCopyBytes (Data, Payload, Length);

  Record->Length   = Length;
  Record->Flags    = Flags;
  Record->Sequence = Sequence;
  Record->Crc      = PStoreLogCrc32 (0, (CONST UINT8 *)Record, OFFSET_OF (PSTORE_LOG_RECORD_HEADER, Crc));
  Record->Crc      = PStoreLogCrc32 (Record->Crc, Data, Length);

  PStoreLogWriteBytes (Base, Capacity, Offset, Buffer, sizeof (PSTORE_LOG_RECORD_HEADER) + Length);
}

/**
  Appends NumberOfBytes to the log, split into records of at most
  PSTORE_RECORD_MAX_PAYLOAD bytes each.
**/
static inline VOID
PStoreLogAppend (IN ARM_MEMORY_REGION_DESCRIPTOR_EX *Region, IN CONST UINT8 *Buffer, IN UINTN NumberOfBytes)
{
  PSTORE_LOG_HEADER Header;
  UINT8             *Base     = (UINT8 *)(UINTN)Region->Address;
  UINT64            Capacity  = PStoreLogDataCapacity (Region->Length);

  PStoreLogAttach (Region, &Header);

  while (NumberOfBytes > 0) {
    UINT16 Chunk      = (UINT16)MIN (NumberOfBytes, (UINTN)PSTORE_RECORD_MAX_PAYLOAD);
    UINT64 RecordSize = sizeof (PSTORE_LOG_RECORD_HEADER) + Chunk;

    if (Header.WriteOffset + RecordSize > Capacity) {
      if (Capacity - Header.WriteOffset >= sizeof (PSTORE_LOG_RECORD_HEADER)) {
        PStoreLogWriteRecord (Base, Capacity, Header.WriteOffset, Header.NextSequence++, PSTORE_RECORD_FLAG_WRAP, NULL, 0);
      }

      Header.WriteOffset = 0;
      Header.Flags      |= PSTORE_LOG_FLAG_WRAPPED;
      PStoreLogCommitHeader (Base, &Header);
    }

    PStoreLogWriteRecord (Base, Capacity, Header.WriteOffset, Header.NextSequence, 0, Buffer, Chunk);

    Header.WriteOffset += RecordSize;
    Header.NextSequence++;
    PStoreLogCommitHeader (Base, &Header);

    Buffer        += Chunk;
    NumberOfBytes -= Chunk;
  }
}

#endif
