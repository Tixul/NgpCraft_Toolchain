/* CORRECTNESS (F35): `x16 op= v8` with v8 a named s8/u8 scalar => before packet 278, `ld WA,(_v8)` read 16 bits
   at the byte's address (the neighbour became the high byte), without extension. thc: `ld A,(_v8) ; exts WA`.
   The neighbours hold 0x5A so the fault shows. Expected for j=0..3 (s8v = -100 + j, u8v = 0xF0 + j):
   [0] g16 = -300 ; g16 -= s8v  => -200 - j          [1] u16v = 0x1000 ; u16v += s8v => 0x1000 - 100 + j
   [2] g16 = 7 ; g16 += x (param s8 = s8v)  => s8v + 7   [3] g16 = 0 ; g16 -= u8v => -(0xF0 + j) */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef signed char s8; typedef short s16; typedef unsigned short u16; typedef unsigned char u8;
static s16 g16; static u16 u16v;
static s8 s8v; static s8 pad1;
static u8 u8v; static u8 pad2;
static void fz_ajout(s8 x) { g16 += x; }
static void fz_run(void)
{
    unsigned char j;
    pad1 = 0x5A; pad2 = 0x5A;
    for (j = 0; j < 4; j++) {
        s8v = (s8)(-100 + (s16)j); u8v = (u8)(0xF0u + j);
        g16 = -300; g16 -= s8v;   fz_res[j * 4 + 0] = (unsigned long)(long)g16;   fz_emp[j * 4 + 0] = 0;
        u16v = 0x1000; u16v += s8v; fz_res[j * 4 + 1] = u16v;                   fz_emp[j * 4 + 1] = 0;
        g16 = 7; fz_ajout(s8v);   fz_res[j * 4 + 2] = (unsigned long)(long)g16;   fz_emp[j * 4 + 2] = 0;
        g16 = 0; g16 -= u8v;      fz_res[j * 4 + 3] = (unsigned long)(long)g16;   fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
