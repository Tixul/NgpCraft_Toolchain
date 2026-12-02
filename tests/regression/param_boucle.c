/* Regression 243: parameter read many times inside loops with index chains (image display routine) */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
typedef struct { unsigned short w, h; const unsigned char *pi1, *pi2; } IMG;
static unsigned short plan1[32 * 8];
static unsigned short plan2[32 * 8];
static const unsigned char pa[12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
static const unsigned char pb[12] = {12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
static const IMG im = {4, 3, pa, pb};

static void montre(unsigned short offset, const IMG *img, unsigned char x, unsigned char y)
{
	unsigned short i, j, l = img->w * img->h;
	for (j = 0; j < 8; j++)
		for (i = 0; i < 20; i++) {
			plan1[j * 32 + i] = offset;
			plan2[j * 32 + i] = offset;
		}
	for (i = 0; i < img->h; i++)
		for (j = 0; j < img->w; j++) {
			unsigned short a = img->pi1[i * img->w + j] + 1;
			plan1[(i + y) * 32 + j + x] = (a << 9) + (offset + 1 + i * img->w + j);
			a = img->pi2[i * img->w + j] + 1;
			plan2[(i + y) * 32 + j + x] = (a << 9) + (offset + 1 + i * img->w + j + l);
		}
}

static void fz_run(void)
{
	unsigned short i, h;
	unsigned char j;
	for (j = 0; j < 4; j++) {
		montre(100 + j * 50, &im, j, j + 1);
		h = 0;
		for (i = 0; i < 256; i++)
			h = (unsigned short)((h << 5) - h + plan1[i] + (plan2[i] << 1));
		fz_res[j * 2 + 0] = h;
		fz_emp[j * 2 + 0] = 0;
		fz_res[j * 2 + 1] = plan1[(j + 1) * 32 + j + 1];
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
