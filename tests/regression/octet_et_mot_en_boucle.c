unsigned long fz_res[72];
unsigned long fz_emp[72];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
static u16 t[4]; static s32 m; static u32 gl; static const u8 k8[8] = { 3, 200, 7, 1, 90, 255, 128, 2 };
static const s16 k16[8] = { 3, -200, 700, 1, -9000, 25, 128, 2 }; static const s32 k32[8] = { 3, -70000, 70000, 1, -9, 100000, 128, 2 };
static u32 g0(u8 j, u8 i) { u8 n; s16 r = 0; for (n = 0; n < 3; n++) { r = r * 5 + (k16[n] ^ (u8)(j + i)); } return (u32)r; }
static u32 g2(u8 j, u8 i) { u8 n; u32 r = 1; for (n = 0; n < 3; n++) { r = r * 9 + 300; r ^= (j - 7); } return (u32)r; }
static u32 g3(u8 j, u8 i) { u8 n; s32 r = 0; for (n = 0; n < 3; n++) { r = r * 3 + ((u8)(j + i) | k32[n]); } return (u32)r; }
static u32 g4(u8 j, u8 i) { u8 n; s32 r = j; for (n = 0; n < 3; n++) { u8 k; for (k = 0; k < 2; k++) { r = r * 5 + (k32[n] - i); } } return (u32)r; }
static u32 g5(u8 j, u8 i) { u8 n; s32 r = j; m = k32[j]; for (n = 0; n < 3; n++) { r = r * 9 + (t[n & 3] + m); r = r * 3 + (n < j ? 7 : n); } return (u32)r; }
static u32 g6(u8 j, u8 i) { u8 n; s16 r = 0; for (n = 4; n != 0; n--) { r = r * 5 + (300 & k8[i & 7]); } return (u32)r; }
static u32 g7(u8 j, u8 i) { s16 r = j; r = r * 5 + (300 & k8[i & 7]); return (u32)r; }
static u32 g8(u8 j, u8 i) { u16 r; r = 300 ^ k8[i & 7]; return (u32)r; }
static u32 g9(u8 j, u8 i) { u8 n; u16 r = 0; for (n = 4; n != 0; n--) { r = r * 5 + (300 + k8[n]); } return (u32)r; }
static u32 f0(u8 j) { t[0] = t[1] = t[2] = t[3] = j; return g0(j, k8[j ^ 5]); }
static u32 f1(u8 j) { t[0] = t[1] = t[2] = t[3] = j; return g2(j, k8[j ^ 5]); }
static u32 f2(u8 j) { t[0] = t[1] = t[2] = t[3] = j; return g3(j, k8[j ^ 5]); }
static u32 f3(u8 j) { t[0] = t[1] = t[2] = t[3] = j; return g4(j, k8[j ^ 5]); }
static u32 f4(u8 j) { t[0] = t[1] = t[2] = t[3] = j; return g5(j, k8[j ^ 5]); }
static u32 f5(u8 j) { t[0] = t[1] = t[2] = t[3] = j; return g6(j, k8[j ^ 5]); }
static u32 f6(u8 j) { t[0] = t[1] = t[2] = t[3] = j; return g7(j, k8[j ^ 5]); }
static u32 f7(u8 j) { t[0] = t[1] = t[2] = t[3] = j; return g8(j, k8[j ^ 5]); }
static u32 f8(u8 j) { t[0] = t[1] = t[2] = t[3] = j; return g9(j, k8[j ^ 5]); }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 9 + 0] = f0((u8)j);
        fz_emp[j * 9 + 0] = 0;
        fz_res[j * 9 + 1] = f1((u8)j);
        fz_emp[j * 9 + 1] = 0;
        fz_res[j * 9 + 2] = f2((u8)j);
        fz_emp[j * 9 + 2] = 0;
        fz_res[j * 9 + 3] = f3((u8)j);
        fz_emp[j * 9 + 3] = 0;
        fz_res[j * 9 + 4] = f4((u8)j);
        fz_emp[j * 9 + 4] = 0;
        fz_res[j * 9 + 5] = f5((u8)j);
        fz_emp[j * 9 + 5] = 0;
        fz_res[j * 9 + 6] = f6((u8)j);
        fz_emp[j * 9 + 6] = 0;
        fz_res[j * 9 + 7] = f7((u8)j);
        fz_emp[j * 9 + 7] = 0;
        fz_res[j * 9 + 8] = f8((u8)j);
        fz_emp[j * 9 + 8] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
