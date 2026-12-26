unsigned long fz_res[80];
unsigned long fz_emp[80];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
static const s32 k32[8] = { 3, -70000, 70000, 1, -9, 100000, 128, 2 }; static const s16 k16[8] = { 3, -200, 700, 1, -9000, 25, 128, 2 }; static u32 gl; static s16 gs; static u16 gu;
static u32 f0(u8 j) { s32 r = 1; r = r * 9 + (k32[j] | (s16)j); return (u32)r; }
static u32 f1(u8 j) { u8 n; s32 r = 1; for (n = 4; n != 0; n--) { r = r * 9 + (k32[n] | (s16)j); } return (u32)r; }
static u32 f2(u8 j) { u8 n; s32 r = 1; for (n = 4; n != 0; n--) { r = r * 9 + (k16[n] ^ k32[j]); } return (u32)r; }
static u32 f3(u8 j) { u8 n; u32 r = 1; gl = k32[j]; gs = k16[j]; for (n = 4; n != 0; n--) { r = r * 3 + (gl & gs); } return r; }
static u32 f4(u8 j) { u8 n; u32 r = 1; gl = k32[j]; gu = k16[j]; for (n = 4; n != 0; n--) { r = r * 3 + (gu ^ gl); } return r; }
static u32 f5(u8 j) { u32 r = j; u16 w = k16[j]; r = r * 5 + (k32[j] | w); return r; }
static u32 f6(u8 j) { s32 r = j; s16 w = k16[j]; r = (r * 5 + (w & k32[j])) - (w | r); return (u32)r; }
static u32 f7(u8 j) { s16 r = j; r = r * 5 + (k32[j] ^ k16[j]); return (u32)r; }
static u32 f8(u8 j) { s32 r = j; r = r * 5 + (k16[j] | 70000); return (u32)r; }
static u32 f9(u8 j) { s32 r = j; r = r * 5 + (k32[j] - k16[j]) + (k16[j] + k32[j]); return (u32)r; }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 10 + 0] = f0((u8)j);
        fz_emp[j * 10 + 0] = 0;
        fz_res[j * 10 + 1] = f1((u8)j);
        fz_emp[j * 10 + 1] = 0;
        fz_res[j * 10 + 2] = f2((u8)j);
        fz_emp[j * 10 + 2] = 0;
        fz_res[j * 10 + 3] = f3((u8)j);
        fz_emp[j * 10 + 3] = 0;
        fz_res[j * 10 + 4] = f4((u8)j);
        fz_emp[j * 10 + 4] = 0;
        fz_res[j * 10 + 5] = f5((u8)j);
        fz_emp[j * 10 + 5] = 0;
        fz_res[j * 10 + 6] = f6((u8)j);
        fz_emp[j * 10 + 6] = 0;
        fz_res[j * 10 + 7] = f7((u8)j);
        fz_emp[j * 10 + 7] = 0;
        fz_res[j * 10 + 8] = f8((u8)j);
        fz_emp[j * 10 + 8] = 0;
        fz_res[j * 10 + 9] = f9((u8)j);
        fz_emp[j * 10 + 9] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
