#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
unsigned char g_c;

static long f1(unsigned short a) { unsigned char v = 0xff; if (a == 1) return v; g_c |= v; return 0xdeadbeefUL; }
static long f2(unsigned short a, unsigned char b) { unsigned char v = b; if (a == 1) return v; g_c |= v; return 5; }
static unsigned long f3(unsigned short a) { unsigned short v = 0x1234; if (a == 1) return v; g_c = (unsigned char)v; return 0xdeadbeefUL; }
static long f4(unsigned short a) { signed char v = -3; if (a == 1) return v; g_c |= v; return 0xdeadbeefUL; }

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 3; j++) {
        fz_res[j * 4 + 0] = (unsigned long)f1(j);
        fz_res[j * 4 + 1] = (unsigned long)f2(j, (unsigned char)(0x80 + j));
        fz_res[j * 4 + 2] = f3(j);
        fz_res[j * 4 + 3] = (unsigned long)f4(j);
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
