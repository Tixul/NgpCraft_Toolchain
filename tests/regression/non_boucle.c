/* Negated leaves in logical loop conditions (while, for, do-while), with side effects and mixed && / ||. */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16;
static u8 spr[64];
static u8 n;
static u8 f(u8 v) { n++; return (u8)(v & 3u); }
static void fz_run(void)
{
    static u8 j;
    u8 k;
    for (k = 0; k < 64u; k++) spr[k] = (u8)((k * 37u) ^ 0x5Au);
    for (j = 0; j < 4; j++) {
        u8 i, a = 0, b = 0;
        const u8 *o = spr + j;
        n = 0;
        for (i = 0; i < 14u && !(*o & 0x18u); i++, o += 4) ;
        while (!f((u8)(a + j)) || (a < 3u && !(spr[a] & 1u))) { if (++a > 20u) break; }
        do { b++; } while (!(spr[(u8)(b * 5u) & 63u] & 0x40u) && b < 30u);
        fz_res[j * 4 + 0] = i; fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = a; fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = b; fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = n; fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
