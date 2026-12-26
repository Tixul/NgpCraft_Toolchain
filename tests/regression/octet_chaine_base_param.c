#include "game.h"
unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;
typedef struct { unsigned char a; unsigned char b; signed char c; unsigned char d; unsigned short w; short x; unsigned short y; short z; unsigned char e; unsigned char n; unsigned char t[4]; } Vx;
Vx gv[3];
unsigned char g8[8];
short gs;
static unsigned char h0(unsigned char p0)
{
    unsigned char q = 2; unsigned char i;
    i = 0;
    if ((unsigned short)(g8[q & 7]) > g8[p0 & 7]) {
    if ((300) < 1) return 1;
    }
    if ((unsigned short)(g8[p0 & 7]) >= 1) {
    if ((short)(g8[p0 & 7]) < 4) return 0;
    if ((short)(3) < g8[p0 & 7]) return g8[q & 7];
    }
    q = (unsigned char)(((unsigned short)(100) >> 5));
    if ((unsigned short)(g8[p0 & 7]) > g8[q & 7]) {
    if ((short)(g8[q & 7]) < 1) return 1;
    }
    return 0;
}
static unsigned short h1(unsigned short *p0)
{
    short q = 6; unsigned char i;
    i = 0;
    q = (short)(*p0);
    if (h0((unsigned char)((g8[q & 7] & g8[q & 7])))) {
    if ((short)(g8[q & 7]) != 4) return 1;
    }
    q = (short)(*p0);
    return 0;
}
static unsigned short h2(Vx *v, short p1)
{
    unsigned char q = 8; unsigned char i;
    i = 0;
    v->y = (unsigned short)(v->n);
    if (!h1(&v->y)) {
    if ((unsigned short)(v->t[q & 3]) > 0) return 1;
    }
    v->c ^= (signed char)(v->a);
    if ((unsigned short)(v->z) >= p1) {
    h0((unsigned char)(v->n));
    } else {
    if ((unsigned short)(p1) != 0) return 1;
    }
    return q;
}
static short h3(Vx *v)
{
    short q = 2; unsigned char i;
    i = 0;
    for (i = 0; i < 3; i++) {
    v->n = (unsigned char)(1);
    if (h2(v, (short)(v->c))) {
    v->c = (signed char)(v->c);
    }
    }
    if ((v->t[q & 3]) >= 1) {
    if (h1(&v->w)) {
    v->d = (unsigned char)(q);
    }
    } else {
    if ((unsigned char)(v->b) > 0) return 0;
    }
    q = (short)(v->n);
    return q;
}
static unsigned short h4(short p0)
{
    short q = 8; unsigned char i;
    i = 0;
    if ((short)(g8[p0 & 7]) <= 1) {
    p0 = (short)((g8[p0 & 7] + q));
    }
    if ((g8[p0 & 7]) > 0) {
    if ((short)(0) < 1) return 1;
    if ((unsigned short)(15) != 0) return g8[q & 7];
    }
    if ((short)(g8[q & 7]) > 0) {
    p0 = (short)(((unsigned short)(g8[p0 & 7]) >> 4));
    } else {
    p0 = (short)(q);
    }
    return 1;
}
static unsigned char h5(Vx *v, unsigned short p1)
{
    unsigned char q = 1; unsigned char i;
    i = 0;
    for (i = 0; i < 2; i++) {
    v->e ^= (unsigned char)(v->a);
    v->e ^= (unsigned char)(((unsigned short)(v->c) >> 5));
    }
    if (h4((short)(((unsigned short)(v->w) >> 6)))) {
    if (h4((short)(v->n))) {
    if ((unsigned short)(v->d) == 0) return 0;
    }
    }
    v->d ^= (unsigned char)(v->x);
    v->y += (unsigned short)((v->t[p1 & 3] ^ v->e));
    return 1;
}
static short h6(Vx *v, unsigned short p1, unsigned char p2, unsigned char p3, unsigned char p4)
{
    unsigned short q = 5; unsigned char i;
    i = 0;
    for (i = 0; i < 2; i++) {
    v->z ^= (short)((v->y - v->y));
    v->d = (unsigned char)((15 ^ v->z));
    }
    v->b = (unsigned char)(p2);
    if (!h5(v, (unsigned short)((q + v->x)))) {
    p1 = (unsigned short)(p4);
    }
    if (!h3(v)) {
    h4((short)((g8[p4 & 7] & v->n)));
    }
    if ((unsigned char)(v->t[p3 & 3]) <= 4) {
    if ((unsigned char)(g8[p1 & 7]) >= 0) return v->w;
    }
    return v->e;
}
static short h7(Vx *v)
{
    unsigned short q = 9; unsigned char i;
    i = 0;
    if (h6(v, (unsigned short)(2), (unsigned char)(v->c), (unsigned char)(v->y), (unsigned char)((100 + q)))) {
    q = (unsigned short)(15);
    }
    v->w += (unsigned short)((v->n + q));
    return 0;
}
static unsigned char h8(Vx *v, short *p1, signed char *p2)
{
    short q = 5; unsigned char i;
    i = 0;
    q = (short)(g8[q & 7]);
    *p2 += (signed char)(v->z);
    return q;
}
static unsigned long f0(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    for (i = 0; i < 1; i++) {
        v->y = (unsigned short)((v->c - v->c));
        v->w = (unsigned short)((15 + v->w));
        s = (unsigned char)(v->w);
        if (h7(v)) u ^= 146;
        if (h8(v, &v->x, &v->c)) u ^= 592;
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f1(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    for (i = 0; i < 1; i++) {
        v->a = (unsigned char)((v->z & v->e));
        h6(v, (unsigned short)(v->x), (unsigned char)((v->t[s & 3] | v->y)), (unsigned char)(v->d), (unsigned char)((s & m)));
        v->w += (unsigned short)(((unsigned short)(v->d) >> 6));
        if (h6(v, (unsigned short)(15), (unsigned char)((v->w - v->e)), (unsigned char)((v->e & v->x)), (unsigned char)(((unsigned short)(v->z) >> 6)))) u ^= 593;
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f2(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    for (i = 0; i < 3; i++) {
        v->z += (short)(u);
        if ((s) == 4) {
        g8[4] ^= (unsigned char)((v->a ^ v->y));
        v->y = (unsigned short)(((unsigned short)(v->b) >> 1));
        } else {
        m = (short)(m);
        }
        if ((v->w) == 0) {
        m = (short)(2);
        g8[2] ^= (unsigned char)((v->d - v->x));
        } else {
        v->z = (short)(v->y);
        }
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f3(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    for (i = 0; i < 1; i++) {
        if ((unsigned short)(u) >= 0) {
        v->c = (signed char)((m ^ m));
        v->e = (unsigned char)((s - v->x));
        } else {
        v->x = (short)((v->t[m & 3] | 255));
        }
        if ((unsigned short)(300) <= 4) {
        v->x ^= (short)(s);
        }
        if ((unsigned short)(0) == v->b) {
        g8[4] ^= (unsigned char)((m | v->e));
        } else {
        v->a ^= (unsigned char)((g8[u & 7] ^ v->d));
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
        gv[j].a = (unsigned char)(j * 33080 + 1);
        gv[j].b = (unsigned char)(j * 24015 + 2);
        gv[j].c = (signed char)(j * 8872 + 0);
        gv[j].d = (unsigned char)(j * 22232 + 3);
        gv[j].w = (unsigned short)(j * 4792 + 1);
        gv[j].x = (short)(j * 26622 + 2);
        gv[j].y = (unsigned short)(j * 21765 + 1);
        gv[j].z = (short)(j * 18235 + 3);
        gv[j].e = (unsigned char)(j * 21114 + 2);
        gv[j].n = (unsigned char)(j * 12003 + 2);
        for (k = 0; k < 4; k++) gv[j].t[k] = (unsigned char)(j + k);
    }
    gs = 0;
    for (j = 0; j < 12; j++) {
        fz_res[j * 4 + 0] = f0(&gv[j % 3], (unsigned char)(j * 87));
        fz_emp[j * 4 + 0] = fz_empreinte();
        fz_res[j * 4 + 1] = f1(&gv[j % 3], (unsigned char)(j * 92));
        fz_emp[j * 4 + 1] = fz_empreinte();
        fz_res[j * 4 + 2] = f2(&gv[j % 3], (unsigned char)(j * 33));
        fz_emp[j * 4 + 2] = fz_empreinte();
        fz_res[j * 4 + 3] = f3(&gv[j % 3], (unsigned char)(j * 5));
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
