/* tronquer() - NgpCraft C library (math.h), written from scratch (C89).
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

/* troncature vers zéro, sur les bits (exacte) ; masque construit en boucle (pas de
 * décalage d'une constante par une variable, pas d'appel interne : voir README) */
void __ngpcraft_tronquer(dbl *r, unsigned long lo, unsigned long hi)
{
    int e = (int)((hi >> 20) & 0x7FFUL) - 1023;
    int n;
    unsigned long m = 0;
    if (e < 0) {
        r->lo = 0;
        r->hi = 0;
        return;
    }
    if (e >= 52) {
        r->lo = lo;
        r->hi = hi;
        return;
    }
    n = 52 - e;                             /* bits de fraction à effacer (1..52) */
    if (n >= 32) {
        n -= 32;
        while (n-- > 0)
            m = m + m + 1UL;
        r->lo = 0;
        r->hi = hi & ~m;
    } else {
        while (n-- > 0)
            m = m + m + 1UL;
        r->lo = lo & ~m;
        r->hi = hi;
    }
}
