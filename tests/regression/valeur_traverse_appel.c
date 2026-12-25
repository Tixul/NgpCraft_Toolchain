#include "game.h"
unsigned long fz_res[60];
unsigned long fz_emp[60];
unsigned char fz_fait;
unsigned char g8[8];
unsigned short g16[8];
unsigned long g32[4];
short gs;
static unsigned long h0(short a, unsigned char b)
{
    g8[3] = (unsigned char)(g16[7]);
    if ((unsigned short)(a) == (unsigned short)(g16[6])) g16[5] = (unsigned short)(7);
    g16[0]++;
    return (unsigned long)(a);
}
static unsigned long h1(unsigned short a, unsigned long b, signed char c)
{
    __asm("nop");
    if ((unsigned char)(24) != (unsigned short)((c - 16))) a = (unsigned short)((c - c));
    if ((unsigned short)((a - a)) != (unsigned short)(g8[a & 7])) b = (unsigned long)(1);
    return (unsigned long)((a - a));
}
static short h2(unsigned short *a, unsigned short b)
{
    if ((short)(b) == (unsigned short)((b - 3))) b = (unsigned short)(g16[6]);
    b = (unsigned short)(128);
    return (short)(g16[7]);
}
static short h3(unsigned short a, unsigned short b, unsigned short c, unsigned short d, unsigned short *e)
{
    return (short)(b);
}
static short h4(signed char a, unsigned long b)
{
    if ((short)(255) != (short)(2)) b = (unsigned long)(a);
    if ((unsigned char)(b) > (unsigned char)((b & b))) b = (unsigned long)(a);
    b = (unsigned long)(a);
    return (short)(0);
}
static unsigned long h5(unsigned char a, unsigned char *b, unsigned short c)
{
    __asm("nop");
    gs = (short)(gs + (short)(a));
    return (unsigned long)(c);
}
static unsigned long h6(unsigned char a, signed char b, unsigned char c)
{
    __asm("nop");
    g16[4]++;
    g32[2] ^= (unsigned long)((b | b));
    a = (unsigned char)(a);
    return (unsigned long)(g8[b & 7]);
}
static unsigned char h7(unsigned char *a, unsigned short b, unsigned long c)
{
    b = (unsigned short)(c);
    return (unsigned char)(c);
}
static unsigned long h8(unsigned char a, unsigned long b, signed char c, unsigned long d, short e, signed char f)
{
    if ((unsigned char)(e) < (unsigned short)(g16[0])) c = (signed char)(e);
    if ((unsigned char)(g16[5]) != (unsigned char)(d)) e = (short)(f);
    c = (signed char)((c >> 4));
    return (unsigned long)(7);
}
static unsigned long f0(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    for (i = 0; i < 3; i++) {
    h4((signed char)(128), (unsigned long)(0));
        l += (unsigned long)h5((unsigned char)(a), g8, (unsigned short)(i));
    g32[1] ^= (unsigned long)((s ^ s));
    if ((short)((a & u)) < (unsigned char)((i | 3))) g16[6] = (unsigned short)(s);
    }
    l = (l << 3) ^ (h1((unsigned short)(128), (unsigned long)(l), (signed char)(u)) + (unsigned long)h8((unsigned char)((l | l)), (unsigned long)(s), (signed char)(l), (unsigned long)((a >> 4)), (short)(u), (signed char)(4660)));
    return l ^ u ^ ((unsigned long)s << 16);
}
static unsigned long f1(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    for (i = 0; i < 3; i++) {
    if ((unsigned char)(g8[a & 7]) != (short)(g8[a & 7])) g16[6] = (unsigned short)(h8((unsigned char)(255), (unsigned long)(a), (signed char)(s), (unsigned long)(g8[b & 7]), (short)(4660), (signed char)(l)));
    g8[2] = (unsigned char)(i);
    a = (unsigned char)(g16[2]);
        l += (unsigned long)h0((short)((a | 16)), (unsigned char)(128));
    }
    l = (l << 3) ^ (h1((unsigned short)(255), (unsigned long)(g16[1]), (signed char)(g8[i & 7])) + (unsigned long)h8((unsigned char)(i), (unsigned long)((u - u)), (signed char)((b ^ a)), (unsigned long)(2), (short)(255), (signed char)(b)));
    return l ^ u ^ ((unsigned long)s << 16);
}
static unsigned long f2(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    for (i = 0; i < 1; i++) {
    g8[5] = (unsigned char)(s);
    g8[3] = (unsigned char)(l);
        l += (unsigned long)h7(&g8[b & 3], (unsigned short)(i), (unsigned long)(h8((unsigned char)(1), (unsigned long)(g8[i & 7]), (signed char)((l + 3)), (unsigned long)(g16[4]), (short)(i), (signed char)(g8[i & 7]))));
    }
    l = (l << 3) ^ (h8((unsigned char)(h4((signed char)(u), (unsigned long)(g16[5]))), (unsigned long)(1), (signed char)(a), (unsigned long)(h8((unsigned char)(128), (unsigned long)(a), (signed char)(g8[s & 7]), (unsigned long)(g8[u & 7]), (short)(a), (signed char)((b ^ b)))), (short)(g8[s & 7]), (signed char)(g16[3])) + (unsigned long)h8((unsigned char)((i + 3)), (unsigned long)(h2(g16, (unsigned short)(l))), (signed char)(h8((unsigned char)(i), (unsigned long)(g8[a & 7]), (signed char)((u >> 2)), (unsigned long)((b - 16)), (short)(u), (signed char)((a | 16)))), (unsigned long)((u ^ u)), (short)(l), (signed char)(7)));
    return l ^ u ^ ((unsigned long)s << 16);
}
static unsigned long f3(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    for (i = 0; i < 1; i++) {
    h5((unsigned char)(h4((signed char)(g8[s & 7]), (unsigned long)(i))), &g8[2], (unsigned short)((i + u)));
    if ((unsigned char)(g8[a & 7]) == (unsigned char)(a)) g16[5] = (unsigned short)(i);
        l += (unsigned long)h8((unsigned char)(255), (unsigned long)(a), (signed char)(h4((signed char)(2), (unsigned long)(i))), (unsigned long)(a), (short)((b + b)), (signed char)(b));
    }
    l = (l << 3) ^ (h8((unsigned char)(g16[6]), (unsigned long)(u), (signed char)(0), (unsigned long)(g8[a & 7]), (short)((b | s)), (signed char)(a)) + (unsigned long)h1((unsigned short)(h4((signed char)(a), (unsigned long)(g8[s & 7]))), (unsigned long)((l + l)), (signed char)((b + s))));
    return l ^ u ^ ((unsigned long)s << 16);
}
static unsigned long f4(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (unsigned short)(a + 3); unsigned long l = b; unsigned char i;
    for (i = 0; i < 1; i++) {
    h2(g16, (unsigned short)(i));
    g8[1] = (unsigned char)(i);
    l = (unsigned long)(s);
        l += (unsigned long)h7(&g8[i & 3], (unsigned short)((b >> 4)), (unsigned long)(g8[b & 7]));
    if ((short)(7) == (short)(g8[a & 7])) g16[2] = (unsigned short)((i + 3));
    }
    l = (l << 3) ^ (h1((unsigned short)(a), (unsigned long)(g16[7]), (signed char)(g8[s & 7])) + (unsigned long)h8((unsigned char)(h7(g8, (unsigned short)(i), (unsigned long)((s | b)))), (unsigned long)(l), (signed char)(7), (unsigned long)((u - u)), (short)(u), (signed char)(g16[0])));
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
        fz_res[j * 5 + 0] = f0(j, (unsigned char)(j * 60), (unsigned short)(j * 8629));
        fz_emp[j * 5 + 0] = fz_empreinte();
        fz_res[j * 5 + 1] = f1(j, (unsigned char)(j * 43), (unsigned short)(j * 1243));
        fz_emp[j * 5 + 1] = fz_empreinte();
        fz_res[j * 5 + 2] = f2(j, (unsigned char)(j * 77), (unsigned short)(j * 9443));
        fz_emp[j * 5 + 2] = fz_empreinte();
        fz_res[j * 5 + 3] = f3(j, (unsigned char)(j * 59), (unsigned short)(j * 6441));
        fz_emp[j * 5 + 3] = fz_empreinte();
        fz_res[j * 5 + 4] = f4(j, (unsigned char)(j * 38), (unsigned short)(j * 3218));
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
