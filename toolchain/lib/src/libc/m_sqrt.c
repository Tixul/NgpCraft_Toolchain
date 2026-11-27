/* sqrt() - NgpCraft C library (math.h), written from scratch (C89).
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

static const dbl demi = { 0x00000000UL, 0x3FE00000UL };
static dbl x;
static dbl g;
static dbl q;

void sqrt(dbl *r, unsigned long lo, unsigned long hi)
{
    int i;
    int ex;
    if ((hi & 0x7FF00000UL) == 0 || (hi & 0x80000000UL)) {
        if (hi & 0x80000000UL && (hi & 0x7FF00000UL))
            errno = EDOM;
        r->lo = 0;
        r->hi = 0;
        return;
    }
    x.lo = lo;
    x.hi = hi;
    /* départ : exposant divisé par deux */
    ex = (int)((hi >> 20) & 0x7FFUL) - 1023;
    g.lo = 0;
    g.hi = (unsigned long)(ex / 2 + 1023) << 20;
    for (i = 0; i < 7; i++) {
        DIV(&q, &x, &g);
        ADD(&g, &g, &q);
        MUL(&g, &g, &demi);
    }
    r->lo = g.lo;
    r->hi = g.hi;
}
