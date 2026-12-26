#include "game.h"
unsigned long fz_res[60];
unsigned long fz_emp[60];
unsigned char fz_fait;
static unsigned char g8[8];
static unsigned short g16[8];
static unsigned long g32[4];
static short gs;
static unsigned long h0(short a, signed char b)
{
    return (unsigned long)(b);
}
static unsigned short h1(unsigned char *a, unsigned short *b, unsigned char *c, signed char d)
{
    return (unsigned short)(g8[d & 7]);
}
static unsigned char h2(unsigned short a, unsigned short b, short c, unsigned short d, unsigned char e)
{
    return (unsigned char)((e & 16));
}
static short h3(unsigned short a, signed char b)
{
    return (short)(b);
}
static short h4(unsigned short *a, unsigned char *b, unsigned short *c)
{
    return (short)(gs);
}
static short h5(unsigned char a, unsigned short b, unsigned char c, unsigned char *d, unsigned char *e, unsigned short *f)
{
    return (short)(b);
}
static short h6(unsigned char *a, signed char b)
{
    return (short)(b);
}
static short h7(unsigned short a, unsigned short *b, signed char c, unsigned long d, unsigned char e, unsigned short f, unsigned short g)
{
    return (short)(h3((unsigned short)((a ^ c)), (signed char)((c >> 1))));
}
static unsigned long h8(unsigned short *a)
{
    return (unsigned long)(gs);
}
static unsigned long f0(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    for (i = 0; i < 1; i++) {
    }
    return l ^ u ^ ((unsigned long)s << 16);
}
static unsigned long f1(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    for (i = 0; i < 1; i++) {
    }
    return l ^ u ^ ((unsigned long)s << 16);
}
static unsigned long f2(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    for (i = 0; i < 3; i++) {
    }
    return l ^ u ^ ((unsigned long)s << 16);
}
static unsigned long f3(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    for (i = 0; i < 1; i++) {
    if ((short)(i) != (unsigned short)(4660)) g16[5] = (unsigned short)((b & i));
    }
    l = (l << 3) ^ (h4(g16, &g8[u & 3], &g16[1]) + (unsigned long)h2((unsigned short)((i >> 4)), (unsigned short)((i ^ b)), (short)(h4(g16, g8, g16)), (unsigned short)(h2((unsigned short)(i), (unsigned short)((l ^ a)), (short)(g8[a & 7]), (unsigned short)(l), (unsigned char)(g8[a & 7]))), (unsigned char)(255)));
    return l ^ u ^ ((unsigned long)s << 16);
}
static unsigned long f4(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    for (i = 0; i < 3; i++) {
    }
    return l ^ u ^ ((unsigned long)s << 16);
}
static unsigned long fz_empreinte(void)
{
    unsigned long h = (unsigned short)gs; unsigned char i;
    for (i = 0; i < 8; i++) h = (h << 3) + (h >> 27) + g8[i] + g16[i];
    return h ^ g32[0] ^ (g32[1] << 1) ^ (g32[2] << 2) ^ (g32[3] << 3);
}
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 8; j++) { g8[j] = (unsigned char)(j * 37); g16[j] = (unsigned short)(j * 1111); }
    for (j = 0; j < 4; j++) g32[j] = j;
    gs = 0;
    for (j = 0; j < 12; j++) {
        fz_res[j * 5 + 0] = f0(j, (unsigned char)(j * 98), (unsigned short)(j * 6123));
        fz_emp[j * 5 + 0] = fz_empreinte();
        fz_res[j * 5 + 1] = f1(j, (unsigned char)(j * 12), (unsigned short)(j * 5211));
        fz_emp[j * 5 + 1] = fz_empreinte();
        fz_res[j * 5 + 2] = f2(j, (unsigned char)(j * 16), (unsigned short)(j * 4410));
        fz_emp[j * 5 + 2] = fz_empreinte();
        fz_res[j * 5 + 3] = f3(j, (unsigned char)(j * 77), (unsigned short)(j * 1460));
        fz_emp[j * 5 + 3] = fz_empreinte();
        fz_res[j * 5 + 4] = f4(j, (unsigned char)(j * 3), (unsigned short)(j * 2934));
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
