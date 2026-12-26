#include "game.h"
unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;
typedef struct { unsigned char a; unsigned char b; signed char c; unsigned char d; unsigned short w; short x; unsigned short y; short z; unsigned char e; unsigned char n; unsigned char t[4]; } Vx;
Vx gv[3];
unsigned char g8[8];
short gs;
static unsigned short h0(Vx *v, unsigned short *p1, short p2)
{
    short q = 3; unsigned char i;
    short t0 = (short)(((short)(*p1 + v->y) / 4));
    signed char t1 = (signed char)((p2 - 3));
    signed char t2 = (signed char)((v->x | g8[p2 & 7]));
    i = 0;
    *p1 -= (unsigned short)(((unsigned short)(v->x) >> 2));
    g8[6] ^= (unsigned char)(v->z);
    if ((unsigned short)(*p1) > 4) {
    if ((*p1) >= 1) return 1;
    }
    if ((short)(g8[q & 7]) != 0) {
    *p1 -= (unsigned short)(v->t[t2 & 3]);
    }
    return 1;
}
static unsigned short h1(Vx *v, unsigned char p1, unsigned short *p2)
{
    unsigned char q = 2; unsigned char i;
    unsigned short t0 = (unsigned short)(p1);
    i = 0;
    *p2 += (unsigned short)(*p2);
    return q;
}
static unsigned short h2(Vx *v, signed char *p1, unsigned short p2)
{
    short q = 6; unsigned char i;
    short t0 = (short)((100 - v->t[p2 & 3]));
    unsigned char t1 = (unsigned char)((300 | *p1));
    unsigned char t2 = (unsigned char)(*p1);
    i = 0;
    if ((unsigned short)(7) == 0) return q;
    for (i = 0; i < 4; i++) {
    *p1 -= (signed char)((g8[q & 7] - 15));
    q = (short)((0 + 100));
    }
    if (h1(v, (unsigned char)(*p1), &v->y)) {
    if (!h1(v, (unsigned char)((g8[p2 & 7] | v->t[t0 & 3])), &v->w)) {
    if ((*p1) != 1) return 1;
    }
    }
    if ((short)(v->x) < 0) {
    if ((*p1) != *p1) return 0;
    if (h1(v, (unsigned char)((*p1 + t1)), &v->w)) {
    v->n ^= (unsigned char)(100);
    }
    }
    return q;
}
static unsigned char h3(unsigned char p0, unsigned short p1, short *p2, short p3, signed char *p4, unsigned char *p5)
{
    unsigned short q = 4; unsigned char i;
    short t0 = (short)(g8[p0 & 7]);
    signed char t1 = (signed char)(0);
    i = 0;
    if ((1) < *p4) return 0;
    if ((unsigned char)(p0) < g8[q & 7]) {
    if ((short)(g8[t0 & 7]) != 0) return 0;
    p1 = (unsigned short)((g8[p1 & 7] + 2));
    }
    *p5 = (unsigned char)((*p5 - *p2));
    return 1;
}
static short h4(Vx *v, unsigned short *p1, short p2, unsigned char *p3, unsigned char *p4, unsigned char p5, signed char *p6)
{
    unsigned char q = 3; unsigned char i;
    short t0 = (short)((*p6 - v->e));
    unsigned short t1 = (unsigned short)(((unsigned short)(v->t[p2 & 3]) >> 3));
    unsigned char t2 = (unsigned char)((*p3 - v->w));
    short t3 = (short)(15);
    i = 0;
    if ((t2) != 0) return 1;
    if (!h0(v, &v->w, (short)(v->n))) {
    if ((short)(*p3) >= 4) return 1;
    }
    if ((unsigned short)(v->e) > 0) return 1;
    return (15 - g8[q & 7]);
}
static unsigned char h5(unsigned char p0, unsigned char p1, unsigned short p2, unsigned short *p3)
{
    short q = 5; unsigned char i;
    unsigned short t0 = (unsigned short)(((unsigned short)(*p3) >> 6));
    i = 0;
    *p3 -= (unsigned short)((g8[p1 & 7] | g8[t0 & 7]));
    if ((1) > 0) return 1;
    q = (short)((g8[p2 & 7] - *p3));
    p1 = (unsigned char)(((short)(255 + 300) / 8));
    return 0;
}
static unsigned char h6(Vx *v, unsigned char p1, unsigned char *p2, unsigned char p3, short *p4, unsigned char p5, signed char *p6)
{
    unsigned char q = 3; unsigned char i;
    unsigned short t0 = (unsigned short)(v->b);
    i = 0;
    if (h4(v, &v->w, (short)((*p2 + v->e)), &v->a, &v->n, (unsigned char)(v->t[t0 & 3]), p6)) {
    v->w = (unsigned short)(v->y);
    }
    return q;
}
static unsigned char h7(Vx *v)
{
    unsigned char q = 7; unsigned char i;
    signed char t0 = (signed char)(v->a);
    unsigned char t1 = (unsigned char)((v->t[1 & 3] + v->a));
    short t2 = (short)(g8[2 & 7]);
    unsigned char t3 = (unsigned char)(((short)(v->d + v->d) / 128));
    i = 0;
    if ((unsigned short)(v->z) < 4) {
    h5((unsigned char)((v->n + v->y)), (unsigned char)((v->c | 0)), (unsigned short)(((int)(v->c + v->b) / 4)), &v->w);
    }
    if (!h3((unsigned char)(t2), (unsigned short)((7 | v->n)), &v->z, (short)((v->t[t0 & 3] | v->c)), &v->c, &v->e)) {
    if ((unsigned short)(v->y) == 0) return 0;
    }
    if (h6(v, (unsigned char)((v->t[t2 & 3] - v->z)), &v->a, (unsigned char)((v->y ^ v->y)), &v->z, (unsigned char)((v->a ^ 2)), &v->c)) {
    v->b += (unsigned char)(v->w);
    }
    return 0;
}
static unsigned char h8(Vx *v, unsigned char p1, signed char *p2, unsigned char p3, signed char *p4, unsigned short p5, unsigned short p6)
{
    unsigned short q = 5; unsigned char i;
    short t0 = (short)(*p2);
    short t1 = (short)((*p4 + g8[p3 & 7]));
    i = 0;
    if ((unsigned short)(2) >= p1) return q;
    for (i = 0; i < 2; i++) {
    if (!h3((unsigned char)(*p2), (unsigned short)(v->a), &gs, (short)(((unsigned short)(7) >> 6)), p4, &g8[1])) {
    v->c += (signed char)(((int)(v->t[t1 & 3] - v->n) / 64));
    }
    v->z ^= (short)(g8[p6 & 7]);
    }
    p3 = (unsigned char)((v->t[p1 & 3] - *p2));
    return 0;
}
static unsigned long f0(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    for (i = 0; i < 3; i++) {
        if (!h3((unsigned char)(v->n), (unsigned short)((100 - v->c)), &gs, (short)(((short)(v->e + v->t[m & 3]) / 32)), &v->c, &v->b)) {
        v->y = (unsigned short)((100 + v->y));
        }
        m = h2(v, &v->c, (unsigned short)(v->b));
        v->z ^= (short)(v->b);
        if (h7(v)) u ^= 919;
        if (h8(v, (unsigned char)((v->n | v->c)), &v->c, (unsigned char)((v->b ^ 15)), &v->c, (unsigned short)(((unsigned char)(15 + s) / 4)), (unsigned short)(g8[m & 7]))) u ^= 551;
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f1(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    for (i = 0; i < 2; i++) {
        s = h7(v);
        if ((unsigned char)(v->e) > v->t[s & 3]) {
        v->e = (unsigned char)(v->w);
        }
        if (!h2(v, &v->c, (unsigned short)((v->n - v->a)))) {
        g8[3] ^= (unsigned char)((s ^ v->w));
        }
        if (h0(v, &v->w, (short)((15 + v->t[s & 3])))) u ^= 316;
        if (h2(v, &v->c, (unsigned short)(v->e))) u ^= 628;
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f2(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    for (i = 0; i < 2; i++) {
        g8[7] ^= (unsigned char)(g8[m & 7]);
        if ((s) > 4) {
        v->d += (unsigned char)((v->w | v->y));
        v->b ^= (unsigned char)(v->y);
        }
        if ((unsigned char)(v->c) != v->b) {
        v->b = (unsigned char)((v->z + v->w));
        m = (short)(((unsigned char)(7 + v->y) / 128));
        }
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f3(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    for (i = 0; i < 3; i++) {
        if ((short)(v->w) != v->z) {
        g8[4] ^= (unsigned char)((s | v->y));
        } else {
        g8[6] ^= (unsigned char)(m);
        }
        if ((g8[m & 7]) <= 0) {
        s = (unsigned char)(((short)(m + 3) / 128));
        }
        if ((unsigned short)(v->c) > 0) {
        v->d = (unsigned char)((7 + v->b));
        v->c = (signed char)(u);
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
        gv[j].a = (unsigned char)(j * 11014 + 3);
        gv[j].b = (unsigned char)(j * 32483 + 2);
        gv[j].c = (signed char)(j * 8895 + 1);
        gv[j].d = (unsigned char)(j * 29349 + 0);
        gv[j].w = (unsigned short)(j * 14003 + 3);
        gv[j].x = (short)(j * 22203 + 0);
        gv[j].y = (unsigned short)(j * 15533 + 0);
        gv[j].z = (short)(j * 13017 + 3);
        gv[j].e = (unsigned char)(j * 33853 + 3);
        gv[j].n = (unsigned char)(j * 33742 + 2);
        for (k = 0; k < 4; k++) gv[j].t[k] = (unsigned char)(j + k);
    }
    gs = 0;
    for (j = 0; j < 12; j++) {
        fz_res[j * 4 + 0] = f0(&gv[j % 3], (unsigned char)(j * 47));
        fz_emp[j * 4 + 0] = fz_empreinte();
        fz_res[j * 4 + 1] = f1(&gv[j % 3], (unsigned char)(j * 94));
        fz_emp[j * 4 + 1] = fz_empreinte();
        fz_res[j * 4 + 2] = f2(&gv[j % 3], (unsigned char)(j * 46));
        fz_emp[j * 4 + 2] = fz_empreinte();
        fz_res[j * 4 + 3] = f3(&gv[j % 3], (unsigned char)(j * 69));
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
