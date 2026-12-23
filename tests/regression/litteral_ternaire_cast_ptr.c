#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
unsigned char g_buf[8];
unsigned short g_p;
short g_s;
long g_l;
unsigned long g_u;

static unsigned long j1(void) { g_u = g_p ? 0x8304 : 0x8800; return g_u; }
static unsigned long j2(void) { g_u = g_p ? g_s : 0x8800; return g_u; }
static long j3(void) { g_l = g_p ? g_s : 40000; return g_l; }
static unsigned long j4(void) { g_u = g_p ? -1 : 0xffff; return g_u; }
static unsigned char o1(unsigned short a, unsigned short k) { return *(volatile unsigned char *)(a + k * 2); }
static unsigned char o2(unsigned short a, unsigned short k) { return *(volatile unsigned char *)(a + k); }

static void fz_run(void)
{
    unsigned char j;
    unsigned short a = (unsigned short)(unsigned long)g_buf;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 8; j++) g_buf[j] = (unsigned char)(0x41 + j * 7);
    for (j = 0; j < 2; j++) {
        g_p = j; g_s = (short)(j ? -2 : 3);
        fz_res[j * 8 + 0] = j1();
        fz_res[j * 8 + 1] = j2();
        fz_res[j * 8 + 2] = (unsigned long)j3();
        fz_res[j * 8 + 3] = j4();
        fz_res[j * 8 + 4] = o1((unsigned short)(a + j), 0x8000);
        fz_res[j * 8 + 5] = o2((unsigned short)(a + 0x1000 + j), 0xF000);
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
