/* CORRECTNESS (F38): `d = (u32)&buf[w - 1u] - (u32)buf` after a first block of the same shape: the second
   `(u32)buf` was a SPILLED copy of an address already held in XWA; the elided copy never wrote its stack slot
   and the subtraction read that slot (shared with `w`): `sub XBC,(XSP)` gave buf - 1 instead of w - 1.
   Expected for j=0..3: [0] (u16)d1 = j   [1] (d1 >> 16) & 0xFF = 0   [2] d2 = j - 1 (0xFFFFFFFF for j=0)
   [3] = 0 */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned short u16; typedef unsigned char u8; typedef unsigned long u32;
static u8 buf[4]; static u16 w;
static void fz_run(void)
{
    u8 j;
    for (j = 0; j < 4; j++) {
        u32 d;
        w = (u16)(j + 1u);
        d = (u32)&buf[w - 1u] - (u32)buf;
        fz_res[j * 4 + 0] = (u16)d; fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = (d >> 16) & 0xFFu; fz_emp[j * 4 + 1] = 0;
        w = j;
        d = (u32)&buf[w] - (u32)buf;
        fz_res[j * 4 + 2] = d; fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = 0; fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
