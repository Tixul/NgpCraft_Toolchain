/* Regression 253 d: indexed base `lda XBC,_tab` overwritten by a value BORN during the chain (pdroms3 showSprites) */
#include "game.h"

unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { u8 x; u8 y; u8 type; u8 pad; } BONUS;

static const u8 PALIDX[12] = {0, 1, 0, 2, 2, 2, 2, 2, 3, 3, 4, 5};
static BONUS bonus[4];
static u8 nbb;
static u16 t_expl;
static u8 p_expl;
static u16 scr_x;
static u16 acc;
static u8 k_out;

static void SetSprite(u8 no, u16 tile, u8 xp, u8 yp, u8 pal, u8 ctrl)
{
    acc = (u16)(acc * 3u + no + tile + xp + yp + pal * 7u + ctrl);
}

static unsigned long f(void)
{
    u8 i, n = 0;
    u16 x = scr_x;
    acc = 0;
    for (i = 0; i < nbb && n < 64; i++) {
        u8 xi = bonus[i].x - 4;
        u8 yi = bonus[i].y - 4;
        if ((xi + 8 > x) && (xi < x + 160) && (yi + 8 > 0) && (yi < 152)) {
            u8 ti = bonus[i].type + 4;
            SetSprite(n++, t_expl + ti, (u8)(xi - x), yi, p_expl + PALIDX[ti], 0x18);
        }
    }
    return ((unsigned long)acc << 8) | n;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        bonus[j].x = (u8)(20 + j * 30);
        bonus[j].y = (u8)(10 + j * 25);
        bonus[j].type = (u8)(j * 2 % 7);
    }
    t_expl = 100;
    for (j = 0; j < 6; j++) {
        nbb = (u8)(j % 5);
        p_expl = (u8)(j * 3 + 1);
        scr_x = (u16)(j * 4);
        fz_emp[j] = 0;
        fz_res[j * 1 + 0] = f();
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
