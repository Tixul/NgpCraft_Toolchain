/* sinh() - NgpCraft C library (math.h), written from scratch (C89).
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

/* sinh(x) : |x| < 1 -> x (1 + x^2/3! + x^4/5! + ...) (pas d'annulation) ;
 * sinon (e^x - e^-x) / 2 */
extern void exp(dbl *r, unsigned long lo, unsigned long hi);
static const dbl demi = { 0x00000000UL, 0x3FE00000UL };
static const dbl un = { 0x00000000UL, 0x3FF00000UL };
static const dbl csh[9] = {
    { 0x55555555UL, 0x3FC55555UL },
    { 0x11111111UL, 0x3F811111UL },
    { 0x1A01A01AUL, 0x3F2A01A0UL },
    { 0xA556C734UL, 0x3EC71DE3UL },
    { 0x67F544E4UL, 0x3E5AE645UL },
    { 0x13A86D09UL, 0x3DE61246UL },
    { 0xE733B81FUL, 0x3D6AE7F3UL },
    { 0x7030AD4AUL, 0x3CE952C7UL },
    { 0x46814157UL, 0x3C62F49BUL }
};
static dbl a;
static dbl b;
static dbl x2;

void sinh(dbl *r, unsigned long lo, unsigned long hi)
{
    int i;
    a.lo = lo;
    a.hi = hi;
    if ((hi & 0x7FFFFFFFUL) < 0x3FF00000UL) {
        if ((hi & 0x7FF00000UL) == 0) {
            r->lo = 0;
            r->hi = 0;
            return;
        }
        MUL(&x2, &a, &a);
        b.lo = csh[8].lo;
        b.hi = csh[8].hi;
        for (i = 7; i >= 0; i--) {
            MUL(&b, &b, &x2);
            ADD(&b, &b, &csh[i]);
        }
        MUL(&b, &b, &x2);
        MUL(&b, &b, &a);
        ADD(&a, &a, &b);
        r->lo = a.lo;
        r->hi = a.hi;
        return;
    }
    exp(&a, lo, hi);
    DIV(&b, &un, &a);
    SUB(&a, &a, &b);
    MUL(&a, &a, &demi);
    r->lo = a.lo;
    r->hi = a.hi;
}
