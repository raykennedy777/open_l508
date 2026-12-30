/* The compiler can call these functions. The Makefile builds them with -fno-builtin. */
#include <stddef.h>
#include <stdint.h>

void *memcpy(void *restrict d, const void *restrict s, size_t n);
void *memset(void *d, int c, size_t n);
void __aeabi_memcpy(void *restrict d, const void *restrict s, size_t n);
void __aeabi_memcpy4(void *restrict d, const void *restrict s, size_t n);
void __aeabi_memclr(void *d, size_t n);
void __aeabi_memclr4(void *d, size_t n);

void *memcpy(void *restrict d, const void *restrict s, size_t n)
{
    volatile uint8_t *a = d;
    const uint8_t *b = s;
    while (n--) {
        *a++ = *b++;
    }
    return d;
}
void *memset(void *d, int c, size_t n)
{
    volatile uint8_t *a = d;
    while (n--) {
        *a++ = (uint8_t)c;
    }
    return d;
}
void __aeabi_memcpy(void *restrict d, const void *restrict s, size_t n) { memcpy(d, s, n); }
void __aeabi_memcpy4(void *restrict d, const void *restrict s, size_t n) { memcpy(d, s, n); }
void __aeabi_memclr(void *d, size_t n) { memset(d, 0, n); }
void __aeabi_memclr4(void *d, size_t n) { memset(d, 0, n); }
void __aeabi_memclr8(void *d, size_t n);
void __aeabi_memcpy8(void *restrict d, const void *restrict s, size_t n);
void __aeabi_memclr8(void *d, size_t n) { memset(d, 0, n); }
void __aeabi_memcpy8(void *restrict d, const void *restrict s, size_t n) { memcpy(d, s, n); }
