/* Long double logarithm kernel (pow, log10) - NgpCraft C library (math.h), written from scratch.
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
static const ldbl xun = { { 0x0000, 0x0000, 0x0000, 0x8000, 0x3FFF } };
/* ln 2 = haut (48 bits : e * haut exact) + bas */
static const ldbl ln2_h = { { 0x0000, 0xD1CF, 0x17F7, 0xB172, 0x3FFE } };
static const ldbl ln2_l = { { 0x07E6, 0x6730, 0x93C7, 0xF357, 0x3FCD } };
/* 1 / (2k + 1), k = 0..13 */
static const ldbl cl[14] = {
    { { 0x0000, 0x0000, 0x0000, 0x8000, 0x3FFF } }, { { 0xAAAB, 0xAAAA, 0xAAAA, 0xAAAA, 0x3FFD } },
    { { 0xCCCD, 0xCCCC, 0xCCCC, 0xCCCC, 0x3FFC } }, { { 0x9249, 0x4924, 0x2492, 0x9249, 0x3FFC } },
    { { 0xE38E, 0x8E38, 0x38E3, 0xE38E, 0x3FFB } }, { { 0x2E8C, 0xE8BA, 0x8BA2, 0xBA2E, 0x3FFB } },
    { { 0x9D8A, 0x89D8, 0xD89D, 0x9D89, 0x3FFB } }, { { 0x8889, 0x8888, 0x8888, 0x8888, 0x3FFB } },
    { { 0xF0F1, 0xF0F0, 0xF0F0, 0xF0F0, 0x3FFA } }, { { 0x435E, 0x0D79, 0x35E5, 0xD794, 0x3FFA } },
    { { 0xC30C, 0x0C30, 0x30C3, 0xC30C, 0x3FFA } }, { { 0x2164, 0x590B, 0x42C8, 0xB216, 0x3FFA } },
    { { 0xD70A, 0x70A3, 0x0A3D, 0xA3D7, 0x3FFA } }, { { 0x425F, 0x097B, 0x25ED, 0x97B4, 0x3FFA } }
};
static ldbl xm;
static ldbl xz;
static ldbl xz2;
static ldbl xs;
static ldbl xt;
static ldbl xk;
static dbl md;
static long el;

/* __ngpcraft_logx(r, x) : ln(x) en long double (x > 0, normal) : z = (m - 1) / (m + 1),
 * ln m = 2 z (1 + z^2/3 + ...), plus e ln 2 (ln 2 = haut 48 bits + bas). */
void __ngpcraft_logx(ldbl *r, unsigned long xlo, unsigned long xhi)
{
    int e;
    int i;
    e = (int)((xhi >> 20) & 0x7FFUL) - 1023;
    md.lo = xlo;
    md.hi = (xhi & 0x000FFFFFUL) | 0x3FF00000UL;
    if (md.hi >= 0x3FF6A09EUL) {         /* m dans [0.707, 1.414) */
        md.hi -= 0x00100000UL;
        e++;
    }
    el = e;
    __ngpcraft_dconv(0x0201, &xm, &md);
    XSUB(&xz, &xm, &xun);
    XADD(&xt, &xm, &xun);
    XDIV(&xz, &xz, &xt);                 /* z = (m - 1) / (m + 1) */
    XMUL(&xz2, &xz, &xz);
    xs = cl[13];
    for (i = 12; i >= 0; i--) {
        XMUL(&xs, &xs, &xz2);
        XADD(&xs, &xs, &cl[i]);
    }
    XMUL(&xs, &xs, &xz);
    XADD(&xs, &xs, &xs);                 /* ln m = 2 z (1 + z^2/3 + ...) */
    __ngpcraft_dconv(0x0203, &xk, &el);
    XMUL(&xt, &xk, &ln2_l);
    XADD(&xs, &xs, &xt);
    XMUL(&xt, &xk, &ln2_h);              /* exact */
    XADD(&xs, &xs, &xt);
    *r = xs;
}
