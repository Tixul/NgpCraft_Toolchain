/* Regression 240: tile copy loops with a post-incremented destination index (pdroms3 loadGfx style) */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
static unsigned short ram[160];
static const unsigned short srcA[24] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24};
static const unsigned short srcB[16] = {100,200,300,400,500,600,700,800,900,1000,1100,1200,1300,1400,1500,1600};
static unsigned short t_b, t_c;

static void charge(unsigned char b)
{
	unsigned short i, n = 0;
	for (i = 0; i < 8; i++)
		ram[n++] = 0;
	for (i = 0; i < 24; i++)
		ram[n++] = srcA[i];
	t_b = n >> 3;
	for (i = 0; i < 16; i++)
		ram[n++] = srcB[i];
	t_c = (n - 1) >> 3;
	if (b)
		n += 16;
	else
		for (i = 0; i < 16; i++)
			ram[n++] = srcA[i] + srcB[i];
	for (i = 0; i < 24; i++)
		ram[n++] = srcB[i & 15] ^ srcA[i];
}

static void fz_run(void)
{
	unsigned short i, h;
	unsigned char j;
	for (j = 0; j < 2; j++) {
		for (i = 0; i < 160; i++)
			ram[i] = 0x5555;
		charge(j);
		h = 0;
		for (i = 0; i < 160; i++)
			h = (unsigned short)((h << 5) - h + ram[i]);
		fz_res[j * 4 + 0] = h;
		fz_emp[j * 4 + 0] = 0;
		fz_res[j * 4 + 1] = t_b;
		fz_emp[j * 4 + 1] = 0;
		fz_res[j * 4 + 2] = t_c;
		fz_emp[j * 4 + 2] = 0;
		fz_res[j * 4 + 3] = ram[60 + j];
		fz_emp[j * 4 + 3] = 0;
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
