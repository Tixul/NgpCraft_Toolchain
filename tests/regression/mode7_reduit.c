/* Regression 239: mode-7 style renderer (12 setup longs, hot aX/aY/acc, color u16) */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
static unsigned char piste[1024];
static unsigned short tuiles[2048];
static const short tc[8] = {120, 90, 40, -10, -60, -100, -120, -90};
static const short ts[8] = {-20, 50, 100, 125, 110, 70, 10, -50};

static void rendu(long worldX, long worldY, unsigned short teta)
{
	long far1X = worldX + ((tc[(teta - 1) & 7] * 31) >> 7);
	long near1X = worldX + ((tc[(teta - 1) & 7] * 5) >> 7);
	long fn1X = (far1X - near1X) << 6;
	long far1Y = worldY + ((ts[(teta - 1) & 7] * 31) >> 7);
	long near1Y = worldY + ((ts[(teta - 1) & 7] * 5) >> 7);
	long fn1Y = (far1Y - near1Y) << 6;
	long far2X = worldX + ((tc[(teta + 1) & 7] * 31) >> 7);
	long near2X = worldX + ((tc[(teta + 1) & 7] * 5) >> 7);
	long fn2X = (far2X - near2X) << 6;
	long far2Y = worldY + ((ts[(teta + 1) & 7] * 31) >> 7);
	long near2Y = worldY + ((ts[(teta + 1) & 7] * 5) >> 7);
	long fn2Y = (far2Y - near2Y) << 6;
	long startX, startY, dX, dY, aX, aY;
	unsigned short x, y, color;
	unsigned long acc;
	unsigned short *ty;
	for (y = 1; y < 16; ++y) {
		startX = (fn1X >> (y & 7)) + near1X;
		startY = (fn1Y >> (y & 7)) + near1Y;
		dX = (fn2X >> (y & 7)) + near2X - startX;
		dY = (fn2Y >> (y & 7)) + near2Y - startY;
		ty = tuiles + ((y >> 3) << 7) + (y & 7) + 8;
		aX = startX << 7;
		aY = startY << 7;
		for (x = 0; x < 16; ++x, ty += 8) {
			acc = 0;
			if ((aX | aY) & 0xfffe0000L)
				acc |= 3;
			else {
				color = piste[((aX >> 8) + ((aY & 0x1ff00L) << 1)) & 1023];
				if (color & 4)
					acc |= (unsigned long)(color - 3) << 16;
				else
					acc |= color;
			}
			acc <<= 2;
			aX += dX;
			aY += dY;
			*ty = (unsigned short)acc;
			*(ty + 1024) = (unsigned short)(acc >> 16);
		}
	}
}

static void fz_run(void)
{
	unsigned short i, h;
	unsigned char j;
	for (i = 0; i < 1024; i++)
		piste[i] = (unsigned char)((i << 3) - i + (i >> 4));
	for (j = 0; j < 4; j++) {
		for (i = 0; i < 2048; i++)
			tuiles[i] = 0;
		rendu(200L + j * 37, 300L - j * 11, j);
		h = 0;
		for (i = 0; i < 2048; i++)
			h = (unsigned short)((h << 5) - h + tuiles[i]);
		fz_res[j * 2 + 0] = h;
		fz_emp[j * 2 + 0] = 0;
		fz_res[j * 2 + 1] = tuiles[8 + j * 130];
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
