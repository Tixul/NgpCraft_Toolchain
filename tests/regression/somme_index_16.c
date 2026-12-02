/* Regression 246: 2-D byte tables indexed by int sums inside a loop with several live values */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
static signed char tx[8][64], ty[8][64];
static unsigned char spd[4], dirs[4], cpt[4];
static signed char ddx, ddy;
static short px[4], py[4];
static const short pre[40] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,
                              -1,-2,-3,-4,-5,-6,-7,-8,-9,-10,-11,-12,-13,-14,-15,-16,-17,-18,-19,-20};

static void avance(void)
{
	unsigned char n;
	for (n = 0; n < 4; n++) {
		if (spd[n] > 0 && cpt[n] == 0)
			--spd[n];
		if (cpt[n] > 0)
			--cpt[n];
		else
			cpt[n] = 3;
		ddx = tx[spd[n]][dirs[n]];
		ddy = ty[spd[n]][dirs[n]];
		px[n] += ddx;
		py[n] += ddy;
	}
}

static short lit_pre(unsigned char i, unsigned char j)
{
	short z = 0;
	if (j < 5)
		z = pre[i * 5 + j];
	return z;
}

static void fz_run(void)
{
	unsigned short i;
	unsigned char j;
	for (i = 0; i < 8 * 64; i++) {
		tx[i >> 6][i & 63] = (signed char)((i * 13) ^ (i >> 2));
		ty[i >> 6][i & 63] = (signed char)((i * 7) + (i >> 3));
	}
	for (j = 0; j < 4; j++) {
		spd[j] = (unsigned char)(j + 3);
		dirs[j] = (unsigned char)(j * 15 + 2);
		cpt[j] = j;
		px[j] = py[j] = 0;
	}
	for (j = 0; j < 6; j++)
		avance();
	for (j = 0; j < 4; j++) {
		fz_res[j * 2 + 0] = (unsigned long)(long)px[j] ^ ((unsigned long)(unsigned short)py[j] << 16);
		fz_emp[j * 2 + 0] = 0;
		fz_res[j * 2 + 1] = (unsigned long)(long)lit_pre(j + 2, j);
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
