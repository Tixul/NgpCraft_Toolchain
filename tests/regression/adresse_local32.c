#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16; typedef long s32; typedef unsigned long u32;
typedef struct { u8 a; s16 b; u32 c; } ST;
static u8 tab[8];
static u32 mix(u8 a, s16 b, u32 c, s8 d, u8 *p) { return ((u32)a << 24) + ((u32)(s32)b << 8) + c + (u32)(s32)d + (u32)(p - tab); }
static s16 mix2(s8 a, u8 b, s8 c, u16 d) { return (s16)(a * 100 + b * 10 + c) + (s16)d; }
static ST fabrique(u8 j) { ST s; s.a = (u8)(j + 1); s.b = (s16)(-300 * (s16)j); s.c = 0x01020304UL + ((u32)j << 16); return s; }
static u32 somme(ST s) { return (u32)s.a + ((u32)(u16)s.b << 8) + s.c; }
static u8 fa(u8 x) { return (u8)(x + 3); } static u8 fb(u8 x) { return (u8)(x * 5); }
typedef u8 (*FN)(u8); static const FN tf[2] = { fa, fb };
static u16 fact(u8 n) { return n <= 1 ? 1 : (u16)(n * fact((u8)(n - 1))); }
static void sortie(u8 *pa, s16 *pb, u32 *pc, u8 j) { *pa = (u8)(j * 3); *pb = (s16)(-j); *pc = 0xCAFE0000UL + j; }

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        u32 r = 0;
        { u8 a; s16 b; u32 c; sortie(&a, &b, &c, j); r = (u32)a + ((u32)(u16)b << 8) + c; }; fz_res[j * 4 + 0] = r; fz_emp[j * 4 + 0] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
