#include "game.h"
unsigned long fz_res[108];
unsigned long fz_emp[108];
unsigned char fz_fait;
unsigned char g8[8];
unsigned short g16[8];
short gs;
static unsigned short aide(unsigned char a, unsigned short b) { gs = (short)(gs + a); return (unsigned short)(b ^ (a << 3)); }
static unsigned long f0(unsigned short s, unsigned char a, unsigned short b)
{
    short u = (a + 3); unsigned short v = b; unsigned short w = 5; unsigned char i;
    for (i = 0; i < 1; i++) {
        g8[a & 7] = (unsigned char)(u);
        switch ((s ^ i)) {
        case 0:  break;
        case 1: v = (unsigned short)(b) >> 3; break;
        case 2: w = ((unsigned short)gs + b); b = (v + 100); g8[a & 7] = (unsigned char)(u); break;
        case 3: if (g16[b & 7] > g16[b & 7]) w++; u = aide((unsigned char)(g16[b & 7]), 4660); break;
        case 4: v = ((unsigned short)gs + w); u = (a | b); break;
        case 6:  break;
        default: if (v > v) b++; break;
        }
        g8[a & 7] = (unsigned char)(w);
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f1(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (a + 3); short v = b; signed char w = 5; unsigned char i;
    for (i = 0; i < 2; i++) {
        b = (g16[b & 7] & u);
        switch (s) {
        case 1: w = (1 - u); break;
        case 2: b = (g8[a & 7] & g16[b & 7]); break;
        case 4: b = (u + g8[a & 7]); v = (g8[a & 7] & w); break;
        case 5: w = (u ^ v); g16[3] ^= b; break;
        case 6: v = (b - g8[a & 7]); v = ((unsigned short)gs - (unsigned short)gs); v = (g8[a & 7] ^ u); break;
        case 7: g16[3] += w; g16[0] ^= b; break;
        case 8:  break;
        case 9: w = (255 | g16[b & 7]); break;
        case 10:  break;
        case 11:  break;
        case 12: g8[v & 7] = (unsigned char)(w); g16[5] += w; break;
        case 15:  break;
        }
        b = (w + a);
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f2(unsigned char s, unsigned char a, unsigned char b)
{
    unsigned char u = (a + 3); short v = b; signed char w = 5; unsigned char i;
    for (i = 0; i < 2; i++) {
        b = (v - a);
        switch ((s ^ i)) {
        case 0: u = (u & g16[b & 7]); u = (u ^ u); v = aide((unsigned char)(u), w);
        case 1: g8[a & 7] = (unsigned char)(u); break;
        case 2: b = (unsigned short)((unsigned short)gs) >> 2; v = aide((unsigned char)(1), g8[a & 7]); g16[0] ^= b; break;
        case 3: w = (g16[b & 7] & v); u = (w - v);
        case 4: g16[6] = a; g16[6] += b; break;
        case 5: g16[7] = b; g16[6] ^= u; break;
        case 6: v = (a | g16[b & 7]); v = (b & 2); b = ((unsigned short)gs - w); break;
        default: v = aide((unsigned char)(g16[b & 7]), b); break;
        }
        w = (v + w);
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f3(unsigned short s, unsigned char a, signed char b)
{
    unsigned char u = (a + 3); short v = b; unsigned short w = 5; unsigned char i;
    for (i = 0; i < 3; i++) {
        v = aide((unsigned char)(g8[a & 7]), u);
        switch (s) {
        case 0: v = (v - u); g8[u & 7] = (unsigned char)(2); break;
        case 1: v = ((unsigned short)gs | v); if (g16[b & 7] > u) b++; break;
        case 2: g8[u & 7] = (unsigned char)(v); break;
        case 3: w = aide((unsigned char)(g16[b & 7]), b); v = (a ^ w); break;
        case 4:  break;
        case 5:  break;
        case 6: b = (7 + a); g8[v & 7] = (unsigned char)(g8[a & 7]); u = (u | a); break;
        case 7:  break;
        case 8: g8[a & 7] = (unsigned char)(v); return (unsigned long)b;
        case 9: w = (v ^ a); break;
        case 10: w = (b | 7); break;
        case 11: g8[u & 7] = (unsigned char)(b); u = (v | w); u = (a - g8[a & 7]); break;
        case 12: w = (b & v); g16[0] ^= w; break;
        case 13: u = (v - b); b = (unsigned short)(u) << 6; if (v > b) b++; break;
        case 14: b = ((unsigned short)gs & w); v = (w & b); break;
        default: w = (g8[a & 7] | g16[b & 7]); break;
        }
        if (a > (unsigned short)gs) w++;
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f4(unsigned short s, unsigned char a, short b)
{
    unsigned short u = (a + 3); short v = b; short w = 5; unsigned char i;
    for (i = 0; i < 3; i++) {
        u = (b - g8[a & 7]);
        switch (s) {
        case 3: w = ((unsigned short)gs - b); break;
        case 4: v = aide((unsigned char)((unsigned short)gs), u); w = (a - g16[b & 7]);
        case 5: g8[a & 7] = (unsigned char)(g8[a & 7]); break;
        case 6:  break;
        case 7: g8[u & 7] = (unsigned char)(2); u = (unsigned short)(a) << 5; b = aide((unsigned char)(w), 7); break;
        case 8: if (g16[b & 7] > a) u++; w = (b + u); g16[0] += 100; break;
        case 9: v = (unsigned short)(v) << 1; u = (u ^ g8[a & 7]); v = (unsigned short)(b) >> 7; break;
        case 10: v = ((unsigned short)gs & w); b = (255 | w); v = (u + (unsigned short)gs); return (unsigned long)w;
        case 11:  break;
        case 12: g8[u & 7] = (unsigned char)((unsigned short)gs); break;
        case 13: b = ((unsigned short)gs + v); break;
        case 14: b = (a ^ u); u = (v + g16[b & 7]);
        case 15: w = (b & 100); return (unsigned long)100;
        case 16: w = (b ^ (unsigned short)gs); w = ((unsigned short)gs | (unsigned short)gs); break;
        case 17: u = (u ^ v); b = (7 - g16[b & 7]); break;
        default: b = (g16[b & 7] - b); break;
        }
        g16[7] ^= b;
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f5(unsigned char s, unsigned char a, unsigned char b)
{
    unsigned short u = (a + 3); short v = b; unsigned short w = 5; unsigned char i;
    for (i = 0; i < 1; i++) {
        v = (a & v);
        switch (s) {
        case 0:  break;
        case 1: u = ((unsigned short)gs ^ a); break;
        case 2: g8[v & 7] = (unsigned char)(g8[a & 7]); w = aide((unsigned char)(v), g16[b & 7]); break;
        case 5: u = (g8[a & 7] | a); break;
        default: u = (g16[b & 7] + u); break;
        }
        g16[7] += v;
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
        fz_res[j * 6 + 0] = f0(j, (unsigned char)(j * 61), (short)(j * 7789));
        fz_emp[j * 6 + 0] = fz_empreinte();
        fz_res[j * 6 + 1] = f1(j, (unsigned char)(j * 50), (short)(j * 9028));
        fz_emp[j * 6 + 1] = fz_empreinte();
        fz_res[j * 6 + 2] = f2(j, (unsigned char)(j * 44), (short)(j * 9187));
        fz_emp[j * 6 + 2] = fz_empreinte();
        fz_res[j * 6 + 3] = f3(j, (unsigned char)(j * 91), (short)(j * 6645));
        fz_emp[j * 6 + 3] = fz_empreinte();
        fz_res[j * 6 + 4] = f4(j, (unsigned char)(j * 53), (short)(j * 6375));
        fz_emp[j * 6 + 4] = fz_empreinte();
        fz_res[j * 6 + 5] = f5(j, (unsigned char)(j * 46), (short)(j * 9730));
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
