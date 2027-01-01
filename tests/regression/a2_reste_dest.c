#include "game.h"
unsigned long fz_res[60];
unsigned long fz_emp[60];
unsigned char fz_fait;
unsigned char g8[8];
unsigned short g16[8];
unsigned long g32[4];
short gs;
static unsigned short h0(unsigned short a, signed char b, unsigned short c)
{
    return (unsigned short)((a & b));
}
static unsigned char h1(unsigned long a, short b)
{
}
static unsigned short h2(short a)
{
}
static unsigned long h3(signed char a, short b, signed char c, unsigned char d, unsigned char e)
{
    if ((unsigned char)(0) == (unsigned short)(g16[2])) d = (unsigned char)((c & 16));
    if ((short)((e ^ 3)) != (short)((b ^ b))) c = (signed char)((c ^ 3));
    if ((unsigned short)(d) < (unsigned char)(c)) e = (unsigned char)(g16[4]);
    return (unsigned long)(g8[b & 7]);
}
static unsigned short h4(short a, unsigned short *b, signed char c, unsigned short d, signed char e)
{
}
static unsigned long h5(unsigned long a, short b)
{
}
static unsigned short h6(unsigned char a, unsigned short *b)
{
}
static unsigned char h7(unsigned short a, unsigned short *b, unsigned char c, unsigned short d, unsigned short e, short f, unsigned short g)
{
}
static unsigned char h8(unsigned char *a, unsigned short b, unsigned long c)
{
    return (unsigned char)((b - b));
}
static unsigned long f0(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    return l ^ u ^ ((unsigned long)s << 16);
}
static unsigned long f1(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    for (i = 0; i < 3; i++) {
    h0((unsigned short)(h6((unsigned char)((s + u)), g16)), (signed char)(g8[i & 7]), (unsigned short)(h3((signed char)(0), (short)(g8[a & 7]), (signed char)(g8[b & 7]), (unsigned char)((b - 16)), (unsigned char)((u >> 1)))));
    }
    l = (l << 3) ^ (h3((signed char)((l >> 2)), (short)(24), (signed char)(h8(&g8[i & 3], (unsigned short)(1), (unsigned long)((i + 3)))), (unsigned char)(g8[b & 7]), (unsigned char)(a)) + (unsigned long)h3((signed char)(a), (short)(7), (signed char)(g8[i & 7]), (unsigned char)((b >> 5)), (unsigned char)(h6((unsigned char)(b), g16))));
    return l ^ u ^ ((unsigned long)s << 16);
}
static unsigned long f2(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    return l ^ u ^ ((unsigned long)s << 16);
}
static unsigned long f3(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    for (i = 0; i < 3; i++) {
        l += (unsigned long)h0((unsigned short)(g8[s & 7]), (signed char)(b), (unsigned short)(l));
    if ((unsigned char)(l) > (short)((l & a))) g16[7] = (unsigned short)((b | s));
    }
    l = (l << 3) ^ (h3((signed char)((b >> 2)), (short)(b), (signed char)(s), (unsigned char)(h6((unsigned char)((i & b)), &g16[1])), (unsigned char)(a)) + (unsigned long)h3((signed char)(2), (short)(4660), (signed char)(g8[a & 7]), (unsigned char)(s), (unsigned char)(i)));
    return l ^ u ^ ((unsigned long)s << 16);
}
static unsigned long f4(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    for (i = 0; i < 3; i++) {
    }
    l = (l << 3) ^ (h3((signed char)(i), (short)(4660), (signed char)(1), (unsigned char)(b), (unsigned char)(a)) + (unsigned long)h3((signed char)(g8[b & 7]), (short)(g8[b & 7]), (signed char)(g8[i & 7]), (unsigned char)(b), (unsigned char)(g8[b & 7])));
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
    for (j = 0; j < 12; j++) {
        fz_res[j * 5 + 0] = f0(j, (unsigned char)(j * 89), (unsigned short)(j * 6148));
        fz_emp[j * 5 + 0] = fz_empreinte();
        fz_res[j * 5 + 1] = f1(j, (unsigned char)(j * 13), (unsigned short)(j * 5847));
        fz_emp[j * 5 + 1] = fz_empreinte();
        fz_res[j * 5 + 2] = f2(j, (unsigned char)(j * 72), (unsigned short)(j * 4800));
        fz_emp[j * 5 + 2] = fz_empreinte();
        fz_res[j * 5 + 3] = f3(j, (unsigned char)(j * 11), (unsigned short)(j * 7619));
        fz_emp[j * 5 + 3] = fz_empreinte();
        fz_res[j * 5 + 4] = f4(j, (unsigned char)(j * 92), (unsigned short)(j * 2110));
        fz_emp[j * 5 + 4] = fz_empreinte();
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
