#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
static u16 tab[256];
static u8 *h(u16 *p, u16 y)
{
	return (u8 *)(p + y);
}
static u8 *h2(u16 y)
{
	return (u8 *)((u16 *)tab + ((y >> 3) << 4) + (y & 7) + 8);
}
static u8 *h3(u32 *p, u16 y)
{
	return (u8 *)(p - y);
}
static void fz_run(void)
{
	u16 i;
	u8 j, k;
	static const u16 cas[4] = {0, 3, 17, 50};
	for (i = 0; i < 256; i++) tab[i] = (u16)(i * 0x0101u + 0x1234u);
	for (j = 0; j < 4; j++) {
		u16 y = cas[j];
		fz_res[j * 8 + 0] = *h(tab, y) | ((u32)h(tab, y)[1] << 8);
		fz_res[j * 8 + 1] = (u32)(h(tab, y) - (u8 *)tab);
		fz_res[j * 8 + 2] = *h2(y) | ((u32)h2(y)[1] << 8);
		fz_res[j * 8 + 3] = (u32)(h2(y) - (u8 *)tab);
		fz_res[j * 8 + 4] = (u32)((u8 *)(tab + 64) - h3((u32 *)(tab + 64), (u16)(y & 15)));
		fz_res[j * 8 + 5] = 0; fz_res[j * 8 + 6] = 0; fz_res[j * 8 + 7] = 0;
		for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
	}
	fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
