unsigned long fz_res[24];
unsigned long fz_emp[24];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
static u16 t[4]; static const s16 k16[8] = { 3, -200, 700, 1, -9000, 25, 128, 2 }; static const s16 q16[8] = { 5, 100, -700, 8, 900, 27, 1280, 6 }; static const s32 k32[8] = { 3, -70000, 70000, 1, -9, 100000, 128, 2 };
static u32 g0(u8 j, u8 i) { u8 n; u16 a = 1; s16 r = 1; for (n = 4; n != 0; n--) { r = r * 5 + (n < j ? i : ((j & 3) == 2 ? k16[j] : j)); if (n < j) { r = r * 3 + (40000u | i); } else { r = r * 5 + (k16[n] | k16[n]); } } return (u32)r + a + t[1]; }
static u32 g1(u8 j, u8 i) { u8 n; u16 a = 1; s16 r = 1; for (n = 4; n != 0; n--) { r = r * 5 + (n < j ? i : ((j & 3) == 2 ? k16[j] : j)); if (n < j) { r = r * 3 + (40000u | i); } else { r = r * 5 + (k16[n] | q16[n]); } } return (u32)r + a + t[1]; }
static u32 g2(u8 j, u8 i) { u8 n; u16 a = 1; s16 r = 1; for (n = 4; n != 0; n--) { r = r * 5 + (n < j ? i : ((j & 3) == 2 ? k16[j] : j)); if (n < j) { r = r * 3 + (40000u | i); } else { r = r * 5 + (k16[n] - q16[j]); } } return (u32)r + a + t[1]; }
static u32 f0(u8 j) { return g0(j, j * 7 + 90); }
static u32 f1(u8 j) { return g1(j, j * 7 + 90); }
static u32 f2(u8 j) { return g2(j, j * 7 + 90); }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 3 + 0] = f0((u8)j);
        fz_emp[j * 3 + 0] = 0;
        fz_res[j * 3 + 1] = f1((u8)j);
        fz_emp[j * 3 + 1] = 0;
        fz_res[j * 3 + 2] = f2((u8)j);
        fz_emp[j * 3 + 2] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
