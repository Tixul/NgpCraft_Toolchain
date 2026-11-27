/* fmod() - NgpCraft C library (math.h), written from scratch (C89).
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
#define NUL(x)  (((x).hi & 0x7FF00000UL) == 0)
#define NEG(x)  (((x).hi & 0x80000000UL) != 0)
#define EXPO(x) ((int)(((x).hi >> 20) & 0x7FFUL))

/* EXACT : tant que |x| >= |y|, on retire de x le plus grand y * 2^k qui ne le dépasse pas
 * (soustraction de deux nombres à moins d un facteur 2 : sans erreur). Signe de x. */
static dbl x;
static dbl y;
static dbl t;

void fmod(dbl *r, unsigned long xlo, unsigned long xhi, unsigned long ylo, unsigned long yhi)
{
    long ex;
    long ey;
    if ((yhi & 0x7FF00000UL) == 0) {
        errno = EDOM;
        r->lo = 0;
        r->hi = 0;
        return;
    }
    x.lo = xlo;
    x.hi = xhi & 0x7FFFFFFFUL;
    y.lo = ylo;
    y.hi = yhi & 0x7FFFFFFFUL;
    while ((x.hi & 0x7FF00000UL) && (x.hi > y.hi || (x.hi == y.hi && x.lo >= y.lo))) {
        ex = (long)(x.hi >> 20);
        ey = (long)(y.hi >> 20);
        t.lo = y.lo;
        t.hi = (y.hi & 0x000FFFFFUL) | ((unsigned long)ex << 20);   /* y * 2^(ex-ey) */
        if (t.hi > x.hi || (t.hi == x.hi && t.lo > x.lo))
            t.hi -= 0x00100000UL;                                      /* un rang de moins */
        SUB(&x, &x, &t);
    }
    if (x.hi & 0x7FF00000UL)
        x.hi |= xhi & 0x80000000UL;
    else {
        x.lo = 0;
        x.hi = 0;
    }
    r->lo = x.lo;
    r->hi = x.hi;
}
