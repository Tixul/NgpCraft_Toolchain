/* exp() - NgpCraft C library (math.h), written from scratch (C89).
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

/* exp(x) = 2^k exp(r), k = arrondi(x / ln2), |r| <= ln2/2 ; exp(r) par Horner */
extern void ldexp(dbl *r, unsigned long lo, unsigned long hi, int n);
static const dbl ln2_h = { 0xFEE00000UL, 0x3FE62E42UL };
static const dbl ln2_l = { 0x35793C76UL, 0x3DEA39EFUL };
static const dbl inv_ln2 = { 0x652B82FEUL, 0x3FF71547UL };
static const dbl demi = { 0x00000000UL, 0x3FE00000UL };
static const dbl ce[14] = {
    { 0x00000000UL, 0x3FF00000UL },
    { 0x00000000UL, 0x3FF00000UL },
    { 0x00000000UL, 0x3FE00000UL },
    { 0x55555555UL, 0x3FC55555UL },
    { 0x55555555UL, 0x3FA55555UL },
    { 0x11111111UL, 0x3F811111UL },
    { 0x16C16C17UL, 0x3F56C16CUL },
    { 0x1A01A01AUL, 0x3F2A01A0UL },
    { 0x1A01A01AUL, 0x3EFA01A0UL },
    { 0xA556C734UL, 0x3EC71DE3UL },
    { 0xB7789F5CUL, 0x3E927E4FUL },
    { 0x67F544E4UL, 0x3E5AE645UL },
    { 0xEFF8D898UL, 0x3E21EED8UL },
    { 0x13A86D09UL, 0x3DE61246UL }
};
static dbl x;
static dbl t;
static dbl s;
static dbl kd;
static long kl;

void exp(dbl *r, unsigned long lo, unsigned long hi)
{
    int i;
    x.lo = lo;
    x.hi = hi;
    if ((hi & 0x7FF00000UL) == 0) {
        r->lo = ce[0].lo;
        r->hi = ce[0].hi;
        return;
    }
    if ((hi & 0x7FFFFFFFUL) >= 0x40862000UL) {          /* |x| >= 708 */
        if (hi & 0x80000000UL) {
            r->lo = 0;
            r->hi = 0;
        } else {
            r->lo = 0xFFFFFFFFUL;
            r->hi = 0x7FEFFFFFUL;
        }
        return;
    }
    MUL(&t, &x, &inv_ln2);
    if (t.hi & 0x80000000UL)
        SUB(&t, &t, &demi);
    else
        ADD(&t, &t, &demi);
    __ngpcraft_dconv(0x0301, &kl, &t);
    __ngpcraft_dconv(0x0103, &kd, &kl);
    MUL(&t, &kd, &ln2_h);
    SUB(&x, &x, &t);
    MUL(&t, &kd, &ln2_l);
    SUB(&x, &x, &t);
    s.lo = ce[13].lo;
    s.hi = ce[13].hi;
    for (i = 12; i >= 0; i--) {
        MUL(&s, &s, &x);
        ADD(&s, &s, &ce[i]);
    }
    ldexp(r, s.lo, s.hi, (int)kl);
}
