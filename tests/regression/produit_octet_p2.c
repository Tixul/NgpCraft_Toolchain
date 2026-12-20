#include "game.h"

unsigned long fz_res[36];
unsigned long fz_emp[36];
unsigned char fz_fait;
unsigned char ga;

static unsigned short n0(short p) { return (unsigned short)((unsigned char)2 * (unsigned char)(p)); }
static unsigned short n1(short p) { unsigned long v = 3; return (unsigned short)((unsigned char)(v) * (unsigned char)(p)); }
static unsigned short n2(short p) { unsigned long v = 4; return (unsigned short)((unsigned char)(v) * (unsigned char)(p)); }
static unsigned short n3(short p) { unsigned long v = 8; return (unsigned short)((unsigned char)(v) * (unsigned char)(p)); }
static unsigned short n4(short p) { ga = (unsigned char)p; return (unsigned short)(ga * 2); }
static unsigned short n5(short p) { short v = 0x102; return (unsigned short)((unsigned char)(v) * (unsigned char)(p)) | 1; }
static unsigned short n6(short p) { ga = (unsigned char)p; return (unsigned short)(ga * (unsigned char)4); }
static unsigned short n7(short p) { unsigned char c = 2; ga = (unsigned char)p; return (unsigned short)(ga * c); }
static unsigned short n8(short p)
{
    unsigned long v = 2;
    unsigned short r = (unsigned short)((unsigned char)(v) * (unsigned char)(p)) | 1;
    if (p & 2)
        v = 0;
    return r + (unsigned short)v;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        short p = (short)(j * 61 + 140);
        fz_res[j * 9 + 0] = n0(p);
        fz_res[j * 9 + 1] = n1(p);
        fz_res[j * 9 + 2] = n2(p);
        fz_res[j * 9 + 3] = n3(p);
        fz_res[j * 9 + 4] = n4(p);
        fz_res[j * 9 + 5] = n5(p);
        fz_res[j * 9 + 6] = n6(p);
        fz_res[j * 9 + 7] = n7(p);
        fz_res[j * 9 + 8] = n8(p);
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
