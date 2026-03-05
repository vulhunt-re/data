/*
 * Syscall definitions for NOLIBC (those in man(2));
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

#ifndef _NOLIBC_SYS_H
#define _NOLIBC_SYS_H

#include <stdarg.h>
#include "std.h"

#include "arch.h"
#include "errno.h"
#include "types.h"

pid_t wait3(int *status, int options, struct rusage *rusage);
void *sys_brk(void *addr);
int brk(void *addr);
void *sbrk(intptr_t inc);
int sys_chdir(const char *path);
int chdir(const char *path);
int sys_chmod(const char *path, mode_t mode);
int chmod(const char *path, mode_t mode);
int sys_chown(const char *path, uid_t owner, gid_t group);
int chown(const char *path, uid_t owner, gid_t group);
int sys_chroot(const char *path);
int chroot(const char *path);
int sys_close(int fd);
int close(int fd);
int sys_dup(int fd);
int dup(int fd);
int sys_dup2(int old, int newv);
int dup2(int old, int newv);
int sys_dup3(int old, int newv, int flags);
int dup3(int old, int newv, int flags);
int sys_execve(const char *filename, char *const argv[], char *const envp[]);
int execve(const char *filename, char *const argv[], char *const envp[]);
void sys_exit(int status);
void exit(int status);
pid_t sys_fork(void);
pid_t fork(void);
int sys_fsync(int fd);
int fsync(int fd);
int sys_getdents64(int fd, struct linux_dirent64 *dirp, int count);
int getdents64(int fd, struct linux_dirent64 *dirp, int count);
pid_t sys_getpgid(pid_t pid);
pid_t getpgid(pid_t pid);
pid_t sys_getpgrp(void);
pid_t getpgrp(void);
pid_t sys_getpid(void);
pid_t getpid(void);
pid_t sys_gettid(void);
int sys_gettimeofday(struct timeval *tv, struct timezone *tz);
int gettimeofday(struct timeval *tv, struct timezone *tz);
int sys_ioctl(int fd, unsigned long req, void *value);
int ioctl(int fd, unsigned long req, void *value);
int sys_kill(pid_t pid, int signal);
int kill(pid_t pid, int signal);
int sys_link(const char *old, const char *newv);
int link(const char *old, const char *newv);
off_t sys_lseek(int fd, off_t offset, int whence);
off_t lseek(int fd, off_t offset, int whence);
int sys_mkdir(const char *path, mode_t mode);
int mkdir(const char *path, mode_t mode);
long sys_mknod(const char *path, mode_t mode, dev_t dev);
int mknod(const char *path, mode_t mode, dev_t dev);
int sys_mount(const char *src, const char *tgt, const char *fst,
              unsigned long flags, const void *data);
int mount(const char *src, const char *tgt, const char *fst,
          unsigned long flags, const void *data);
int open(const char *path, int flags, ...);
int sys_pivot_root(const char *newv, const char *old);
int pivot_root(const char *newv, const char *old);
int sys_poll(struct pollfd *fds, int nfds, int timeout);
int poll(struct pollfd *fds, int nfds, int timeout);
ssize_t sys_read(int fd, void *buf, size_t count);
ssize_t read(int fd, void *buf, size_t count);
ssize_t sys_reboot(int magic1, int magic2, int cmd, void *arg);
int reboot(int cmd);
int sys_sched_yield(void);
int sched_yield(void);
int sys_select(int nfds, fd_set *rfds, fd_set *wfds, fd_set *efds,
               struct timeval *timeout);
int select(int nfds, fd_set *rfds, fd_set *wfds, fd_set *efds,
           struct timeval *timeout);
int sys_setpgid(pid_t pid, pid_t pgid);
int setpgid(pid_t pid, pid_t pgid);
pid_t sys_setsid(void);
pid_t setsid(void);
int sys_stat(const char *path, struct stat *buf);
int stat(const char *path, struct stat *buf);
int sys_symlink(const char *old, const char *newv);
int symlink(const char *old, const char *newv);
mode_t sys_umask(mode_t mode);
mode_t umask(mode_t mode);
int sys_umount2(const char *path, int flags);
int umount2(const char *path, int flags);
int sys_unlink(const char *path);
int unlink(const char *path);
pid_t sys_wait4(pid_t pid, int *status, int options, struct rusage *rusage);
pid_t wait(int *status);
pid_t wait4(pid_t pid, int *status, int options, struct rusage *rusage);
pid_t waitpid(pid_t pid, int *status, int options);
ssize_t sys_write(int fd, const void *buf, size_t count);
ssize_t write(int fd, const void *buf, size_t count);

#endif /* _NOLIBC_SYS_H */
