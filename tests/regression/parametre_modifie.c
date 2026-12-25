#include "game.h"
unsigned long fz_res[108];
unsigned long fz_emp[108];
unsigned char fz_fait;
unsigned char g8[8];
unsigned short g16[8];
short gs;
static unsigned short aide(unsigned char a, unsigned short b) { gs = (short)(gs + a); return (unsigned short)(b ^ (a << 3)); }
static unsigned long f4(unsigned short s, unsigned char a, unsigned char b)
{
    short u = (a + 3); short v = b; signed char w = 5; unsigned char i;
    for (i = 0; i < 3; i++) {
        g8[v & 7] = (unsigned char)(g8[a & 7]);
        switch (s) {
        case 3:  break;
        case 7: if (v > (unsigned short)gs) v++; break;
        case 8: w = aide((unsigned char)(a), g16[b & 7]); if (v > u) b++; w = (w ^ w); break;
        case 9: g16[1] ^= g16[b & 7]; u = aide((unsigned char)(b), v);
        case 10: w = (w | b); break;
        case 11: g16[6] = g16[b & 7]; g8[v & 7] = (unsigned char)((unsigned short)gs); b = (100 | 1); break;
        case 12: g8[a & 7] = (unsigned char)(2); u = (unsigned short)(7) << 7; g8[u & 7] = (unsigned char)((unsigned short)gs); break;
        case 13: w = ((unsigned short)gs - u); break;
        case 14: w = (b + (unsigned short)gs); g16[5] ^= a; g8[v & 7] = (unsigned char)(g8[a & 7]); break;
        case 15: v = (1 ^ g8[a & 7]); b = (u - (unsigned short)gs);
        case 16: g8[v & 7] = (unsigned char)(2); break;
        case 17: w = (unsigned short)(v) << 4; w = (u - b); v = (g8[a & 7] & w); break;
        default: v = (a + w); break;
        }
        if (b > b) u++;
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
        fz_res[j * 6 + 4] = f4(j, (unsigned char)(j * 12), (short)(j * 2051));
        fz_emp[j * 6 + 4] = fz_empreinte();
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