#include "game.h"
unsigned long fz_res[18];
unsigned long fz_emp[18];
unsigned char fz_fait;
unsigned char g8[8];
unsigned short g16[8];
short gs;
static unsigned short aide(unsigned char a, unsigned short b) { gs = (short)(gs + a); return (unsigned short)(b ^ (a << 3)); }
static unsigned long f(unsigned char s, unsigned char a, short b)
{
    unsigned char u = (a + 3); short v = b; signed char w = 5; unsigned char i;
    for (i = 0; i < 1; i++) {
        switch (s) {
        case 1: b = (255 + (unsigned short)gs);
        case 2: break;
        case 3: u = aide((unsigned char)(1), (unsigned short)gs);
        case 4: v = (v + a);
        case 5: v = aide((unsigned char)(g16[b & 7]), g8[a & 7]);
        case 8: w = (g16[b & 7] ^ b);
        case 9: u = (u - g16[b & 7]);
        case 10: u = aide((unsigned char)(4660), b);
        }
        v = (b ^ (unsigned short)gs);
    }
    return ((unsigned long)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 8; j++) { g8[j] = (unsigned char)(j * 37); g16[j] = (unsigned short)(j * 1111); }
    gs = 0;
    for (j = 0; j < 18; j++) {
        fz_res[j * 1 + 0] = f(j, (unsigned char)(j * 41), (short)(j * 913));
        fz_emp[j * 1 + 0] = g16[7];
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
