unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
typedef struct { u8 h; u8 a; s8 b; u16 c; s16 d; u32 e; s32 f; } S;
static u16 t[4]; static s16 q[4]; static S gs; static s32 m; static u16 xu; static u32 gl;
static const u8 k8[8] = { 3, 200, 7, 1, 90, 255, 128, 2 }; static const s16 k16[8] = { 3, -200, 700, 1, -9000, 25, 128, 2 }; static const s32 k32[8] = { 3, -70000, 70000, 1, -9, 100000, 128, 2 };
static s16 gz; static s8 gb; static s16 ga[4]; static s8 gt[4];
static S *ps; static u16 r16; static s16 rs; static u32 r32; static u16 id(u16 x) { return x; } static s16 ids(s16 x) { return x; } static u32 id4(u32 x) { return x; } static u8 id1(u8 x) { return x; }
#define av2(j) (void)0
static void av(u8 j) { ps = &gs; xu = j & 1; m = k32[j]; gl = 70000ul * j; }
static u32 g0(u8 j, u8 i) { u8 n; u16 a = 1; u32 r = 1; av2(j); for (n = j & 1; n < 5; n += 2) { r = r * 5 + ((u8)(j + i) | (u8)(j + i)); if (j > 4) { if ((j & 3) == 2) { r += (i != 200 ? k8[i & 7] : gl); } else { a += (i & 1 ? k8[i & 7] : k8[i & 7]); } } else { r += (k32[n] & (s16)i); } r = r * 3 + (j < i ? gl : (i != 200 ? k8[i & 7] : (s16)i)); } return (u32)r + a + t[1]; }
static u32 f0(u8 j) { t[0] = t[1] = t[2] = t[3] = j; return g0(j, k8[j ^ 5]); } /* { u8 n; u16 a = 1; u32 r = 1; av2(j); for (n = j & 1; n < 5; n += 2) { r = r * 5 + ((u8)(j + i) | (u8)(j + i)); if (j > 4) { if ((j & 3) == 2) { r += (i != 200 ? k8[i & 7] : gl); } else { a += (i & 1 ? k8[i & 7] : k8[i & 7]); } } else { r += (k32[n] & (s16)i); } r = r * 3 + (j < i ? gl : (i != 200 ? k8[i & 7] : (s16)i)); } return (u32)r + a + t[1]; } */
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        av((u8)j);
        fz_res[j * 1 + 0] = f0((u8)j);
        fz_emp[j * 1 + 0] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
