/* Mixed && / || in an if condition, with side effects (calls, n++) in every operand. */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef short s16;
static u8 n, trace;
static s16 x1, y1, x2, y2;
static u8 f(u8 v) { trace = (u8)(trace * 3 + v); return v & 1; }
static u8 g(u8 v) { trace = (u8)(trace * 5 + v); n++; return v > 2; }
static void fz_run(void)
{
    static u8 j;
    for (j = 0; j < 4; j++) {
        u8 r = 0;
        n = 0; trace = 0;
        x1 = (s16)(j - 1); y1 = (s16)(2 - j); x2 = (s16)(j * 50); y2 = (s16)(130 - j * 40);
        if ((f(j) || g(j)) && (g((u8)(j + 1)) || f((u8)(j + 2)))) r |= 1;
        if ((x1 < 0 || y1 < 0 || x1 > 127 || y1 > 127) && (x2 < 0 || y2 < 0 || x2 > 127 || y2 > 127)) r |= 2;
        if ((n++ > 1 || f(j)) && g(j)) r |= 4; else r |= 8;
        if (f(j) && (g(j) || n++ == 3)) r |= 16;
        fz_res[j * 4 + 0] = r; fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = n; fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = trace; fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = (u8)(x1 + y2); fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
