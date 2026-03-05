/*
 * unistd function definitions for NOLIBC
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

#ifndef _NOLIBC_UNISTD_H
#define _NOLIBC_UNISTD_H

#include "std.h"
#include "arch.h"
#include "types.h"
#include "sys.h"

unsigned int alarm(unsigned int seconds);

char *crypt(const char *key, const char *salt);

char *getcwd(char *buf, size_t size);
char *getwd(char *buf);

int getopt(int argc, char *const argv[], const char *optstring);

int getpagesize(void);

pid_t getsid(pid_t pid);

int pipe(int pipefd[2]);
int pipe2(int pipefd[2], int flags);

off_t lseek(int fd, off_t offset, int whence);
off64_t lseek64(int fd, off64_t offset, int whence);

char *mktemp(char *tmplate);
int mkstemp(char *tmplate);
int mkstemp64(char *tmplate);
char *mkdtemp(char *tmplate);
char *mkdtempat_np(int dfd, char *tmplate);
int mkstemps(char *tmplate, int suffixlen);
int mkstempsat_np(int dfd, char *tmplate, int suffixlen);
int mkostemp(char *tmplate, int oflags);
int mkostemps(char *tmplate, int suffixlen, int oflags);
int mkostempsat_np(int dfd, char *tmplate, int suffixlen, int oflags);

int chown(const char *path, uid_t owner, gid_t group);
int fchown(int fd, uid_t owner, gid_t group);
int lchown(const char *path, uid_t owner, gid_t group);

int setresuid(uid_t ruid, uid_t euid, uid_t suid);
int setresgid(gid_t rgid, gid_t egid, gid_t sgid);

void sync(void);

pid_t tcgetpgrp(int fd);
int tcsetpgrp(int fd, pid_t pgrp);

int truncate(const char *path, off_t length);
int ftruncate(int fd, off_t length);
int ftruncate64(int fd, off64_t length);

int fcntl(int fd, int cmd, ...);
int fcntl64(int fd, int cmd, ...);

int msleep(unsigned int msecs);
unsigned int sleep(unsigned int seconds);
int usleep(unsigned int usecs);
int tcsetpgrp(int fd, pid_t pid);

ssize_t read(int fd, void *buf, size_t size);
ssize_t write(int fd, const void *buf, size_t size);

#endif /* _NOLIBC_UNISTD_H */
