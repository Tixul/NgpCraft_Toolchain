#include "game.h"
unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;
typedef struct { unsigned char a; unsigned char b; signed char c; unsigned char d; unsigned short w; short x; unsigned short y; short z; unsigned char e; unsigned char n; unsigned char t[4]; } Vx;
static Vx gv[3];
static unsigned char g8[8];
static short gs;
static unsigned char h0(Vx *v, unsigned char p1, short *p2, signed char *p3, unsigned short *p4)
{
    short q = 2; unsigned char i; unsigned char o;
    unsigned short t0 = (unsigned short)(((unsigned short)(g8[p1 & 7]) >> 4));
    unsigned short t1 = (unsigned short)((p1 + p1));
    signed char t2 = (signed char)(1);
    i = 0;
    for (o = 0; o < 3; o++) {
    gv[o].d += (unsigned char)(gv[o].z + v->b);
    if (gv[o].w != 100) {
    *p2 -= (short)((3 ^ v->w));
    gv[o].n = (unsigned char)(((unsigned short)(*p3 - 7) % 2));
    }
    }
    if ((short)(*p2) < 4) {
    if ((unsigned short)(*p4) >= 4) return ((short)(v->w + v->e) / 16);
    if ((unsigned char)(g8[p1 & 7]) < 0) return ((short)(2 + 255) % 64);
    }
    if ((short)(t2) > 0) {
    (*p3)--;
    }
    v->n += (unsigned char)((7 - p1));
    return 1;
}
static unsigned char h1(Vx *v, unsigned short p1, unsigned char *p2, unsigned char p3, unsigned char p4, short p5, unsigned char p6)
{
    short q = 5; unsigned char i; unsigned char o;
    signed char t0 = (signed char)(((unsigned short)(*p2) >> 3));
    unsigned short t1 = (unsigned short)((255 ^ 3));
    unsigned char t2 = (unsigned char)((p5 - v->t[p6 & 3]));
    i = 0;
    t1 = (unsigned short)(((short)(*p2 - g8[p6 & 7]) / 256));
    return 1;
}
static unsigned char h2(Vx *v, unsigned char *p1, unsigned short *p2, short *p3, short p4)
{
    unsigned char q = 8; unsigned char i; unsigned char o;
    short t0 = (short)(v->t[p4 & 3]);
    signed char t1 = (signed char)(*p2);
    signed char t2 = (signed char)(g8[p4 & 7]);
    i = 0;
    for (i = 0; i < 3; i++) {
    q = (unsigned char)(((int)(*p1 - v->x) / 2));
    *p1 += (unsigned char)((*p2 - *p3));
    }
    for (o = 1; o < (unsigned char)(g8[1] & 3); o++) {
    gv[o].t[1 & 3]++;
    if (gv[o].n > 4) {
    g8[1] ^= (unsigned char)(*p3);
    gv[o].d = (unsigned char)(v->b);
    }
    }
    if ((unsigned short)(v->w) >= v->t[t2 & 3]) return 1;
    (*p2)--;
    v->e ^= (unsigned char)((255 ^ p4));
    return 1;
}
static unsigned char h3(Vx *v, unsigned char p1)
{
    unsigned short q = 9; unsigned char i; unsigned char o;
    signed char t0 = (signed char)(((short)(v->n + 0) / 8));
    i = 0;
    t0 = (signed char)((v->c + 1));
    h1(v, (unsigned short)(v->a), &v->b, (unsigned char)(0), (unsigned char)(v->e), (short)(((unsigned short)(v->z) >> 6)), (unsigned char)((300 + p1)));
    if (h0(v, (unsigned char)((100 | v->t[q & 3])), &gs, &v->c, &v->y)) {
    t0 = (signed char)(((unsigned short)(7) >> 3));
    }
    if (h2(v, &v->d, &v->y, &v->x, (short)(300))) {
    v->a += (unsigned char)((v->y ^ v->e));
    }
    return q;
}
static unsigned char h4(unsigned char p0, short p1, unsigned short *p2, signed char *p3, short *p4, signed char *p5)
{
    unsigned char q = 5; unsigned char i; unsigned char o;
    signed char t0 = (signed char)(((unsigned short)(g8[p0 & 7]) >> 5));
    short t1 = (short)(((short)(1 + *p3) % 16));
    i = 0;
    for (o = 1; o < (unsigned char)(g8[1] & 3); o++) {
    if ((unsigned short)(255) <= 0) break;
    gv[o].y ^= (unsigned short)(gv[o].c ^ g8[p0 & 7]);
    if (!gv[o].b) continue;
    gv[o].z -= (short)(gv[o].c - 1);
    if (gv[o].e) continue;
    }
    if ((unsigned short)(*p4) >= 4) {
    *p4 = (short)((7 ^ p1));
    } else {
    q = (unsigned char)(((unsigned char)(g8[q & 7] - 3) % 128));
    }
    return 1;
}
static short h5(Vx *v, short *p1, unsigned char p2, unsigned short *p3, unsigned char p4)
{
    unsigned short q = 2; unsigned char i; unsigned char o;
    short t0 = (short)(*p3);
    unsigned short t1 = (unsigned short)(((short)(300 + p2) / 16));
    short t2 = (short)(((unsigned char)(v->d + v->z) / 64));
    i = 0;
    p2 = (unsigned char)(*p1);
    p2 = h3(v, (unsigned char)(v->z));
    return 1;
}
static unsigned char h6(Vx *v, unsigned short p1)
{
    unsigned char q = 4; unsigned char i; unsigned char o;
    unsigned short t0 = (unsigned short)(v->n);
    signed char t1 = (signed char)((p1 - p1));
    i = 0;
    if ((unsigned char)(g8[t1 & 7]) < t0) return 1;
    for (o = 1; o < 3; o++) {
    if ((short)(v->y) <= 4) break;
    if (gv[o].e == 4) {
    t1 = (signed char)(((short)(v->x - 2) / 4));
    gv[o].n = (unsigned char)(v->y);
    }
    if (gv[o].y == 0) {
    v->a = (unsigned char)((v->n & p1));
    gv[o].b = (unsigned char)((v->d - t1));
    }
    if (h5(v, &v->x, (unsigned char)((1 + v->a)), &v->y, (unsigned char)((v->a - v->e)))) gv[o].z++;
    if ((2) >= 1) break;
    }
    if (!h3(v, (unsigned char)((300 + 7)))) {
    v->w += (unsigned short)(p1);
    }
    if (h2(v, &v->n, &v->w, &v->z, (short)((v->e - t1)))) {
    h0(v, (unsigned char)(v->n), &gs, &v->c, &v->w);
    }
    return 1;
}
static unsigned short h7(unsigned char p0, unsigned short *p1, unsigned char p2, unsigned short p3, unsigned char p4, unsigned char p5)
{
    short q = 2; unsigned char i; unsigned char o;
    signed char t0 = (signed char)(*p1);
    unsigned short t1 = (unsigned short)(g8[p2 & 7]);
    unsigned char t2 = (unsigned char)(((unsigned short)(g8[p2 & 7] + *p1) / 4));
    i = 0;
    if ((unsigned short)(*p1) == 1) return q;
    for (i = 0; i < 2; i++) {
    g8[5] ^= (unsigned char)(g8[p2 & 7]);
    p2 = (unsigned char)(((short)(t1 - g8[p2 & 7]) % 4));
    }
    for (o = 0; o < 2; o++) {
    gv[o].c ^= (signed char)(gv[o].w + g8[q & 7]);
    gv[o].w = (unsigned short)(gv[o].e ^ p3);
    if (gv[o].y > 4) {
    g8[1] ^= (unsigned char)(1);
    gv[o].w = (unsigned short)(((unsigned short)(*p1) >> 1));
    }
    }
    t2 = (unsigned char)(15);
    if (h4((unsigned char)((300 & g8[t0 & 7])), (short)((*p1 + p4)), p1, &gv[1].c, &gs, &gv[1].c)) {
    if ((unsigned char)(p4) >= 0) return 1;
    }
    t2 = (unsigned char)(((int)(g8[p4 & 7] + g8[t1 & 7]) / 128));
    return 1;
}
static unsigned char h8(Vx *v)
{
    unsigned short q = 1; unsigned char i; unsigned char o;
    unsigned short t0 = (unsigned short)(v->d);
    short t1 = (short)(v->y);
    i = 0;
    if ((short)(v->d) >= 1) return 0;
    for (i = 0; i < 3; i++) {
    if (!h7((unsigned char)(0), &v->y, (unsigned char)(((int)(v->y - 2) % 128)), (unsigned short)(((unsigned short)(v->b) >> 5)), (unsigned char)((300 ^ v->e)), (unsigned char)(((unsigned short)(t0) >> 2)))) {
    q = h7((unsigned char)(v->a), &v->y, (unsigned char)(i), (unsigned short)((v->a ^ 15)), (unsigned char)(((short)(g8[q & 7] - t1) / 128)), (unsigned char)(2));
    }
    g8[3] ^= (unsigned char)(v->c);
    }
    if (!h6(v, (unsigned short)((7 | v->c)))) {
    v->x ^= (short)(((short)(v->t[t1 & 3] + v->a) / 16));
    }
    v->c += (signed char)(7);
    if ((short)(v->e) != 1) return 1;
    return t1;
}
static unsigned long f0(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    for (i = 0; i < 3; i++) {
        v->x = (short)(((unsigned short)(v->y) >> 2));
        v->b = (unsigned char)((v->a - 2));
        u = (unsigned short)(g8[s & 7]);
        if (h5(v, &v->x, (unsigned char)(((unsigned char)(m + m) % 32)), &v->w, (unsigned char)(v->e))) u ^= 128;
        if (h8(v)) u ^= 987;
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f1(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    for (i = 0; i < 2; i++) {
        if ((unsigned char)(u) <= 0) {
        if (!h8(v)) {
        v->x ^= (short)(v->a);
        }
        } else {
        if (h5(v, &v->x, (unsigned char)(1), &v->y, (unsigned char)(v->b))) {
        v->n = (unsigned char)((m + v->a));
        }
        }
        s = (unsigned char)((u - v->c));
        v->y ^= (unsigned short)(((short)(v->n - u) / 4));
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f2(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    for (i = 0; i < 1; i++) {
        for (o = 0; o < (unsigned char)(g8[1] & 3); o++) {
        if (gv[o].e) continue;
        gv[o].b = (unsigned char)(gv[o].x - v->n);
        gv[o].b += (unsigned char)(gv[o].n - v->e);
        }
        if ((unsigned char)(v->e) > 4) {
        v->b = (unsigned char)(v->a);
        v->c += (signed char)(v->y);
        } else {
        v->w = (unsigned short)((v->z | v->a));
        }
        if ((v->n) >= 1) {
        v->c = (signed char)(((short)(v->a + v->x) / 4));
        v->a = (unsigned char)(v->d);
        }
        if ((unsigned char)(3) <= 4) {
        g8[2] ^= (unsigned char)(((short)(v->z - v->z) % 64));
        }
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f3(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i; unsigned char o;
    for (i = 0; i < 1; i++) {
        for (o = 0; o < 2; o++) {
        if ((short)(255) != 0) break;
        if ((short)(g8[s & 7]) <= 0) break;
        if (gv[o].e == 100) {
        o = (unsigned char)((7 & v->z));
        gv[o].n = (unsigned char)(((short)(v->t[s & 3] - 7) / 8));
        }
        }
        v->y = (unsigned short)(((short)(v->t[s & 3] + 255) / 8));
        v->b ^= (unsigned char)(15);
        if ((short)(v->c) != 0) {
        v->x += (short)(((unsigned short)(v->z + 7) / 16));
        } else {
        v->y = (unsigned short)(v->w);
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
        gv[j].a = (unsigned char)(j * 3300 + 1);
        gv[j].b = (unsigned char)(j * 30745 + 2);
        gv[j].c = (signed char)(j * 18708 + 0);
        gv[j].d = (unsigned char)(j * 33989 + 1);
        gv[j].w = (unsigned short)(j * 34735 + 3);
        gv[j].x = (short)(j * 18072 + 0);
        gv[j].y = (unsigned short)(j * 12258 + 3);
        gv[j].z = (short)(j * 29698 + 2);
        gv[j].e = (unsigned char)(j * 6762 + 0);
        gv[j].n = (unsigned char)(j * 10220 + 2);
        for (k = 0; k < 4; k++) gv[j].t[k] = (unsigned char)(j + k);
    }
    gs = 0;
    for (j = 0; j < 12; j++) {
        fz_res[j * 4 + 0] = f0(&gv[j % 3], (unsigned char)(j * 28));
        fz_emp[j * 4 + 0] = fz_empreinte();
        fz_res[j * 4 + 1] = f1(&gv[j % 3], (unsigned char)(j * 30));
        fz_emp[j * 4 + 1] = fz_empreinte();
        fz_res[j * 4 + 2] = f2(&gv[j % 3], (unsigned char)(j * 67));
        fz_emp[j * 4 + 2] = fz_empreinte();
        fz_res[j * 4 + 3] = f3(&gv[j % 3], (unsigned char)(j * 53));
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
