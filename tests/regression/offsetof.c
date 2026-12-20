#include "game.h"

typedef struct S { unsigned long PC; unsigned char bank; struct S * next; unsigned short tab[3]; } S;

unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
static const unsigned short off_pc = (unsigned short)&(((S *)0)->PC);
static const unsigned short off_next = (unsigned short)&(((S *)0)->next);
static const unsigned short off_tab = (unsigned short)&(((S *)0)->tab[2]);
static const unsigned char off_bank = (unsigned char)&(((S *)0)->bank);

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        fz_res[j * 4 + 0] = off_pc + j;
        fz_res[j * 4 + 1] = off_next * (j + 1u);
        fz_res[j * 4 + 2] = off_tab + j * 16u;
        fz_res[j * 4 + 3] = off_bank + off_next * 256u;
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
