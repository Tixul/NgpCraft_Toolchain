#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned long u32; typedef unsigned short u16; typedef unsigned char u8;
typedef signed long s32;
static u32 g_l[4];
/* g : produits 32 bits par (2^p +- 1) 2^k, valeurs vivantes dans tous les registres de travail */
static u32 m1(u32 r, u16 w, u8 n)
{
    u32 a = r, b = r ^ 0x5a5a5a5aUL, c = (u32)w << 3, d = (u32)n * 7u;
    u8 i;
    for (i = 0; i < n; i++) {
        a = a * 3u + w;
        b = b * 7u - i;
        c = c * 12u + (u32)(a >> 9);
        d = d * 255u ^ b;
        g_l[i & 3] = a + b + c + d;
    }
    return a ^ (b << 1) ^ (c >> 2) ^ d;
}
static s32 m2(s32 x, s32 y, u8 n)
{
    s32 s = 0; u8 i;
    for (i = 0; i < n; i++) {
        s += x * 5 - y * 9;
        x = x * 31 + i;
        y = y * 24 - x;
    }
    return s + x + y;
}
static void fz_run(void)
{
    u8 j, k;
    for (j = 0; j < 4; j++) {
        fz_res[j * 8 + 0] = m1(0x12345678UL + j * 0x1111UL, (u16)(j * 777u + 1u), (u8)(j + 3u));
        fz_res[j * 8 + 1] = g_l[0] + g_l[1];
        fz_res[j * 8 + 2] = g_l[2] ^ g_l[3];
        fz_res[j * 8 + 3] = (u32)m2((s32)(0x7000 - j * 0x3000L), (s32)(-12345L + j * 9999L), (u8)(j + 2u));
        fz_res[j * 8 + 4] = 0; fz_res[j * 8 + 5] = 0; fz_res[j * 8 + 6] = 0; fz_res[j * 8 + 7] = 0;
        for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
