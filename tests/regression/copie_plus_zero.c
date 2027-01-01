unsigned long fz_res[36];
unsigned long fz_emp[36];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned long u32;
typedef struct { u8 h; u8 a; u8 *q; } Z;
static u8 ga[8]; static Z gz; static u8 *gp;
static u8 lis2(u8 *x) { return x[1]; }
static u8 f0(u8 c, u8 k, u16 s, u8 *p, Z *z)
{
    u8 r;
    r = (u8)((-p[1] > 0 ? 7 : 9));
    return r;
}
static s16 f1(u8 c, u8 k, u16 s, u8 *p, Z *z)
{
    s16 r;
    r = (s16)((-gp[k & 3] > k ? 7 : 9));
    return r;
}
static u32 f2(u8 c, u8 k, u16 s, u8 *p, Z *z)
{
    u32 r;
    r = (u32)((u16)(-*(c ? p : gp)) / 3);
    return r;
}
static u16 f3(u8 c, u8 k, u16 s, u8 *p, Z *z)
{
    u16 r;
    r = (u16)(!*(c ? p : gp));
    return r;
}
static u16 f4(u8 c, u8 k, u16 s, u8 *p, Z *z)
{
    u16 r;
    r = (u16)((-*z->q > 0 ? 7 : 9));
    return r;
}
static u32 f5(u8 c, u8 k, u16 s, u8 *p, Z *z)
{
    u32 r;
    r = (u32)((u8)(-p[k]));
    return r;
}
static void fz_run(void)
{
    unsigned char j, k;
    gp = ga + 1; gz.q = ga + 3;
    for (j = 0; j < 6; j++) {
        for (k = 0; k < 8; k++) ga[k] = (u8)((k * 71 + 13) * (j * 37 + 1)); ga[j] = 0;
        gz.a = (u8)(j * 77 + 5);
        fz_res[j * 6 + 0] = (u32)f0((u8)(j & 1), (u8)(j >> 1), (u16)(j * 3), ga + 2, &gz);
        fz_res[j * 6 + 1] = (u32)f1((u8)(j & 1), (u8)(j >> 1), (u16)(j * 3), ga + 2, &gz);
        fz_res[j * 6 + 2] = (u32)f2((u8)(j & 1), (u8)(j >> 1), (u16)(j * 3), ga + 2, &gz);
        fz_res[j * 6 + 3] = (u32)f3((u8)(j & 1), (u8)(j >> 1), (u16)(j * 3), ga + 2, &gz);
        fz_res[j * 6 + 4] = (u32)f4((u8)(j & 1), (u8)(j >> 1), (u16)(j * 3), ga + 2, &gz);
        fz_res[j * 6 + 5] = (u32)f5((u8)(j & 1), (u8)(j >> 1), (u16)(j * 3), ga + 2, &gz);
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
