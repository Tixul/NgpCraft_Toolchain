unsigned long fz_res[36];
unsigned long fz_emp[36];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned long u32; typedef long s32;
static u8 ga[4];
static u32 f0(u8 a, s8 b, u16 s, s16 t, u32 u, s32 v, u8 *p)
{
    u32 r;
    r = (u32)(b < (t || b));
    return r;
}
static u8 f1(u8 a, s8 b, u16 s, s16 t, u32 u, s32 v, u8 *p)
{
    u8 r;
    r = (u8)(((a == *p) - v) >= -*p);
    return r;
}
static u8 f2(u8 a, s8 b, u16 s, s16 t, u32 u, s32 v, u8 *p)
{
    u8 r;
    r = (u8)((s32)(~(a < 3)) / 5);
    return r;
}
static u16 f3(u8 a, s8 b, u16 s, s16 t, u32 u, s32 v, u8 *p)
{
    u16 r;
    r = (u16)((u32)(!u - !v));
    return r;
}
static u16 f4(u8 a, s8 b, u16 s, s16 t, u32 u, s32 v, u8 *p)
{
    u16 r;
    r = (u16)((!(b && v) - (v == b)) >> 1);
    return r;
}
static u32 f5(u8 a, s8 b, u16 s, s16 t, u32 u, s32 v, u8 *p)
{
    u32 r;
    r = (u32)(a < !(b && -*p));
    return r;
}
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 6; j++) {
        ga[0] = j; ga[1] = (u8)(j * 91); ga[2] = 0; ga[3] = (u8)(200 + j);
        fz_res[j * 6 + 0] = (u32)f0((u8)(j * 77), (s8)(j * 53 - 106), (u16)(j * 13111), (s16)(j * 9111 - 18222), (u32)j * 0x31234567ul, (s32)(j - 2) * 70001l, ga + (j & 3));
        fz_res[j * 6 + 1] = (u32)f1((u8)(j * 77), (s8)(j * 53 - 106), (u16)(j * 13111), (s16)(j * 9111 - 18222), (u32)j * 0x31234567ul, (s32)(j - 2) * 70001l, ga + (j & 3));
        fz_res[j * 6 + 2] = (u32)f2((u8)(j * 77), (s8)(j * 53 - 106), (u16)(j * 13111), (s16)(j * 9111 - 18222), (u32)j * 0x31234567ul, (s32)(j - 2) * 70001l, ga + (j & 3));
        fz_res[j * 6 + 3] = (u32)f3((u8)(j * 77), (s8)(j * 53 - 106), (u16)(j * 13111), (s16)(j * 9111 - 18222), (u32)j * 0x31234567ul, (s32)(j - 2) * 70001l, ga + (j & 3));
        fz_res[j * 6 + 4] = (u32)f4((u8)(j * 77), (s8)(j * 53 - 106), (u16)(j * 13111), (s16)(j * 9111 - 18222), (u32)j * 0x31234567ul, (s32)(j - 2) * 70001l, ga + (j & 3));
        fz_res[j * 6 + 5] = (u32)f5((u8)(j * 77), (s8)(j * 53 - 106), (u16)(j * 13111), (s16)(j * 9111 - 18222), (u32)j * 0x31234567ul, (s32)(j - 2) * 70001l, ga + (j & 3));
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void)
{
    fz_fait = 0;
    fz_run();
}
void ngc_game_tick(void)
{
}
