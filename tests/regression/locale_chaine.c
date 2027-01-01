unsigned long fz_res[36];
unsigned long fz_emp[36];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef unsigned long u32;
typedef struct { u16 a; u8 b; u8 c; } S;
typedef struct { u8 h; u8 i; S t[2][8]; S u[8]; } Z;
static S ga[8], gm[2][8], g3[2][2][8]; static Z gs, ts[2]; static S *gp, *gq; static u8 kk;
static u32 lis(S *x) { return (u32)(x[0]).b + (x[0]).a * 5ul + (u32)(x[1]).b + (x[1]).a; }
static u32 f0(u8 c, u8 k, u16 s)
{
    S la[8], lm[2][8]; Z ls; S (*pl)[8] = gm; S *p = ga; S *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n].a = (u16)(n * 311 + c); la[n].b = (u8)(n * 311 + c >> 3); la[n].c = 0; lm[0][n].a = (u16)(n * 17 + 900 + c); lm[0][n].b = (u8)(n * 17 + 900 + c >> 3); lm[0][n].c = 0; lm[1][n].a = (u16)(n * 19 + 1500 + k); lm[1][n].b = (u8)(n * 19 + 1500 + k >> 3); lm[1][n].c = 0; ls.t[0][n].a = (u16)(n * 23 + 2000); ls.t[0][n].b = (u8)(n * 23 + 2000 >> 3); ls.t[0][n].c = 0; ls.t[1][n].a = (u16)(n * 29 + 2500); ls.t[1][n].b = (u8)(n * 29 + 2500 >> 3); ls.t[1][n].c = 0; ls.u[n].a = (u16)(n * 31 + 3000); ls.u[n].b = (u8)(n * 31 + 3000 >> 3); ls.u[n].c = 0; }
    q = &p[kk]; q += (k & 3); r = (u32)(*q).b + (*q).a;
    return r;
}
static u32 f1(u8 c, u8 k, u16 s)
{
    S la[8], lm[2][8]; Z ls; S (*pl)[8] = gm; S *p = ga; S *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n].a = (u16)(n * 311 + c); la[n].b = (u8)(n * 311 + c >> 3); la[n].c = 0; lm[0][n].a = (u16)(n * 17 + 900 + c); lm[0][n].b = (u8)(n * 17 + 900 + c >> 3); lm[0][n].c = 0; lm[1][n].a = (u16)(n * 19 + 1500 + k); lm[1][n].b = (u8)(n * 19 + 1500 + k >> 3); lm[1][n].c = 0; ls.t[0][n].a = (u16)(n * 23 + 2000); ls.t[0][n].b = (u8)(n * 23 + 2000 >> 3); ls.t[0][n].c = 0; ls.t[1][n].a = (u16)(n * 29 + 2500); ls.t[1][n].b = (u8)(n * 29 + 2500 >> 3); ls.t[1][n].c = 0; ls.u[n].a = (u16)(n * 31 + 3000); ls.u[n].b = (u8)(n * 31 + 3000 >> 3); ls.u[n].c = 0; }
    r = (u32)((p + (1 + 1))[1]).b + ((p + (1 + 1))[1]).a;
    return r;
}
static S *rend2(u8 c, u8 k, u16 s) { return g3[(u16)(k & 1)][(u16)(k & 1)] + (k & 3) + 1; }
static u32 f2(u8 c, u8 k, u16 s)
{
    S la[8], lm[2][8]; Z ls; S (*pl)[8] = gm; S *p = ga; S *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n].a = (u16)(n * 311 + c); la[n].b = (u8)(n * 311 + c >> 3); la[n].c = 0; lm[0][n].a = (u16)(n * 17 + 900 + c); lm[0][n].b = (u8)(n * 17 + 900 + c >> 3); lm[0][n].c = 0; lm[1][n].a = (u16)(n * 19 + 1500 + k); lm[1][n].b = (u8)(n * 19 + 1500 + k >> 3); lm[1][n].c = 0; ls.t[0][n].a = (u16)(n * 23 + 2000); ls.t[0][n].b = (u8)(n * 23 + 2000 >> 3); ls.t[0][n].c = 0; ls.t[1][n].a = (u16)(n * 29 + 2500); ls.t[1][n].b = (u8)(n * 29 + 2500 >> 3); ls.t[1][n].c = 0; ls.u[n].a = (u16)(n * 31 + 3000); ls.u[n].b = (u8)(n * 31 + 3000 >> 3); ls.u[n].c = 0; }
    r = (u32)(*rend2(c, k, s)).b + (*rend2(c, k, s)).a;
    return r;
}
static u32 f3(u8 c, u8 k, u16 s)
{
    S la[8], lm[2][8]; Z ls; S (*pl)[8] = gm; S *p = ga; S *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n].a = (u16)(n * 311 + c); la[n].b = (u8)(n * 311 + c >> 3); la[n].c = 0; lm[0][n].a = (u16)(n * 17 + 900 + c); lm[0][n].b = (u8)(n * 17 + 900 + c >> 3); lm[0][n].c = 0; lm[1][n].a = (u16)(n * 19 + 1500 + k); lm[1][n].b = (u8)(n * 19 + 1500 + k >> 3); lm[1][n].c = 0; ls.t[0][n].a = (u16)(n * 23 + 2000); ls.t[0][n].b = (u8)(n * 23 + 2000 >> 3); ls.t[0][n].c = 0; ls.t[1][n].a = (u16)(n * 29 + 2500); ls.t[1][n].b = (u8)(n * 29 + 2500 >> 3); ls.t[1][n].c = 0; ls.u[n].a = (u16)(n * 31 + 3000); ls.u[n].b = (u8)(n * 31 + 3000 >> 3); ls.u[n].c = 0; }
    q = g3[kk][(s16)(k & 1)] + (1 + 1); *q = la[1]; r = (u32)(*(g3[kk][(s16)(k & 1)] + (1 + 1))).b + (*(g3[kk][(s16)(k & 1)] + (1 + 1))).a;
    return r;
}
static u32 f4(u8 c, u8 k, u16 s)
{
    S la[8], lm[2][8]; Z ls; S (*pl)[8] = gm; S *p = ga; S *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n].a = (u16)(n * 311 + c); la[n].b = (u8)(n * 311 + c >> 3); la[n].c = 0; lm[0][n].a = (u16)(n * 17 + 900 + c); lm[0][n].b = (u8)(n * 17 + 900 + c >> 3); lm[0][n].c = 0; lm[1][n].a = (u16)(n * 19 + 1500 + k); lm[1][n].b = (u8)(n * 19 + 1500 + k >> 3); lm[1][n].c = 0; ls.t[0][n].a = (u16)(n * 23 + 2000); ls.t[0][n].b = (u8)(n * 23 + 2000 >> 3); ls.t[0][n].c = 0; ls.t[1][n].a = (u16)(n * 29 + 2500); ls.t[1][n].b = (u8)(n * 29 + 2500 >> 3); ls.t[1][n].c = 0; ls.u[n].a = (u16)(n * 31 + 3000); ls.u[n].b = (u8)(n * 31 + 3000 >> 3); ls.u[n].c = 0; }
    r = lis(gm[(u16)(k & 1)]);
    return r;
}
static u32 f5(u8 c, u8 k, u16 s)
{
    S la[8], lm[2][8]; Z ls; S (*pl)[8] = gm; S *p = ga; S *q; Z *z = &ts[k & 1]; u32 r; u8 n;
    for (n = 0; n < 8; n++) { la[n].a = (u16)(n * 311 + c); la[n].b = (u8)(n * 311 + c >> 3); la[n].c = 0; lm[0][n].a = (u16)(n * 17 + 900 + c); lm[0][n].b = (u8)(n * 17 + 900 + c >> 3); lm[0][n].c = 0; lm[1][n].a = (u16)(n * 19 + 1500 + k); lm[1][n].b = (u8)(n * 19 + 1500 + k >> 3); lm[1][n].c = 0; ls.t[0][n].a = (u16)(n * 23 + 2000); ls.t[0][n].b = (u8)(n * 23 + 2000 >> 3); ls.t[0][n].c = 0; ls.t[1][n].a = (u16)(n * 29 + 2500); ls.t[1][n].b = (u8)(n * 29 + 2500 >> 3); ls.t[1][n].c = 0; ls.u[n].a = (u16)(n * 31 + 3000); ls.u[n].b = (u8)(n * 31 + 3000 >> 3); ls.u[n].c = 0; }
    gq = (lm[(s & 1)] + 0); r = (u32)(gq[1]).b + (gq[1]).a;
    return r;
}
static void fz_run(void)
{
    unsigned char j, k; u32 h;
    gp = ga;
    for (j = 0; j < 6; j++) {
        for (k = 0; k < 8; k++) { ga[k].a = (u16)(k * 2711 + 5); ga[k].b = (u8)(k * 2711 + 5 >> 3); ga[k].c = 0; gm[0][k].a = (u16)(k * 1711 + 3); gm[0][k].b = (u8)(k * 1711 + 3 >> 3); gm[0][k].c = 0; gm[1][k].a = (u16)(k * 1712 + 103); gm[1][k].b = (u8)(k * 1712 + 103 >> 3); gm[1][k].c = 0; g3[0][0][k].a = (u16)(k * 811 + 0); g3[0][0][k].b = (u8)(k * 811 + 0 >> 3); g3[0][0][k].c = 0; g3[0][1][k].a = (u16)(k * 812 + 50); g3[0][1][k].b = (u8)(k * 812 + 50 >> 3); g3[0][1][k].c = 0; g3[1][0][k].a = (u16)(k * 813 + 300); g3[1][0][k].b = (u8)(k * 813 + 300 >> 3); g3[1][0][k].c = 0; g3[1][1][k].a = (u16)(k * 814 + 350); g3[1][1][k].b = (u8)(k * 814 + 350 >> 3); g3[1][1][k].c = 0; gs.t[0][k].a = (u16)(k * 611 + 0); gs.t[0][k].b = (u8)(k * 611 + 0 >> 3); gs.t[0][k].c = 0; gs.t[1][k].a = (u16)(k * 612 + 7); gs.t[1][k].b = (u8)(k * 612 + 7 >> 3); gs.t[1][k].c = 0; ts[0].t[0][k].a = (u16)(k * 615 + 91); ts[0].t[0][k].b = (u8)(k * 615 + 91 >> 3); ts[0].t[0][k].c = 0; ts[0].t[1][k].a = (u16)(k * 616 + 98); ts[0].t[1][k].b = (u8)(k * 616 + 98 >> 3); ts[0].t[1][k].c = 0; ts[1].t[0][k].a = (u16)(k * 619 + 182); ts[1].t[0][k].b = (u8)(k * 619 + 182 >> 3); ts[1].t[0][k].c = 0; ts[1].t[1][k].a = (u16)(k * 620 + 189); ts[1].t[1][k].b = (u8)(k * 620 + 189 >> 3); ts[1].t[1][k].c = 0; gs.u[k].a = (u16)(k * 511 + 0); gs.u[k].b = (u8)(k * 511 + 0 >> 3); gs.u[k].c = 0; ts[0].u[k].a = (u16)(k * 515 + 93); ts[0].u[k].b = (u8)(k * 515 + 93 >> 3); ts[0].u[k].c = 0; ts[1].u[k].a = (u16)(k * 519 + 186); ts[1].u[k].b = (u8)(k * 519 + 186 >> 3); ts[1].u[k].c = 0; }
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
