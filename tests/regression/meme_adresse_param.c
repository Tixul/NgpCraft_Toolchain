#include "game.h"
unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;
typedef struct { unsigned char a; unsigned char b; signed char c; unsigned char d; unsigned short w; short x; unsigned short y; short z; unsigned char e; unsigned char n; unsigned char t[4]; } Vx;
Vx gv[3];
unsigned char g8[8];
short gs;
static unsigned char h0(Vx *v, unsigned char p1, unsigned char *p2)
{
    unsigned short q = 0; unsigned char i; unsigned char o;
    unsigned char t0 = (unsigned char)(((int)(*p2 + v->t[p1 & 3]) / 2));
    short t1 = (short)(v->w);
    i = 0;
    if ((unsigned short)(*p2) == 1) return 1;
    for (i = 0; i < 2; i++) {
    v->z ^= (short)(((unsigned short)(t0 + *p2) % 64));
    v->n += (unsigned char)(v->t[q & 3]);
    }
    if ((short)(p1) > 0) {
    *p2 -= (unsigned char)(v->a);
    }
    if ((unsigned char)(v->d) <= 0) {
    if ((unsigned short)(v->a) > 4) return 1;
    if ((q) <= 0) return v->e;
    }
    if ((*p2) > 0) {
    v->c ^= (signed char)((100 + *p2));
    if ((v->t[t1 & 3]) <= v->d) return (q - *p2);
    }
    return 0;
}
static unsigned char h1(Vx *v, short p1, short *p2, unsigned char *p3, short p4, signed char *p5, signed char *p6)
{
    short q = 1; unsigned char i; unsigned char o;
    unsigned char t0 = (unsigned char)(v->a);
    signed char t1 = (signed char)((*p6 | v->z));
    unsigned char t2 = (unsigned char)((p4 | *p6));
    i = 0;
    *p2 = (short)(7);
    if (h0(v, (unsigned char)((300 ^ g8[t1 & 7])), &v->e)) {
    if ((v->c) != 0) return ((unsigned char)(v->t[q & 3] - 15) / 256);
    }
    return 1;
}
static unsigned char h2(Vx *v, unsigned char p1, unsigned short *p2, unsigned char *p3, unsigned char *p4)
{
    unsigned char q = 6; unsigned char i; unsigned char o;
    unsigned char t0 = (unsigned char)(*p3);
    short t1 = (short)((100 + *p2));
    i = 0;
    for (o = 0; o < (unsigned char)(g8[1] & 3); o++) {
    if (gv[o].b != 100) {
    v->d = (unsigned char)((v->t[t1 & 3] + v->e));
    gv[o].d = (unsigned char)(((unsigned char)(*p3 + 15) % 2));
    }
    gv[o].t[1 & 3]++;
    if (gv[o].z) continue;
    if (!gv[o].a) continue;
    }
    if (!h1(v, (short)(((short)(*p3 + v->w) / 2)), &v->x, &v->n, (short)(t0), &v->c, &v->c)) {
    if (!h1(v, (short)(*p2), &v->z, &v->d, (short)((v->t[t0 & 3] + *p4)), &v->c, &v->c)) {
    if ((unsigned char)(*p3) != 0) return 0;
    }
    }
    return ((unsigned short)(v->x) >> 1);
}
static unsigned char h3(Vx *v, unsigned short *p1, signed char *p2, short p3, unsigned char *p4, signed char *p5, unsigned short p6)
{
    unsigned char q = 3; unsigned char i; unsigned char o;
    unsigned char t0 = (unsigned char)(((unsigned short)(v->z) >> 6));
    unsigned char t1 = (unsigned char)((*p5 + v->e));
    signed char t2 = (signed char)((p3 ^ p3));
    i = 0;
    if ((v->t[t1 & 3]) >= 1) return 0;
    for (o = 1; o < 3; o++) {
    gv[o].x -= (short)(gv[o].d - v->z);
    if (!gv[o].c) continue;
    gv[o].e -= (unsigned char)(gv[o].c - 3);
    if (h2(v, (unsigned char)(*p1), &v->y, &v->n, &v->b)) gv[o].b++;
    }
    if ((unsigned short)(g8[q & 7]) >= v->c) {
    *p2 = (signed char)(((unsigned short)(v->b) >> 5));
    }
    return q;
}
static unsigned short h4(unsigned short *p0, unsigned char *p1, unsigned short p2, unsigned char *p3, short *p4, short *p5)
{
    unsigned char q = 8; unsigned char i; unsigned char o;
    short t0 = (short)(g8[p2 & 7]);
    short t1 = (short)((255 ^ *p0));
    signed char t2 = (signed char)(g8[p2 & 7]);
    short t3 = (short)(((short)(*p0 - g8[p2 & 7]) / 4));
    i = 0;
    for (o = 0; o < 2; o++) {
    if (gv[o].y == 2) return 0;
    t0 = (short)(t2);
    if (gv[o].y != 0) {
    (*p4)--;
    gv[o].c = (signed char)((t1 - q));
    }
    }
    if ((unsigned short)(*p3) != 0) {
    if ((3) == 0) return (300 ^ t0);
    t3 = (short)((g8[t3 & 7] | g8[q & 7]));
    }
    return 0;
}
static unsigned short h5(Vx *v, unsigned short p1, unsigned char p2, short *p3, short p4)
{
    short q = 5; unsigned char i; unsigned char o;
    unsigned short t0 = (unsigned short)(((short)(p4 + v->d) / 256));
    i = 0;
    if ((100) == 0) {
    if (h4(&v->w, &v->n, (unsigned short)((v->e + 300)), &g8[4], p3, &v->x)) {
    v->e = (unsigned char)(*p3);
    }
    q = h4(&v->y, &v->n, (unsigned short)(((short)(*p3 + v->t[t0 & 3]) % 8)), &v->a, &gs, &v->x);
    }
    h3(v, &v->w, &v->c, (short)(v->n), &v->d, &v->c, (unsigned short)((p4 ^ q)));
    if (!h3(v, &v->w, &v->c, (short)(((unsigned short)(v->t[p4 & 3] - 255) / 2)), &v->d, &v->c, (unsigned short)((v->c + v->z)))) {
    h3(v, &v->w, &v->c, (short)(((unsigned char)(v->x - v->t[p4 & 3]) / 16)), &v->a, &v->c, (unsigned short)(*p3));
    }
    return q;
}
static unsigned short h6(Vx *v, unsigned short *p1, short *p2, unsigned char *p3, unsigned char *p4, unsigned short *p5, short *p6)
{
    short q = 4; unsigned char i; unsigned char o;
    unsigned char t0 = (unsigned char)((g8[2 & 7] - g8[2 & 7]));
    short t1 = (short)((gs - v->n));
    unsigned short t2 = (unsigned short)(((short)(*p6 - gs) / 256));
    i = 0;
    g8[0] ^= (unsigned char)(t1);
    return 0;
}
static unsigned char h7(Vx *v, unsigned char p1, short *p2, unsigned short *p3, unsigned char *p4)
{
    short q = 0; unsigned char i; unsigned char o;
    unsigned char t0 = (unsigned char)(((unsigned char)(*p3 - v->e) / 16));
    unsigned char t1 = (unsigned char)(p1);
    short t2 = (short)(*p2);
    signed char t3 = (signed char)(g8[p1 & 7]);
    i = 0;
    for (o = 0; o < 3; o++) {
    if (gv[o].y == 0) return 0;
    if (!gv[o].a) continue;
    }
    if (h6(v, p3, &v->x, &v->b, &g8[7], &v->w, &gs)) {
    (*p2)--;
    }
    if ((*p2) < 0) {
    t2 = (short)(((int)(*p3 + *p3) / 2));
    }
    v->z ^= (short)((*p3 + t2));
    if ((unsigned char)(v->w) >= 0) {
    t1 = (unsigned char)(v->t[t0 & 3]);
    } else {
    *p3 = (unsigned short)(t3);
    }
    return (*p3 - 2);
}
static short h8(Vx *v, unsigned short p1, short p2, unsigned char *p3, signed char *p4, short p5, unsigned short p6)
{
    short q = 3; unsigned char i; unsigned char o;
    unsigned short t0 = (unsigned short)(((short)(v->t[p2 & 3] - p1) / 128));
    i = 0;
    for (o = 1; o < 3; o++) {
    gv[o].t[o & 3]++;
    if (h7(v, (unsigned char)(((unsigned short)(*p3 + v->d) / 32)), &v->x, &v->y, p3)) gv[o].b++;
    }
    if (h7(v, (unsigned char)((0 + 0)), &v->z, &v->w, &v->n)) {
    (*p4)++;
    }
    if (h5(v, (unsigned short)((p5 - p5)), (unsigned char)(((unsigned short)(p6 + *p3) / 64)), &v->z, (short)(3))) {
    if ((short)(g8[p5 & 7]) < 0) return 1;
    }
    return q;
}
static unsigned long f0(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    for (i = 0; i < 1; i++) {
        for (o = 1; o < 3; o++) {
        if (gv[o].b < 0) {
        v->w = (unsigned short)((v->w - g8[s & 7]));
        gv[o].c = (signed char)((v->e ^ v->z));
        }
        if (!gv[o].x) continue;
        if (!gv[o].a) continue;
        if (gv[o].x > 4) {
        g8[1] ^= (unsigned char)(3);
        gv[o].a = (unsigned char)(v->t[u & 3]);
        }
        }
        v->c = (signed char)((v->b + v->y));
        s = h8(v, (unsigned short)(m), (short)((s | 2)), &v->a, &v->c, (short)(((unsigned short)(v->z + s) % 64)), (unsigned short)((u - 0)));
        v->a = (unsigned char)(3);
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f1(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    for (i = 0; i < 1; i++) {
        v->n = (unsigned char)(v->w);
        m = (short)((3 & v->x));
        if ((short)(v->w) < v->y) {
        v->e += (unsigned char)(((int)(v->e + 7) / 32));
        } else {
        u = (unsigned short)(v->b);
        }
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f2(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    for (i = 0; i < 1; i++) {
        for (o = 0; o < (unsigned char)(g8[1] & 3); o++) {
        gv[o].w += (unsigned short)(gv[o].w + 1);
        if (gv[o].z == 0) {
        v->w = (unsigned short)(v->a);
        gv[o].c = (signed char)((v->x ^ u));
        }
        v->w += (unsigned short)((v->x - v->a));
        gv[o].t[o & 3]++;
        if (gv[o].d) continue;
        }
        m = (short)((3 + v->a));
        v->y = (unsigned short)(((unsigned short)(m + v->y) / 64));
        v->w += (unsigned short)((7 + v->n));
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f3(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    for (i = 0; i < 3; i++) {
        if ((unsigned char)(100) > 0) {
        g8[7] ^= (unsigned char)((m - v->e));
        v->x = (short)(g8[u & 7]);
        }
        v->c = (signed char)(v->n);
        v->w = (unsigned short)((v->b & v->t[m & 3]));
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
        gv[j].a = (unsigned char)(j * 29431 + 2);
        gv[j].b = (unsigned char)(j * 26294 + 2);
        gv[j].c = (signed char)(j * 3042 + 0);
        gv[j].d = (unsigned char)(j * 22443 + 1);
        gv[j].w = (unsigned short)(j * 22977 + 2);
        gv[j].x = (short)(j * 2271 + 2);
        gv[j].y = (unsigned short)(j * 35676 + 1);
        gv[j].z = (short)(j * 6185 + 2);
        gv[j].e = (unsigned char)(j * 36969 + 1);
        gv[j].n = (unsigned char)(j * 29034 + 0);
        for (k = 0; k < 4; k++) gv[j].t[k] = (unsigned char)(j + k);
    }
    gs = 0;
    for (j = 0; j < 12; j++) {
        fz_res[j * 4 + 0] = f0(&gv[j % 3], (unsigned char)(j * 68));
        fz_emp[j * 4 + 0] = fz_empreinte();
        fz_res[j * 4 + 1] = f1(&gv[j % 3], (unsigned char)(j * 62));
        fz_emp[j * 4 + 1] = fz_empreinte();
        fz_res[j * 4 + 2] = f2(&gv[j % 3], (unsigned char)(j * 24));
        fz_emp[j * 4 + 2] = fz_empreinte();
        fz_res[j * 4 + 3] = f3(&gv[j % 3], (unsigned char)(j * 71));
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
