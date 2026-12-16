/* Regression 253 b: pointer chain sheltered from XWA (mul) only on ONE side of a ternary (Over Rev id_lap3_pack_draw) */
#include "game.h"

unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef struct { u8 order[12]; u16 pos[12]; s16 lane[12]; s16 want[12]; u16 base; } Race;

static Race race;
static const u8 sizes[4] = {3, 16, 12, 8};

static Race *state(void) { return &race; }

static unsigned long f(u8 j, s16 curve)
{
    Race *s = state();
    u8 car, size;
    u16 tile;
    s16 x, lane;
    car = s->order[j];
    size = sizes[j & 3];
    x = (s16)(-curve + (s->want[car] - s->lane[car]) * 4);
    tile = x < -36 ? 2u : x < -8 ? 1u : x > 36 ? 4u : x > 8 ? 3u : 0u;
    tile = (u16)(s->base + (size == 3u ? 50u
                 : tile * 10u + (size == 16u ? 0u : size == 12u ? 4u : size == 8u ? 8u : 9u)));
    lane = car == 11u ? curve : s->lane[car];
    return ((unsigned long)tile << 16) | (u16)(lane + s->pos[car]);
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 12; j++) {
        race.order[j] = (u8)(11 - j);
        race.pos[j] = (u16)(100 + j * 7);
        race.lane[j] = (s16)(j * 5 - 20);
        race.want[j] = (s16)(j * 3);
    }
    race.base = 300;
    for (j = 0; j < 8; j++) {
        fz_emp[j] = 0;
        fz_res[j * 1 + 0] = f(j, (s16)(j * 9 - 30));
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
