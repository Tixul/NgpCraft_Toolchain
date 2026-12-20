#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef signed char s8; typedef short s16; typedef unsigned short u16;
static s16 v16; static s16 pad1;
static u16 w16; static u16 pad2;
static s8 v8; static s8 pad3; static s16 pad4;
static void fz_run(void)
{
    unsigned char j;
    pad1 = 0x5A5A; pad2 = 0x5A5A; pad3 = 0x5A; pad4 = 0x5A5A;
    for (j = 0; j < 4; j++) {
        v16 = (s16)(-5 - (s16)j); w16 = (u16)(0xFFF0u + j); v8 = (s8)(-1 - (s16)j);
        { long t = v16; fz_res[j * 4 + 0] = (unsigned long)(t + 1); }             fz_emp[j * 4 + 0] = 0;
        { unsigned long t = w16; t += 5; fz_res[j * 4 + 1] = t; }                 fz_emp[j * 4 + 1] = 0;
        { long t = v8; fz_res[j * 4 + 2] = (unsigned long)(t + 1); }              fz_emp[j * 4 + 2] = 0;
        { long t = v16; fz_res[j * 4 + 3] = (unsigned long)(t * 3); }             fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
