#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned long u32; typedef unsigned short u16; typedef unsigned char u8; typedef short s16;
typedef u16 (*Kernel)(u16);
#define R8(a) (*(volatile u8 *)(a))
#define R16(a) (*(volatile u16 *)(a))
#define R32(a) (*(volatile u32 *)(a))
static const u8 COUNTS[] = {128, 96, 95, 65};
static const signed char SC[] = {-3, 5, -128, 127};
static u32 g1, g2, g3, g4;
static u16 gv;
static u8 octets[4];
static u16 k_a(u16 x) { return (u16)(x * 3 + 1); }
static u16 k_b(u16 x) { return (u16)(x ^ 0x5A5A); }
static u16 k_c(u16 x) { return (u16)(x + 0x1000); }
static Kernel table[3];
static void st32(u8 *p) { R32(0x5E44) = *p; }
static void remplir(void)
{
    u16 i, j; u32 a = g1, b = g2, c = g3, d = g4;
    for (j = 0; j < 4; ++j) for (i = 0; i < 4; ++i) {
        R16(0x5E00 + (j * 4 + i) * 2) = 0; R16(0x5E20 + (j * 4 + i) * 2) = (u16)(338u + ((i / 2 + j / 3) & 7));
    }
    g1 = a + b; g2 = c + d; g3 = a ^ c; g4 = b - d;
}
static void put_cell(u16 plane, u16 cell, u16 entry)
{
    u16 addr;
    addr = (u16)(0x5E80 + (plane << 5) + ((cell & 3) << 1) + ((cell >> 2) << 3));
    R16(addr) = entry; R16(addr + 2) = entry;
}
static void fz_run(void)
{
    u8 j, k;
    u16 x, y, m, s;
    s16 z;
    Kernel fn;
    table[0] = k_a; table[1] = k_b; table[2] = k_c;
    for (j = 0; j < 4; j++) {
        g1 = 0x10001ul * j; g2 = 0x20002ul + j; g3 = 0x30003ul; g4 = 7;
        for (k = 0; k < 64; k++) R8(0x5E00 + k) = 0xEE;
        for (k = 0; k < 32; k++) R8(0x5E80 + k) = 0xEE;
        remplir();
        fz_res[j * 8 + 0] = R16(0x5E20 + j * 2) | ((u32)R16(0x5E26) << 16);
        fz_res[j * 8 + 1] = R16(0x5E00 + j * 2) | ((u32)R16(0x5E3E) << 16);
        R16(0x5E40) = COUNTS[j]; R16(0x5E42) = SC[j];
        octets[0] = (u8)(0xF0 + j); R32(0x5E44) = 0xFFFFFFFFul; st32(&octets[0]);
        fz_res[j * 8 + 2] = R16(0x5E40) | ((u32)R16(0x5E42) << 16);
        fz_res[j * 8 + 3] = R32(0x5E44);
        gv = (R32(0x5E44) == 0xF1) ? 1 : 0; R32(0x5E48) = j;
        s = (R32(0x5E48) == 0); m = (R16(0x5E40) > 100);
        fz_res[j * 8 + 4] = (u32)gv | ((u32)s << 8) | ((u32)m << 16);
        m = (u16)(j + 3); x = (u16)(1000 + j * 77); y = (u16)(5000 - j); z = (s16)(-700 + j);
        x %= m; y /= m; z /= (s16)m;
        fz_res[j * 8 + 5] = x | ((u32)y << 8) | ((u32)(u16)z << 16);
        fn = (j & 1) ? table[j >> 1] : table[2 - (j >> 1)];
        fz_res[j * 8 + 6] = fn((u16)(j * 100));
        put_cell(j & 1, (u16)(j * 3 + 1), (u16)(0x100 + j));
        fz_res[j * 8 + 7] = R16(0x5E80 + ((j & 1) << 5) + (((j * 3 + 1) & 3) << 1) + ((((u16)(j * 3 + 1)) >> 2) << 3))
                            | ((u32)R16(0x5E80) << 16);
        fz_emp[j * 8 + 0] = 0; fz_emp[j * 8 + 1] = 0; fz_emp[j * 8 + 2] = 0; fz_emp[j * 8 + 3] = 0;
        fz_emp[j * 8 + 4] = 0; fz_emp[j * 8 + 5] = 0; fz_emp[j * 8 + 6] = 0; fz_emp[j * 8 + 7] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
