/* Sums with several constants: 16-bit wrap, signed int, byte terms (not merged), side-effect order, array index. */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef short s16;
static u8 tab[600];
static u16 trace;
static u16 f(u16 v) { trace = (u16)(trace * 3u + v); return v; }
static u16 g(u16 v) { trace = (u16)(trace * 5u + v); return (u16)(v + 1u); }
static void fz_run(void)
{
    static u8 j;
    u16 i;
    for (i = 0; i < 600u; i++) tab[i] = (u8)(i * 7u);
    for (j = 0; j < 4; j++) {
        u16 x = (u16)(0xFFE0u + j * 0x11u), r;
        s16 s = (s16)(j * 300 - 500);
        u8 b = (u8)(250u + j);
        trace = 0;
        r = 2u + x * 3u + 0x16;                       /* wraps over 0xFFFF */
        r = (u16)(r + (u16)(s + 40 + s + -7));        /* signed int terms */
        r = (u16)(r + (u8)(b + 3 + 4));               /* byte terms: computed on 8 bits, not merged */
        r = (u16)(r + 1u + f(j) + 2u + g(j) + 3u);    /* calls keep their order */
        fz_res[j * 4 + 0] = r; fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = trace; fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = tab[2u + (u16)j * 64u + 0x16]; fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = tab[1u + (u16)(j + 5u) * 50u + 0x20 + 0x11]; fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
