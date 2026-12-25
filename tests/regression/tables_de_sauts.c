#include "game.h"
unsigned long fz_res[108];
unsigned long fz_emp[108];
unsigned char fz_fait;
unsigned char g8[8];
unsigned short g16[8];
short gs;
static unsigned short aide(unsigned char a, unsigned short b) { gs = (short)(gs + a); return (unsigned short)(b ^ (a << 3)); }
static unsigned long f0(unsigned char s, unsigned char a, unsigned char b)
{
    unsigned short u = (a + 3); unsigned short v = b; unsigned short w = 5; unsigned char i;
    for (i = 0; i < 3; i++) {
        g16[1] = v;
        switch (s) {
        case 0: u = (u + b); return (unsigned long)g8[a & 7];
        case 1: 
        case 2: if (w > a) v++; v = (u | b); break;
        case 3:  return (unsigned long)g8[a & 7];
        case 4: g8[a & 7] = (unsigned char)((unsigned short)gs); g16[2] = u; return (unsigned long)g16[b & 7];
        case 5: b = (a - a); v = (b & 255); g8[v & 7] = (unsigned char)(g16[b & 7]); break;
        }
        w = (unsigned short)(u) >> 7;
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f1(unsigned char s, unsigned char a, short b)
{
    short u = (a + 3); short v = b; unsigned short w = 5; unsigned char i;
    for (i = 0; i < 1; i++) {
        g16[5] ^= g8[a & 7];
        switch ((s ^ i)) {
        case 0: if (7 > v) b++; break;
        case 1: u = aide((unsigned char)(v), a); break;
        case 2: b = (b ^ b); break;
        case 3:  break;
        case 4: if (b > u) b++; break;
        case 6: u = (2 ^ a); break;
        case 7: v = (u & w); g16[4] = (unsigned short)gs; v = ((unsigned short)gs + v);
        case 9: g16[7] += 4660; g8[v & 7] = (unsigned char)(v); break;
        case 10:  break;
        case 11: v = (v + g8[a & 7]); v = (unsigned short)(v) >> 7; if (a > (unsigned short)gs) v++; break;
        case 13: w = (a - b); g8[a & 7] = (unsigned char)(g8[a & 7]); break;
        case 14: u = (unsigned short)(g8[a & 7]) << 3; break;
        case 15: g8[u & 7] = (unsigned char)(a); v = (b ^ 7); if (a > a) v++; break;
        default: w = (b + b); break;
        }
        v = (a + (unsigned short)gs);
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f2(unsigned short s, unsigned char a, short b)
{
    short u = (a + 3); unsigned short v = b; unsigned char w = 5; unsigned char i;
    for (i = 0; i < 2; i++) {
        b = (unsigned short)(w) << 4;
        switch (s) {
        case 0:  break;
        case 1:  break;
        case 2: g8[a & 7] = (unsigned char)(a); v = (100 ^ v); break;
        case 3:  break;
        case 4: if ((unsigned short)gs > a) v++; break;
        case 5: if (100 > a) v++; v = (unsigned short)(4660) >> 1; break;
        case 6: u = (u | v); break;
        case 7: v = aide((unsigned char)((unsigned short)gs), v); b = (a ^ v); g8[v & 7] = (unsigned char)(w); break;
        case 8:  break;
        default: w = (g16[b & 7] ^ b); break;
        }
        v = (u + 7);
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f3(unsigned short s, unsigned char a, unsigned short b)
{
    unsigned short u = (a + 3); unsigned short v = b; signed char w = 5; unsigned char i;
    for (i = 0; i < 1; i++) {
        if (w > w) b++;
        switch ((s ^ i)) {
        case 0: v = (b - w); u = (v ^ b); b = (255 + a); break;
        case 1:  break;
        case 2: g8[v & 7] = (unsigned char)((unsigned short)gs);
        case 3:  break;
        case 4: g8[v & 7] = (unsigned char)(w); return (unsigned long)1;
        case 5:  break;
        case 6: w = ((unsigned short)gs + (unsigned short)gs); return (unsigned long)u;
        case 7: b = (4660 + (unsigned short)gs); u = (v - v); v = (g8[a & 7] + g16[b & 7]); break;
        case 8:  return (unsigned long)u;
        default: g16[2] += a; break;
        }
        w = (v & 100);
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f4(unsigned short s, unsigned char a, short b)
{
    short u = (a + 3); unsigned short v = b; unsigned char w = 5; unsigned char i;
    for (i = 0; i < 2; i++) {
        g16[7] += g16[b & 7];
        switch (s) {
        case 0:  break;
        case 1: b = (a + v); u = (4660 | 7); break;
        case 2: g16[7] ^= g16[b & 7]; b = (g16[b & 7] & a); v = (unsigned short)(g8[a & 7]) >> 4; break;
        case 3:  break;
        case 4: b = (unsigned short)((unsigned short)gs) << 3; g16[0] += u;
        case 5: w = ((unsigned short)gs ^ 4660); break;
        case 6: if (w > g16[b & 7]) v++; break;
        case 8:  break;
        case 9: w = (w ^ u); u = (b + u); g16[7] += 255; return (unsigned long)u;
        case 10: w = (unsigned short)(b) << 1; g16[2] += v; v = (b ^ (unsigned short)gs); break;
        case 11: 
        case 12: w = (unsigned short)((unsigned short)gs) << 3; v = (w + g8[a & 7]); v = (a | w); break;
        case 13:  break;
        case 14: g8[u & 7] = (unsigned char)(w); u = (g16[b & 7] | w);
        default: w = ((unsigned short)gs - g16[b & 7]); break;
        }
        g16[3] = b;
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f5(unsigned short s, unsigned char a, signed char b)
{
    short u = (a + 3); unsigned short v = b; unsigned short w = 5; unsigned char i;
    for (i = 0; i < 3; i++) {
        w = (v ^ 4660);
        switch (s) {
        case 3: v = (unsigned short)((unsigned short)gs) >> 6; g16[2] ^= w; break;
        case 4: g16[7] += (unsigned short)gs; g16[4] ^= g8[a & 7]; break;
        case 5: u = (a & (unsigned short)gs); w = aide((unsigned char)(255), (unsigned short)gs); break;
        case 6: g16[5] = v; v = (b | 4660); break;
        case 7:  break;
        case 8: u = (7 & g8[a & 7]); w = (unsigned short)(g8[a & 7]) << 3; break;
        case 9:  break;
        case 10: b = (a | w); break;
        }
        g16[2] ^= b;
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long fz_empreinte(void)
{
    unsigned long h = (unsigned short)gs; unsigned char i;
    for (i = 0; i < 8; i++) h = (h << 3) + (h >> 27) + g8[i] + g16[i];
    return h;
}
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 8; j++) { g8[j] = (unsigned char)(j * 37); g16[j] = (unsigned short)(j * 1111); }
    gs = 0;
    for (j = 0; j < 18; j++) {
        fz_res[j * 6 + 0] = f0(j, (unsigned char)(j * 14), (short)(j * 5955));
        fz_emp[j * 6 + 0] = fz_empreinte();
        fz_res[j * 6 + 1] = f1(j, (unsigned char)(j * 41), (short)(j * 927));
        fz_emp[j * 6 + 1] = fz_empreinte();
        fz_res[j * 6 + 2] = f2(j, (unsigned char)(j * 97), (short)(j * 4010));
        fz_emp[j * 6 + 2] = fz_empreinte();
        fz_res[j * 6 + 3] = f3(j, (unsigned char)(j * 9), (short)(j * 6354));
        fz_emp[j * 6 + 3] = fz_empreinte();
        fz_res[j * 6 + 4] = f4(j, (unsigned char)(j * 72), (short)(j * 5020));
        fz_emp[j * 6 + 4] = fz_empreinte();
        fz_res[j * 6 + 5] = f5(j, (unsigned char)(j * 40), (short)(j * 3230));
        fz_emp[j * 6 + 5] = fz_empreinte();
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
