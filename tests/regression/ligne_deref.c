unsigned long fz_res[36];
unsigned long fz_emp[36];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef unsigned long u32;
typedef struct { u16 a; u8 b; u8 c; } S;
typedef struct { u8 h; u8 i; s16 t[2][8]; s16 u[8]; } Z;
static s16 ga[8], gm[2][8], g3[2][2][8]; static Z gs, ts[2]; static s16 *gp, *gq; static u8 kk;
static u32 lis(s16 *x) { return (u32)(x[0]) * 5ul + (u32)(x[1]); }
static u32 f0(u8 c, u8 k, u16 s)
{
    s16 la[8], lm[2][8]; Z ls; s16 (*pl)[8] = gm; s16 *p = ga; s16 *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n] = (s16)(n * 311 + c); lm[0][n] = (s16)(n * 17 + 900 + c); lm[1][n] = (s16)(n * 19 + 1500 + k); ls.t[0][n] = (s16)(n * 23 + 2000); ls.t[1][n] = (s16)(n * 29 + 2500); ls.u[n] = (s16)(n * 31 + 3000); }
    q = (c ? gm[(s & 1)] : *(gm + (u8)((k + 1) & 1)) + 1); r = (u32)(q == gp + 4 - (s & 3));
    return r;
}
static u32 f1(u8 c, u8 k, u16 s)
{
    s16 la[8], lm[2][8]; Z ls; s16 (*pl)[8] = gm; s16 *p = ga; s16 *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n] = (s16)(n * 311 + c); lm[0][n] = (s16)(n * 17 + 900 + c); lm[1][n] = (s16)(n * 19 + 1500 + k); ls.t[0][n] = (s16)(n * 23 + 2000); ls.t[1][n] = (s16)(n * 29 + 2500); ls.u[n] = (s16)(n * 31 + 3000); }
    q = *(pl + 1) + (kk + 1); *q = la[1]; r = (u32)(*(*(pl + 1) + (kk + 1)));
    return r;
}
static u32 f2(u8 c, u8 k, u16 s)
{
    s16 la[8], lm[2][8]; Z ls; s16 (*pl)[8] = gm; s16 *p = ga; s16 *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n] = (s16)(n * 311 + c); lm[0][n] = (s16)(n * 17 + 900 + c); lm[1][n] = (s16)(n * 19 + 1500 + k); ls.t[0][n] = (s16)(n * 23 + 2000); ls.t[1][n] = (s16)(n * 29 + 2500); ls.u[n] = (s16)(n * 31 + 3000); }
    q = (k & 1 ? la : g3[(s16)(k & 1)][(u16)(k & 1)]) + (s & 3); *q = la[1]; r = (u32)(*((k & 1 ? la : g3[(s16)(k & 1)][(u16)(k & 1)]) + (s & 3)));
    return r;
}
static u32 f3(u8 c, u8 k, u16 s)
{
    s16 la[8], lm[2][8]; Z ls; s16 (*pl)[8] = gm; s16 *p = ga; s16 *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n] = (s16)(n * 311 + c); lm[0][n] = (s16)(n * 17 + 900 + c); lm[1][n] = (s16)(n * 19 + 1500 + k); ls.t[0][n] = (s16)(n * 23 + 2000); ls.t[1][n] = (s16)(n * 29 + 2500); ls.u[n] = (s16)(n * 31 + 3000); }
    q = la + 4 - (u16)(k & 1); r = (u32)(*q);
    return r;
}
static u32 f4(u8 c, u8 k, u16 s)
{
    s16 la[8], lm[2][8]; Z ls; s16 (*pl)[8] = gm; s16 *p = ga; s16 *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n] = (s16)(n * 311 + c); lm[0][n] = (s16)(n * 17 + 900 + c); lm[1][n] = (s16)(n * 19 + 1500 + k); ls.t[0][n] = (s16)(n * 23 + 2000); ls.t[1][n] = (s16)(n * 29 + 2500); ls.u[n] = (s16)(n * 31 + 3000); }
    q = (c ? la : z->u + 1); q += 1; r = (u32)(*q);
    return r;
}
static u32 f5(u8 c, u8 k, u16 s)
{
    s16 la[8], lm[2][8]; Z ls; s16 (*pl)[8] = gm; s16 *p = ga; s16 *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n] = (s16)(n * 311 + c); lm[0][n] = (s16)(n * 17 + 900 + c); lm[1][n] = (s16)(n * 19 + 1500 + k); ls.t[0][n] = (s16)(n * 23 + 2000); ls.t[1][n] = (s16)(n * 29 + 2500); ls.u[n] = (s16)(n * 31 + 3000); }
    q = (gm[(s & 1)] + (k & 3)); q += 1; r = (u32)(*q);
    return r;
}
static void fz_run(void)
{
    unsigned char j, k; u32 h;
    gp = ga;
    for (j = 0; j < 6; j++) {
        for (k = 0; k < 8; k++) { ga[k] = (s16)(k * 2711 + 5); gm[0][k] = (s16)(k * 1711 + 3); gm[1][k] = (s16)(k * 1712 + 103); g3[0][0][k] = (s16)(k * 811 + 0); g3[0][1][k] = (s16)(k * 812 + 50); g3[1][0][k] = (s16)(k * 813 + 300); g3[1][1][k] = (s16)(k * 814 + 350); gs.t[0][k] = (s16)(k * 611 + 0); gs.t[1][k] = (s16)(k * 612 + 7); ts[0].t[0][k] = (s16)(k * 615 + 91); ts[0].t[1][k] = (s16)(k * 616 + 98); ts[1].t[0][k] = (s16)(k * 619 + 182); ts[1].t[1][k] = (s16)(k * 620 + 189); gs.u[k] = (s16)(k * 511 + 0); ts[0].u[k] = (s16)(k * 515 + 93); ts[1].u[k] = (s16)(k * 519 + 186); }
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
