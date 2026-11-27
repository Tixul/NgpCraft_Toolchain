/* Regression: sizeof(struct S), struct T with a struct S s[3] field, struct T * pointer,
   sizeof passed to an unsigned long parameter. */
#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;

struct S { char a[6]; };
struct T { long x; struct S s[3]; };
static struct T gt[2];
static struct T *pt;

static unsigned long g2(unsigned long a, int b)
{
    return a * 16UL + (unsigned long)b;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 1; j++) {
        fz_res[j * 8 + 0] = g2(sizeof(struct S), 3);
        fz_res[j * 8 + 1] = g2(sizeof(struct T) * 2, sizeof(struct S));
        pt = &gt[0];
        pt++;
        fz_res[j * 8 + 2] = (unsigned long)(pt == &gt[1]);
        fz_res[j * 8 + 3] = (unsigned long)((char *)pt - (char *)&gt[0]);
        fz_res[j * 8 + 4] = sizeof(gt);
        fz_res[j * 8 + 5] = (unsigned long)((char *)&gt[1].s[2] - (char *)&gt[0]);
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
