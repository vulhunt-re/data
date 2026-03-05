#ifndef _NOLIBC_OBSTACK_H
#define _NOLIBC_OBSTACK_H

#include "std.h"

#define PTR_INT_TYPE ptrdiff_t

struct _obstack_chunk;

struct _obstack_chunk /* Lives at front of each chunk. */
{
  char *limit;                 /* 1 past end of this chunk */
  struct _obstack_chunk *prev; /* address of prior chunk or NULL */
  char contents[4];            /* objects begin here */
};

struct obstack /* control current object in current chunk */
{
  long chunk_size;              /* preferred size to allocate chunks in */
  struct _obstack_chunk *chunk; /* address of current struct obstack_chunk */
  char *object_base;            /* address of object we are building */
  char *next_free;              /* where to add next char to current object */
  char *chunk_limit;            /* address of char after current chunk */
  union {
    PTR_INT_TYPE tempint;
    void *tempptr;
  } temp;             /* Temporary for some macros.  */
  int alignment_mask; /* Mask of alignment for each object. */
  /* These prototypes vary based on 'use_extra_arg', and we use
     casts to the prototypeless function type in all assignments,
     but having prototypes here quiets -Wstrict-prototypes.  */
  struct _obstack_chunk *(*chunkfun)(void *, long);
  void (*freefun)(void *, struct _obstack_chunk *);
  void *extra_arg;            /* first arg for chunk alloc/dealloc funcs */
  unsigned use_extra_arg : 1; /* chunk alloc/dealloc funcs take extra arg */
  unsigned maybe_empty_object : 1; /* There is a possibility that the current
                                      chunk contains a zero-length object.  This
                                      prevents freeing the chunk if we allocate
                                      a bigger chunk to replace it. */
  unsigned alloc_failed : 1;       /* No longer used, as we now call the failed
                                      handler on error, but retained for binary
                                      compatibility.  */
};

#endif
