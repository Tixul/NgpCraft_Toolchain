unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
static const s32 k32[8] = { 3, -70000, 70000, 1, -9, 100000, 128, 2 };
static u32 f0(u8 j) { s32 r = j; r = r * 5 + (k32[j] - j); return (u32)r; }
static u32 f1(u8 j) { u8 n; s32 r = j; for (n = 0; n < 3; n++) { r = r * 5 + (k32[n] - j); } return (u32)r; }
static u32 f2(u8 j) { u8 n; s32 r = j; for (n = 0; n < 3; n++) { r = r * 3 + (k32[n] - j); } return (u32)r; }
static u32 f3(u8 j) { u8 n; s32 r = j; for (n = 0; n < 3; n++) { r = r * 5 + k32[n]; } return (u32)r; }
static u32 f4(u8 j) { u8 n; u32 r = j; for (n = 0; n < 3; n++) { u8 k; for (k = 0; k < 2; k++) { r = r * 5 + (k32[n] - j); } } return (u32)r; }
static u32 f5(u8 j) { u8 n; s32 r = j; for (n = 0; n < 3; n++) { u8 k; for (k = 0; k < 2; k++) { r = r * 5 + (k32[n] - j); } } return (u32)r; }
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
