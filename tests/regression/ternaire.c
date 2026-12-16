/* Constant ternaries whose target lives on the stack across calls (Bresenham-style line, both directions). */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef short s16; typedef unsigned short u16;
static u16 acc, n;
static void plot(s16 x, s16 y, u16 c) { acc = (u16)(acc * 7u + (u16)x * 3u + (u16)y + c); n++; }
static void tline(s16 x1, s16 y1, s16 x2, s16 y2, u16 c)
{
    s16 dx, dy, inx, iny, e;
    dx = x2 - x1;
    dy = y2 - y1;
    inx = dx > 0 ? 1 : -1;
    iny = dy > 0 ? 1 : -1;
    dx = dx < 0 ? -dx : dx;
    dy = dy < 0 ? -dy : dy;
    e = dy - dx;
    while (x1 != x2) {
        plot(x1, y1, c);
        if (e >= 0) { y1 += iny; e -= dx; }
        e += dy;
        x1 += inx;
    }
}
static void fz_run(void)
{
    static unsigned char j;
    static const s16 pts[4][4] = { { 0, 0, 20, 7 }, { 30, 5, 2, 19 }, { 9, 40, 25, 3 }, { 50, 50, 10, 49 } };
    for (j = 0; j < 4; j++) {
        acc = j; n = 0;
        tline(pts[j][0], pts[j][1], pts[j][2], pts[j][3], (u16)(j + 1));
        fz_res[j * 4 + 0] = acc; fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = n; fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = 0; fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = 0; fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
