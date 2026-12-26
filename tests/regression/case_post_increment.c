#include "game.h"
typedef struct { unsigned char a, b, c, d; } V;
unsigned long fz_res[24];
unsigned long fz_emp[24];
unsigned char fz_fait;
static V t[3]; static short gs; static unsigned char k, z;
static void h(unsigned char *p) { __asm("nop"); k += *p; }
static void f(V *v)
{
    unsigned char *p; unsigned char t;
    __asm("nop");
    p = &v->a;
    t = *p;
    p++;
    v->d ^= t >> 5;
    k = t;
    h(p);
}
static void g(unsigned char *q, short a, short b, short c, short d)
{
    unsigned char *p = q;
    __asm("nop");
    a += b * c; b ^= d; c -= a;
    z = *p++;
    q[3] ^= z;
    gs = a + b + c + d;
    h(p);
}
static unsigned long e(void)
{
    unsigned long s = k; unsigned char i; unsigned char *p = (unsigned char *)t;
    for (i = 0; i < 12; i++) s = (s << 2) + (s >> 27) + p[i];
    return s ^ (unsigned short)gs;
}
static void pose(unsigned char j)
{
    unsigned char i; unsigned char *p = (unsigned char *)t;
    for (i = 0; i < 12; i++) p[i] = (unsigned char)(i * 37 + j * 91);
    k = j;
}
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 12; j++) {
        pose(j); f(&t[1]);
        fz_res[j * 2 + 0] = e();
        fz_emp[j * 2 + 0] = k;
        pose(j); g((unsigned char *)&t[1], j, 3, 5, 7);
        fz_res[j * 2 + 1] = e();
        fz_emp[j * 2 + 1] = k;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
