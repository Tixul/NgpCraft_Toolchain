/* Correctness (packet 216 e): hardware 8x8 multiply of two WIDENED bytes is exact only when both
   factors were extended the same way (both zero -> mul, both sign -> muls). thc2 picks the
   instruction from the type of the operation, which is wrong for mixed or "cast-away" signs:
   (short)u8 * (short)u8 with factors >= 128, (u16)s8 * (u16)s8 with negative factors, u8 * s8.
   Expected values are computed outside (the official ROM is NOT the reference here). */
#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;

static unsigned char tu[4];
static signed char ts[4];
static unsigned short ru;
static short rs;

static void m1(unsigned char a, signed char v) { ru = (unsigned short)a * (unsigned short)v; }
static void m2(unsigned char a, signed char v) { rs = (short)((unsigned short)a * (unsigned short)v); }
static void m3(unsigned char a, signed char v) { rs = (short)a * (short)v; }
static void m6(signed char a, signed char v) { ru = (unsigned short)a * (unsigned short)v; }
static void m7(unsigned char a, unsigned char b) { rs = (short)a * (short)b; }
static void m8(signed char a, signed char b) { rs = (short)a * (short)b; }
static void m9(unsigned char a, unsigned char b) { ru = (unsigned short)a * (unsigned short)b; }

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    tu[0] = 200; tu[1] = 255; tu[2] = 128; tu[3] = 7;
    ts[0] = -1; ts[1] = -128; ts[2] = 100; ts[3] = -56;
    for (j = 0; j < 4; j++) {
        m1(tu[j], ts[j]);
        fz_res[j * 8 + 0] = ru;
        m2(tu[j], ts[(j + 1) & 3]);
        fz_res[j * 8 + 1] = (unsigned short)rs;
        m3(tu[j], ts[(j + 2) & 3]);
        fz_res[j * 8 + 2] = (unsigned short)rs;
        m6(ts[j], ts[(j + 3) & 3]);
        fz_res[j * 8 + 3] = ru;
        m7(tu[j], tu[(j + 1) & 3]);
        fz_res[j * 8 + 4] = (unsigned short)rs;
        m8(ts[j], ts[(j + 1) & 3]);
        fz_res[j * 8 + 5] = (unsigned short)rs;
        m9(tu[j], tu[(j + 2) & 3]);
        fz_res[j * 8 + 6] = ru;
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
