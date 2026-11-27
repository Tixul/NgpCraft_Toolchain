/* trig() - NgpCraft C library (math.h), written from scratch (C89).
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

/* Noyau : x = k pi/2 + r, |r| <= pi/4 ; sin(r) et cos(r) par Horner (coefficients
 * précalculés, aucune division). quel : 0 = sin, 1 = cos, 2 = sin/cos (tangente). */
static const dbl deux_sur_pi = { 0x6DC9C883UL, 0x3FE45F30UL };
static const dbl pi2_h = { 0x54400000UL, 0x3FF921FBUL };
static const dbl pi2_l = { 0x1A626331UL, 0x3DD0B461UL };
static const dbl demi = { 0x00000000UL, 0x3FE00000UL };
static const dbl un = { 0x00000000UL, 0x3FF00000UL };
static const dbl cs[8] = {
    { 0x55555555UL, 0xBFC55555UL },
    { 0x11111111UL, 0x3F811111UL },
    { 0x1A01A01AUL, 0xBF2A01A0UL },
    { 0xA556C734UL, 0x3EC71DE3UL },
    { 0x67F544E4UL, 0xBE5AE645UL },
    { 0x13A86D09UL, 0x3DE61246UL },
    { 0xE733B81FUL, 0xBD6AE7F3UL },
    { 0x7030AD4AUL, 0x3CE952C7UL }
};
static const dbl cc[8] = {
    { 0x00000000UL, 0xBFE00000UL },
    { 0x55555555UL, 0x3FA55555UL },
    { 0x16C16C17UL, 0xBF56C16CUL },
    { 0x1A01A01AUL, 0x3EFA01A0UL },
    { 0xB7789F5CUL, 0xBE927E4FUL },
    { 0xEFF8D898UL, 0x3E21EED8UL },
    { 0xA8C07C9DUL, 0xBDA93974UL },
    { 0xE733B81FUL, 0x3D2AE7F3UL }
};
static dbl x;
static dbl x2;
static dbl s;
static dbl c;
static dbl t;
static dbl kd;
static long kl;
static int q;
static int qs;
static int qc;

static void calc_sin(void)
{
    int i;
    s.lo = cs[7].lo;
    s.hi = cs[7].hi;
    for (i = 6; i >= 0; i--) {
        MUL(&s, &s, &x2);
        ADD(&s, &s, &cs[i]);
    }
    MUL(&s, &s, &x2);
    MUL(&s, &s, &x);
    ADD(&s, &s, &x);
}

static void calc_cos(void)
{
    int i;
    c.lo = cc[7].lo;
    c.hi = cc[7].hi;
    for (i = 6; i >= 0; i--) {
        MUL(&c, &c, &x2);
        ADD(&c, &c, &cc[i]);
    }
    MUL(&c, &c, &x2);
    ADD(&c, &c, &un);
}

void __ngpcraft_trig(dbl *r, unsigned long lo, unsigned long hi, int quel)
{
    x.lo = lo;
    x.hi = hi;
    q = quel;
    MUL(&t, &x, &deux_sur_pi);
    if (t.hi & 0x80000000UL)
        SUB(&t, &t, &demi);
    else
        ADD(&t, &t, &demi);
    __ngpcraft_dconv(0x0301, &kl, &t);
    __ngpcraft_dconv(0x0103, &kd, &kl);
    MUL(&t, &kd, &pi2_h);
    SUB(&x, &x, &t);
    MUL(&t, &kd, &pi2_l);
    SUB(&x, &x, &t);
    MUL(&x2, &x, &x);
    qs = (int)(kl & 3L);                    /* quart pour le sinus */
    qc = (qs + 1) & 3;                      /* et pour le cosinus */
    /* sin(x) = [s, c, -s, -c][qs] ; cos(x) = [s, c, -s, -c][qc] */
    if (q == 2) {
        calc_sin();
        calc_cos();
        if (qs & 1) {               /* tan = -c / s */
            DIV(&t, &c, &s);
            t.hi ^= 0x80000000UL;
        } else {
            DIV(&t, &s, &c);
        }
    } else {
        if (q == 1)
            qs = qc;
        if (qs & 1) {
            calc_cos();
            t.lo = c.lo;
            t.hi = c.hi;
        } else {
            calc_sin();
            t.lo = s.lo;
            t.hi = s.hi;
        }
        if (qs & 2)
            t.hi ^= 0x80000000UL;
    }
    if ((t.hi & 0x7FF00000UL) == 0) {
        t.lo = 0;
        t.hi = 0;
    }
    r->lo = t.lo;
    r->hi = t.hi;
}
