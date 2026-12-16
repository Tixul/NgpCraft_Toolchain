/* Structure array initialisation in a loop (local counters); px without a product.
   initialisations de gen_tpl : produits u8 x constante dans des champs de structure */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned long u32;
typedef struct { u8 x; u8 y; s8 vx; s16 px; u16 t; u32 sc; } OBJ;
static OBJ o[4];
static void fz_run(void)
{
    u8 n, j = 0;
    for (n = 0; n < 4; n++) {
        o[n].x = (u8)(10 + 40 * n + j); o[n].y = (u8)(3 * n + j); o[n].vx = (s8)(3 - 2 * n + j);
        o[n].px = (s16)(n + j); o[n].t = (u16)(1000 * n + 7 * j); o[n].sc = ((u32)n << 16) + j;
    }
    for (j = 0; j < 4; j++) {
        fz_res[j * 4 + 0] = (u32)o[j].x * 65536UL + (u8)o[j].vx * 256U + o[j].y; fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = (u16)o[j].px; fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = o[j].t; fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = o[j].sc; fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
