/* atan() - NgpCraft C library (math.h), written from scratch (C89).
 * A double result goes through the hidden pointer the compiler passes FIRST; a double
 * argument arrives as two longs (low word first). The arithmetic is done by the library's
 * own floating point routines; temporaries are static (not reentrant). Accuracy: a few
 * units in the last place. No special values (as the rest of the library). */
#include <errno.h>

typedef struct {
    unsigned long lo;
    unsigned long hi;
} dbl;

void __ngpcraft_dop(unsigned int op, dbl *dst, const dbl *a, const dbl *b);
void __ngpcraft_dconv(unsigned int quoi, void *dst, const void *src);
#define ADD(d, a, b) __ngpcraft_dop(0, (d), (a), (b))
#define SUB(d, a, b) __ngpcraft_dop(1, (d), (a), (b))
#define MUL(d, a, b) __ngpcraft_dop(2, (d), (a), (b))
#define DIV(d, a, b) __ngpcraft_dop(3, (d), (a), (b))

typedef struct {
    unsigned short w[5];
} ldbl;
void __ngpcraft_xop(unsigned int op, ldbl *dst, const ldbl *a, const ldbl *b);
#define XADD(d, a, b) __ngpcraft_xop(0, (d), (a), (b))
#define XSUB(d, a, b) __ngpcraft_xop(1, (d), (a), (b))
#define XMUL(d, a, b) __ngpcraft_xop(2, (d), (a), (b))
#define XDIV(d, a, b) __ngpcraft_xop(3, (d), (a), (b))
void __ngpcraft_atanx(ldbl *r, const ldbl *t);
void __ngpcraft_sqrtx(ldbl *r, const ldbl *v);
static const ldbl xun = { { 0x0000, 0x0000, 0x0000, 0x8000, 0x3FFF } };
static const ldbl xpi_2 = { { 0xC235, 0x2168, 0xDAA2, 0xC90F, 0x3FFF } };
static const ldbl xpi = { { 0xC235, 0x2168, 0xDAA2, 0xC90F, 0x4000 } };

/* atan(x) : noyau long double (m_arcx.c), un seul arrondi vers double */
static ldbl a;

void atan(dbl *r, unsigned long lo, unsigned long hi)
{
    dbl x;
    x.lo = lo;
    x.hi = hi & 0x7FFFFFFFUL;
    if ((hi & 0x7FF00000UL) == 0) {
        r->lo = 0;
        r->hi = 0;
        return;
    }
    __ngpcraft_dconv(0x0201, &a, &x);
    __ngpcraft_atanx(&a, &a);
    __ngpcraft_dconv(0x0102, r, &a);
    if (hi & 0x80000000UL)
        r->hi ^= 0x80000000UL;
}
