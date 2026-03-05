/*
 * RISCV (32 and 64) specific definitions for NOLIBC
 * Copyright (C) 2017-2022 Willy Tarreau <w@1wt.eu>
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

#ifndef _NOLIBC_ARCH_RISCV_H
#define _NOLIBC_ARCH_RISCV_H

/* O_* macros for fcntl/open are architecture-specific */
#define O_RDONLY 0
#define O_WRONLY 1
#define O_RDWR 2
#define O_CREAT 0x100
#define O_EXCL 0x200
#define O_NOCTTY 0x400
#define O_TRUNC 0x1000
#define O_APPEND 0x2000
#define O_NONBLOCK 0x4000
#define O_DIRECTORY 0x200000

struct sys_stat_struct {
  unsigned long st_dev;  /* Device.  */
  unsigned long st_ino;  /* File serial number.  */
  unsigned int st_mode;  /* File mode.  */
  unsigned int st_nlink; /* Link count.  */
  unsigned int st_uid;   /* User ID of the file's owner.  */
  unsigned int st_gid;   /* Group ID of the file's group. */
  unsigned long st_rdev; /* Device number, if device.  */
  unsigned long __pad1;
  long st_size;   /* Size of file, in bytes.  */
  int st_blksize; /* Optimal block size for I/O.  */
  int __pad2;
  long st_blocks; /* Number 512-byte blocks allocated. */
  long st_atime;  /* Time of last access.  */
  unsigned long st_atime_nsec;
  long st_mtime; /* Time of last modification.  */
  unsigned long st_mtime_nsec;
  long st_ctime; /* Time of last status change.  */
  unsigned long st_ctime_nsec;
  unsigned int __unused4;
  unsigned int __unused5;
};

#endif // _NOLIBC_ARCH_RISCV_H
