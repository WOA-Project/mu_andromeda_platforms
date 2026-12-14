/** @file
  The C library subset QHYP uses (QhypImage/Src/QhypLibc.c).

  SPDX-License-Identifier: BSD-2-Clause-Patent
**/

#ifndef QHYP_LIBC_H_
#define QHYP_LIBC_H_

typedef __SIZE_TYPE__ size_t;

#ifndef offsetof
#define offsetof(Type, Member)  __builtin_offsetof (Type, Member)
#endif

void   *
memset (
  void    *s,
  int     c,
  size_t  n
  );

void   *
memcpy (
  void        *d,
  const void  *s,
  size_t      n
  );

int
memcmp (
  const void  *a,
  const void  *b,
  size_t      n
  );

int
strcmp (
  const char  *a,
  const char  *b
  );

int
strncmp (
  const char  *a,
  const char  *b,
  size_t      n
  );

size_t
strlen (
  const char  *s
  );

size_t
strlcpy (
  char        *d,
  const char  *s,
  size_t      n
  );

#define va_start(ap, last)  __builtin_va_start (ap, last)
#define va_end(ap)          __builtin_va_end (ap)
#define va_arg(ap, type)    __builtin_va_arg (ap, type)

#endif
