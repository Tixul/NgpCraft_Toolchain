#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned long u32; typedef unsigned short u16; typedef unsigned char u8;
struct S { u32 a; u16 b; u32 c; };
static u32 G1, G2, G3; static u16 g16; static u32 bruit;
static void salir(void) { u8 k; for (k = 0; k < 3; k++) bruit = bruit * 5 + 0x12345678ul; }
static void fz_run(void)
{
    struct S s; u8 j; u32 x, y, t, v, w, d;
    G1 = 0x1234FFF0ul; G2 = 0x00018001ul; G3 = 0x7FFF8001ul; g16 = 0xBEEF; bruit = 1;
    x = G3; y = G3 >> 3;
    for (j = 0; j < 4; j++) {
        s.a = G1 + j; s.b = g16; s.c = G2 << j;
        t = s.a + x; v = y ^ s.c; w = x - s.a; d = s.c - s.a;
        salir();
        fz_res[j * 4 + 0] = t; fz_res[j * 4 + 1] = v; fz_res[j * 4 + 2] = w; fz_res[j * 4 + 3] = d;
        fz_emp[j * 4 + 0] = 0; fz_emp[j * 4 + 1] = 0; fz_emp[j * 4 + 2] = 0; fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
