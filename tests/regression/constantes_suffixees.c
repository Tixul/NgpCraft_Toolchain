unsigned long fz_res[72];
unsigned long fz_emp[72];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
static s8 g[4]; static u8 h[4]; static u16 y; static const s8 v[8] = { 3, -51, 7, 1, 90, -1, -128, 2 };
static u32 f0(u8 j) { g[1] = v[j]; y = (u16)(g[1] & -70000L); return y; }
static u32 f1(u8 j) { g[1] = v[j]; return (u32)(g[1] & -70000L) + (u32)(g[1] | ~5L); }
static u32 f2(u8 j) { h[1] = v[j]; return (u32)(h[1] | -5L) ^ (u32)(h[1] ^ ~0x81L); }
static u32 f3(u8 j) { h[1] = v[j]; y = h[1] | -5u; return y; }
static u32 f4(u8 j) { u8 a = v[j]; s32 b = a & -5L; b += a | ~300L; return b; }
static u32 f5(u8 j) { u8 a = v[j]; a &= -5L; a |= ~0xF0L; h[1] = a & ~6L; return h[1] + (u32)a; }
static u32 f6(u8 j) { s8 a = v[j]; if (a & -256L) return 3; if (a | -1L) return 4; return 9; }
static u32 f7(u8 j) { u8 a = v[j]; u32 r = 0; if (a == -5L) r = 3; if ((a & ~1L) == (3L - 1L)) r |= 4; return r + (a + -5L) + (a * -3L) + (a - ~4L); }
static u32 f8(u8 j) { u8 a = v[j]; return (u32)(j ? a & -5L : a ^ -70000L); }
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
