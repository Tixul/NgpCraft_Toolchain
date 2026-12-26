#include "game.h"
unsigned long fz_res[384];
unsigned long fz_emp[384];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
typedef struct { u8 a; u16 b; } P2; typedef struct { P2 p; u8 t[3]; const char *s; } P3; typedef u8 (*Fn)(u8);
typedef struct { u8 a : 3; u8 b : 5; u16 c : 9; u16 d : 7; } Bi;
struct I2 { u8 n; struct { u8 x, y; } p; union { u8 o; u16 m; } u; };
struct N { struct N *s; u8 v; };
typedef struct { u8 m[3][4]; } M3;
enum { E0, E1 = 5, E2 }; enum Etat { A, B = 7, C };
#define M(a, b) do { a = b; } while (0)
static const P2 gp = { 1, 0x4321 }; static const P2 gp2 = { 2, 0x8765 }; static const P2 * const pp = &gp2; static P2 gq; static u8 gt[8]; static u16 gm; static Bi bz; static M3 q3; static enum Etat e0;
static const u8 src[8] = { 9, 8, 7, 6, 5, 4, 3, 2 };
static const char * const nn[] = { "un", "deux" }; static const char n2[][5] = { "un", "deux" };
static const P2 * const k2[2] = { &gp, &gp2 }; static const u16 * const q5 = &gp2.b; static const u8 * const q6 = &src[3];
static u8 un(u8 x) { return (u8)(x + 1); }
static u8 deux(u8 x) { return (u8)(x * 3); }
static u8 (* const tf[])(u8) = { un, deux, un };
static Fn choix(u8 j) { return j & 1 ? un : deux; }
static P2 rend(u8 j) { P2 r; r.a = (u8)(j + 1); r.b = (u16)(j * 1000); return r; }
static u32 prend(P2 x, u8 j) { x.b++; return x.b + ((u32)x.a << 16) + j; }
static u16 vieux(a, b) u8 a; u16 b; { return (u16)(a + b); }
static u16 fibo(u8 n) { return n < 2 ? n : (u16)(fibo((u8)(n - 1)) + fibo((u8)(n - 2))); }
static u32 f0(u8 j) { u8 i, x = j; for (i = 0; i < 5; i++) { switch (x) { case 1: continue; case 2: break; case E1: return 3; default: x++; } } return x; }
static u32 f1(u8 j) { u8 x = (u8)(j + 5); do { x--; if (x == 3) break; } while (x); return x; }
static u32 f2(u8 j) { u8 x = j; if (x & 1) goto fin; x = 40; fin: return x; }
static u32 f3(u8 j) { u8 i, k, x = j; for (i = 0, k = 9; i < k; i++, k--) x += (u8)(i * k); return x; }
static u32 f4(u8 j) { return (j & 1 ? gp : *pp).b; }
static u32 f5(u8 j) { P2 z; z = j & 1 ? gp : *pp; gq = j & 2 ? z : gp; return (j & 1 ? &gp : pp)->b + ((u32)z.b << 16) + gq.b; }
static u32 f6(u8 j) { P2 a, b; a.a = j; a.b = (u16)(j * 700); b = a; gq = b; return gq.b + ((u32)b.a << 16); }
static u32 f7(u8 j) { P2 r; r = rend(j); return r.b + ((u32)r.a << 16); }
static u32 f8(u8 j) { P2 a; a.a = 5; a.b = (u16)(j * 3); return prend(a, j); }
static u32 f9(u8 j) { return rend(j).b; }
static u32 f10(u8 j) { Bi z; z.a = j; z.b = (u8)(j * 3); z.c = (u16)(j * 77); z.c++; z.a++; z.b -= 2; return z.a + ((u32)z.b << 8) + ((u32)z.c << 16); }
static u32 f11(u8 j) { bz.c = (u16)(j * 50); bz.d |= j; bz.d ^= 3; return bz.c + ((u32)bz.d << 16); }
static u32 f12(u8 j) { return sizeof(gt) / sizeof(gt[0]) + sizeof(P3) + sizeof(Bi) * 256ul; }
static u32 f13(u8 j) { return (u16)&((P3 *)0)->s; }
static u32 f14(u8 j) { u8 x = j; { u8 x = 3; gt[1] = x; } { u16 x = 400; gm = x; } return x + gt[1] + gm; }
static u32 f15(u8 j) { return vieux(j, (u16)(j * 300)); }
static u32 f16(u8 j) { return tf[j % 3](j); }
static u32 f17(u8 j) { return choix(j)(3); }
static u32 f18(u8 j) { return (u8)"abcdef"[j % 6]; }
static u32 f19(u8 j) { return (u8)nn[j & 1][1] + ((u32)(u8)n2[j & 1][j % 4] << 8); }
static u32 f20(u8 j) { e0 = C; return (e0 == B) + (e0 << 4) + (j == A); }
static u32 f21(u8 j) { enum { X = 3, Y }; return Y * j; }
static u32 f22(u8 j) { struct { u8 a; u16 b; } x; x.b = (u16)(j * 9); x.a = 2; return x.b + x.a; }
static u32 f23(u8 j) { struct I2 y; y.p.y = 3; y.p.x = j; y.u.m = 0x1234; return y.u.o + ((u32)y.p.y << 8) + ((u32)y.p.x << 16); }
static u32 f24(u8 j) { struct N c, b, a; struct N *n = &a; a.s = &b; b.s = &c; c.s = 0; a.v = 1; b.v = j; c.v = 9; while (n->s && n->v) n = n->s; return n->v; }
static u32 f25(u8 j) { return !!j + (!j << 4) + (-j & 0xFFul); }
static u32 f26(u8 j) { return 0xFFFFul + 010 + 'a' + 5L + 6u + 0x7Fu + j; }
static u32 f27(u8 j) { u32 l = 0x12345678ul; l <<= 3; l >>= j; l *= 5; l %= 100003ul; return l; }
static u32 f28(u8 j) { u16 w = 50000u; w ^= 0x55; w /= 7; w %= 1000; w <<= (j & 3); return w; }
static u32 f29(u8 j) { u8 b = 200; b += j; b *= 3; b >>= 1; b %= 50; b |= 0x40; return b; }
static u32 f30(u8 j) { s16 w = -300; w /= 7; w += j; w >>= 1; w *= -3; return (u32)(s32)w; }
static u32 f31(u8 j) { s32 l = -100000l; l /= (s32)(j + 3); l >>= 2; return (u32)l; }
static u32 f32(u8 j) { s8 b = -100; b -= j; b >>= 2; b /= 3; return (u32)(s32)b; }
static u32 f33(u8 j) { *(u16 *)(gt + 2) = (u16)(j * 5000); ((P2 *)gt)->b += 3; return *(u32 *)(gt + 2); }
static u32 f34(u8 j) { u8 d[6]; u8 n = 6; u8 *p = d; const u8 *q = src; while (n--) *p++ = *q++; return d[j % 6] + ((u32)(p - d) << 8); }
static u32 f35(u8 j) { u16 x = (u16)(j == 0 ? 1000 : j == 1 ? 0xFFFFu : j + 3); switch (x) { case 1000: return 1; case 0xFFFF: return 2; case 5: case 6: return 3; } return 0; }
static u32 f36(u8 j) { u32 x = j == 2 ? 100000ul : j; switch (x) { case 100000: return 1; case 5: return 2; } return 0; }
static u32 f37(u8 j) { if (j & 1) M(gm, 3); else M(gm, 4); return gm; }
static u32 f38(u8 j) { q3.m[j % 3][j & 3] = j; q3.m[2][3] = 7; return q3.m[j % 3][j & 3] + q3.m[2][3]; }
static u32 f39(u8 j) { const u8 *p = src + j; return (p >= src + 2 && p < src + 5) + ((u32)(p - src) << 4); }
static u32 f40(u8 j) { u8 a, b; u16 w; a = b = (u8)(j * 3); w = b += 2; return a + b + ((u32)w << 8); }
static u32 f41(u8 j) { static u8 n; static u16 t[3]; n++; t[n % 3] += j; return n + ((u32)t[1] << 8); }
static u32 f42(u8 j) { return k2[j & 1]->b; }
static u32 f43(u8 j) { return *q5 + ((u32)*q6 << 16); }
static u32 f44(u8 j) { volatile u8 v = j; register u8 r = v; return r + v; }
static u32 f45(u8 j) { u8 t[3][2]; u8 a, b; for (a = 0; a < 3; a++) for (b = 0; b < 2; b++) t[a][b] = (u8)(a * 10 + b); return t[j % 3][j & 1]; }
static u32 f46(u8 j) { u16 h = fibo(j); return h; }
static u32 f47(u8 j) { u8 r = 0; if (j > 2 && src[j] != 3 || !j) r = 1; if (!(j > 2 || j == 1)) r |= 2; return r; }
void ngc_game_init(void)
{
    u16 j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) gt[j] = (u8)j;
    for (j = 0; j < 8; j++) {
        fz_res[j * 48 + 0] = f0((u8)j);
        fz_emp[j * 48 + 0] = 0;
        fz_res[j * 48 + 1] = f1((u8)j);
        fz_emp[j * 48 + 1] = 0;
        fz_res[j * 48 + 2] = f2((u8)j);
        fz_emp[j * 48 + 2] = 0;
        fz_res[j * 48 + 3] = f3((u8)j);
        fz_emp[j * 48 + 3] = 0;
        fz_res[j * 48 + 4] = f4((u8)j);
        fz_emp[j * 48 + 4] = 0;
        fz_res[j * 48 + 5] = f5((u8)j);
        fz_emp[j * 48 + 5] = 0;
        fz_res[j * 48 + 6] = f6((u8)j);
        fz_emp[j * 48 + 6] = 0;
        fz_res[j * 48 + 7] = f7((u8)j);
        fz_emp[j * 48 + 7] = 0;
        fz_res[j * 48 + 8] = f8((u8)j);
        fz_emp[j * 48 + 8] = 0;
        fz_res[j * 48 + 9] = f9((u8)j);
        fz_emp[j * 48 + 9] = 0;
        fz_res[j * 48 + 10] = f10((u8)j);
        fz_emp[j * 48 + 10] = 0;
        fz_res[j * 48 + 11] = f11((u8)j);
        fz_emp[j * 48 + 11] = 0;
        fz_res[j * 48 + 12] = f12((u8)j);
        fz_emp[j * 48 + 12] = 0;
        fz_res[j * 48 + 13] = f13((u8)j);
        fz_emp[j * 48 + 13] = 0;
        fz_res[j * 48 + 14] = f14((u8)j);
        fz_emp[j * 48 + 14] = 0;
        fz_res[j * 48 + 15] = f15((u8)j);
        fz_emp[j * 48 + 15] = 0;
        fz_res[j * 48 + 16] = f16((u8)j);
        fz_emp[j * 48 + 16] = 0;
        fz_res[j * 48 + 17] = f17((u8)j);
        fz_emp[j * 48 + 17] = 0;
        fz_res[j * 48 + 18] = f18((u8)j);
        fz_emp[j * 48 + 18] = 0;
        fz_res[j * 48 + 19] = f19((u8)j);
        fz_emp[j * 48 + 19] = 0;
        fz_res[j * 48 + 20] = f20((u8)j);
        fz_emp[j * 48 + 20] = 0;
        fz_res[j * 48 + 21] = f21((u8)j);
        fz_emp[j * 48 + 21] = 0;
        fz_res[j * 48 + 22] = f22((u8)j);
        fz_emp[j * 48 + 22] = 0;
        fz_res[j * 48 + 23] = f23((u8)j);
        fz_emp[j * 48 + 23] = 0;
        fz_res[j * 48 + 24] = f24((u8)j);
        fz_emp[j * 48 + 24] = 0;
        fz_res[j * 48 + 25] = f25((u8)j);
        fz_emp[j * 48 + 25] = 0;
        fz_res[j * 48 + 26] = f26((u8)j);
        fz_emp[j * 48 + 26] = 0;
        fz_res[j * 48 + 27] = f27((u8)j);
        fz_emp[j * 48 + 27] = 0;
        fz_res[j * 48 + 28] = f28((u8)j);
        fz_emp[j * 48 + 28] = 0;
        fz_res[j * 48 + 29] = f29((u8)j);
        fz_emp[j * 48 + 29] = 0;
        fz_res[j * 48 + 30] = f30((u8)j);
        fz_emp[j * 48 + 30] = 0;
        fz_res[j * 48 + 31] = f31((u8)j);
        fz_emp[j * 48 + 31] = 0;
        fz_res[j * 48 + 32] = f32((u8)j);
        fz_emp[j * 48 + 32] = 0;
        fz_res[j * 48 + 33] = f33((u8)j);
        fz_emp[j * 48 + 33] = 0;
        fz_res[j * 48 + 34] = f34((u8)j);
        fz_emp[j * 48 + 34] = 0;
        fz_res[j * 48 + 35] = f35((u8)j);
        fz_emp[j * 48 + 35] = 0;
        fz_res[j * 48 + 36] = f36((u8)j);
        fz_emp[j * 48 + 36] = 0;
        fz_res[j * 48 + 37] = f37((u8)j);
        fz_emp[j * 48 + 37] = 0;
        fz_res[j * 48 + 38] = f38((u8)j);
        fz_emp[j * 48 + 38] = 0;
        fz_res[j * 48 + 39] = f39((u8)j);
        fz_emp[j * 48 + 39] = 0;
        fz_res[j * 48 + 40] = f40((u8)j);
        fz_emp[j * 48 + 40] = 0;
        fz_res[j * 48 + 41] = f41((u8)j);
        fz_emp[j * 48 + 41] = 0;
        fz_res[j * 48 + 42] = f42((u8)j);
        fz_emp[j * 48 + 42] = 0;
        fz_res[j * 48 + 43] = f43((u8)j);
        fz_emp[j * 48 + 43] = 0;
        fz_res[j * 48 + 44] = f44((u8)j);
        fz_emp[j * 48 + 44] = 0;
        fz_res[j * 48 + 45] = f45((u8)j);
        fz_emp[j * 48 + 45] = 0;
        fz_res[j * 48 + 46] = f46((u8)j);
        fz_emp[j * 48 + 46] = 0;
        fz_res[j * 48 + 47] = f47((u8)j);
        fz_emp[j * 48 + 47] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
