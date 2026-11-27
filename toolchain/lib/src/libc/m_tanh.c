/* tanh() - NgpCraft C library (math.h), written from scratch (C89).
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

/* tanh(x) : |x| < 1 -> sinh(x) / cosh(x), toutes deux en série (pas d'annulation : la
 * forme (e^2x - 1) / (e^2x + 1) perd jusqu'à 50 ulp près de 0) ; sinon (e^2x - 1) / (e^2x + 1). */
extern void exp(dbl *r, unsigned long lo, unsigned long hi);
extern void sinh(dbl *r, unsigned long lo, unsigned long hi);
static const dbl un = { 0x00000000UL, 0x3FF00000UL };
/* 1 / (2k)!, k = 1..10 : cosh(x) = 1 + x^2 (c1 + x^2 (c2 + ...)) */
static const dbl cch[10] = {
    { 0x00000000UL, 0x3FE00000UL },
    { 0x55555555UL, 0x3FA55555UL },
    { 0x16C16C17UL, 0x3F56C16CUL },
    { 0x1A01A01AUL, 0x3EFA01A0UL },
    { 0xB7789F5CUL, 0x3E927E4FUL },
    { 0xEFF8D898UL, 0x3E21EED8UL },
    { 0xA8C07C9DUL, 0x3DA93974UL },
    { 0xE733B81FUL, 0x3D2AE7F3UL },
    { 0x63B97D97UL, 0x3CA68278UL },
    { 0xA4020225UL, 0x3C1E542BUL }
};
static dbl a;
static dbl b;
static dbl x2;

void tanh(dbl *r, unsigned long lo, unsigned long hi)
{
    int i;
    if ((hi & 0x7FFFFFFFUL) >= 0x40360000UL) {          /* |x| >= 22 : +/-1 */
        r->lo = 0;
        r->hi = 0x3FF00000UL | (hi & 0x80000000UL);
        return;
    }
    if ((hi & 0x7FFFFFFFUL) < 0x3FF00000UL) {           /* |x| < 1 */
        if ((hi & 0x7FF00000UL) == 0) {
            r->lo = 0;
            r->hi = 0;
            return;
        }
        a.lo = lo;
        a.hi = hi;
        MUL(&x2, &a, &a);
        b.lo = cch[9].lo;
        b.hi = cch[9].hi;
        for (i = 8; i >= 0; i--) {
            MUL(&b, &b, &x2);
            ADD(&b, &b, &cch[i]);
        }
        MUL(&b, &b, &x2);
        ADD(&b, &b, &un);                                /* cosh(x) */
        sinh(&a, lo, hi);
        DIV(&a, &a, &b);
        r->lo = a.lo;
        r->hi = a.hi;
        return;
    }
    a.lo = lo;
    a.hi = hi;
    ADD(&a, &a, &a);
    exp(&a, a.lo, a.hi);
    SUB(&b, &a, &un);
    ADD(&a, &a, &un);
    DIV(&a, &b, &a);
    r->lo = a.lo;
    r->hi = a.hi;
}
