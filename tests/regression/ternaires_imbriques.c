unsigned long fz_res[40];
unsigned long fz_emp[40];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
typedef struct { u8 h; u8 a; s8 b; u16 c; s16 d; u32 e; s32 f; } S;
static u16 t[4]; static s16 q[4]; static S gs; static s32 m; static u16 xu; static u32 gl;
static const u8 k8[8] = { 3, 200, 7, 1, 90, 255, 128, 2 }; static const s16 k16[8] = { 3, -200, 700, 1, -9000, 25, 128, 2 }; static const s32 k32[8] = { 3, -70000, 70000, 1, -9, 100000, 128, 2 };
static u32 f0(u8 j) { q[0] = j & 1; t[0] = (u16)((j & 2) ? (q[0] ? 0 : 0xdeadbeefUL) : 5); return t[0]; }
static u32 f1(u8 j) { gs.d = j & 1; xu = j & 2; m = k32[j]; return (u32)(s32)(gs.d ? (xu ? 5 : m) : -70000L); }
static u32 f2(u8 j) { gl = 70000ul * j; q[1] = j & 4; return (u32)(q[1] ? ((j & 1) ? gl : 7) : ((j & 2) ? 0xdeadbeefUL : m)); }
static u32 f3(u8 j) { u16 a = (u16)(k16[j] * 3); u8 b = (u8)(k8[j] + 5); s16 c = (s16)(k16[j] * 3); s32 d = (s32)(k32[j] * 1001); u32 e = (u32)(k32[j] * 1001); S z; z.a = b ^ 3; z.d = c; z.e = e + j; z.f = d; return (u32)(s32)(gs.d ? ((j & 1) && a ? (j < 2 || gs.a ? 5 : z.f) : 5) : -70000L) + z.a + (u32)z.d + z.e; }
static u32 f4(u8 j) { u16 a = (u16)(k16[j] * 3); s16 c = (s16)(k16[j] * 3); u32 e = (u32)(k32[j] * 1001); s32 d = (s32)(k32[j] * 1001); u8 b = (u8)(k8[j] + 5); S z; z.a = b ^ 3; z.c = a ^ 9; z.d = c; z.e = e + j; z.f = d; return (u32)z.a + z.c + (u32)z.d * 3 + z.e + (u32)z.f; }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 5 + 0] = f0((u8)j);
        fz_emp[j * 5 + 0] = 0;
        fz_res[j * 5 + 1] = f1((u8)j);
        fz_emp[j * 5 + 1] = 0;
        fz_res[j * 5 + 2] = f2((u8)j);
        fz_emp[j * 5 + 2] = 0;
        fz_res[j * 5 + 3] = f3((u8)j);
        fz_emp[j * 5 + 3] = 0;
        fz_res[j * 5 + 4] = f4((u8)j);
        fz_emp[j * 5 + 4] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
