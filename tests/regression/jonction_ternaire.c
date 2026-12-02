/* Regression 248: ternary join value kept in a register across the join (tile-row fill loop) */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
static unsigned short lvl1[4][32], lvl0[4][32];
static unsigned short plan1[64], plan2[64];
static const unsigned char pal1[16] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,0};
static const unsigned char pal0[16] = {7,6,5,4,3,2,1,0,7,6,5,4,3,2,1,0};
static unsigned short t_s1, t_s2;

static void remplit(unsigned short n, unsigned short r)
{
	unsigned short *sp1 = plan1;
	unsigned short *sp2 = plan2;
	unsigned short j, f, t;
	for (j = 0; j < 32; j++) {
		f = lvl1[r][j] & 0xf000;
		t = lvl1[r][j] & 0x0fff;
		sp1[n] = f | (t == 0 ? 0 : (t + t_s1) | (((unsigned short)pal1[(t - 1) & 15]) << 9));
		f = lvl0[r][j] & 0xf000;
		t = lvl0[r][j] & 0x0fff;
		sp2[n++] = f | (t == 0 ? 0 : (t + t_s2) | (((unsigned short)pal0[(t - 1) & 15]) << 9));
	}
}

static void fz_run(void)
{
	unsigned short i, h;
	unsigned char j;
	for (i = 0; i < 4 * 32; i++) {
		lvl1[i >> 5][i & 31] = (unsigned short)((i * 37) & 0xf00f) | (unsigned short)((i % 3) ? (i & 7) : 0);
		lvl0[i >> 5][i & 31] = (unsigned short)((i * 91) & 0xf00f) | (unsigned short)((i % 5) ? (i & 3) : 0);
	}
	t_s1 = 100; t_s2 = 200;
	for (j = 0; j < 4; j++) {
		remplit((unsigned short)(j * 8), j);
		h = 0;
		for (i = 0; i < 64; i++)
			h = (unsigned short)((h << 5) - h + plan1[i] + (plan2[i] << 1));
		fz_res[j * 2 + 0] = h;
		fz_emp[j * 2 + 0] = 0;
		fz_res[j * 2 + 1] = plan2[j * 8 + 3];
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
