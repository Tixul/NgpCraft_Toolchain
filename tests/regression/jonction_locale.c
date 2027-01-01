unsigned long fz_res[36];
unsigned long fz_emp[36];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef unsigned long u32;
typedef struct { u16 a; u8 b; u8 c; } S;
typedef struct { u8 h; u8 i; u32 t[2][8]; u32 u[8]; } Z;
static u32 ga[8], gm[2][8], g3[2][2][8]; static Z gs, ts[2]; static u32 *gp, *gq; static u8 kk;
static u32 lis(u32 *x) { return (u32)(x[0]) * 5ul + (u32)(x[1]); }
static u32 f0(u8 c, u8 k, u16 s)
{
    u32 la[8], lm[2][8]; Z ls; u32 (*pl)[8] = gm; u32 *p = ga; u32 *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n] = (u32)(n * 311 + c); lm[0][n] = (u32)(n * 17 + 900 + c); lm[1][n] = (u32)(n * 19 + 1500 + k); ls.t[0][n] = (u32)(n * 23 + 2000); ls.t[1][n] = (u32)(n * 29 + 2500); ls.u[n] = (u32)(n * 31 + 3000); }
    q = (k & 1 ? ls.t[(s & 1)] : ga) + 0; *q = la[1]; r = (u32)(*((k & 1 ? ls.t[(s & 1)] : ga) + 0));
    return r;
}
static u32 f1(u8 c, u8 k, u16 s)
{
    u32 la[8], lm[2][8]; Z ls; u32 (*pl)[8] = gm; u32 *p = ga; u32 *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n] = (u32)(n * 311 + c); lm[0][n] = (u32)(n * 17 + 900 + c); lm[1][n] = (u32)(n * 19 + 1500 + k); ls.t[0][n] = (u32)(n * 23 + 2000); ls.t[1][n] = (u32)(n * 29 + 2500); ls.u[n] = (u32)(n * 31 + 3000); }
    r = lis(ga + (u16)(k & 1) + 1);
    return r;
}
static u32 f2(u8 c, u8 k, u16 s)
{
    u32 la[8], lm[2][8]; Z ls; u32 (*pl)[8] = gm; u32 *p = ga; u32 *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n] = (u32)(n * 311 + c); lm[0][n] = (u32)(n * 17 + 900 + c); lm[1][n] = (u32)(n * 19 + 1500 + k); ls.t[0][n] = (u32)(n * 23 + 2000); ls.t[1][n] = (u32)(n * 29 + 2500); ls.u[n] = (u32)(n * 31 + 3000); }
    r = (u32)(*(ga + 0 + 1));
    return r;
}
static u32 f3(u8 c, u8 k, u16 s)
{
    u32 la[8], lm[2][8]; Z ls; u32 (*pl)[8] = gm; u32 *p = ga; u32 *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n] = (u32)(n * 311 + c); lm[0][n] = (u32)(n * 17 + 900 + c); lm[1][n] = (u32)(n * 19 + 1500 + k); ls.t[0][n] = (u32)(n * 23 + 2000); ls.t[1][n] = (u32)(n * 29 + 2500); ls.u[n] = (u32)(n * 31 + 3000); }
    q = (u32 *)z->u + (s & 3); q += kk; r = (u32)(*q);
    return r;
}
static u32 f4(u8 c, u8 k, u16 s)
{
    u32 la[8], lm[2][8]; Z ls; u32 (*pl)[8] = gm; u32 *p = ga; u32 *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n] = (u32)(n * 311 + c); lm[0][n] = (u32)(n * 17 + 900 + c); lm[1][n] = (u32)(n * 19 + 1500 + k); ls.t[0][n] = (u32)(n * 23 + 2000); ls.t[1][n] = (u32)(n * 29 + 2500); ls.u[n] = (u32)(n * 31 + 3000); }
    q = (p + (u16)(k & 1)); r = (u32)(q == (k & 1 ? p : ga) + (u16)(k & 1));
    return r;
}
static u32 f5(u8 c, u8 k, u16 s)
{
    u32 la[8], lm[2][8]; Z ls; u32 (*pl)[8] = gm; u32 *p = ga; u32 *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n] = (u32)(n * 311 + c); lm[0][n] = (u32)(n * 17 + 900 + c); lm[1][n] = (u32)(n * 19 + 1500 + k); ls.t[0][n] = (u32)(n * 23 + 2000); ls.t[1][n] = (u32)(n * 29 + 2500); ls.u[n] = (u32)(n * 31 + 3000); }
    q = (s & 3) + pl[(k & 1)]; r = (u32)(*q);
    return r;
}
static void fz_run(void)
{
    unsigned char j, k; u32 h;
    gp = ga;
    for (j = 0; j < 6; j++) {
        for (k = 0; k < 8; k++) { ga[k] = (u32)(k * 2711 + 5); gm[0][k] = (u32)(k * 1711 + 3); gm[1][k] = (u32)(k * 1712 + 103); g3[0][0][k] = (u32)(k * 811 + 0); g3[0][1][k] = (u32)(k * 812 + 50); g3[1][0][k] = (u32)(k * 813 + 300); g3[1][1][k] = (u32)(k * 814 + 350); gs.t[0][k] = (u32)(k * 611 + 0); gs.t[1][k] = (u32)(k * 612 + 7); ts[0].t[0][k] = (u32)(k * 615 + 91); ts[0].t[1][k] = (u32)(k * 616 + 98); ts[1].t[0][k] = (u32)(k * 619 + 182); ts[1].t[1][k] = (u32)(k * 620 + 189); gs.u[k] = (u32)(k * 511 + 0); ts[0].u[k] = (u32)(k * 515 + 93); ts[1].u[k] = (u32)(k * 519 + 186); }
        kk = (u8)(j & 1);
        fz_res[j * 6 + 0] = f0((u8)(j & 1), (u8)(j >> 1), (u16)(j * 3));
        fz_res[j * 6 + 1] = f1((u8)(j & 1), (u8)(j >> 1), (u16)(j * 3));
        fz_res[j * 6 + 2] = f2((u8)(j & 1), (u8)(j >> 1), (u16)(j * 3));
        fz_res[j * 6 + 3] = f3((u8)(j & 1), (u8)(j >> 1), (u16)(j * 3));
        fz_res[j * 6 + 4] = f4((u8)(j & 1), (u8)(j >> 1), (u16)(j * 3));
        fz_res[j * 6 + 5] = f5((u8)(j & 1), (u8)(j >> 1), (u16)(j * 3));
        h = 0; for (k = 0; k < sizeof(ga); k++) h = (h << 5) + (h >> 27) + ((u8 *)ga)[k];
        for (k = 0; k < sizeof(gm); k++) h = (h << 5) + (h >> 27) + ((u8 *)gm)[k];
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
