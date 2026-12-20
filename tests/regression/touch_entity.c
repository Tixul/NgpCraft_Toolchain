#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16;
typedef struct { u8 x,y; u8 tempo; u8 power; u8 speed; u8 life; } ENTITY;
static ENTITY pl;
static u8 touchEntity(u8 x,u8 y,u8 s,ENTITY *e,u8 se,s8 p)
{
	u8 ret = (x>(e->x-se-s) && x<(e->x+se+s) &&	y>(e->y-se-s) && y<(e->y+se+s));
	if (ret)
	{
		if (p>0)
			e->life = p>e->life ? 0 : e->life-p;
		else
			e->life = 0;
	}
	return ret;
}
static void fz_run(void)
{
	u8 j, k;
	static const u8 cas[4][4] = { {80, 130, 78, 128}, {5, 3, 2, 250}, {250, 252, 255, 1}, {100, 140, 96, 147} };
	for (j = 0; j < 4; j++) {
		u16 acc = 0;
		for (k = 0; k < 8; k++) {
			pl.x = cas[j][0]; pl.y = cas[j][1]; pl.life = 31;
			acc = (u16)(acc * 3u + touchEntity((u8)(cas[j][2] + k), (u8)(cas[j][3] + k), 2, &pl, 6, (s8)(k - 2)) * 7u + pl.life);
		}
		fz_res[j * 8 + 0] = acc;
		fz_res[j * 8 + 1] = 0; fz_res[j * 8 + 2] = 0; fz_res[j * 8 + 3] = 0;
		fz_res[j * 8 + 4] = 0; fz_res[j * 8 + 5] = 0; fz_res[j * 8 + 6] = 0; fz_res[j * 8 + 7] = 0;
		for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
	}
	fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
