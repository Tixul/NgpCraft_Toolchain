#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
typedef long s32;
#define FMASK16 0xfe000000u
static u16 piste[1024];
u16 *track;
static u8 tuiles[4096];
#define MODE7_TRACK_COLOR(x, y) t[((u32)(x) >> 16) + (((u32)(y) & 0x01ff0000u) >> 7)]
#define PIXEL_FIRST \
	if (((u32)aX | (u32)aY) & FMASK16)\
		acc = 3;\
	else\
		acc = MODE7_TRACK_COLOR(aX, aY);\
	aX += dX;\
	aY += dY;
#define PIXEL_NEXT \
	acc <<= 2;\
	if (((u32)aX | (u32)aY) & FMASK16)\
		acc |= 3;\
	else\
		acc |= MODE7_TRACK_COLOR(aX, aY);\
	aX += dX;\
	aY += dY;

static void ligne(s32 aX, s32 aY, s32 dX, s32 dY)
{
	u16 x;
	register u32 acc;
	register u8 *tb = tuiles;
	const u16 *t = track;
	aX <<= 8; aY <<= 8; dX <<= 8; dY <<= 8;
	for (x = 0; x < 16; ++x, tb += 16)
	{
		PIXEL_FIRST
		PIXEL_NEXT
		PIXEL_NEXT
		PIXEL_NEXT
		tb[1] = (u8)acc;
		tb[2049] = (u8)(acc >> 8);
		PIXEL_FIRST
		PIXEL_NEXT
		PIXEL_NEXT
		PIXEL_NEXT
		tb[0] = (u8)acc;
		tb[2048] = (u8)(acc >> 8);
	}
}

static u32 somme(void)
{
	u16 i;
	u32 s = 0;
	for (i = 0; i < 4096; i++) s = s * 31u + tuiles[i];
	return s;
}

static void fz_run(void)
{
	u16 i;
	u8 j, k;
	static const s32 cas[4][4] = {
		{0x00000L, 0x00000L, 0x00400L, 0x00010L},
		{0x0F000L, 0x00800L, 0x00180L, 0x00020L},
		{0x1F000L, 0x00100L, -0x00200L, 0x00004L},
		{0x00800L, 0x1FC00L, 0x00300L, 0x00040L},
	};
	for (i = 0; i < 1024; i++) piste[i] = (u16)((i * 7u + (i >> 5)) & 3u) | (u16)(((i >> 3) & 1u) << 8);
	track = piste;
	for (j = 0; j < 4; j++) {
		for (i = 0; i < 4096; i++) tuiles[i] = 0;
		ligne(cas[j][0], cas[j][1], cas[j][2], cas[j][3]);
		fz_res[j * 8 + 0] = somme();
		fz_res[j * 8 + 1] = tuiles[1] | ((u32)tuiles[2049] << 8) | ((u32)tuiles[16] << 16) | ((u32)tuiles[2048 + 32] << 24);
		fz_res[j * 8 + 2] = tuiles[0] | ((u32)tuiles[17] << 8) | ((u32)tuiles[241] << 16) | ((u32)tuiles[2048 + 240] << 24);
		fz_res[j * 8 + 3] = 0; fz_res[j * 8 + 4] = 0; fz_res[j * 8 + 5] = 0; fz_res[j * 8 + 6] = 0; fz_res[j * 8 + 7] = 0;
		for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
	}
	fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
