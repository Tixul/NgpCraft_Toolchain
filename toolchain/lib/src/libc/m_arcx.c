/* Long double kernels of atan / asin / acos / atan2 - NgpCraft C library (math.h), written from scratch.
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
extern void sqrt(dbl *r, unsigned long lo, unsigned long hi);

/* __ngpcraft_atanx(r, t) : atan(t) en long double, t >= 0.
 * t > 1 : pi/2 - atan(1/t) ; puis c = j/8 le plus proche (j = 0..8) et
 * atan(t) = atan(c) + atan(z), z = (t - c) / (1 + t c), |z| <= 1/16 : 9 termes de la série
 * suffisent pour 64 bits. Constantes en long double (calculées à 200 bits, arrondies au pair). */
static const ldbl xun = { { 0x0000, 0x0000, 0x0000, 0x8000, 0x3FFF } };
static const ldbl xhuit = { { 0x0000, 0x0000, 0x0000, 0x8000, 0x4002 } };
static const ldbl xdemi = { { 0x0000, 0x0000, 0x0000, 0x8000, 0x3FFE } };
static const ldbl xpi_2 = { { 0xC235, 0x2168, 0xDAA2, 0xC90F, 0x3FFF } };
static const ldbl atan_j8[8] = {
    { { 0x6E33, 0x617B, 0xD4D5, 0xFEAD, 0x3FFB } }, { { 0xEB15, 0x6406, 0xAFC9, 0xFADB, 0x3FFC } },
    { { 0x8474, 0x26F7, 0xCA0F, 0xB7B0, 0x3FFD } }, { { 0x7B45, 0x0DDA, 0x382B, 0xED63, 0x3FFD } },
    { { 0x9F9B, 0xF7F5, 0x5D5E, 0x8F00, 0x3FFE } }, { { 0x0924, 0x34F7, 0x7D19, 0xA4BC, 0x3FFE } },
    { { 0x9E74, 0xC231, 0x3E2B, 0xB805, 0x3FFE } }, { { 0xC235, 0x2168, 0xDAA2, 0xC90F, 0x3FFE } }
};
/* 1 / (2k + 1), k = 0..8 */
static const ldbl cl[9] = {
    { { 0x0000, 0x0000, 0x0000, 0x8000, 0x3FFF } }, { { 0xAAAB, 0xAAAA, 0xAAAA, 0xAAAA, 0x3FFD } },
    { { 0xCCCD, 0xCCCC, 0xCCCC, 0xCCCC, 0x3FFC } }, { { 0x9249, 0x4924, 0x2492, 0x9249, 0x3FFC } },
    { { 0xE38E, 0x8E38, 0x38E3, 0xE38E, 0x3FFB } }, { { 0x2E8C, 0xE8BA, 0x8BA2, 0xBA2E, 0x3FFB } },
    { { 0x9D8A, 0x89D8, 0xD89D, 0x9D89, 0x3FFB } }, { { 0x8889, 0x8888, 0x8888, 0x8888, 0x3FFB } },
    { { 0xF0F1, 0xF0F0, 0xF0F0, 0xF0F0, 0x3FFA } }
};
static ldbl t;
static ldbl c;
static ldbl z;
static ldbl z2;
static ldbl p;
static ldbl q;
static long jl;
static dbl sd;

void __ngpcraft_atanx(ldbl *r, const ldbl *tp)
{
    int inverse = 0;
    int j;
    int k;
    t = *tp;
    if ((t.w[4] & 0x7FFF) == 0) {              /* atan(0) = 0 */
        *r = t;
        return;
    }
    if ((t.w[4] & 0x7FFF) >= 0x3FFF) {         /* t >= 1 */
        XDIV(&t, &xun, &t);
        inverse = 1;
    }
    XMUL(&c, &t, &xhuit);
    XADD(&c, &c, &xdemi);
    __ngpcraft_dconv(0x0302, &jl, &c);         /* j = arrondi(8 t), 0..8 */
    j = (int)jl;
    if (j == 0) {
        z = t;
    } else {
        __ngpcraft_dconv(0x0203, &c, &jl);
        XDIV(&c, &c, &xhuit);                  /* c = j / 8 (exact) */
        XSUB(&z, &t, &c);
        XMUL(&q, &t, &c);
        XADD(&q, &q, &xun);
        XDIV(&z, &z, &q);
    }
    XMUL(&z2, &z, &z);
    p = cl[8];
    for (k = 7; k >= 0; k--) {
        XMUL(&p, &p, &z2);
        if (k & 1)
            XSUB(&p, &p, &cl[k]);              /* p = (-1)^k / (2k+1) + z^2 p */
        else
            XADD(&p, &p, &cl[k]);
    }
    XMUL(&p, &p, &z);                          /* atan(z) */
    if (j)
        XADD(&p, &p, &atan_j8[j - 1]);
    if (inverse)
        XSUB(&p, &xpi_2, &p);
    *r = p;
}

/* __ngpcraft_sqrtx(r, v) : racine en long double, v >= 0 : celle du double, puis une étape
 * de Newton (s + v / s) / 2. */
void __ngpcraft_sqrtx(ldbl *r, const ldbl *vp)
{
    q = *vp;
    if ((q.w[4] & 0x7FFF) == 0) {
        *r = q;
        return;
    }
    __ngpcraft_dconv(0x0102, &sd, &q);
    sqrt(&sd, sd.lo, sd.hi);
    __ngpcraft_dconv(0x0201, &c, &sd);
    XDIV(&p, &q, &c);
    XADD(&p, &p, &c);
    XMUL(&p, &p, &xdemi);
    *r = p;
}
