unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
typedef struct { u8 h; u8 a; s8 b; u16 c; s16 d; u32 e; s32 f; } S;
static u8 g_u8[4]; static s8 g_s8[4]; static u16 g_u16[4]; static s16 g_s16[4]; static u32 g_u32[4]; static s32 g_s32[4];
static u8 h_u8; static s8 h_s8; static u16 h_u16; static s16 h_s16; static u32 h_u32; static s32 h_s32; static S gs; static S * const ps = &gs;
static const u8 k8[8] = { 3, 200, 7, 1, 90, 255, 128, 2 }; static const s16 k16[8] = { 3, -200, 700, 1, -9000, 25, 128, 2 }; static const s32 k32[8] = { 3, -70000, 70000, 1, -9, 100000, 128, 2 };
static u32 f0(u8 j) { u16 xu16 = (u16)(k16[j] * 3); u32 xu32 = (u32)(k32[j] * 1001); s16 xs16 = (s16)(k16[j] * 3); s8 xs8 = (s8)(k8[j] + 5); u8 xu8 = (u8)(k8[j] + 5); s32 xs32 = (s32)(k32[j] * 1001); S z; z.a = xu8 ^ 3; z.b = xs8; z.c = xu16 ^ 9; z.d = xs16; z.e = xu32 + j; z.f = xs32; { u8 n; u32 r = 0; for (n = 0; n < 3; n++) { r = r * 5 + (u32)(s32)(!xu32 ? (ps->c & 0) : (j > 4 ? 40000u : (j > 4 ? 300 : (xs8 & 0)))); xu8++; } return r; } }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 1 + 0] = f0((u8)j);
        fz_emp[j * 1 + 0] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
