/* atan2() - NgpCraft C library (math.h), written from scratch (C89).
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

/* atan2(y, x) : atan(y / x) et le demi-tour selon le signe de x, en long double */
static const dbl pi_2 = { 0x54442D18UL, 0x3FF921FBUL };
static ldbl a;
static ldbl b;

void atan2(dbl *r, unsigned long ylo, unsigned long yhi, unsigned long xlo, unsigned long xhi)
{
    dbl y;
    dbl x;
    int neg;
    if ((xhi & 0x7FF00000UL) == 0) {
        if ((yhi & 0x7FF00000UL) == 0) {
            r->lo = 0;
            r->hi = 0;
            return;
        }
        r->lo = pi_2.lo;
        r->hi = pi_2.hi | (yhi & 0x80000000UL);
        return;
    }
    y.lo = ylo;
    y.hi = yhi & 0x7FFFFFFFUL;
    if ((yhi & 0x7FF00000UL) == 0)
        y.hi = 0;
    x.lo = xlo;
    x.hi = xhi & 0x7FFFFFFFUL;
    neg = ((yhi ^ xhi) & 0x80000000UL) != 0 && (yhi & 0x7FF00000UL) != 0;
    __ngpcraft_dconv(0x0201, &a, &y);
    __ngpcraft_dconv(0x0201, &b, &x);
    XDIV(&a, &a, &b);
    __ngpcraft_atanx(&a, &a);                           /* atan(|y / x|) */
    if (neg)
        a.w[4] ^= 0x8000;
    if (xhi & 0x80000000UL) {                           /* x < 0 : demi-tour */
        if (yhi & 0x80000000UL)
            XSUB(&a, &a, &xpi);
        else
            XADD(&a, &a, &xpi);
    }
    __ngpcraft_dconv(0x0102, r, &a);
}
