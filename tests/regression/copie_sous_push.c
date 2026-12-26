#include "game.h"
unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;
typedef struct { unsigned char a; unsigned char b; signed char c; unsigned char d; unsigned short w; short x; unsigned short y; short z; unsigned char e; unsigned char n; unsigned char t[4]; } Vx;
static Vx gv[3];
static unsigned char g8[8];
static short gs;
static short h0(Vx *v, unsigned short *p1, unsigned char *p2, signed char *p3, unsigned short *p4)
{
    short q = 8; unsigned char i;
    i = 0;
    for (i = 0; i < 2; i++) {
    *p1 += (unsigned short)((v->b & i));
    v->x += (short)(*p2);
    }
    g8[3] ^= (unsigned char)(*p3);
    if ((unsigned short)(*p3) <= 0) {
    v->y = (unsigned short)(((unsigned short)(v->x) >> 6));
    *p3 = (signed char)(0);
    }
    if ((unsigned char)(1) != 0) {
    q = (short)((*p3 & q));
    if ((unsigned short)(q) > *p1) return 1;
    } else {
    *p3 = (signed char)(v->t[q & 3]);
    }
    if ((short)(q) > 4) {
    if ((short)(255) != q) return 0;
    } else {
    if ((short)(v->b) != 0) return (*p2 - v->w);
    }
    return 0;
}
static unsigned char h1(Vx *v, unsigned char p1, unsigned char *p2, short *p3, unsigned short p4, short *p5, unsigned short p6)
{
    short q = 4; unsigned char i;
    i = 0;
    for (i = 0; i < 4; i++) {
    *p2 += (unsigned char)((*p2 | *p3));
    *p5 = (short)((q + 7));
    }
    if (h0(v, &v->y, &v->n, &v->c, &v->y)) {
    if ((unsigned short)(q) > 0) return *p3;
    }
    if ((*p5) >= 0) {
    if ((255) > 2) return 1;
    if ((unsigned char)(v->z) == 1) return 0;
    }
    p6 = (unsigned short)((7 - v->x));
    return 0;
}
static unsigned char h2(Vx *v, unsigned short *p1)
{
    unsigned short q = 2; unsigned char i;
    i = 0;
    for (i = 0; i < 4; i++) {
    q = (unsigned short)((q + 0));
    *p1 = (unsigned short)((q - g8[q & 7]));
    }
    q = h1(v, (unsigned char)((v->t[q & 3] - *p1)), &v->d, &gs, (unsigned short)(q), &gs, (unsigned short)((q + q)));
    h1(v, (unsigned char)((*p1 + v->y)), &v->a, &gs, (unsigned short)((q ^ *p1)), &v->z, (unsigned short)((*p1 & 2)));
    v->a += (unsigned char)(q);
    q = h1(v, (unsigned char)(g8[q & 7]), &g8[1], &gs, (unsigned short)((v->n ^ v->y)), &gs, (unsigned short)(v->t[q & 3]));
    return 0;
}
static unsigned short h3(Vx *v, signed char *p1)
{
    unsigned short q = 9; unsigned char i;
    i = 0;
    for (i = 0; i < 4; i++) {
    (*p1)--;
    v->c ^= (signed char)((v->z & 2));
    }
    (*p1)++;
    if ((short)(*p1) == 4) {
    if (h2(v, &v->w)) {
    *p1 -= (signed char)(q);
    }
    }
    return q;
}
static unsigned char h4(short p0, unsigned short *p1, short *p2, short p3)
{
    unsigned short q = 2; unsigned char i;
    i = 0;
    for (i = 0; i < 2; i++) {
    p0 = (short)((7 | g8[i & 7]));
    *p1 = (unsigned short)((*p2 & g8[p3 & 7]));
    }
    p0 = (short)(g8[q & 7]);
    *p1 = (unsigned short)(*p1);
    if ((unsigned short)(*p1) != 0) {
    p0 = (short)(15);
    if ((unsigned char)(*p2) <= 4) return ((unsigned short)(p0) >> 5);
    } else {
    if ((short)(g8[q & 7]) >= 1) return 1;
    }
    return 0;
}
static short h5(Vx *v, unsigned short p1, unsigned short *p2, unsigned short p3, unsigned short *p4, short *p5, unsigned char p6)
{
    short q = 4; unsigned char i;
    i = 0;
    for (i = 0; i < 2; i++) {
    g8[7] ^= (unsigned char)((i ^ p1));
    v->a += (unsigned char)(v->x);
    }
    *p2 = (unsigned short)(g8[p6 & 7]);
    *p2 = (unsigned short)(*p4);
    if (h3(v, &v->c)) {
    if ((3) >= 4) return 1;
    }
    q = h4((short)(*p5), &v->w, &v->x, (short)((v->b ^ 2)));
    return 0;
}
static unsigned short h6(Vx *v, short *p1, unsigned char *p2, unsigned char p3, unsigned short *p4, unsigned short *p5, unsigned short p6)
{
    unsigned short q = 0; unsigned char i;
    i = 0;
    if (h5(v, (unsigned short)((*p4 - g8[p6 & 7])), p4, (unsigned short)((v->z - 15)), p5, &v->z, (unsigned char)(((unsigned short)(v->d) >> 1)))) {
    if ((short)(*p5) == 4) return *p5;
    }
    return 1;
}
static unsigned char h7(unsigned short p0, short p1, unsigned char p2, unsigned char p3)
{
    short q = 1; unsigned char i;
    i = 0;
    if ((100) < 0) {
    if ((unsigned short)(g8[p1 & 7]) >= 1) return 1;
    if ((g8[p3 & 7]) != 1) return 0;
    }
    if ((short)(g8[p0 & 7]) != 0) return 0;
    return (g8[q & 7] - g8[p1 & 7]);
}
static short h8(Vx *v, short *p1, unsigned char p2, unsigned char p3, short *p4)
{
    unsigned short q = 1; unsigned char i;
    i = 0;
    for (i = 0; i < 4; i++) {
    g8[2] ^= (unsigned char)((q | v->c));
    *p1 = (short)((*p1 & 1));
    }
    if ((v->t[p2 & 3]) == 0) return 0;
    return 1;
}
static unsigned long f0(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    for (i = 0; i < 3; i++) {
        g8[6] ^= (unsigned char)((u - v->d));
        if ((v->e) >= 4) {
        s = (unsigned char)((0 & s));
        v->w = (unsigned short)((1 + s));
        }
        g8[7] ^= (unsigned char)(((unsigned short)(m) >> 4));
        if (h7((unsigned short)(v->c), (short)((100 + 3)), (unsigned char)(v->z), (unsigned char)((v->d - g8[m & 7])))) u ^= 353;
        if (h8(v, &v->z, (unsigned char)(1), (unsigned char)((v->x & v->n)), &v->z)) u ^= 13;
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f1(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    for (i = 0; i < 2; i++) {
        if (!h6(v, &v->x, &g8[2], (unsigned char)((v->t[u & 3] | v->t[m & 3])), &v->y, &v->w, (unsigned short)((v->z - v->e)))) {
        h5(v, (unsigned short)(0), &v->y, (unsigned short)((g8[s & 7] & g8[s & 7])), &v->y, &v->x, (unsigned char)(((unsigned short)(v->t[s & 3]) >> 4)));
        }
        v->a = (unsigned char)((v->t[m & 3] | 1));
        if (!h6(v, &gs, &v->d, (unsigned char)((v->e ^ g8[s & 7])), &v->y, &v->y, (unsigned short)(g8[m & 7]))) {
        if (!h7((unsigned short)((v->x - g8[s & 7])), (short)(v->n), (unsigned char)((15 ^ g8[u & 7])), (unsigned char)(s))) {
        v->z = (short)((v->t[s & 3] - 3));
        }
        }
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f2(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    for (i = 0; i < 3; i++) {
        v->e = (unsigned char)(v->b);
        if ((unsigned short)(v->e) < 4) {
        v->x = (short)((3 + v->z));
        }
        m = (short)(v->t[u & 3]);
    }
    return ((unsigned long)u << 16) ^ (unsigned short)m ^ s;
}
static unsigned long f3(Vx *v, unsigned char s)
{
    unsigned short u = 3; short m = s; unsigned char i;
    for (i = 0; i < 2; i++) {
        v->y ^= (unsigned short)((s & v->c));
        v->d ^= (unsigned char)((g8[u & 7] | 1));
        v->x += (short)(v->b);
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
        gv[j].a = (unsigned char)(j * 25621 + 1);
        gv[j].b = (unsigned char)(j * 10254 + 0);
        gv[j].c = (signed char)(j * 29676 + 1);
        gv[j].d = (unsigned char)(j * 30446 + 2);
        gv[j].w = (unsigned short)(j * 35149 + 2);
        gv[j].x = (short)(j * 37027 + 1);
        gv[j].y = (unsigned short)(j * 34204 + 0);
        gv[j].z = (short)(j * 6236 + 3);
        gv[j].e = (unsigned char)(j * 3665 + 0);
        gv[j].n = (unsigned char)(j * 21197 + 0);
        for (k = 0; k < 4; k++) gv[j].t[k] = (unsigned char)(j + k);
    }
    gs = 0;
    for (j = 0; j < 12; j++) {
        fz_res[j * 4 + 0] = f0(&gv[j % 3], (unsigned char)(j * 14));
        fz_emp[j * 4 + 0] = fz_empreinte();
        fz_res[j * 4 + 1] = f1(&gv[j % 3], (unsigned char)(j * 98));
        fz_emp[j * 4 + 1] = fz_empreinte();
        fz_res[j * 4 + 2] = f2(&gv[j % 3], (unsigned char)(j * 79));
        fz_emp[j * 4 + 2] = fz_empreinte();
        fz_res[j * 4 + 3] = f3(&gv[j % 3], (unsigned char)(j * 77));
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
