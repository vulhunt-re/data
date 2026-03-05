#ifndef BRLY_TLIB_TELNETD_V2_7_TYPES_H_
#define BRLY_TLIB_TELNETD_V2_7_TYPES_H_

#include "../../libc.h"

/*
 * telnetd/utility.c
 */
struct line_expander {
  int state;          /* Current state */
  int level;          /* The nesting level */
  char *source;       /* The source string */
  char *cp;           /* Current position in the source */
  struct obstack stk; /* Obstack for expanded version */
};

static char *_expand_var(struct line_expander *exp);

/*
 * telnetd/pty.c
 */
void start_login(char *host, int autologin, char *name);

/*
 * telnetd/telnetd.c
 */
void telnetd_setup(int fd);

#endif
