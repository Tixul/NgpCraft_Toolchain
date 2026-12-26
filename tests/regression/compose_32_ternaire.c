unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
static u32 gl; static const u8 k8[8] = { 3, 200, 7, 1, 90, 255, 128, 2 };static const s16 k16[8] = { 3, -200, 700, 1, -9000, 25, 128, 2 };
static u32 g0(u8 j, u8 i) { u8 n; u16 a = 1; u32 r = j; gl = 70000ul * j; for (n = 0; n < 3; n++) { r ^= (k8[j] > i ? gl : ((j & 3) == 2 ? k8[i & 7] : n)); if ((j & 3) == 2) continue; a += k16[n]; } return (u32)r + a; }
static u32 g1(u8 j, u8 i) { u8 n; u16 a = 1; u32 r = j; gl = 70000ul * j; for (n = 0; n < 3; n++) { r ^= (k8[j] > i ? gl : n);  a += k16[n]; } return r + a; }
static u32 g2(u8 j, u8 i) { u8 n; u16 a = 1; u32 r = j; gl = 70000ul * j; for (n = 0; n < 3; n++) { r += (k8[j] > i ? gl : ((j & 3) == 2 ? k8[i & 7] : n));  a += k16[n]; } return r + a; }
static u32 g3(u8 j, u8 i) { u8 n; u16 a = 1; u32 r = j; gl = 70000ul * j; for (n = 0; n < 3; n++) { r -= (k8[j] > i ? gl : n);  a += k16[n]; } return r + a; }
static u32 f0(u8 j) { return g0(j, k8[j ^ 5]); }
static u32 f1(u8 j) { return g1(j, k8[j ^ 5]); }
static u32 f2(u8 j) { return g2(j, k8[j ^ 5]); }
static u32 f3(u8 j) { return g3(j, k8[j ^ 5]); }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 4 + 0] = f0((u8)j);
        fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = f1((u8)j);
        fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = f2((u8)j);
        fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = f3((u8)j);
        fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
