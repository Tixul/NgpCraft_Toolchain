/* Regression: mode-7 style pixel loop, 32-bit coordinates above 0xFFFF */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
static const unsigned char trk[512] = { 6,2,7,0,1,1,6,0,4,0,1,7,7,1,4,1,7,0,1,4,0,7,0,4,0,2,5,7,2,1,5,2,1,4,6,1,1,0,4,3,7,6,3,3,6,5,4,2,4,1,5,3,6,3,5,1,1,7,2,6,2,3,7,0,1,6,6,6,3,3,1,1,5,3,1,0,5,3,5,7,6,0,3,6,2,1,3,0,4,5,2,4,7,7,3,1,2,3,7,5,2,7,5,7,6,7,4,2,1,2,2,4,4,0,3,2,5,5,0,2,7,6,6,2,0,3,7,7,7,7,1,3,7,0,4,1,4,3,2,1,6,0,1,0,2,1,6,0,1,4,7,2,5,6,6,3,1,1,3,3,3,3,5,1,2,1,6,5,3,2,0,4,6,2,0,5,1,5,6,2,6,4,6,4,4,4,7,4,4,3,6,0,0,5,3,5,4,6,3,6,6,1,4,1,4,3,4,6,4,3,0,3,6,1,1,7,4,3,2,7,6,1,7,3,7,1,2,2,2,0,2,3,2,3,6,2,2,0,0,1,2,7,4,4,0,5,4,5,4,6,5,7,2,0,6,3,7,2,2,0,3,2,0,2,2,2,3,1,0,6,3,1,0,4,4,5,0,1,3,0,1,3,6,4,5,3,3,4,5,4,3,2,7,1,7,3,6,1,4,7,1,4,5,1,2,6,2,5,2,3,4,1,7,3,2,4,2,7,7,6,7,4,6,6,1,6,0,6,3,3,0,7,6,5,1,1,4,1,1,5,5,0,2,5,2,7,5,7,2,3,6,1,5,0,2,7,1,5,0,1,5,1,4,1,5,1,3,0,6,7,5,2,0,4,1,2,5,0,2,4,5,5,4,5,3,2,5,6,0,5,0,0,0,4,3,4,3,1,7,3,7,5,4,4,6,4,2,7,6,0,2,0,1,5,7,2,0,1,7,5,4,5,0,3,2,2,5,3,0,5,6,6,6,4,0,5,4,6,2,0,6,7,1,3,5,4,4,0,1,5,1,2,7,0,7,0,5,5,4,1,2,7,6,3,2,5,2,0,7,2,0,4,1,0,0,2,6,1,7,3,0,0,4,3,5,0,3,1,1,1,3,5,1,5,4,4,4,3,3,7,1,3,5,0,4,1,2,6,5,5,2,0 };
#define track trk
#define FSHIFT 8
#define FMASK 0xfffe0000
#define FMASK_INV 0x0001ff00
#define TF_SHIFT 1
#define PIXEL 	if ((aX | aY) & FMASK)		acc |= 3;	else {		color = track[((aX) >> FSHIFT) + (((aY) & FMASK_INV) << TF_SHIFT)];		if (color & 4)			acc |= (unsigned long)(color - 3) << 16;		else			acc |= color;	}	aX+=dX;	aY+=dY;
#define PIXEL_SHIFT PIXEL acc <<= 2;

static const long tAX[4]={0x10000L,0x13400L,0x17000L,0x1C000L};
static const long tBX[4]={0x10100L,0x12000L,0x15000L,0x18000L};
static const long tDX[4]={775L,875L,975L,1075L};
static unsigned long ligne(long aX, long aY, long dX, long dY)
{
	unsigned long acc;
	unsigned short color;
	acc = 0;
	PIXEL_SHIFT
	PIXEL_SHIFT
	PIXEL_SHIFT
	PIXEL_SHIFT
	PIXEL_SHIFT
	PIXEL_SHIFT
	PIXEL_SHIFT
	PIXEL
	return acc;
}

static void fz_run(void)
{
	unsigned char j;
	for (j = 0; j < 4; j++) {
		fz_res[j * 2 + 0] = ligne(tAX[j], 0x40L, 300L, 0L);
		fz_emp[j * 2 + 0] = 0;
		fz_res[j * 2 + 1] = ligne(tBX[j], 0x10L + j, 200L, 3L);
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
