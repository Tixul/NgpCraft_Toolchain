/* CORRECTNESS (F40, since 237 at least): a STRUCT passed BY VALUE from a global (`som(g)`), through a pointer
   (`som(*gp)`) or straight from a call returning a struct (`som(fab(j))`, `som2(1, fab(j), 2)`) pushed 2 or 4
   bytes (or the buffer ADDRESS) while the caller then removed sizeof(ST) bytes: stack out of sync.
   thc2 reserves the room and block-copies the struct. */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef unsigned long u32;
typedef struct { u8 a; s16 b; u32 c; } ST;
static ST g; static ST *gp;
static ST fab(u8 j)
{
    ST s;
    s.a = (u8)(j + 1); s.b = (s16)(-(s16)j * 100); s.c = ((u32)j << 16) + 7;
    return s;
}
static u32 som(ST s) { return s.a + ((u32)(u16)s.b << 4) + s.c; }
static u32 som2(u8 x, ST s, u8 y) { return ((u32)x << 10) + som(s) + y; }
static void fz_run(void)
{
    u8 j;
    gp = &g;
    for (j = 0; j < 4; j++) {
        g.a = (u8)(0x40 + j); g.b = (s16)(j * 3 - 5); g.c = 0x01020304UL + j;
        fz_res[j * 4 + 0] = som(g);            fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = som(*gp) + 1;      fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = som(fab(j));       fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = som2(1, fab((u8)(j + 2)), 2); fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
