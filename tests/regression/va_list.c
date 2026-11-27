/* Regression: va_start(ap, n) then a call with the va_list (the compiler crashed, then `ap`
   was read from a register never set); byte arithmetic passed as a variable argument. */
#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;

typedef char *va_list;
#define va_start(ap, last) (ap = (char *)&last + sizeof(last))
#define va_arg(ap, T) (*(T *)((ap += sizeof(T)) - sizeof(T)))

static int vsom(int n, va_list ap)
{
    int s = 0;
    while (n-- > 0)
        s += va_arg(ap, int);
    return s;
}

static int som(int k, int n, ...)
{
    va_list ap;
    int r;
    va_start(ap, n);
    r = vsom(n, ap) + k;
    return r;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        fz_res[j * 8 + 0] = (unsigned long)som(j, 3, 10, 20 + j, 300);
        fz_res[j * 8 + 1] = (unsigned long)som(100, 2, j * 7, 5);
    }
    fz_fait = 0x5A;
}

void ngc_game_init(void)
{
    fz_fait = 0;
    fz_run();
}

void ngc_game_tick(void)
{
}
