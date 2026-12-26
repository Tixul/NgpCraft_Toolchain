#include "game.h"
unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;
typedef struct { unsigned char a; unsigned char b; signed char c; unsigned char d; unsigned short w; short x; unsigned short y; short z; unsigned char e; unsigned char n; unsigned char t[4]; } Vx;
static Vx gv[3];
static unsigned char g8[8];
static short gs;
static unsigned char h0(Vx *v, unsigned char p1, unsigned char p2, unsigned short *p3, unsigned short p4)
{
    unsigned char q = 8; unsigned char i; unsigned char o;
    unsigned char t0 = (unsigned char)(3);
    short t1 = (short)(v->w);
    i = 0;
    if ((v->t[p4 & 3]) >= 1) {
    if ((unsigned char)(p4) >= *p3) return 0;
    }
    return ((unsigned char)(100 + g8[t1 & 7]) / 8);
}
static unsigned short h1(Vx *v)
{
    short q = 0; unsigned char i; unsigned char o;
    unsigned short t0 = (unsigned short)(v->t[1 & 3]);
    short t1 = (short)(((unsigned short)(v->t[1 & 3] + 2) / 2));
    unsigned short t2 = (unsigned short)(v->y);
    i = 0;
    if ((short)(t1) == 0) return 0;
    g8[7] ^= (unsigned char)(((unsigned short)(v->w + v->c) / 8));
    if ((unsigned char)(3) == 1) {
    if (!h0(v, (unsigned char)((v->n ^ v->t[q & 3])), (unsigned char)(((unsigned short)(v->x + q) % 16)), &v->w, (unsigned short)(v->y))) {
    if ((short)(100) < 4) return 1;
    }
    }
    return 1;
}
static unsigned char h2(Vx *v, unsigned short p1)
{
    unsigned short q = 8; unsigned char i; unsigned char o;
    unsigned char t0 = (unsigned char)(3);
    i = 0;
    v->a = (unsigned char)(3);
    return q;
}
static unsigned short h3(Vx *v, short *p1, unsigned char p2, unsigned char p3, short p4, short *p5, unsigned char p6)
{
    short q = 6; unsigned char i; unsigned char o;
    short t0 = (short)(p3);
    i = 0;
    if ((short)(*p5) >= 4) return 1;
    for (i = 0; i < 2; i++) {
    p2 = h2(v, (unsigned short)(((unsigned short)(p3) >> 3)));
    p3 = h0(v, (unsigned char)(*p1), (unsigned char)((v->t[p4 & 3] - v->z)), &v->w, (unsigned short)(255));
    }
    v->n += (unsigned char)(p2);
    return q;
}
static unsigned short h4(Vx *v)
{
    unsigned short q = 4; unsigned char i; unsigned char o;
    unsigned short t0 = (unsigned short)((v->w | gs));
    i = 0;
    for (o = 0; o < 3; o++) {
    gv[o].t[o & 3]++;
    if ((v->t[o & 3]) <= 4) break;
    gv[o].w ^= (unsigned short)(gv[o].c - g8[t0 & 7]);
    }
    if ((unsigned short)(0) <= 0) {
    if (!h3(v, &gs, (unsigned char)((0 + 300)), (unsigned char)(v->y), (short)(0), &v->z, (unsigned char)(300))) {
    v->d = (unsigned char)(((unsigned short)(v->y) >> 6));
    }
    g8[7] ^= (unsigned char)((v->e & v->x));
    }
    return (v->d ^ v->n);
}
static short h5(short *p0, unsigned short p1, short *p2, unsigned short p3)
{
    unsigned char q = 3; unsigned char i; unsigned char o;
    signed char t0 = (signed char)(g8[p3 & 7]);
    unsigned char t1 = (unsigned char)(p3);
    i = 0;
    if ((short)(*p2) != 4) return q;
    for (o = 0; o < 3; o++) {
    if ((short)(p3) < 300) break;
    gv[o].t[gv[o].a & 3]++;
    gv[o].b += (unsigned char)(gv[o].n ^ *p0);
    gv[o].t[1 & 3]++;
    if (gv[o].c != gv[o].x) {
    (*p0)--;
    gv[o].x = (short)((g8[p1 & 7] & g8[o & 7]));
    }
    }
    if ((unsigned short)(g8[q & 7]) == 0) {
    if ((unsigned short)(g8[p3 & 7]) < 1) return 0;
    } else {
    if ((unsigned char)(g8[p3 & 7]) == 0) return 0;
    }
    if ((unsigned short)(p3) < g8[t0 & 7]) {
    p1 = (unsigned short)((*p2 + 15));
    }
    return 1;
}
static unsigned short h6(Vx *v, unsigned char *p1, short *p2, signed char *p3, short p4, unsigned char *p5, unsigned char p6)
{
    unsigned short q = 0; unsigned char i; unsigned char o;
    short t0 = (short)((255 ^ *p3));
    unsigned short t1 = (unsigned short)((v->w | v->t[p4 & 3]));
    i = 0;
    if ((*p1) == 4) return 1;
    for (o = 0; o < (unsigned char)(g8[1] & 3); o++) {
    if (gv[o].a) continue;
    if (gv[o].a > gv[o].n) {
    v->a = (unsigned char)(v->e);
    gv[o].n = (unsigned char)(*p1);
    }
    if (gv[o].c < 100) {
    q = (unsigned short)(v->d);
    gv[o].a = (unsigned char)((2 + 300));
    }
    }
    if (h1(v)) {
    if (!h4(v)) {
    if ((unsigned char)(t1) <= 4) return 1;
    }
    }
    if ((short)(1) != 4) {
    if ((unsigned char)(g8[t1 & 7]) > 0) return 1;
    }
    *p1 -= (unsigned char)(*p1);
    v->c += (signed char)(p6);
    return 0;
}
static unsigned char h7(Vx *v, unsigned short p1)
{
    short q = 4; unsigned char i; unsigned char o;
    short t0 = (short)(v->c);
    short t1 = (short)((100 & v->b));
    i = 0;
    if (h4(v)) {
    v->c ^= (signed char)(q);
    }
    t0 = (short)((v->n - v->e));
    v->d ^= (unsigned char)(t0);
    if ((unsigned char)(0) > 0) {
    h5(&v->x, (unsigned short)(v->x), &gs, (unsigned short)((v->w + 0)));
    if ((v->n) != v->e) return 1;
    }
    return 1;
}
static unsigned char h8(unsigned short p0, short *p1)
{
    unsigned short q = 6; unsigned char i; unsigned char o;
    signed char t0 = (signed char)((g8[p0 & 7] + g8[p0 & 7]));
    unsigned short t1 = (unsigned short)(((unsigned short)(*p1) >> 4));
    signed char t2 = (signed char)((255 ^ 300));
    short t3 = (short)((255 + g8[p0 & 7]));
    i = 0;
    *p1 -= (short)(t1);
    t2 = (signed char)(((unsigned short)(g8[t0 & 7] - t0) / 2));
    if ((300) != 4) {
    if ((short)(t2) == 4) return 0;
    }
    if ((unsigned short)(255) >= 0) {
    *p1 = (short)((255 + *p1));
    *p1 = (short)(((short)(t0 + g8[t2 & 7]) / 16));
    } else {
    if ((unsigned char)(*p1) == 0) return ((unsigned short)(3) >> 6);
    }
    return 0;
}
static unsigned long f0(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    for (i = 0; i < 1; i++) {
        v->a += (unsigned char)(((unsigned char)(g8[s & 7] + v->x) / 256));
        u = h6(v, &v->a, &gs, &v->c, (short)((v->w - v->x)), &g8[7], (unsigned char)((300 - 100)));
        v->z = (short)(((short)(v->e - v->c) % 16));
        if (h7(v, (unsigned short)(((int)(v->e + v->a) % 4)))) u ^= 191;
        if (h8((unsigned short)((v->t[m & 3] + v->z)), &gs)) u ^= 662;
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f1(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    for (i = 0; i < 1; i++) {
        for (o = 0; o < 2; o++) {
        if (gv[o].c != 4) {
        v->d += (unsigned char)((2 + v->t[m & 3]));
        gv[o].x = (short)((v->w - g8[u & 7]));
        }
        gv[o].b += (unsigned char)(gv[o].x - v->t[m & 3]);
        gv[o].t[gv[o].a & 3]++;
        if (!gv[o].c) continue;
        gv[o].c = (signed char)(gv[o].z ^ v->x);
        }
        if ((unsigned char)(v->z) >= v->a) {
        h6(v, &g8[4], &v->z, &v->c, (short)((v->n | v->y)), &v->n, (unsigned char)((v->e ^ g8[u & 7])));
        } else {
        v->y = (unsigned short)(((unsigned char)(0 + v->x) / 256));
        }
        if ((s) < 4) {
        m = h8((unsigned short)((0 & g8[s & 7])), &v->x);
        v->w = (unsigned short)(v->y);
        }
        if ((unsigned short)(v->e) < 0) {
        g8[2] ^= (unsigned char)(((short)(v->a - u) / 4));
        v->z ^= (short)((v->b & g8[m & 7]));
        } else {
        v->y += (unsigned short)(g8[m & 7]);
        }
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f2(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    for (i = 0; i < 2; i++) {
        for (o = 1; o < 3; o++) {
        v->w = (unsigned short)(v->t[s & 3]);
        gv[o].n -= (unsigned char)(gv[o].e ^ g8[s & 7]);
        if (!gv[o].x) continue;
        v->x ^= (short)(((unsigned short)(15) >> 6));
        gv[o].t[gv[o].a & 3]++;
        }
        if ((unsigned char)(v->d) < u) {
        v->c = (signed char)(((unsigned short)(1 - 1) / 32));
        g8[3] ^= (unsigned char)((v->y + v->c));
        } else {
        g8[6] ^= (unsigned char)((v->y | g8[m & 7]));
        }
        v->n ^= (unsigned char)((v->x + g8[m & 7]));
        v->b += (unsigned char)((3 + v->w));
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f3(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    for (i = 0; i < 2; i++) {
        if ((unsigned short)(v->y) <= 4) {
        v->n = (unsigned char)(((unsigned char)(v->a - v->d) / 8));
        g8[3] ^= (unsigned char)((300 & v->d));
        } else {
        v->w ^= (unsigned short)(((short)(v->w - 7) / 64));
        }
        m = (short)((v->d + v->w));
        if ((short)(v->w) == v->a) {
        v->b = (unsigned char)(v->b);
        }
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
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
        gv[j].a = (unsigned char)(j * 24456 + 2);
        gv[j].b = (unsigned char)(j * 15432 + 0);
        gv[j].c = (signed char)(j * 31250 + 1);
        gv[j].d = (unsigned char)(j * 31803 + 0);
        gv[j].w = (unsigned short)(j * 33189 + 1);
        gv[j].x = (short)(j * 5891 + 0);
        gv[j].y = (unsigned short)(j * 38697 + 3);
        gv[j].z = (short)(j * 30045 + 3);
        gv[j].e = (unsigned char)(j * 8256 + 1);
        gv[j].n = (unsigned char)(j * 38557 + 0);
        for (k = 0; k < 4; k++) gv[j].t[k] = (unsigned char)(j + k);
    }
    gs = 0;
    for (j = 0; j < 12; j++) {
        fz_res[j * 4 + 0] = f0(&gv[j % 3], (unsigned char)(j * 29));
        fz_emp[j * 4 + 0] = fz_empreinte();
        fz_res[j * 4 + 1] = f1(&gv[j % 3], (unsigned char)(j * 52));
        fz_emp[j * 4 + 1] = fz_empreinte();
        fz_res[j * 4 + 2] = f2(&gv[j % 3], (unsigned char)(j * 10));
        fz_emp[j * 4 + 2] = fz_empreinte();
        fz_res[j * 4 + 3] = f3(&gv[j % 3], (unsigned char)(j * 79));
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
