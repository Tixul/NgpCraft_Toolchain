/* acos() - NgpCraft C library (math.h), written from scratch (C89).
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

/* acos(x) = 2 atan(sqrt((1 - x) / (1 + x))) en long double (pas de pi/2 - asin(x),
 * qui perd des bits près de 1) ; |x| > 1 : domaine (comme asin) */
static const dbl pi_d = { 0x54442D18UL, 0x400921FBUL };
static ldbl a;
static ldbl b;
static ldbl c;

void acos(dbl *r, unsigned long lo, unsigned long hi)
{
    dbl x;
    if ((hi & 0x7FFFFFFFUL) > 0x3FF00000UL || ((hi & 0x7FFFFFFFUL) == 0x3FF00000UL && lo)) {
        errno = EDOM;
        r->lo = 0x54442D18UL;                           /* pi/2 - asin : pi/2 - 0 */
        r->hi = 0x3FF921FBUL;
        return;
    }
    if (hi == 0x3FF00000UL && lo == 0) {                /* acos(1) = 0 */
        r->lo = 0;
        r->hi = 0;
        return;
    }
    if (hi == 0xBFF00000UL && lo == 0) {                /* acos(-1) = pi */
        *r = pi_d;
        return;
    }
    x.lo = lo;
    x.hi = hi;
    if ((hi & 0x7FF00000UL) == 0)
        x.hi = 0;
    __ngpcraft_dconv(0x0201, &a, &x);
    XSUB(&b, &xun, &a);
    XADD(&c, &xun, &a);
    XDIV(&b, &b, &c);
    __ngpcraft_sqrtx(&b, &b);
    __ngpcraft_atanx(&a, &b);
    XADD(&a, &a, &a);
    __ngpcraft_dconv(0x0102, r, &a);
}
