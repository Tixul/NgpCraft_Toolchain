/* Packet 281 (F47): a 32-bit accumulator compounded with a value read through a pointer (`k += *p;`, p to u8,
   s8 or u16): the byte case emitted `add XHL,WA` (refused by the assembler), a u16 source read four bytes,
   and a u32 destination in memory (`Rg += *w;`) was updated on 16 bits only (carry and sign lost).
   Expected: same as the vendor compiler. */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef unsigned long u32;
static u8 ta[8]; static s8 ts[8]; static u16 tw[8]; static u8 gcount; static u32 Rg;
static void h(u8 i) { gcount = (u8)(gcount + i); }
static void fz_run(void)
{
    u8 j, i;
    for (j = 0; j < 8; j++) { ta[j] = (u8)(0xF0 + j); ts[j] = (s8)(-100 + j * 3); tw[j] = (u16)(0xFFF0u - j); }
    for (j = 0; j < 4; j++) {
        u32 k = 0x00010005UL; u32 m = 0x7FFFFFF0UL; u32 n = 3;
        u8 *p = &ta[j]; s8 *q = &ts[j]; u16 *w = &tw[j];
        Rg = 0x0000FFF0UL;
        for (i = 0; i < 3; i++) {
            h(i);
            k += *p; m -= *q; n += *w;
            Rg += *w; Rg -= *q;          /* destination u32 EN MÉMOIRE : retenue et signe (F47 b) */
            p++; q++; w++;
        }
        fz_res[j * 4 + 0] = k; fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = m; fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = n; fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = Rg + gcount; fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
