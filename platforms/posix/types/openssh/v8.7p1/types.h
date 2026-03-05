#ifndef BRLY_TLIB_OPENSSH_V8_7P1_TYPES_H_
#define BRLY_TLIB_OPENSSH_V8_7P1_TYPES_H_

#include "../../types.h"
#include "../../socket.h"
#include "../../stdio.h"

/*
 * log.h
 */
typedef enum {
  SYSLOG_LEVEL_QUIET,
  SYSLOG_LEVEL_FATAL,
  SYSLOG_LEVEL_ERROR,
  SYSLOG_LEVEL_INFO,
  SYSLOG_LEVEL_VERBOSE,
  SYSLOG_LEVEL_DEBUG1,
  SYSLOG_LEVEL_DEBUG2,
  SYSLOG_LEVEL_DEBUG3,
  SYSLOG_LEVEL_NOT_SET = -1
} LogLevel;

void sshsigdie(const char *file, const char *func, int line, int showfunc,
               LogLevel level, const char *suffix, const char *fmt, ...);

void sshlogv(const char *file, const char *func, int line, int showfunc,
             LogLevel level, const char *suffix, const char *fmt, va_list args);

#endif
