/*
 * string function definitions for NOLIBC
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

#ifndef _NOLIBC_STRING_H
#define _NOLIBC_STRING_H

#include "std.h"

void *memchr(const void *s, int c, size_t n);
void *memrchr(const void *s, int c, size_t n);

void *memcpy(void *dst, const void *src, size_t n);
void *mempcpy(void *dest, const void *src, size_t n);
errno_t memcpy_s(void *dst, rsize_t dstsz, const void *src, rsize_t n);
void *memccpy(void *dest, const void *src, int c, size_t n);
void *__memcpy_generic(void *dst, const void *src, size_t n);
void *__memcpy_sse2(void *dst, const void *src, size_t n);

char *strcat(char *dest, const char *src);
errno_t strcat_s(char *dst, rsize_t dstsz, const char *src);
char *strncat(char *dest, const char *src, size_t n);

int strcmp(const char *s1, const char *s2);
int strncmp(const char *s1, const char *s2, size_t n);

size_t strlen(const char *str);

char *strdup(const char *s1);
char *strndup(const char *s1, size_t n);

char *strpbrk(const char *s, const char *charset);
char *strsep(char **stringp, const char *delim);
char *strtok(char *str, const char *sep);

size_t strspn(const char *s, const char *charset);
size_t strcspn(const char *s, const char *charset);

char *strchrnul(const char *s, int c);

int strverscmp(const char *s1, const char *s2);

char *strerror(int errnum);

int memcmp(const void *s1, const void *s2, size_t n);
void *memmove(void *dst, const void *src, size_t n);
errno_t memmove_s(void *dst, rsize_t dstsz, const void *src, rsize_t n);
void *memset(void *dst, int b, size_t n);
errno_t memset_s(void *dst, rsize_t destsz, int ch, rsize_t n);
void *memset_explicit(void *dest, int ch, size_t n);
void bcopy(const void *src, void *dst, size_t n);
char *strchr(const char *s, int c);
char *strcpy(char *dst, const char *src);
errno_t strcpy_s(char *dst, rsize_t destsz, const char *src);
char *__strcpy_sse2(char *dst, const char *src);
char *stpcpy(char *dst, const char *src);
size_t strlcat(char *dst, const char *src, size_t size);
size_t strlcpy(char *dst, const char *src, size_t size);
char *strncat(char *dst, const char *src, size_t size);
char *strncpy(char *dst, const char *src, size_t size);
char *strrchr(const char *s, int c);

#endif /* _NOLIBC_STRING_H */
