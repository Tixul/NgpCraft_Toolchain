/* Regression 253 g: loop rotation moved an empty fall-through block, the last block fell OFF the function
   (pdroms4 playLevel shape: while + if/else-if chain with `continue`, final `showLevel(5)`) */
#include "game.h"

unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;

static const u8 script[24] = {1, 0, 2, 0, 4, 0, 1, 2, 0, 4, 1, 1, 0, 2, 4, 0, 1, 0, 2, 2, 0, 1, 4, 0};
static u8 step, menu_ans, updateBG;
static s16 tgtx, srcx;
static u16 acc;

static u8 joy_read(void)
{
    u8 v = script[step % 24];
    step++;
    if (step > 40) tgtx = -1;
    return v;
}
static u8 gameMenu(void) { menu_ans++; return (u8)(menu_ans % 3 == 2 ? 0 : 0); }
static void showLevel(u8 k) { acc = (u16)(acc * 5u + k + step); }
static void updateGfx(void) { acc = (u16)(acc + 3u); }
static u8 update(u8 d) { acc = (u16)(acc ^ (d + 0x55u)); return (u8)(acc & 1u); }

static u8 play(void)
{
    u8 rotDir = 0;
    u8 joy, n = 0;
    showLevel(0);
    while (tgtx >= 0 && srcx >= 0) {
        joy = joy_read();
        if (joy & 1) {
            rotDir = 0;
        } else if (joy & 2) {
            rotDir = 1;
        } else if (joy & 4) {
            switch (gameMenu()) {
                case 0: break;
                case 1: return 250;
                case 2: return 251;
                case 3: return 252;
                case 4: return 253;
            }
            showLevel(0);
            continue;
        } else {
            if (!updateBG)
                updateGfx();
            continue;
        }
        if (update(rotDir) && n < 250)
            n += 1;
        showLevel(5);
    }
    return n;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        step = (u8)(j * 3);
        tgtx = 0;
        srcx = 0;
        acc = j;
        updateBG = (u8)(j & 1);
        fz_emp[j] = 0;
        fz_res[j * 1 + 0] = ((unsigned long)play() << 16) | acc;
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
