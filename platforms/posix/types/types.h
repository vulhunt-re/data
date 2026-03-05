/*
 * Special types used by various syscalls for NOLIBC
 * Copyright (C) 2017-2021 Willy Tarreau <w@1wt.eu>
 *
 * Permission is hereby granted, free of charge, to any person obtaining
 * a copy of this software and associated documentation files (the
 * "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to
 * permit persons to whom the Software is furnished to do so, subject to
 * the following conditions:
 *
 * The above copyright notice and this permission notice shall be
 * included in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
 * OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
 * HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
 * WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR
 * OTHER DEALINGS IN THE SOFTWARE.
 */

#ifndef _NOLIBC_TYPES_H
#define _NOLIBC_TYPES_H

#include "std.h"
// #include <linux/time.h>

typedef signed long time_t;
typedef signed long suseconds_t;

struct timeval {
  time_t tv_sec;       /* seconds */
  suseconds_t tv_usec; /* microseconds */
};

struct timex {
  int modes;           /* mode selector */
  long offset;         /* time offset (usec) */
  long freq;           /* frequency offset (scaled ppm) */
  long maxerror;       /* maximum error (usec) */
  long esterror;       /* estimated error (usec) */
  int status;          /* clock command/status */
  long constant;       /* pll time constant */
  long precision;      /* clock precision (usec) (read-only) */
  long tolerance;      /* clock frequency tolerance (ppm)
                          (read-only) */
  struct timeval time; /* current time (read-only) */
  long tick;           /* usecs between clock ticks */
};

struct timezone {
  int tz_minuteswest; /* minutes west of Greenwich */
  int tz_dsttime;     /* type of DST correction */
};

struct timespec {
  time_t tv_sec; /* seconds */
  long tv_nsec;  /* nanoseconds */
};

typedef unsigned long rlim_t;
typedef unsigned long long rlim64_t;

struct rlimit {
  rlim_t rlim_cur; /* Soft limit */
  rlim_t rlim_max; /* Hard limit (ceiling for rlim_cur) */
};

struct rlimit64 {
  rlim64_t rlim_cur; /* Soft limit */
  rlim64_t rlim_max; /* Hard limit (ceiling for rlim_cur) */
};

/* Only the generic macros and types may be defined here. The arch-specific
 * ones such as the O_RDONLY and related macros used by fcntl() and open(), or
 * the layout of sys_stat_struct must not be defined here.
 */

/* stat flags (WARNING, octal here) */
#define S_IFDIR 0040000
#define S_IFCHR 0020000
#define S_IFBLK 0060000
#define S_IFREG 0100000
#define S_IFIFO 0010000
#define S_IFLNK 0120000
#define S_IFSOCK 0140000
#define S_IFMT 0170000

#define S_ISDIR(mode) (((mode) & S_IFDIR) == S_IFDIR)
#define S_ISCHR(mode) (((mode) & S_IFCHR) == S_IFCHR)
#define S_ISBLK(mode) (((mode) & S_IFBLK) == S_IFBLK)
#define S_ISREG(mode) (((mode) & S_IFREG) == S_IFREG)
#define S_ISFIFO(mode) (((mode) & S_IFIFO) == S_IFIFO)
#define S_ISLNK(mode) (((mode) & S_IFLNK) == S_IFLNK)
#define S_ISSOCK(mode) (((mode) & S_IFSOCK) == S_IFSOCK)

/* dirent types */
#define DT_UNKNOWN 0x0
#define DT_FIFO 0x1
#define DT_CHR 0x2
#define DT_DIR 0x4
#define DT_BLK 0x6
#define DT_REG 0x8
#define DT_LNK 0xa
#define DT_SOCK 0xc

/* commonly an fd_set represents 256 FDs */
#ifndef FD_SETSIZE
#define FD_SETSIZE 256
#endif

/* PATH_MAX and MAXPATHLEN are often used and found with plenty of different
 * values.
 */
#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

#ifndef MAXPATHLEN
#define MAXPATHLEN (PATH_MAX)
#endif

/* Special FD used by all the *at functions */
#ifndef AT_FDCWD
#define AT_FDCWD (-100)
#endif

/* whence values for lseek() */
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

/* cmd for reboot() */
#define LINUX_REBOOT_MAGIC1 0xfee1dead
#define LINUX_REBOOT_MAGIC2 0x28121969
#define LINUX_REBOOT_CMD_HALT 0xcdef0123
#define LINUX_REBOOT_CMD_POWER_OFF 0x4321fedc
#define LINUX_REBOOT_CMD_RESTART 0x01234567
#define LINUX_REBOOT_CMD_SW_SUSPEND 0xd000fce2

/* Macros used on waitpid()'s return status */
#define WEXITSTATUS(status) (((status) & 0xff00) >> 8)
#define WIFEXITED(status) (((status) & 0x7f) == 0)

/* standard exit() codes */
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

/* for select() */
typedef struct {
  uint32_t fd32[(FD_SETSIZE + 31) / 32];
} fd_set;

#define FD_CLR(fd, set)                                                        \
  do {                                                                         \
    fd_set *__set = (set);                                                     \
    int __fd = (fd);                                                           \
    if (__fd >= 0) __set->fd32[__fd / 32] &= ~(1U << (__fd & 31));             \
  } while (0)

#define FD_SET(fd, set)                                                        \
  do {                                                                         \
    fd_set *__set = (set);                                                     \
    int __fd = (fd);                                                           \
    if (__fd >= 0) __set->fd32[__fd / 32] |= 1U << (__fd & 31);                \
  } while (0)

#define FD_ISSET(fd, set)                                                      \
  ({                                                                           \
    fd_set *__set = (set);                                                     \
    int __fd = (fd);                                                           \
    int __r = 0;                                                               \
    if (__fd >= 0) __r = !!(__set->fd32[__fd / 32] & 1U << (__fd & 31));       \
    __r;                                                                       \
  })

#define FD_ZERO(set)                                                           \
  do {                                                                         \
    fd_set *__set = (set);                                                     \
    int __idx;                                                                 \
    for (__idx = 0; __idx < (FD_SETSIZE + 31) / 32; __idx++)                   \
      __set->fd32[__idx] = 0;                                                  \
  } while (0)

/* for poll() */
struct pollfd {
  int fd;
  short int events;
  short int revents;
};

/* for getdents64() */
struct linux_dirent64 {
  char d_name[];
};

/* needed by wait4() */
struct rusage {
  struct timeval ru_utime;
  struct timeval ru_stime;
  long ru_maxrss;
  long ru_ixrss;
  long ru_idrss;
  long ru_isrss;
  long ru_minflt;
  long ru_majflt;
  long ru_nswap;
  long ru_inblock;
  long ru_oublock;
  long ru_msgsnd;
  long ru_msgrcv;
  long ru_nsignals;
  long ru_nvcsw;
  long ru_nivcsw;
};

/* The format of the struct as returned by the libc to the application, which
 * significantly differs from the format returned by the stat() syscall
 * flavours.
 */
struct stat {
  dev_t st_dev;         /* ID of device containing file */
  ino_t st_ino;         /* inode number */
  mode_t st_mode;       /* protection */
  nlink_t st_nlink;     /* number of hard links */
  uid_t st_uid;         /* user ID of owner */
  gid_t st_gid;         /* group ID of owner */
  dev_t st_rdev;        /* device ID (if special file) */
  off_t st_size;        /* total size, in bytes */
  blksize_t st_blksize; /* blocksize for file system I/O */
  blkcnt_t st_blocks;   /* number of 512B blocks allocated */
  time_t st_atime;      /* time of last access */
  time_t st_mtime;      /* time of last modification */
  time_t st_ctime;      /* time of last status change */
};

/* WARNING, it only deals with the 4096 first majors and 256 first minors */
#define makedev(major, minor)                                                  \
  ((dev_t)((((major) & 0xfff) << 8) | ((minor) & 0xff)))
#define major(dev) ((unsigned int)(((dev) >> 8) & 0xfff))
#define minor(dev) ((unsigned int)(((dev) & 0xff))

/* <sys/inotify.h> */
struct inotify_event {
  int wd;          /* Watch descriptor.  */
  uint32_t mask;   /* Watch mask.  */
  uint32_t cookie; /* Cookie to synchronize two events.  */
  uint32_t len;    /* Length (including NULs) of name.  */
  char name[];     /* Name.  */
};

/* <sys/uio.h> */
struct iovec {
  void *iov_base; /* Pointer to data.  */
  size_t iov_len; /* Length of data.  */
};

/* <limits.h> */
#define NAME_MAX 255

/* <net/if_ether.h> */
#define ETH_ALEN 6

/* <net/if.h> */
#define IF_NAMESIZE 16

/* <linux/if_infiniband.h> */
#define INFINIBAND_ALEN 20

/* <stddef.h> */
#define offsetof(type,ident) ((size_t)&(((type*)0)->ident))

#endif /* _NOLIBC_TYPES_H */
