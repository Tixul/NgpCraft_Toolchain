/* copie de structure o[n] = init[n] dans une boucle (init const) : forme minimale */
#include "game.h"
unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
typedef struct { unsigned char x; unsigned char y; signed char vx; short px; unsigned short t; unsigned long sc; } OBJ;
static OBJ o[4];
static const OBJ init[4] = { {10, 0, 3, -150, 0, 0UL}, {50, 3, 1, -50, 1000, 65536UL}, {90, 6, -1, 50, 2000, 131072UL}, {130, 9, -3, 150, 3000, 196608UL} };
static void fz_run(void)
{
    unsigned char j, n;
    for (j = 0; j < 4; j++) {
        for (n = 0; n < 4; n++)
            o[n] = init[n];
        fz_res[j * 2 + 0] = o[j].x + (unsigned long)o[j].t * 256UL;
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = o[j].sc;
        fz_emp[j * 2 + 1] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
