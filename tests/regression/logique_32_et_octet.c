unsigned long fz_res[240];
unsigned long fz_emp[240];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
typedef struct { u8 h; u8 a; s8 b; u16 c; } S; static S gs; static S *ps; static const u8 *pu; static u16 t[4];
static const u8 k8[8] = { 3, 200, 7, 1, 90, 255, 128, 2 }; static const s8 ks[8] = { 3, -100, 7, -1, 90, 127, -128, 2 };
static const s16 k16[8] = { 3, -200, 700, 1, -9000, 25, 128, 2 };
static const s32 k32[8] = { 3, -70000, 70000, 1, -9, 100000, 128, 2 };
static u32 g0(u8 j, u8 i) { u8 n = j; s16 r = 1;  for (n = 4; n != 0; n--) { r = r * 2 + ((u8)(j + i) + k16[n & 7]); } return (u32)r; }
static u32 g1(u8 j, u8 i) { u8 n = j; s32 r = 1;  for (n = 4; n != 0; n--) { r = r * 2 + (k16[n & 7] + (u8)(j + i)); } return (u32)r; }
static u32 g2(u8 j, u8 i) { u8 n = j; s16 r = 1;  for (n = 0; n < 3; n++) { t[n & 3] = ((u8)(j + i) - k16[n & 7]); r += t[n & 3] ^ n; } return (u32)r; }
static u32 g3(u8 j, u8 i) { u8 n = j; s16 r = 1;  for (n = 4; n != 0; n--) { r = r * 2 + (k16[n & 7] & (u8)(j + i)); } return (u32)r; }
static u32 g4(u8 j, u8 i) { u8 n = j; u32 r = j;  for (n = 4; n != 0; n--) { r = r * 5 + ((u8)(j + i) & k16[n & 7]); } return (u32)r; }
static u32 g5(u8 j, u8 i) { u8 n = j; s16 r = 1;  for (n = 0; n < 3; n++) { t[n & 3] = (k16[n & 7] | (u8)(j + i)); r += t[n & 3] ^ n; } return (u32)r; }
static u32 g6(u8 j, u8 i) { u8 n = j; u16 r;  r = ((u8)(j + i) ^ k16[n & 7]); n = 0; return (u32)r + n; }
static u32 g7(u8 j, u8 i) { u8 n = j; u32 r = j;  for (n = 4; n != 0; n--) { r = r * 5 + (k16[n & 7] ^ (u8)(j + i)); } return (u32)r; }
static u32 g8(u8 j, u8 i) { u8 n = j; s32 r = 1;  for (n = 4; n != 0; n--) { r = r * 2 + ((u8)(j + i) + k16[j]); } return (u32)r; }
static u32 g9(u8 j, u8 i) { u8 n = j; u16 r;  r = (k16[j] - (u8)(j + i)); n = 0; return (u32)r + n; }
static u32 g10(u8 j, u8 i) { u8 n = j; s16 r = 1;  for (n = 4; n != 0; n--) { r = r * 2 + ((u8)(j + i) & k16[j]); } return (u32)r; }
static u32 g11(u8 j, u8 i) { u8 n = j; s32 r = 1;  for (n = 4; n != 0; n--) { r = r * 2 + (k16[j] & (u8)(j + i)); } return (u32)r; }
static u32 g12(u8 j, u8 i) { u8 n = j; s16 r = 1;  for (n = 0; n < 3; n++) { t[n & 3] = ((u8)(j + i) | k16[j]); r += t[n & 3] ^ n; } return (u32)r; }
static u32 g13(u8 j, u8 i) { u8 n = j; s16 r = 1;  for (n = 4; n != 0; n--) { r = r * 2 + (k16[j] ^ (u8)(j + i)); } return (u32)r; }
static u32 g14(u8 j, u8 i) { u8 n = j; u32 r = j;  for (n = 4; n != 0; n--) { r = r * 5 + ((u8)(j + i) ^ k16[j]); } return (u32)r; }
static u32 g15(u8 j, u8 i) { u8 n = j; s16 r = 1;  for (n = 0; n < 3; n++) { t[n & 3] = (k32[n & 7] + (u8)(j + i)); r += t[n & 3] ^ n; } return (u32)r; }
static u32 g16(u8 j, u8 i) { u8 n = j; u16 r;  r = ((u8)(j + i) - k32[n & 7]); n = 0; return (u32)r + n; }
static u32 g17(u8 j, u8 i) { u8 n = j; u32 r = j;  for (n = 4; n != 0; n--) { r = r * 5 + (k32[n & 7] - (u8)(j + i)); } return (u32)r; }
static u32 g18(u8 j, u8 i) { u8 n = j; s32 r = 1;  for (n = 4; n != 0; n--) { r = r * 2 + ((u8)(j + i) & k32[n & 7]); } return (u32)r; }
static u32 g19(u8 j, u8 i) { u8 n = j; u16 r;  r = (k32[n & 7] | (u8)(j + i)); n = 0; return (u32)r + n; }
static u32 g20(u8 j, u8 i) { u8 n = j; s16 r = 1;  for (n = 4; n != 0; n--) { r = r * 2 + ((u8)(j + i) ^ k32[n & 7]); } return (u32)r; }
static u32 g21(u8 j, u8 i) { u8 n = j; s32 r = 1;  for (n = 4; n != 0; n--) { r = r * 2 + (k32[n & 7] ^ (u8)(j + i)); } return (u32)r; }
static u32 g22(u8 j, u8 i) { u8 n = j; s16 r = 1;  for (n = 0; n < 3; n++) { t[n & 3] = ((u8)(j + i) + ps->c); r += t[n & 3] ^ n; } return (u32)r; }
static u32 g23(u8 j, u8 i) { u8 n = j; s16 r = 1;  for (n = 4; n != 0; n--) { r = r * 2 + (ps->c - (u8)(j + i)); } return (u32)r; }
static u32 g24(u8 j, u8 i) { u8 n = j; u32 r = j;  for (n = 4; n != 0; n--) { r = r * 5 + ((u8)(j + i) - ps->c); } return (u32)r; }
static u32 g25(u8 j, u8 i) { u8 n = j; s16 r = 1;  for (n = 0; n < 3; n++) { t[n & 3] = (ps->c & (u8)(j + i)); r += t[n & 3] ^ n; } return (u32)r; }
static u32 g26(u8 j, u8 i) { u8 n = j; u16 r;  r = ((u8)(j + i) | ps->c); n = 0; return (u32)r + n; }
static u32 g27(u8 j, u8 i) { u8 n = j; u32 r = j;  for (n = 4; n != 0; n--) { r = r * 5 + (ps->c | (u8)(j + i)); } return (u32)r; }
static u32 g28(u8 j, u8 i) { u8 n = j; s32 r = 1;  for (n = 4; n != 0; n--) { r = r * 2 + ((u8)(j + i) ^ ps->c); } return (u32)r; }
static u32 g29(u8 j, u8 i) { u8 n = j; u16 r;  r = (t[n & 3] + (u8)(j + i)); n = 0; return (u32)r + n; }
static u32 f0(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g0(j, k8[j ^ 5]); }
static u32 f1(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g1(j, k8[j ^ 5]); }
static u32 f2(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g2(j, k8[j ^ 5]); }
static u32 f3(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g3(j, k8[j ^ 5]); }
static u32 f4(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g4(j, k8[j ^ 5]); }
static u32 f5(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g5(j, k8[j ^ 5]); }
static u32 f6(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g6(j, k8[j ^ 5]); }
static u32 f7(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g7(j, k8[j ^ 5]); }
static u32 f8(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g8(j, k8[j ^ 5]); }
static u32 f9(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g9(j, k8[j ^ 5]); }
static u32 f10(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g10(j, k8[j ^ 5]); }
static u32 f11(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g11(j, k8[j ^ 5]); }
static u32 f12(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g12(j, k8[j ^ 5]); }
static u32 f13(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g13(j, k8[j ^ 5]); }
static u32 f14(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g14(j, k8[j ^ 5]); }
static u32 f15(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g15(j, k8[j ^ 5]); }
static u32 f16(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g16(j, k8[j ^ 5]); }
static u32 f17(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g17(j, k8[j ^ 5]); }
static u32 f18(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g18(j, k8[j ^ 5]); }
static u32 f19(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g19(j, k8[j ^ 5]); }
static u32 f20(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g20(j, k8[j ^ 5]); }
static u32 f21(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g21(j, k8[j ^ 5]); }
static u32 f22(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g22(j, k8[j ^ 5]); }
static u32 f23(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g23(j, k8[j ^ 5]); }
static u32 f24(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g24(j, k8[j ^ 5]); }
static u32 f25(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g25(j, k8[j ^ 5]); }
static u32 f26(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g26(j, k8[j ^ 5]); }
static u32 f27(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g27(j, k8[j ^ 5]); }
static u32 f28(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g28(j, k8[j ^ 5]); }
static u32 f29(u8 j) { gs.a = k8[j]; gs.b = ks[j]; gs.c = j * 700u; ps = &gs; pu = &k8[j & 3]; t[0] = t[1] = t[2] = t[3] = j * 300u; return g29(j, k8[j ^ 5]); }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 30 + 0] = f0((u8)j);
        fz_emp[j * 30 + 0] = 0;
        fz_res[j * 30 + 1] = f1((u8)j);
        fz_emp[j * 30 + 1] = 0;
        fz_res[j * 30 + 2] = f2((u8)j);
        fz_emp[j * 30 + 2] = 0;
        fz_res[j * 30 + 3] = f3((u8)j);
        fz_emp[j * 30 + 3] = 0;
        fz_res[j * 30 + 4] = f4((u8)j);
        fz_emp[j * 30 + 4] = 0;
        fz_res[j * 30 + 5] = f5((u8)j);
        fz_emp[j * 30 + 5] = 0;
        fz_res[j * 30 + 6] = f6((u8)j);
        fz_emp[j * 30 + 6] = 0;
        fz_res[j * 30 + 7] = f7((u8)j);
        fz_emp[j * 30 + 7] = 0;
        fz_res[j * 30 + 8] = f8((u8)j);
        fz_emp[j * 30 + 8] = 0;
        fz_res[j * 30 + 9] = f9((u8)j);
        fz_emp[j * 30 + 9] = 0;
        fz_res[j * 30 + 10] = f10((u8)j);
        fz_emp[j * 30 + 10] = 0;
        fz_res[j * 30 + 11] = f11((u8)j);
        fz_emp[j * 30 + 11] = 0;
        fz_res[j * 30 + 12] = f12((u8)j);
        fz_emp[j * 30 + 12] = 0;
        fz_res[j * 30 + 13] = f13((u8)j);
        fz_emp[j * 30 + 13] = 0;
        fz_res[j * 30 + 14] = f14((u8)j);
        fz_emp[j * 30 + 14] = 0;
        fz_res[j * 30 + 15] = f15((u8)j);
        fz_emp[j * 30 + 15] = 0;
        fz_res[j * 30 + 16] = f16((u8)j);
        fz_emp[j * 30 + 16] = 0;
        fz_res[j * 30 + 17] = f17((u8)j);
        fz_emp[j * 30 + 17] = 0;
        fz_res[j * 30 + 18] = f18((u8)j);
        fz_emp[j * 30 + 18] = 0;
        fz_res[j * 30 + 19] = f19((u8)j);
        fz_emp[j * 30 + 19] = 0;
        fz_res[j * 30 + 20] = f20((u8)j);
        fz_emp[j * 30 + 20] = 0;
        fz_res[j * 30 + 21] = f21((u8)j);
        fz_emp[j * 30 + 21] = 0;
        fz_res[j * 30 + 22] = f22((u8)j);
        fz_emp[j * 30 + 22] = 0;
        fz_res[j * 30 + 23] = f23((u8)j);
        fz_emp[j * 30 + 23] = 0;
        fz_res[j * 30 + 24] = f24((u8)j);
        fz_emp[j * 30 + 24] = 0;
        fz_res[j * 30 + 25] = f25((u8)j);
        fz_emp[j * 30 + 25] = 0;
        fz_res[j * 30 + 26] = f26((u8)j);
        fz_emp[j * 30 + 26] = 0;
        fz_res[j * 30 + 27] = f27((u8)j);
        fz_emp[j * 30 + 27] = 0;
        fz_res[j * 30 + 28] = f28((u8)j);
        fz_emp[j * 30 + 28] = 0;
        fz_res[j * 30 + 29] = f29((u8)j);
        fz_emp[j * 30 + 29] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
