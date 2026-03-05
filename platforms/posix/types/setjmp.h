#ifndef _NOLIBC_SETJMP_H
#define _NOLIBC_SETJMP_H

#include "signal.h"

#if defined(__LP64__) || defined(_LP64)
typedef long int __jmp_buf[8];
#else
typedef int __jmp_buf[6];
#endif

typedef struct __jmp_buf_tag {
  __jmp_buf __jmpbuf;
  int __mask_was_saved;
  __sigset_t __saved_mask;
} __jmp_buf_tag;

typedef __jmp_buf_tag jmp_buf[1];

#endif