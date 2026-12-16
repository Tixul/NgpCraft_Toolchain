/* Logical loop conditions with side effects (calls, n++) in operands, plus continue/break and a for step. */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef short s16;
static u8 n, trace, k;
static s16 x1, y1;
static u8 f(u8 v) { trace = (u8)(trace * 3 + v); return v & 1; }
static u8 g(u8 v) { trace = (u8)(trace * 5 + v); n++; return v > 2; }
static void fz_run(void)
{
    static u8 j;
    for (j = 0; j < 4; j++) {
        u8 r = 0, it;
        n = 0; trace = 0; k = 0;
        x1 = (s16)(j - 1); y1 = (s16)(3 - j);
        it = 0;
        while ((f((u8)(j + it)) || g(it)) && (x1 < 6 || y1 > 0)) { x1++; y1--; if (++it > 9) break; }
        r = (u8)(r * 7 + it);
        it = 0;
        while (it < 12 && ((n++ & 1) || f(it)) || (k++ < 2)) { it++; if (it & 2) continue; trace++; }
        r = (u8)(r * 7 + it);
        for (it = 0; (it < 5 || f(j)) && (g(it) || it < 3); it++) { if (it > 7) break; if (it == 1) continue; n += 2; }
        r = (u8)(r * 7 + it);
        it = 0;
        do { it++; if (it == 2) continue; trace = (u8)(trace + it); } while ((it < 4 || n++ < 3) && (f(it) || it < 6));
        r = (u8)(r * 7 + it);
        it = 0;
        while (f(it) || g((u8)(it + j)) || it < 2) { if (++it > 8) break; }
        r = (u8)(r * 7 + it);
        fz_res[j * 4 + 0] = r; fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = n; fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = trace; fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = (u8)(x1 + y1 + k); fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
