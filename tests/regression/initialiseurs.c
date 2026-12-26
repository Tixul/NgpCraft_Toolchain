#include "game.h"
unsigned long fz_res[128];
unsigned long fz_emp[128];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
typedef u8 (*Fn)(u8);
static u8 un(u8 x) { return (u8)(x + 1); }
static u8 deux(u8 x) { return (u8)(x * 3); }
typedef union { u8 o[4]; u32 l; u16 m[2]; } Un;
typedef union { u8 c; u32 l; } Up;
typedef struct { u8 a; Un u; u8 z; } Su;
typedef struct { u8 a; Up u[2]; u16 z; } Sv;
typedef struct { u8 a : 3; u8 b : 5; u16 c : 9; u16 d : 7; } Bi;
typedef struct { u8 t; u8 a : 2; u8 : 3; u8 b : 2; u16 p : 4; u16 : 0; u16 q : 12; s16 r : 5; u8 w; } Bj;
typedef struct { u8 n; Fn f[2]; u8 m; } Sf;
typedef struct { u8 m[2][3]; s16 k; } Sm;
typedef struct { u8 a; s8 b; u16 c; s16 d; u32 e; } Sx;
typedef struct { u8 a, b, c; } S3;
typedef struct { S3 x; u8 y; S3 z[2]; } Sn;
typedef union { u16 m; struct { u8 b, h; } o; } Uo;
static const Un g0[2] = { { { 1, 2, 3, 4 } }, { { 5, 6 } } };
static const Up g1[] = { { 7 }, { 8 }, { 9 } };
static const Su g2[2] = { { 1, { { 2, 3, 4, 5 } }, 6 }, { 7, { { 8, 9, 10, 11 } }, 12 } };
static const Sv g3[2] = { { 1, { { 2 }, { 3 } }, 0x1234 }, { 4, { { 5 }, { 6 } }, 0x5678 } };
static const Bi g4[2] = { { 5, 17, 300, 99 }, { 2, 30, 411, 5 } };
static const Bj h4[2] = { { 9, 1, 2, 11, 3000, -3, 77 }, { 8, 3, 1, 6, 1234, 9, 66 } };
static const Sf g5[2] = { { 1, { un, deux }, 2 }, { 3, { deux, un }, 4 } };
static const Sm g6[2] = { { { { 1, 2, 3 }, { 4, 5, 6 } }, -7 }, { { { 8, 9 }, { 10 } }, 11 } };
static const Sx g7[2] = { { 255, -5, 65535u, -300, 0x12345678ul }, { 'a', 'b' - 'a', 40000u, -1, 100000ul } };
static const Sn g8[2] = { { { 1, 2, 3 }, 4, { { 5, 6, 7 }, { 8, 9, 10 } } }, { { 11, 12, 13 }, 14, { { 15, 16, 17 }, { 18 } } } };
static const Uo g9[3] = { { 0x1122 }, { 0x3344 }, { 0x5566 } };
static const u32 g10[2][3] = { { 1, 70000ul }, { 3 } };
static const char g11[2][6] = { "abc", "defgh" };
static const S3 g12[3] = { 1, 2, 3, 4, 5, 6, 7 };
static u32 f0(u8 j) { return g0[j & 1].l; }
static u32 f1(u8 j) { return g0[j & 1].m[j >> 1 & 1]; }
static u32 f2(u8 j) { return g1[j % 3].l; }
static u32 f3(u8 j) { return g2[j & 1].u.l + g2[j & 1].z; }
static u32 f4(u8 j) { return g3[j & 1].u[j >> 1 & 1].l + ((u32)g3[j & 1].z << 8); }
static u32 f5(u8 j) { return (u32)g4[j & 1].a + ((u32)g4[j & 1].b << 8) + ((u32)g4[j & 1].c << 16); }
static u32 f6(u8 j) { return g4[j & 1].d + ((u32)h4[j & 1].b << 8) + ((u32)h4[j & 1].q << 16) + ((u32)h4[j & 1].a << 12) + h4[j & 1].w + ((u32)h4[j & 1].p << 28) + (u32)(s32)h4[j & 1].r; }
static u32 f7(u8 j) { return g5[j & 1].f[j >> 1 & 1](j) + ((u32)g5[j & 1].m << 8); }
static u32 f8(u8 j) { return g6[j & 1].m[j >> 1 & 1][j % 3] + ((u32)(u16)g6[j & 1].k << 16); }
static u32 f9(u8 j) { return g7[j & 1].a + ((u32)(u8)g7[j & 1].b << 8) + ((u32)g7[j & 1].c << 16); }
static u32 f10(u8 j) { return g7[j & 1].e ^ (u32)(s32)g7[j & 1].d; }
static u32 f11(u8 j) { return g8[j & 1].x.c + ((u32)g8[j & 1].y << 8) + ((u32)g8[j & 1].z[j >> 1 & 1].b << 16); }
static u32 f12(u8 j) { return g9[j % 3].o.h + ((u32)g9[j % 3].m << 8); }
static u32 f13(u8 j) { return g10[j & 1][j % 3]; }
static u32 f14(u8 j) { return (u8)g11[j & 1][j % 6]; }
static u32 f15(u8 j) { return g12[j % 3].a + ((u32)g12[j % 3].c << 8); }
void ngc_game_init(void)
{
    u8 j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 16 + 0] = f0(j);
        fz_emp[j * 16 + 0] = 0;
        fz_res[j * 16 + 1] = f1(j);
        fz_emp[j * 16 + 1] = 0;
        fz_res[j * 16 + 2] = f2(j);
        fz_emp[j * 16 + 2] = 0;
        fz_res[j * 16 + 3] = f3(j);
        fz_emp[j * 16 + 3] = 0;
        fz_res[j * 16 + 4] = f4(j);
        fz_emp[j * 16 + 4] = 0;
        fz_res[j * 16 + 5] = f5(j);
        fz_emp[j * 16 + 5] = 0;
        fz_res[j * 16 + 6] = f6(j);
        fz_emp[j * 16 + 6] = 0;
        fz_res[j * 16 + 7] = f7(j);
        fz_emp[j * 16 + 7] = 0;
        fz_res[j * 16 + 8] = f8(j);
        fz_emp[j * 16 + 8] = 0;
        fz_res[j * 16 + 9] = f9(j);
        fz_emp[j * 16 + 9] = 0;
        fz_res[j * 16 + 10] = f10(j);
        fz_emp[j * 16 + 10] = 0;
        fz_res[j * 16 + 11] = f11(j);
        fz_emp[j * 16 + 11] = 0;
        fz_res[j * 16 + 12] = f12(j);
        fz_emp[j * 16 + 12] = 0;
        fz_res[j * 16 + 13] = f13(j);
        fz_emp[j * 16 + 13] = 0;
        fz_res[j * 16 + 14] = f14(j);
        fz_emp[j * 16 + 14] = 0;
        fz_res[j * 16 + 15] = f15(j);
        fz_emp[j * 16 + 15] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
