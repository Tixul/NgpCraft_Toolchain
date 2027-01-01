#include "game.h"
unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;
typedef struct { unsigned char a; unsigned char b; signed char c; unsigned char d; unsigned short w; short x; unsigned short y; short z; unsigned char e; unsigned char n; unsigned char t[4]; } Vx;
Vx gv[3];
unsigned char g8[8];
short gs;
static unsigned char h0(signed char *p0, unsigned short p1, signed char *p2, short p3, unsigned char *p4, short p5)
{
    unsigned short q = 9; unsigned char i; unsigned char o;
    unsigned char t0 = (unsigned char)((g8[p3 & 7] ^ *p2));
    unsigned char t1 = (unsigned char)((g8[p5 & 7] - g8[p5 & 7]));
    *p4 = (unsigned char)((p3 + g8[p1 & 7]));
    if ((unsigned char)(t1) >= 4) {
    if ((short)(*p4) <= 0) return g8[p3 & 7];
    }
    return q;
}
static unsigned short h3(short p0, short *p1)
{
    unsigned char q = 3; unsigned char i; unsigned char o;
    unsigned short t1 = (unsigned short)(((short)(7 - *p1) % 128));
    signed char t2 = (signed char)((g8[p0 & 7] - 1));
    for (i = 0; i < 3; i++) {
    (*p1)++;
    }
    if (!h0(&gv[1].c, (unsigned short)(((unsigned short)(g8[t2 & 7]) >> 1)), &gv[1].c, (short)(g8[q & 7]), &g8[5], (short)((t1 + 3)))) {
    }
    return 1;
}
static unsigned char h4(short p0, short p1, signed char *p2, short *p3, unsigned char p4, short p5)
{
    unsigned char q = 3; unsigned char i; unsigned char o;
    for (i = 0; i < 2; i++) {
    }
    for (o = 0; o < 3; o++) {
    if (gv[o].a > 0) {
    }
    gv[o].a ^= (unsigned char)(gv[o].d - *p3);
    if (h3((short)(((short)(*p3 - g8[p5 & 7]) / 8)), &gs)) gv[o].n++;
    }
    return ((unsigned short)(g8[p4 & 7]) >> 2);
}
static unsigned char h6(Vx *v, unsigned short p1)
{
    short q = 3; unsigned char i; unsigned char o;
    unsigned char t0 = (unsigned char)((v->e + v->y));
    if (h4((short)((v->b ^ g8[t0 & 7])), (short)((v->t[p1 & 3] + t0)), &v->c, &gs, (unsigned char)((g8[p1 & 7] | v->c)), (short)(v->a))) {
    }
    return q;
}
static unsigned long f0(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    return 0 ^ (unsigned short)m ^ s;
}
static unsigned long f1(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    for (i = 0; i < 2; i++) {
        m = h6(v, 00);
    }
    return 0 ^ (unsigned short)m ^ s;
}
static unsigned long f2(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    return 0 ^ (unsigned short)m ^ s;
}
static unsigned long f3(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    return 0 ^ (unsigned short)m ^ s;
}
static unsigned long fz_empreinte(void)
{
    unsigned long h = (unsigned short)gs; unsigned char i;
    for (i = 0; i < 8; i++) h = (h << 3) + (h >> 27) + g8[i];
    for (i = 0; i < 3; i++) {
    }
    return h;
}
static void fz_run(void)
{
    unsigned char j, k;
    for (j = 0; j < 8; j++) g8[j] = (unsigned char)(j * 37);
    for (j = 0; j < 3; j++) {
    }
    for (j = 0; j < 12; j++) {
        fz_res[j * 4 + 0] = f0(&gv[j % 3], (unsigned char)(j * 16));
        fz_emp[j * 4 + 0] = fz_empreinte();
        fz_res[j * 4 + 1] = f1(&gv[j % 3], (unsigned char)(j * 54));
        fz_emp[j * 4 + 1] = fz_empreinte();
        fz_res[j * 4 + 2] = f2(&gv[j % 3], (unsigned char)(j * 83));
        fz_emp[j * 4 + 2] = fz_empreinte();
        fz_res[j * 4 + 3] = f3(&gv[j % 3], (unsigned char)(j * 6));
        fz_emp[j * 4 + 3] = fz_empreinte();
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
