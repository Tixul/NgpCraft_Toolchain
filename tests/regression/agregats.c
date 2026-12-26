unsigned long fz_res[192];
unsigned long fz_emp[192];
unsigned char fz_fait;
/* 304 z : agregats : base de champ, structure choisie, resultat d'appel, adresse de cadre par branche, bits locaux */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16;
typedef struct { u8 a; u16 b; } S; typedef struct { u8 x, y; S in; u8 t[4]; } G; typedef struct { u8 a : 3; u8 b : 5; u16 c : 9; u16 d : 7; } Bi;
typedef struct { s8 p : 4; s8 q : 4; u16 r : 1; u16 s : 15; u8 z; } Bs;
static const S gp = { 1, 0x4321 }; static const S gp2 = { 2, 0x8765 }; static const S * const pp = &gp2; static S gq; static S * const pq = &gq;
static const G gg[3] = { { 1, 2, { 3, 400 }, { 5, 6, 7, 8 } }, { 11, 12, { 13, 1400 }, { 15, 16, 17, 18 } }, { 21, 22, { 23, 2400 }, { 25, 26, 27, 28 } } };
static const G * const kg = gg; static G gm;
static S rend(u8 j) { S r; r.a = j; r.b = (u16)(j * 1000); return r; }
static G rendg(u8 j) { G r; r = gg[j % 3]; r.in.b += j; return r; }
static S *adr(u8 j) { gq.a = j; gq.b = (u16)(j * 77); return &gq; }
static u16 trois(u16 x) { return x * 3; } static u16 plus(u16 x) { return x + 9; }
static u16 (*choix(u8 j))(u16) { return j & 1 ? trois : plus; }
static u16 deux(u16 a, u16 b) { return a * 16 + b; } static u16 (*sel(u8 j, u8 k))(u16, u16) { gm.x = j + k; return deux; }
static u32 f0(u8 j) { S z; z = j & 1 ? gp : gp2; gq = j & 2 ? z : gp; return gq.b; }
static u32 f1(u8 j) { S z; S *p; z.a = j; z.b = 700; gq = gp; p = j & 1 ? &z : &gq; p->b += j; return (u32)z.b * 65536 + p->b; }
static u32 f2(u8 j) { return (*pp).b + (*(kg + j % 3)).in.b; }
static u32 f3(u8 j) { (*pq).b = j; (*pq).a = 3; (*pq).b += 5; (*pq).b++; return gq.b + ((u32)gq.a << 16); }
static u32 f4(u8 j) { return (*adr(j)).b + adr(j)->a; }
static u32 f5(u8 j) { return rend(j).b; }
static u32 f6(u8 j) { return rend(j).a + (u32)rend((u8)(j + 1)).b * 3; }
static u32 f7(u8 j) { return rendg(j).in.b + rendg(j).t[j & 3]; }
static u32 f8(u8 j) { S z; z = gp; z.a = j; return z.b; }
static u32 f9(u8 j) { S z; z.a = j + 200; z.b = 5; return z.a; }
static u32 f10(u8 j) { Bi z; z.a = j; z.b = j * 3; return z.a + ((u32)z.b << 8); }
static u32 f11(u8 j) { Bi z; z.a = 5; z.b = 0; z.c = j * 60; z.d = 127; z.b += j; z.c -= 1; return z.a + ((u32)z.b << 8) + ((u32)z.c << 16) + z.d; }
static u32 f12(u8 j) { Bs z; z.p = j - 4; z.q = -j; z.r = j; z.s = j * 4000; z.z = 9; return (u32)(z.p + z.q * 16) + z.r + z.s + z.z; }
static u32 f13(u8 j) { Bi t[3]; u8 i; u32 r = 0; for (i = 0; i < 3; i++) { t[i].a = i + j; t[i].b = i * j; } for (i = 0; i < 3; i++) r = r * 7 + t[i].a + t[i].b; return r; }
static u32 f14(u8 j) { Bi z; z.b = j; if (z.b > 3) z.a = 1; else z.a = 6; z.b ^= 9; return z.a * 256u + z.b; }
static u32 f15(u8 j) { return choix(j)(j + 3); }
static u32 f16(u8 j) { return sel(j, 2)(j, 7) + gm.x; }
static u32 f17(u8 j) { return choix(j)(choix((u8)(j + 1))(j)); }
static u32 f18(u8 j) { u8 t[4]; const u8 *p; t[0] = j; t[1] = 9; t[2] = 8; t[3] = 7; p = j & 1 ? t : gg[1].t; return p[0] * 256u + p[j & 3]; }
static u32 f19(u8 j) { u16 x = j * 3, y = 50; u16 *p = j > 3 ? &x : &y; *p += 4; return (u32)x * 65536 + y; }
static u32 f20(u8 j) { G z; z = (j & 1) ? gg[j % 3] : (j & 2) ? gg[2] : kg[0]; return z.in.b + z.t[3]; }
static u32 f21(u8 j) { G z; z = gg[1]; (*&z).in.a = j; (&z)->t[2]++; return z.in.a * 256u + z.t[2]; }
static s16 f22b(u8 j) { struct { s8 a; s16 b; } z; z.a = -j; z.b = -300; return j & 1 ? z.a : z.b; } static u32 f22(u8 j) { return (u32)f22b(j); }
static u32 f23(u8 j) { u32 r = 0; S z[2]; u8 i; for (i = 0; i < 2; i++) { S *p = &z[i]; (*p).a = i; (*p).b = i + j; } for (i = 0; i < 2; i++) r += (*(z + i)).b * (i + 1); return r; }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 24 + 0] = f0((u8)j);
        fz_emp[j * 24 + 0] = 0;
        fz_res[j * 24 + 1] = f1((u8)j);
        fz_emp[j * 24 + 1] = 0;
        fz_res[j * 24 + 2] = f2((u8)j);
        fz_emp[j * 24 + 2] = 0;
        fz_res[j * 24 + 3] = f3((u8)j);
        fz_emp[j * 24 + 3] = 0;
        fz_res[j * 24 + 4] = f4((u8)j);
        fz_emp[j * 24 + 4] = 0;
        fz_res[j * 24 + 5] = f5((u8)j);
        fz_emp[j * 24 + 5] = 0;
        fz_res[j * 24 + 6] = f6((u8)j);
        fz_emp[j * 24 + 6] = 0;
        fz_res[j * 24 + 7] = f7((u8)j);
        fz_emp[j * 24 + 7] = 0;
        fz_res[j * 24 + 8] = f8((u8)j);
        fz_emp[j * 24 + 8] = 0;
        fz_res[j * 24 + 9] = f9((u8)j);
        fz_emp[j * 24 + 9] = 0;
        fz_res[j * 24 + 10] = f10((u8)j);
        fz_emp[j * 24 + 10] = 0;
        fz_res[j * 24 + 11] = f11((u8)j);
        fz_emp[j * 24 + 11] = 0;
        fz_res[j * 24 + 12] = f12((u8)j);
        fz_emp[j * 24 + 12] = 0;
        fz_res[j * 24 + 13] = f13((u8)j);
        fz_emp[j * 24 + 13] = 0;
        fz_res[j * 24 + 14] = f14((u8)j);
        fz_emp[j * 24 + 14] = 0;
        fz_res[j * 24 + 15] = f15((u8)j);
        fz_emp[j * 24 + 15] = 0;
        fz_res[j * 24 + 16] = f16((u8)j);
        fz_emp[j * 24 + 16] = 0;
        fz_res[j * 24 + 17] = f17((u8)j);
        fz_emp[j * 24 + 17] = 0;
        fz_res[j * 24 + 18] = f18((u8)j);
        fz_emp[j * 24 + 18] = 0;
        fz_res[j * 24 + 19] = f19((u8)j);
        fz_emp[j * 24 + 19] = 0;
        fz_res[j * 24 + 20] = f20((u8)j);
        fz_emp[j * 24 + 20] = 0;
        fz_res[j * 24 + 21] = f21((u8)j);
        fz_emp[j * 24 + 21] = 0;
        fz_res[j * 24 + 22] = f22((u8)j);
        fz_emp[j * 24 + 22] = 0;
        fz_res[j * 24 + 23] = f23((u8)j);
        fz_emp[j * 24 + 23] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
