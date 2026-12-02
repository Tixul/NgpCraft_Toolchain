/* Regression 245: byte 2-D arrays indexed by computed 16-bit sums (signed index into the middle too) */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
static signed char vx[8][64];
static unsigned char spd[4], dirs[4];
static const signed char *milieu;

static signed char lit(unsigned char n)
{
	return vx[spd[n]][dirs[n]];
}

static signed char lit_neg(short k)
{
	return milieu[k * 3 - 40];
}

static void fz_run(void)
{
	unsigned short i;
	unsigned char j;
	for (i = 0; i < 8 * 64; i++)
		vx[i >> 6][i & 63] = (signed char)((i * 13) ^ (i >> 2));
	milieu = &vx[4][0];
	for (j = 0; j < 4; j++) {
		spd[j] = (unsigned char)(j * 2 + 1);
		dirs[j] = (unsigned char)(j * 17 + 3);
	}
	for (j = 0; j < 4; j++) {
		fz_res[j * 2 + 0] = (unsigned long)(long)lit(j);
		fz_emp[j * 2 + 0] = 0;
		fz_res[j * 2 + 1] = (unsigned long)(long)lit_neg((short)(j * 5) - 7);
		fz_emp[j * 2 + 1] = 0;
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
