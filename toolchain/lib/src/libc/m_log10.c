/* log10() - NgpCraft C library (math.h), written from scratch (C89).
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

/* log10(x) = ln(x) / ln(10) en long double (noyau m_logx.c), un seul arrondi vers double ;
 * x <= 0 : comme log (EDOM, -MAX). */
typedef struct {
    unsigned short w[5];
} ldbl;
void __ngpcraft_xop(unsigned int op, ldbl *dst, const ldbl *a, const ldbl *b);
void __ngpcraft_logx(ldbl *r, unsigned long xlo, unsigned long xhi);
static const ldbl inv_ln10 = { { 0x7195, 0x3728, 0xD8A9, 0xDE5B, 0x3FFD } };
static ldbl a;

void log10(dbl *r, unsigned long lo, unsigned long hi)
{
    if ((hi & 0x7FF00000UL) == 0 || (hi & 0x80000000UL)) {
        errno = EDOM;
        r->lo = 0xFFFFFFFFUL;           /* log(0) : -MAX */
        r->hi = 0xFFEFFFFFUL;
        return;
    }
    __ngpcraft_logx(&a, lo, hi);
    __ngpcraft_xop(2, &a, &a, &inv_ln10);
    __ngpcraft_dconv(0x0102, r, &a);
}
