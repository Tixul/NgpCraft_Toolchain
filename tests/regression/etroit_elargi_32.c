unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
typedef struct { u8 h; u8 a; s8 b; u16 c; s16 d; u32 e; s32 f; } S;
static u16 t[4]; static s16 q[4]; static S gs; static s32 m; static u16 xu; static u32 gl;
static const u8 k8[8] = { 3, 200, 7, 1, 90, 255, 128, 2 }; static const s16 k16[8] = { 3, -200, 700, 1, -9000, 25, 128, 2 }; static const s32 k32[8] = { 3, -70000, 70000, 1, -9, 100000, 128, 2 };
static s8 gb; static u16 r16; static s16 rs; static S *ps;
static void av(u8 j) { ps = &gs; xu = j & 1; m = k32[j]; gl = 70000ul * j; gs.a = k8[j]; gs.b = (s8)k8[j ^ 2]; gs.c = k16[j]; gs.d = k16[j ^ 1]; }
static u32 f0(u8 j) { av(j); { S z; z.d = k16[j]; return (u32)(xu ? 5 : m) + (u32)z.d; } }
static u32 f1(u8 j) { av(j); { S z; z.b = (s8)k16[j]; return (u32)(xu ? 5 : -70000L) ^ (u32)z.b; } }
static u32 f2(u8 j) { av(j); { s16 z[3]; z[1] = k16[j]; return (xu ? gl : 9ul) | (u32)z[1]; } }
static u32 f3(u8 j) { av(j); { S z; z.c = k16[j]; return (u32)((s32)(xu ? 5 : m) + (s32)z.c); } }
static u32 f4(u8 j) { av(j); { u16 z[3]; z[1] = k16[j]; return (u32)((xu ? m : 9L) & (s32)z[1]); } }
static u32 f5(u8 j) { av(j); { S z; z.a = k8[j]; return (u32)((s32)(xu ? 5 : m) + (s32)z.a); } }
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
