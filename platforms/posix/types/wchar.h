#ifndef _NOLIBC_WCHAR_H
#define _NOLIBC_WCHAR_H

#include "std.h"
#include "stdio.h"
#include "stdlib.h"

wchar_t *wcpcpy(wchar_t *dst, const wchar_t *src);
wchar_t *wcscpy(wchar_t *dst, const wchar_t *src);
errno_t wcscpy_s(wchar_t *dst, rsize_t dstsz, const wchar_t *src);

wchar_t *wcscat(wchar_t *dst, const wchar_t *src);
errno_t wcscat_s(wchar_t *dst, rsize_t dstsz, const wchar_t *src);

int wprintf(const wchar_t *format, ...);
int vwprintf(const wchar_t *format, va_list args);
int vwprintf_s(const wchar_t *format, va_list vlist);
int fwprintf(FILE *stream, const wchar_t *format, ...);
int vfwprintf(FILE *stream, const wchar_t *format, va_list args);
int vfwprintf_s(FILE *stream, const wchar_t *format, va_list args);
int vswprintf(wchar_t *dst, size_t dstsz, const wchar_t *format, va_list args);
int vswprintf_s(wchar_t *dst, rsize_t dstsz, const wchar_t *format,
                va_list vlist);
int swprintf(wchar_t *ws, size_t len, const wchar_t *format, ...);
int vsnwprintf_s(wchar_t *dst, rsize_t dstsz, const wchar_t *format,
                 va_list args);

int vwscanf(const wchar_t *format, va_list vlist);
int vfwscanf(FILE *stream, const wchar_t *format, va_list args);
int vswscanf(const wchar_t *buffer, const wchar_t *format, va_list args);
int vwscanf_s(const wchar_t *format, va_list vlist);
int vfwscanf_s(FILE *stream, const wchar_t *format, va_list vlist);
int vswscanf_s(const wchar_t *buffer, const wchar_t *format, va_list vlist);

wchar_t *wmemcpy(wchar_t *dst, const wchar_t *src, size_t n);
errno_t wmemcpy_s(wchar_t *dst, rsize_t dstsz, const wchar_t *src, rsize_t n);
wchar_t *wmemmove(wchar_t *dst, const wchar_t *src, size_t n);
errno_t wmemmove_s(wchar_t *dst, rsize_t dstsz, const wchar_t *src, rsize_t n);
wchar_t *wmemset(wchar_t *dst, wchar_t ch, size_t n);

int __wprintf_chk(int flag, const wchar_t *format, ...);
int __vwprintf_chk(int flag, const wchar_t *format, va_list args);
int __vfwprintf_chk(FILE *stream, int flag, const wchar_t *format,
                    va_list args);
int __fwprintf_chk(FILE *stream, int flag, const wchar_t *format, ...);
int __swprintf_chk(wchar_t *s, size_t maxlen, int flag, size_t slen,
                   const wchar_t *format, ...);
int __vswprintf_chk(wchar_t *s, size_t maxlen, int flag, size_t slen,
                    const wchar_t *format, va_list args);

#endif /* _NOLIBC_WCHAR_H */
