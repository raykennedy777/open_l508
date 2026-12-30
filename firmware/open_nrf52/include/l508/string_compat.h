#ifndef L508_STRING_COMPAT_H
#define L508_STRING_COMPAT_H

#include <stddef.h>

/* Provide prototypes without pulling in a libc header on the bare-metal
 * target; implementations are in src/libc_stubs.c for target builds and the
 * host C library for unit tests. */
void *memcpy(void *dst, const void *src, size_t n);
void *memmove(void *dst, const void *src, size_t n);
void *memset(void *dst, int c, size_t n);

#endif /* L508_STRING_COMPAT_H */
