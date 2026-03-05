#ifndef _NOLIBC_PTHREAD_H
#define _NOLIBC_PTHREAD_H

/*
 * pthreadtypes-arch.h
 */
#if defined(__LP64__) || defined(_LP64)
#define __SIZEOF_PTHREAD_MUTEX_T 40
#define __SIZEOF_PTHREAD_RWLOCK_T 56
#else
#define __SIZEOF_PTHREAD_MUTEX_T 24
#define __SIZEOF_PTHREAD_RWLOCK_T 32
#endif

#define __SIZEOF_PTHREAD_COND_T 48
#define __LOCK_ALIGNMENT

struct __pthread_internal_list;
struct __pthread_internal_slist;

typedef struct __pthread_internal_list {
  struct __pthread_internal_list *__prev;
  struct __pthread_internal_list *__next;
} __pthread_list_t;

typedef struct __pthread_internal_slist {
  struct __pthread_internal_slist *__next;
} __pthread_slist_t;

/*
struct __pthread_mutex_s {
  int __lock;
  unsigned int __count;
  int __owner;
#if defined(__LP64__) || defined(_LP64)
  unsigned int __nusers;
#endif
  // KIND must stay at this position in the structure to maintain
  // binary compatibility with static initializers.
  int __kind;
#if defined(__LP64__) || defined(_LP64)
  short __spins;
  short __elision;
  __pthread_list_t __list;
#define __PTHREAD_MUTEX_HAVE_PREV 1
#else
  unsigned int __nusers;
  union {
    struct {
      short __espins;
      short __eelision;
#define __spins __elision_data.__espins
#define __elision __elision_data.__eelision
    } __elision_data;
    __pthread_slist_t __list;
  };
#define __PTHREAD_MUTEX_HAVE_PREV 0
#endif
};
*/
// We cannot handle structures with a different number of fields, so for now,
// use a stub instead.
struct __pthread_mutex_s {
#if defined(__LP64__) || defined(_LP64)
  char dummy[40];
#else
  char dummy[24];
#endif
};

typedef union {
  struct __pthread_mutex_s __data;
  char __size[__SIZEOF_PTHREAD_MUTEX_T];
  long int __align;
} pthread_mutex_t;

/*
 * bits/atomic_wide_counter.h
 */
typedef union {
  unsigned long long int __value64;
  struct {
    unsigned int __low;
    unsigned int __high;
  } __value32;
} __atomic_wide_counter;

/*
 * bits/thread-shared-types.h
 */
struct __pthread_cond_s {
  __atomic_wide_counter __wseq;
  __atomic_wide_counter __g1_start;
  unsigned int __g_refs[2] __LOCK_ALIGNMENT;
  unsigned int __g_size[2];
  unsigned int __g1_orig_size;
  unsigned int __wrefs;
  unsigned int __g_signals[2];
};

/*
 * bits/pthreadtypes.h
 */
typedef union {
  struct __pthread_cond_s __data;
  char __size[__SIZEOF_PTHREAD_COND_T];
  long long int __align;
} pthread_cond_t;

/*
 * bits/struct_rwlock.h
 */
/* we cannot handle structs with different fields yet, so we'll use a stub
struct __pthread_rwlock_arch_t {
  unsigned int __readers;
  unsigned int __writers;
  unsigned int __wrphase_futex;
  unsigned int __writers_futex;
  unsigned int __pad3;
  unsigned int __pad4;
#ifdef __X86_64__
  int __cur_writer;
  int __shared;
  signed char __rwelision;
#ifdef __ILP32__
  unsigned char __pad1[3];
#define __PTHREAD_RWLOCK_ELISION_EXTRA                                         \
  0, {                                                                         \
    0, 0, 0                                                                    \
  }
#else
  unsigned char __pad1[7];
#define __PTHREAD_RWLOCK_ELISION_EXTRA                                         \
  0, {                                                                         \
    0, 0, 0, 0, 0, 0, 0                                                        \
  }
#endif
  unsigned long int __pad2;
  // FLAGS must stay at this position in the structure to maintain
  // binary compatibility.
  unsigned int __flags;
#else
  // FLAGS must stay at this position in the structure to maintain
  // binary compatibility.
  unsigned char __flags;
  unsigned char __shared;
  signed char __rwelision;
  unsigned char __pad2;
  int __cur_writer;
#endif
};
*/

struct __pthread_rwlock_arch_t {
#if defined(__LP64__) || defined(_LP64)
  char dummy[56];
#else
  char dummy[32];
#endif
};

typedef union {
  struct __pthread_rwlock_arch_t __data;
  char __size[__SIZEOF_PTHREAD_RWLOCK_T];
  long int __align;
} pthread_rwlock_t;

#endif
