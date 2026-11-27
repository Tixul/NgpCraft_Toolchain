/* ldexp() - NgpCraft C library (math.h), written from scratch (C89).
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

/* x * 2^n, sur l'exposant ; trop grand : +/-MAX, trop petit : +0 */
void ldexp(dbl *r, unsigned long lo, unsigned long hi, int n)
{
    long ex = (long)((hi >> 20) & 0x7FFUL);
    if (ex == 0) {
        r->lo = 0;
        r->hi = 0;
        return;
    }
    ex += n;
    if (ex >= 2047) {
        r->lo = 0xFFFFFFFFUL;
        r->hi = (hi & 0x80000000UL) | 0x7FEFFFFFUL;
    } else if (ex <= 0) {
        r->lo = 0;
        r->hi = 0;
    } else {
        r->lo = lo;
        r->hi = (hi & 0x800FFFFFUL) | ((unsigned long)ex << 20);
    }
}
