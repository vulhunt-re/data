/*
 * minimal stdio function definitions for NOLIBC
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

#ifndef _NOLIBC_STDIO_H
#define _NOLIBC_STDIO_H

#include <stdarg.h>

#include "arch.h"
#include "errno.h"
#include "std.h"
#include "stdlib.h"
#include "string.h"
#include "sys.h"
#include "types.h"
#include "obstack.h"

#ifndef EOF
#define EOF (-1)
#endif

/* just define FILE as a non-empty type */
typedef struct FILE {
  char dummy[1];
} FILE;

ssize_t getline(char **linep, size_t *linecapp, FILE *stream);
ssize_t getdelim(char **linep, size_t *linecapp, int delimiter, FILE *stream);

FILE *popen(const char *command, const char *mode);

FILE *fopen(const char *path, const char *mode);
FILE *fopen64(const char *path, const char *mode);
FILE *fdopen(int fildes, const char *mode);
FILE *freopen(const char *path, const char *mode, FILE *stream);
FILE *freopen64(const char *filename, const char *mode, FILE *fp);

int fclose(FILE *stream);
void fcloseall(void);
void clearerr(FILE *stream);
void clearerr_unlocked(FILE *stream);
int feof(FILE *stream);
int feof_unlocked(FILE *stream);
int ferror(FILE *stream);
int ferror_unlocked(FILE *stream);
int fileno(FILE *stream);
int fileno_unlocked(FILE *stream);

int fseek(FILE *stream, long offset, int whence);
long ftell(FILE *stream);
void rewind(FILE *stream);

int fseeko(FILE *stream, off_t offset, int whence);
off_t ftello(FILE *stream);
int fseeko64(FILE *stream, off64_t offset, int whence);
off64_t ftello64(FILE *stream);

int fflush(FILE *stream);
int fpurge(FILE *stream);

size_t fread(void *ptr, size_t size, size_t nitems, FILE *stream);

int fscanf(FILE *stream, const char *format, ...);
int scanf(const char *format, ...);
int __isoc99_scanf(const char *format, ...);
int sscanf(const char *s, const char *format, ...);

void setbuf(FILE *stream, char *buf);
void setbuffer(FILE *stream, char *buf, size_t size);
void setlinebuf(FILE *stream);
int setvbuf(FILE *stream, char *buf, int mode, size_t size);

int getc(FILE *stream);
int fgetc(FILE *stream);
int getchar(void);

int putc(int c, FILE *stream);
int fputc(int c, FILE *stream);
int putchar(int c);

int _fwrite(const void *buf, size_t size, FILE *stream);
size_t fwrite(const void *s, size_t size, size_t nmemb, FILE *stream);

int fputs(const char *s, FILE *stream);
int puts(const char *s);

char *fgets(char *s, int size, FILE *stream);
char *gets(char *s);
char *gets_s(char *s, rsize_t n);
int vfprintf(FILE *stream, const char *format, va_list args);
int fprintf(FILE *stream, const char *format, ...);
int printf(const char *format, ...);
void perror(const char *msg);

int sprintf(char *s, const char *format, ...);
int snprintf(char *s, size_t size, const char *format, ...);
int asprintf(char **ret, const char *format, ...);
int dprintf(int fd, const char *format, ...);

int vprintf(const char *format, va_list args);
int vfprintf(FILE *stream, const char *format, va_list args);
int vsprintf(char *s, const char *format, va_list args);
int vsnprintf(char *s, size_t size, const char *format, va_list args);
int vasprintf(char **ret, const char *format, va_list args);
int vdprintf(int fd, const char *format, va_list args);

int vsprintf_s(char *buffer, rsize_t bufsz, const char *format, va_list args);
int vprintf_s(const char *format, va_list args);
int vfprintf_s(FILE *stream, const char *format, va_list args);
int vsnprintf_s(char *dst, rsize_t dstsz, const char *format, va_list args);

int vscanf(const char *format, va_list args);
int vscanf_s(const char *format, va_list vlist);
int vfscanf(FILE *stream, const char *format, va_list args);
int vfscanf_s(FILE *stream, const char *format, va_list args);
int vsscanf(const char *buffer, const char *format, va_list args);
int vsscanf_s(const char *buffer, const char *format, va_list args);

int __printf_chk(int flag, const char *format, ...);
int __vprintf_chk(int flag, const char *format, va_list args);
int __asprintf_chk(char **result_ptr, int flag, const char *format, ...);
int __vasprintf_chk(char **result_ptr, int flag, const char *format,
                    va_list args);
int __sprintf_chk(char *s, int flag, size_t slen, const char *format, ...);
int __vsprintf_chk(char *s, int flag, size_t slen, const char *format,
                   va_list args);
int __dprintf_chk(int d, int flag, const char *format, ...);
int __fprintf_chk(FILE *stream, int flag, const char *format, ...);
int __obstack_vprintf_chk(struct obstack *obstack, int flag, const char *format,
                          va_list args);
int __obstack_printf_chk(struct obstack *obstack, int flag, const char *format,
                         ...);
int __vdprintf_chk(int d, int flag, const char *format, va_list args);
int __vfprintf_chk(FILE *stream, int flag, const char *format, va_list args);
int __snprintf_chk(char *s, size_t maxlen, int flag, size_t slen,
                   const char *format, ...);
int __vsnprintf_chk(char *s, size_t maxlen, int flag, size_t slen,
                    const char *format, va_list args);

#endif /* _NOLIBC_STDIO_H */
