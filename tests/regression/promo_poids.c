/* Regression 238: many 32-bit locals, hot ones used in a nested pixel loop (mode-7 style) */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
static unsigned char piste[512];
static unsigned short sortie[80];
static const long tGX[4] = {70000L, 81234L, 99999L, 123456L};
static const long tGY[4] = {90000L, 65000L, 140000L, 77777L};

static void rendu(long gx, long gy)
{
	long a1 = gx + 1000, b1 = gy - 2000, c1 = (a1 - b1) << 3;
	long a2 = gx - 3000, b2 = gy + 500, c2 = (a2 - b2) << 2;
	long aX, aY, dX, dY;
	unsigned long acc;
	unsigned short *ty;
	unsigned short x, y, c;
	for (y = 1; y < 5; ++y) {
		dX = (c1 >> y) + a2 - a1;
		dY = (c2 >> y) + b2 - b1;
		aX = (a1 + y) << 7;
		aY = (b1 - y) << 7;
		ty = sortie + (y << 4);
		for (x = 0; x < 16; ++x, ++ty) {
			acc = 0;
			if ((aX | aY) & 0x10000L)
				acc |= 3;
			else {
				c = piste[((aX >> 8) + ((aY & 0x1ff00L) << 1)) & 511];
				if (c & 4)
					acc |= (unsigned long)(c - 3) << 16;
				else
					acc |= c;
			}
			acc <<= 2;
			aX += dX;
			aY += dY;
			*ty = (unsigned short)acc ^ (unsigned short)(acc >> 16);
		}
	}
}

static void fz_run(void)
{
	unsigned short i, h;
	unsigned char j;
	for (i = 0; i < 512; i++)
		piste[i] = (unsigned char)((i << 3) - i + (i >> 3));
	for (j = 0; j < 4; j++) {
		rendu(tGX[j], tGY[j]);
		h = 0;
		for (i = 16; i < 80; i++)
			h = (unsigned short)((h << 5) - h + sortie[i]);
		fz_res[j * 2 + 0] = h;
		fz_emp[j * 2 + 0] = 0;
		fz_res[j * 2 + 1] = sortie[16 + j * 9];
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
