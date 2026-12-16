#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned long u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u32 a; u32 b; u8 c; u8 d; u16 e; } D;
#define W (*(volatile u16 *)0x5E00)
#define L (*(volatile u32 *)0x5E04)
#define B (*(volatile u8 *)0x5E08)
#define S (*(D *)0x5E10)
static u32 gx; static u16 gy;
static void fz_run(void)
{
    u8 j, k;
    for (j = 0; j < 4; j++) {
        gx = 0x0001FFFFul + j; gy = 0x8001 + j;
        W = 0x1234; L = 0xFFFFFFFFul; B = 0x10;
        S.a = 0xFFFFFFFFul; S.b = 0xFFFFFFFFul; S.c = 0xFF; S.d = 0xFF; S.e = 0xFFFF;
        S.a = 0; S.b = 0x12345678ul; S.c = 3; S.e = 9;
        fz_res[j * 8 + 0] = S.a; fz_res[j * 8 + 1] = S.b; fz_res[j * 8 + 2] = S.c; fz_res[j * 8 + 3] = S.e;
        L = 0;
        for (k = 0; k <= j; k++) {
            W |= 0x0300; W &= 0xFEFF; W ^= 0x1001;
            L |= 0x10000ul; L += 0xFFFFul; L -= 0x12345ul; L += 5; L &= 0xFF0FFFFFul; L += gx; L ^= gx;
            W += gy; B |= 0x81;
            S.a += gx; S.d += 2; S.b -= 0x10001ul;
        }
        fz_res[j * 8 + 4] = ((u32)W << 16) | ((u32)B << 8) | S.d;
        fz_res[j * 8 + 5] = L;
        fz_res[j * 8 + 6] = S.a;
        fz_res[j * 8 + 7] = S.b;
        for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
