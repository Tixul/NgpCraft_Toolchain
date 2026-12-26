#include "game.h"
unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
typedef struct { unsigned char t; unsigned char n; short x; short y; unsigned char p[4]; } Ob;
Ob ob[8];
static unsigned long f3(unsigned char a, short b, const unsigned char *o)
{
    short u = (a + 3); short v = b; unsigned char w = 5; unsigned char m = 0; Ob *q = ob; unsigned char i0;
    b = (b - (unsigned short)((unsigned short)o[13] + ((unsigned short)o[13] << 8)));
    for (i0 = 0; i0 < 40; i0 += 2) { b = (ob[a & 7].p[1] - 7); if (ob[a & 7].n >= ob[w & 7].t) { ob[a & 7].y = v; } else { b = ((unsigned short)*(const unsigned short *)&o[2] + ((unsigned short)w >> 8)); } if ((w - v) == 0) continue; }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b ^ m ^ q->n;
}
unsigned short mots[16];
void ngc_game_init(void)
{
    unsigned char j;
    fz_fait = 0;
    for (j = 0; j < 16; j++) mots[j] = (unsigned short)(j * 1111 + 77);
    for (j = 0; j < 8; j++) { ob[j].t = 200; ob[j].n = (unsigned char)(j * 9); ob[j].x = (short)(j * 777); ob[j].y = j; ob[j].p[0] = j; ob[j].p[1] = (unsigned char)(j * 5); ob[j].p[2] = 3; ob[j].p[3] = 4; }
    for (j = 0; j < 8; j++) {
        fz_res[j * 1 + 0] = f3(j, (short)(j * 321), (const unsigned char *)mots);
        fz_emp[j * 1 + 0] = ob[j].y;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
