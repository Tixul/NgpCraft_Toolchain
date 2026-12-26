#include "game.h"
unsigned long fz_res[96];
unsigned long fz_emp[96];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
typedef struct { u8 a; u16 b; } P2; typedef struct { P2 p; u8 t[3]; const char *s; } P3; typedef union { u8 o[4]; u32 l; u16 m[2]; } Un; typedef u8 (*Fn)(u8);
static P2 gp; static u8 gt[8];
static u8 un(u8 x) { return (u8)(x + 1); }
static u8 deux(u8 x) { return (u8)(x * 3); }
static u32 f0(u8 j) { static const P2 v[] = { { 0, 64 }, { 50, 128 }, { 100, 256 } }; return v[j % 3].a * 1000ul + v[j % 3].b; }
static u32 f1(u8 j) { static const P2 v[4] = { { 1, 2 }, { 3, 4 } }; return v[j & 3].b + v[3].a + ((u32)v[j & 3].a << 8); }
static u32 f2(u8 j) { static const P2 v = { 7, 0x1234 }; static P2 w; w.b += j; return v.b + v.a + ((u32)w.b << 16); }
static u32 f3(u8 j) { static const P3 v[] = { { { 1, 2 }, { 3, 4, 5 }, "abc" }, { { 6, 7 }, { 8, 9, 10 }, "defg" } }; const P3 *q = &v[j & 1]; return q->p.b + ((u32)q->t[2] << 8) + ((u32)(u8)q->s[j % 3] << 16); }
static u32 f4(u8 j) { static const P3 v[2][2] = { { { { 1, 2 }, { 3, 4, 5 }, "ab" }, { { 6, 7 }, { 8, 9, 10 }, "cd" } }, { { { 11, 12 }, { 13, 14, 15 }, "ef" }, { { 16, 17 }, { 18, 19, 20 }, "gh" } } }; const P3 *q = &v[j & 1][(j >> 1) & 1]; return q->p.b + ((u32)q->t[1] << 8) + ((u32)(u8)q->s[1] << 16); }
static u32 f5(u8 j) { static const Un v[] = { { { 1, 2, 3, 4 } }, { { 5, 6, 7, 8 } } }; static Un z; z.l += j; return v[j & 1].l ^ z.m[0]; }
static u32 f6(u8 j) { static const char * const n[] = { "un", "deux", "trois" }; static const char * const s = "xyz"; return (u8)n[j % 3][1] + ((u32)(u8)s[j % 3] << 8); }
static u32 f7(u8 j) { static const Fn t[] = { un, deux, un }; static const Fn f = deux; static Fn const g = un; return t[j % 3](j) + ((u32)f(j) << 8) + ((u32)g(j) << 16); }
static u32 f8(u8 j) { static const u8 * const q[] = { gt, gt + 2, &gt[5] }; static P2 * const p = &gp; static u8 * const r = gt + 3; return q[j % 3][1] + ((u32)p->b << 8) + ((u32)*r << 24); }
static u32 f9(u8 j) { P3 v[] = { { { 1, 2 }, { 3, 4, 5 }, "ab" }, { { 6, 7 }, { 8, 9, 10 }, "cd" } }; Fn t[] = { un, deux }; const u8 *q[] = { gt + 2, gt }; return v[j & 1].p.b + ((u32)t[j & 1](j) << 8) + ((u32)*q[j & 1] << 16) + ((u32)(u8)v[j & 1].s[1] << 24); }
static u32 f10(u8 j) { return (u16)(1.5 * 256) + (u32)(s16)(-0.25 * 256) + (u8)(3 / 2.0 * 10) + j; }
static u32 f11(u8 j) { static const Fn t2[2][2] = { { un, deux }, { deux, un } }; static const P2 * const c = 0; if (c) return 1; return t2[j & 1][(j >> 1) & 1](j); }
void ngc_game_init(void)
{
    u8 j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) gt[j] = (u8)(j * 37 + 11);
    gp.a = 3; gp.b = 0x4321;
    for (j = 0; j < 8; j++) {
        fz_res[j * 12 + 0] = f0(j);
        fz_emp[j * 12 + 0] = 0;
        fz_res[j * 12 + 1] = f1(j);
        fz_emp[j * 12 + 1] = 0;
        fz_res[j * 12 + 2] = f2(j);
        fz_emp[j * 12 + 2] = 0;
        fz_res[j * 12 + 3] = f3(j);
        fz_emp[j * 12 + 3] = 0;
        fz_res[j * 12 + 4] = f4(j);
        fz_emp[j * 12 + 4] = 0;
        fz_res[j * 12 + 5] = f5(j);
        fz_emp[j * 12 + 5] = 0;
        fz_res[j * 12 + 6] = f6(j);
        fz_emp[j * 12 + 6] = 0;
        fz_res[j * 12 + 7] = f7(j);
        fz_emp[j * 12 + 7] = 0;
        fz_res[j * 12 + 8] = f8(j);
        fz_emp[j * 12 + 8] = 0;
        fz_res[j * 12 + 9] = f9(j);
        fz_emp[j * 12 + 9] = 0;
        fz_res[j * 12 + 10] = f10(j);
        fz_emp[j * 12 + 10] = 0;
        fz_res[j * 12 + 11] = f11(j);
        fz_emp[j * 12 + 11] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
