unsigned long fz_res[56];
unsigned long fz_emp[56];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
static const s32 k32[8] = { 3, -70000, 70000, 1, -9, 100000, 128, 2 }; static const s16 k16[8] = { 3, -200, 700, 1, -9000, 25, 128, 2 };
static u32 f0(u8 j) { u8 n; s32 r = 0; for (n = 4; n != 0; n--) { r = r * 9 + ((u16)j * 3 + k32[n]); } return (u32)r; }
static u32 f1(u8 j) { u8 n; s32 r = 0; for (n = 4; n != 0; n--) { if (j == 9) continue; r = r * 9 + ((u16)j * 3 + k32[n]); } return (u32)r; }
static u32 f2(u8 j) { s32 r = j; r = r * 9 + ((u16)j * 3 + k32[j]); return (u32)r; }
static u32 f3(u8 j) { u8 n; s32 r = 0; for (n = 4; n != 0; n--) { r = r * 9 + (k16[j] + k32[n]); } return (u32)r; }
static u32 f4(u8 j) { u8 n; s32 r = 0; for (n = 4; n != 0; n--) { r = r * 9 + (k32[n] - (u16)j * 3); } return (u32)r; }
static u32 g5(u8 j, u8 i) { u8 n; s32 r = 0; for (n = 4; n != 0; n--) { if (i != 200) continue; r = r * 9 + ((u16)j * 3 + k32[n]); } return (u32)r; }
static u32 f5(u8 j) { return g5(j, 200); }
static u32 g6(u8 j, u8 i) { u8 n; s16 r = 1; for (n = 4; n != 0; n--) { r = r * 9 + (j > 4 ? 70000 : 40000u); r = r * 9 + i; } return (u32)r; }
static u32 f6(u8 j) { return g6(j, 200); }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 7 + 0] = f0((u8)j);
        fz_emp[j * 7 + 0] = 0;
        fz_res[j * 7 + 1] = f1((u8)j);
        fz_emp[j * 7 + 1] = 0;
        fz_res[j * 7 + 2] = f2((u8)j);
        fz_emp[j * 7 + 2] = 0;
        fz_res[j * 7 + 3] = f3((u8)j);
        fz_emp[j * 7 + 3] = 0;
        fz_res[j * 7 + 4] = f4((u8)j);
        fz_emp[j * 7 + 4] = 0;
        fz_res[j * 7 + 5] = f5((u8)j);
        fz_emp[j * 7 + 5] = 0;
        fz_res[j * 7 + 6] = f6((u8)j);
        fz_emp[j * 7 + 6] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
