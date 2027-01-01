unsigned long fz_res[36];
unsigned long fz_emp[36];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
typedef struct { u8 a; u8 b; u16 t[6]; } S;
static u16 ga[8], gb[8], gm[3][4]; static S gs; static u16 *gp;
static u16 *gp2_0;
static u16 lis(u16 *x) { return (u16)(x[0] * 5u + x[1]); }
static u32 f0(u8 c, u8 k)
{
    u16 la[6]; u16 v = 77; u16 vv[2]; u16 *p = gb + 2; u16 *q; S *z = &gs; u16 r; u8 n;
    vv[0] = 78; vv[1] = 1234;
    for (n = 0; n < 6; n++) la[n] = (u16)(n * 311 + c);
    gp2_0 = c ? la + k : p++; r = gp2_0[0] + 5u;
    v += r;
    return (u32)(u16)(v + (u16)(p - gb));
}
static u16 *gp2_1;
static u32 f1(u8 c, u8 k)
{
    u16 la[6]; u16 v = 77; u16 vv[2]; u16 *p = gb + 2; u16 *q; S *z = &gs; u16 r; u8 n;
    vv[0] = 78; vv[1] = 1234;
    for (n = 0; n < 6; n++) la[n] = (u16)(n * 311 + c);
    q = c ? gb + 1 : p++; r = *q; r = r * 3u + q[1];
    v += r;
    return (u32)(u16)(v + (u16)(p - gb));
}
static u16 *gp2_2;
static u32 f2(u8 c, u8 k)
{
    u16 la[6]; u16 v = 77; u16 vv[2]; u16 *p = gb + 2; u16 *q; S *z = &gs; u16 r; u8 n;
    vv[0] = 78; vv[1] = 1234;
    for (n = 0; n < 6; n++) la[n] = (u16)(n * 311 + c);
    r = lis(c ? gp : &ga[k]);
    v += r;
    return (u32)(u16)(v + (u16)(p - gb));
}
static u16 *gp2_3;
static u32 f3(u8 c, u8 k)
{
    u16 la[6]; u16 v = 77; u16 vv[2]; u16 *p = gb + 2; u16 *q; S *z = &gs; u16 r; u8 n;
    vv[0] = 78; vv[1] = 1234;
    for (n = 0; n < 6; n++) la[n] = (u16)(n * 311 + c);
    gp2_3 = c ? gb + k + 1 : gp; r = gp2_3[0] + 5u;
    v += r;
    return (u32)(u16)(v + (u16)(p - gb));
}
static u16 *gp2_4;
static u32 f4(u8 c, u8 k)
{
    u16 la[6]; u16 v = 77; u16 vv[2]; u16 *p = gb + 2; u16 *q; S *z = &gs; u16 r; u8 n;
    vv[0] = 78; vv[1] = 1234;
    for (n = 0; n < 6; n++) la[n] = (u16)(n * 311 + c);
    gp2_4 = c ? p : (k ? ga + 1 : gb + k); r = gp2_4[0] + 5u;
    v += r;
    return (u32)(u16)(v + (u16)(p - gb));
}
static u16 *gp2_5;
static u32 f5(u8 c, u8 k)
{
    u16 la[6]; u16 v = 77; u16 vv[2]; u16 *p = gb + 2; u16 *q; S *z = &gs; u16 r; u8 n;
    vv[0] = 78; vv[1] = 1234;
    for (n = 0; n < 6; n++) la[n] = (u16)(n * 311 + c);
    r = *(c ? ga : gp - k);
    v += r;
    return (u32)(u16)(v + (u16)(p - gb));
}
static void fz_run(void)
{
    unsigned char j, k; u32 h;
    gp = ga + 3;
    for (k = 0; k < 8; k++) { ga[k] = (u16)(k * 2711 + 5); gb[k] = (u16)(k * 377 + 9); }
    for (k = 0; k < 12; k++) gm[k >> 2][k & 3] = (u16)(k * 1711 + 3);
    for (k = 0; k < 6; k++) gs.t[k] = (u16)(k * 911 + 7);
    for (j = 0; j < 6; j++) {
        fz_res[j * 6 + 0] = f0((u8)(j & 1), (u8)(j >> 1));
        fz_res[j * 6 + 1] = f1((u8)(j & 1), (u8)(j >> 1));
        fz_res[j * 6 + 2] = f2((u8)(j & 1), (u8)(j >> 1));
        fz_res[j * 6 + 3] = f3((u8)(j & 1), (u8)(j >> 1));
        fz_res[j * 6 + 4] = f4((u8)(j & 1), (u8)(j >> 1));
        fz_res[j * 6 + 5] = f5((u8)(j & 1), (u8)(j >> 1));
        h = 0; for (k = 0; k < 8; k++) h = (h << 5) + (h >> 27) + ga[k];
        fz_emp[j * 6] = h;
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
