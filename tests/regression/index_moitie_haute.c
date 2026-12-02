/* Regression 244: 16-bit index term already in the low half of a chain X-reg, high half left dirty */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
static unsigned char carte[64 * 32];
static const unsigned char *map;
static unsigned short map_w, map_x, map_y, spr_x, spr_y;
static unsigned long sale;

static unsigned char case_sous(unsigned char a)
{
	unsigned char m = 0, sx = (unsigned char)(a & 0xF8);
	if (a & 2) {
		if ((sx & 7) == 0 && (spr_y & 7) == 0) {
			m = map[(map_x + (spr_x >> 3)) + (map_y + (spr_y >> 3) + 1) * map_w];
			if (m != 1 && ((sx & 7) || (spr_x & 7)))
				m = map[(map_x + (spr_x >> 3) + 1) + (map_y + (spr_y >> 3) + 1) * map_w];
		}
	}
	return m;
}

static unsigned long salir(unsigned long v)
{
	return (v << 7) ^ 0xA5A50000UL;
}

static void fz_run(void)
{
	unsigned short i;
	unsigned char j;
	for (i = 0; i < 64 * 32; i++)
		carte[i] = (unsigned char)((i * 7) & 3);
	map = carte;
	map_w = 64;
	for (j = 0; j < 4; j++) {
		map_x = 20 + j;
		map_y = 10 + j;
		spr_x = 0x48 + (j << 3) + (j & 1);
		spr_y = 0x48;
		sale = salir(0x12345UL + j);
		fz_res[j * 2 + 0] = case_sous(0x12);
		fz_emp[j * 2 + 0] = 0;
		sale = salir(sale);
		fz_res[j * 2 + 1] = case_sous(0x1A) + (sale & 1);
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
