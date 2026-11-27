/* pow() - NgpCraft C library (math.h), written from scratch (C89).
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

/* pow(x, y) = exp(y log|x|), signe si y entier impair ; x = 0 : 0 (y > 0).
 * Calcul interne en long double (64 bits de mantisse) : y log|x| doit être bien plus
 * précis qu'un double, sinon l'exponentielle amplifie son erreur. Un seul arrondi vers
 * double à la fin (puis 2^k, exact). */
typedef struct {
    unsigned short w[5];
} ldbl;
void __ngpcraft_xop(unsigned int op, ldbl *dst, const ldbl *a, const ldbl *b);
#define XADD(d, a, b) __ngpcraft_xop(0, (d), (a), (b))
#define XSUB(d, a, b) __ngpcraft_xop(1, (d), (a), (b))
#define XMUL(d, a, b) __ngpcraft_xop(2, (d), (a), (b))
#define XDIV(d, a, b) __ngpcraft_xop(3, (d), (a), (b))
void __ngpcraft_logx(ldbl *r, unsigned long xlo, unsigned long xhi);
extern void ldexp(dbl *r, unsigned long lo, unsigned long hi, int n);
extern void __ngpcraft_tronquer(dbl *r, unsigned long lo, unsigned long hi);
static const dbl un = { 0x00000000UL, 0x3FF00000UL };
/* ln 2 = haut (48 bits : e * haut exact) + bas */
static const ldbl ln2_h = { { 0x0000, 0xD1CF, 0x17F7, 0xB172, 0x3FFE } };
static const ldbl ln2_l = { { 0x07E6, 0x6730, 0x93C7, 0xF357, 0x3FCD } };
static const ldbl inv_ln2 = { { 0xF0BC, 0x5C17, 0x3B29, 0xB8AA, 0x3FFF } };
static const ldbl xun = { { 0x0000, 0x0000, 0x0000, 0x8000, 0x3FFF } };
static const ldbl xdemi = { { 0x0000, 0x0000, 0x0000, 0x8000, 0x3FFE } };
/* 1 / n!, n = 0..17 */
static const ldbl ce[18] = {
    { { 0x0000, 0x0000, 0x0000, 0x8000, 0x3FFF } }, { { 0x0000, 0x0000, 0x0000, 0x8000, 0x3FFF } },
    { { 0x0000, 0x0000, 0x0000, 0x8000, 0x3FFE } }, { { 0xAAAB, 0xAAAA, 0xAAAA, 0xAAAA, 0x3FFC } },
    { { 0xAAAB, 0xAAAA, 0xAAAA, 0xAAAA, 0x3FFA } }, { { 0x8889, 0x8888, 0x8888, 0x8888, 0x3FF8 } },
    { { 0xB60B, 0x0B60, 0x60B6, 0xB60B, 0x3FF5 } }, { { 0xD00D, 0x0D00, 0x00D0, 0xD00D, 0x3FF2 } },
    { { 0xD00D, 0x0D00, 0x00D0, 0xD00D, 0x3FEF } }, { { 0x9C7D, 0xB639, 0x1D2A, 0xB8EF, 0x3FEC } },
    { { 0xE397, 0xC4FA, 0x7DBB, 0x93F2, 0x3FE9 } }, { { 0x1C7F, 0xAA27, 0x2B3F, 0xD732, 0x3FE5 } },
    { { 0xBDAA, 0xC6C4, 0xC77F, 0x8F76, 0x3FE2 } }, { { 0x4BE5, 0x4368, 0x309D, 0xB092, 0x3FDE } },
    { { 0xE906, 0x03E4, 0xA546, 0xC9CB, 0x3FDA } }, { { 0xF88F, 0x9DC0, 0x9F39, 0xD73F, 0x3FD6 } },
    { { 0xF88F, 0x9DC0, 0x9F39, 0xD73F, 0x3FD2 } }, { { 0x5359, 0x856A, 0x3B81, 0xCA96, 0x3FCE } }
};
static ldbl xm;
static ldbl xz;
static ldbl xz2;
static ldbl xs;
static ldbl xt;
static ldbl xk;
static ldbl xy;
static dbl ent;
static dbl md;
static long n;
static long el;
static int impair;

void pow(dbl *r, unsigned long xlo, unsigned long xhi, unsigned long ylo, unsigned long yhi)
{
    int i;
    impair = 0;
    if ((yhi & 0x7FF00000UL) == 0) {                    /* x^0 = 1 */
        r->lo = un.lo;
        r->hi = un.hi;
        return;
    }
    if ((xhi & 0x7FF00000UL) == 0) {
        r->lo = 0;
        r->hi = 0;
        if (yhi & 0x80000000UL) {
            errno = EDOM;
            r->lo = 0xFFFFFFFFUL;
            r->hi = 0x7FEFFFFFUL;
        }
        return;
    }
    if (xhi & 0x80000000UL) {
        __ngpcraft_tronquer(&ent, ylo, yhi);
        if (ent.lo != ylo || ent.hi != yhi) {           /* y non entier : domaine */
            errno = EDOM;
            r->lo = 0;
            r->hi = 0;
            return;
        }
        __ngpcraft_dconv(0x0301, &n, &ent);
        impair = (int)(n & 1L);
        xhi &= 0x7FFFFFFFUL;
    }
    __ngpcraft_logx(&xs, xlo, xhi);
    md.lo = ylo;
    md.hi = yhi;
    __ngpcraft_dconv(0x0201, &xy, &md);
    XMUL(&xs, &xs, &xy);                                /* t = y ln x */
    __ngpcraft_dconv(0x0102, &md, &xs);
    if ((md.hi & 0x7FFFFFFFUL) >= 0x40862000UL) {       /* |t| >= 708 */
        if (md.hi & 0x80000000UL) {
            r->lo = 0;
            r->hi = 0;
        } else {
            r->lo = 0xFFFFFFFFUL;
            r->hi = 0x7FEFFFFFUL;
        }
        if (impair && !(md.hi & 0x80000000UL))
            r->hi ^= 0x80000000UL;
        return;
    }
    /* e^t = 2^k e^r, k = arrondi(t / ln2), r = t - k ln2 */
    XMUL(&xt, &xs, &inv_ln2);
    if (xt.w[4] & 0x8000)
        XSUB(&xt, &xt, &xdemi);
    else
        XADD(&xt, &xt, &xdemi);
    __ngpcraft_dconv(0x0302, &el, &xt);
    __ngpcraft_dconv(0x0203, &xk, &el);
    XMUL(&xt, &xk, &ln2_h);
    XSUB(&xs, &xs, &xt);
    XMUL(&xt, &xk, &ln2_l);
    XSUB(&xs, &xs, &xt);
    xt = ce[17];
    for (i = 16; i >= 0; i--) {
        XMUL(&xt, &xt, &xs);
        XADD(&xt, &xt, &ce[i]);
    }
    __ngpcraft_dconv(0x0102, &md, &xt);
    ldexp(r, md.lo, md.hi, (int)el);
    if (impair)
        r->hi ^= 0x80000000UL;
}
