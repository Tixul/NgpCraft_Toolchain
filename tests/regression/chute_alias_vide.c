#include "game.h"
unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;
typedef struct { unsigned char a; unsigned char b; signed char c; unsigned char d; unsigned short w; short x; unsigned short y; short z; unsigned char e; unsigned char n; unsigned char t[4]; } Vx;
static Vx gv[3];
static unsigned char g8[8];
static short gs;
static short h0(Vx *v, short *p1, unsigned short p2, unsigned char p3, short *p4)
{
    unsigned char q = 1; unsigned char i;
    i = 0;
    if ((v->y) >= 0) {
    if ((unsigned short)(*p4) > *p1) return *p1;
    } else {
    if ((unsigned short)(*p1) > 0) return 1;
    }
    if ((unsigned short)(1) > 1) {
    if ((short)(p3) != 0) return 0;
    v->y ^= (unsigned short)(v->y);
    }
    if ((short)(v->t[p2 & 3]) < 1) {
    if ((q) < 300) return 0;
    } else {
    if ((g8[q & 7]) <= 0) return 1;
    }
    g8[5] ^= (unsigned char)((v->n - 0));
    return 1;
}
static unsigned short h1(Vx *v)
{
    unsigned char q = 6; unsigned char i;
    i = 0;
    for (i = 0; i < 4; i++) {
    q = (unsigned char)((q & g8[i & 7]));
    v->d = (unsigned char)((1 | 1));
    }
    if (h0(v, &v->z, (unsigned short)(v->d), (unsigned char)((0 + v->z)), &gs)) {
    q = h0(v, &gs, (unsigned short)(((unsigned short)(v->c) >> 1)), (unsigned char)((v->n ^ v->d)), &v->x);
    }
    if ((unsigned char)(7) < v->e) {
    if ((unsigned char)(v->a) >= 4) return 1;
    if ((unsigned short)(v->e) == 0) return 1;
    }
    return 1;
}
static unsigned short h2(Vx *v)
{
    short q = 5; unsigned char i;
    i = 0;
    for (i = 0; i < 3; i++) {
    q = (short)(((unsigned short)(v->b) >> 2));
    v->e += (unsigned char)((15 & g8[q & 7]));
    }
    if (!h1(v)) {
    if ((short)(v->z) == 0) return 1;
    }
    return q;
}
static unsigned char h3(short p0)
{
    short q = 7; unsigned char i;
    i = 0;
    p0 = (short)(((unsigned short)(g8[p0 & 7]) >> 3));
    p0 = (short)((100 ^ 15));
    return 1;
}
static unsigned char h4(Vx *v, short *p1)
{
    unsigned short q = 5; unsigned char i;
    i = 0;
    for (i = 0; i < 3; i++) {
    v->w ^= (unsigned short)(*p1);
    g8[2] ^= (unsigned char)((v->x - *p1));
    }
    if (h2(v)) {
    if (!h3((short)((*p1 + 255)))) {
    if ((unsigned char)(v->t[q & 3]) == q) return 1;
    }
    }
    if ((unsigned char)(*p1) != 4) {
    q = (unsigned short)((v->n + *p1));
    if ((unsigned short)(v->c) > v->c) return 0;
    }
    if ((short)(7) > 0) {
    *p1 = (short)((v->z & *p1));
    if ((unsigned short)(*p1) <= 0) return *p1;
    } else {
    if ((v->d) < 1) return 1;
    }
    if ((unsigned short)(v->y) < 4) {
    if ((g8[q & 7]) < 0) return 1;
    } else {
    if ((255) == 4) return 1;
    }
    return q;
}
static unsigned char h5(Vx *v, short *p1)
{
    short q = 0; unsigned char i;
    i = 0;
    if ((unsigned char)(v->t[q & 3]) >= 0) return 0;
    return q;
}
static short h6(Vx *v, unsigned short *p1, unsigned short p2)
{
    unsigned short q = 3; unsigned char i;
    i = 0;
    for (i = 0; i < 2; i++) {
    *p1 += (unsigned short)(*p1);
    p2 = (unsigned short)(g8[i & 7]);
    }
    if ((short)(v->t[p2 & 3]) <= v->t[p2 & 3]) {
    if (!h4(v, &gs)) {
    if ((v->t[q & 3]) < 0) return *p1;
    }
    }
    g8[3] ^= (unsigned char)(p2);
    return (*p1 + v->y);
}
static short h7(unsigned char p0, unsigned char p1, unsigned char p2, short *p3, unsigned char p4, unsigned char p5)
{
    short q = 0; unsigned char i;
    i = 0;
    if ((unsigned short)(*p3) > 0) {
    if ((short)(3) == 1) return 1;
    }
    if ((short)(g8[p5 & 7]) < 0) {
    p0 = (unsigned char)(((unsigned short)(*p3) >> 4));
    if ((unsigned char)(g8[p1 & 7]) != 1) return *p3;
    }
    p5 = (unsigned char)((*p3 ^ *p3));
    return 0;
}
static short h8(unsigned short p0, unsigned short *p1, unsigned char p2, unsigned short p3)
{
    short q = 8; unsigned char i;
    i = 0;
    h7((unsigned char)(g8[q & 7]), (unsigned char)(g8[p2 & 7]), (unsigned char)(((unsigned short)(*p1) >> 6)), &gs, (unsigned char)(1), (unsigned char)(g8[p2 & 7]));
    if ((short)(7) != 1) return 1;
    if ((short)(15) >= 300) {
    if ((*p1) >= *p1) return (*p1 | p2);
    } else {
    p2 = (unsigned char)(*p1);
    }
    p2 = h7((unsigned char)((p0 & p3)), (unsigned char)((p2 - g8[p0 & 7])), (unsigned char)((*p1 & *p1)), &gs, (unsigned char)(*p1), (unsigned char)(p0));
    return 0;
}
static unsigned long f0(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    for (i = 0; i < 3; i++) {
        if (h6(v, &v->y, 00)) u ^= 23;
    }
    return 0 ^ (unsigned short)m ^ s;
}
static unsigned long f1(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    return 0 ^ (unsigned short)m ^ s;
}
static unsigned long f2(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    return 0 ^ (unsigned short)m ^ s;
}
static unsigned long f3(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    return 0 ^ (unsigned short)m ^ s;
}
static unsigned long fz_empreinte(void)
{
    unsigned long h = (unsigned short)gs; unsigned char i;
    for (i = 0; i < 8; i++) h = (h << 3) + (h >> 27) + g8[i];
    for (i = 0; i < 3; i++) {
        h = (h << 5) + (h >> 25) + (unsigned char)gv[i].a;
        h = (h << 5) + (h >> 25) + (unsigned char)gv[i].b;
        h = (h << 5) + (h >> 25) + (unsigned char)gv[i].c;
        h = (h << 5) + (h >> 25) + (unsigned char)gv[i].d;
        h = (h << 5) + (h >> 25) + (unsigned short)gv[i].w;
        h = (h << 5) + (h >> 25) + (unsigned short)gv[i].x;
        h = (h << 5) + (h >> 25) + (unsigned short)gv[i].y;
        h = (h << 5) + (h >> 25) + (unsigned short)gv[i].z;
        h = (h << 5) + (h >> 25) + (unsigned char)gv[i].e;
        h = (h << 5) + (h >> 25) + (unsigned char)gv[i].n;
        h ^= ((unsigned long)gv[i].t[0] << 8) ^ gv[i].t[1] ^ ((unsigned long)gv[i].t[2] << 16) ^ gv[i].t[3];
    }
    return h;
}
static void fz_run(void)
{
    unsigned char j, k;
    for (j = 0; j < 8; j++) g8[j] = (unsigned char)(j * 37);
    for (j = 0; j < 3; j++) {
        gv[j].a = (unsigned char)(j * 35418 + 1);
        gv[j].b = (unsigned char)(j * 12880 + 0);
        gv[j].c = (signed char)(j * 2544 + 0);
        gv[j].d = (unsigned char)(j * 12716 + 2);
        gv[j].w = (unsigned short)(j * 9360 + 1);
        gv[j].x = (short)(j * 38747 + 0);
        gv[j].y = (unsigned short)(j * 12193 + 1);
        gv[j].z = (short)(j * 7399 + 0);
        gv[j].e = (unsigned char)(j * 18791 + 1);
        gv[j].n = (unsigned char)(j * 26776 + 3);
        for (k = 0; k < 4; k++) gv[j].t[k] = (unsigned char)(j + k);
    }
    gs = 0;
    for (j = 0; j < 12; j++) {
        fz_res[j * 4 + 0] = f0(&gv[j % 3], (unsigned char)(j * 86));
        fz_emp[j * 4 + 0] = fz_empreinte();
        fz_res[j * 4 + 1] = f1(&gv[j % 3], (unsigned char)(j * 2));
        fz_emp[j * 4 + 1] = fz_empreinte();
        fz_res[j * 4 + 2] = f2(&gv[j % 3], (unsigned char)(j * 24));
        fz_emp[j * 4 + 2] = fz_empreinte();
        fz_res[j * 4 + 3] = f3(&gv[j % 3], (unsigned char)(j * 84));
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
