unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
static u16 t[4]; static const u8 k8[8] = { 3, 200, 7, 1, 90, 255, 128, 2 };
static u32 g0(u8 j, u8 i) { u8 n; s16 r = 1; for (n = 4; n != 0; n--) { r = r * 2 + ((s16)i ^ k8[i & 7]); t[n & 3] = t[n & 3]; } return (u32)r; }
static u32 g1(u8 j, u8 i) { u8 n; s16 r = 1; for (n = 4; n != 0; n--) { r = r * 2 + ((s16)i ^ k8[i & 7]); } return (u32)r; }
static u32 g2(u8 j, u8 i) { s16 r = j; r = r * 2 + ((s16)i ^ k8[i & 7]); return (u32)r; }
static u32 g3(u8 j, u8 i) { s16 r = j; r = r + ((s16)i ^ k8[j]); return (u32)r; }
static u32 g4(u8 j, u8 i) { u8 n; u16 r = 1; for (n = 4; n != 0; n--) { r = r * 2 + ((u16)i | k8[n]); } return (u32)r; }
static u32 g5(u8 j, u8 i) { u8 n; u16 r = 1; for (n = 4; n != 0; n--) { r = r * 2 + ((u16)i + k8[n]); t[n & 3] = i; } return (u32)r; }
static u32 f0(u8 j) { return g0(j, k8[j ^ 5]); }
static u32 f1(u8 j) { return g1(j, k8[j ^ 5]); }
static u32 f2(u8 j) { return g2(j, k8[j ^ 5]); }
static u32 f3(u8 j) { return g3(j, k8[j ^ 5]); }
static u32 f4(u8 j) { return g4(j, k8[j ^ 5]); }
static u32 f5(u8 j) { return g5(j, k8[j ^ 5]); }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 6 + 0] = f0((u8)j);
        fz_emp[j * 6 + 0] = 0;
        fz_res[j * 6 + 1] = f1((u8)j);
        fz_emp[j * 6 + 1] = 0;
        fz_res[j * 6 + 2] = f2((u8)j);
        fz_emp[j * 6 + 2] = 0;
        fz_res[j * 6 + 3] = f3((u8)j);
        fz_emp[j * 6 + 3] = 0;
        fz_res[j * 6 + 4] = f4((u8)j);
        fz_emp[j * 6 + 4] = 0;
        fz_res[j * 6 + 5] = f5((u8)j);
        fz_emp[j * 6 + 5] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
