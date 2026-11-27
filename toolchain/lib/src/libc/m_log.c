/* log() - NgpCraft C library (math.h), written from scratch (C89).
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

/* log(x) = e ln2 + 2 z (1 + z^2/3 + z^4/5 ...), z = (m-1)/(m+1), m dans [0.707, 1.414) */
static const dbl ln2 = { 0xFEFA39EFUL, 0x3FE62E42UL };
static const dbl un = { 0x00000000UL, 0x3FF00000UL };
static const dbl cl[13] = {
    { 0x00000000UL, 0x3FF00000UL },
    { 0x55555555UL, 0x3FD55555UL },
    { 0x9999999AUL, 0x3FC99999UL },
    { 0x92492492UL, 0x3FC24924UL },
    { 0x1C71C71CUL, 0x3FBC71C7UL },
    { 0x745D1746UL, 0x3FB745D1UL },
    { 0x13B13B14UL, 0x3FB3B13BUL },
    { 0x11111111UL, 0x3FB11111UL },
    { 0x1E1E1E1EUL, 0x3FAE1E1EUL },
    { 0xBCA1AF28UL, 0x3FAAF286UL },
    { 0x18618618UL, 0x3FA86186UL },
    { 0x590B2164UL, 0x3FA642C8UL },
    { 0x47AE147BUL, 0x3FA47AE1UL }
};
static dbl m;
static dbl z;
static dbl z2;
static dbl s;
static dbl t;
static long el;

void log(dbl *r, unsigned long lo, unsigned long hi)
{
    int e;
    int i;
    if ((hi & 0x7FF00000UL) == 0 || (hi & 0x80000000UL)) {
        errno = EDOM;
        r->lo = 0xFFFFFFFFUL;           /* log(0) : -MAX */
        r->hi = 0xFFEFFFFFUL;
        return;
    }
    e = (int)((hi >> 20) & 0x7FFUL) - 1023;
    m.lo = lo;
    m.hi = (hi & 0x000FFFFFUL) | 0x3FF00000UL;
    if (m.hi >= 0x3FF6A09EUL) {
        m.hi -= 0x00100000UL;
        e++;
    }
    el = e;
    SUB(&z, &m, &un);
    ADD(&t, &m, &un);
    DIV(&z, &z, &t);
    MUL(&z2, &z, &z);
    s.lo = cl[12].lo;
    s.hi = cl[12].hi;
    for (i = 11; i >= 0; i--) {
        MUL(&s, &s, &z2);
        ADD(&s, &s, &cl[i]);
    }
    MUL(&s, &s, &z);
    ADD(&s, &s, &s);
    __ngpcraft_dconv(0x0103, &t, &el);
    MUL(&t, &t, &ln2);
    ADD(&s, &s, &t);
    r->lo = s.lo;
    r->hi = s.hi;
}
