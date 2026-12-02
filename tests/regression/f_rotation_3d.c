/* Regression: board rotation through a 3-D array */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
static unsigned char lvlstate[2][16][16];
static unsigned char curstate;
static unsigned short tcount[3];

static void rotateLeft(void)
{
    unsigned short i,j,s=1-curstate,t;
    for (i=0;i<3;++i)
        tcount[i] = 0;
    for (i=0;i<16;++i)
    {
        for (j=0;j<16;++j)
        {
            t = lvlstate[curstate][15-j][i];
            lvlstate[s][i][j] = t;
            if (t>3 && t<7)
                tcount[t-4] += 1;
        }
    }
    curstate = s;
}

static void rotateRight(void)
{
    unsigned char i,j,s=1-curstate,t;
    for (i=0;i<3;++i)
        tcount[i] = 0;
    for (i=0;i<16;++i)
    {
        for (j=0;j<16;++j)
        {
            t = lvlstate[curstate][j][15-i];
            lvlstate[s][i][j] = t;
            if (t>3 && t<7)
                tcount[t-4] += 1;
        }
    }
    curstate = s;
}

static unsigned long somme(void)
{
    unsigned long h = 0;
    unsigned short i, j;
    for (i = 0; i < 16; i++)
        for (j = 0; j < 16; j++)
            h = (h << 5) - h + lvlstate[curstate][i][j] + i;
    return h + ((unsigned long)tcount[0] << 3) + ((unsigned long)tcount[1] << 6) + ((unsigned long)tcount[2] << 9);
}

static void fz_run(void)
{
    unsigned char j;
    unsigned short i, k;
    for (j = 0; j < 4; j++) {
        curstate = j & 1;
        for (i = 0; i < 16; i++)
            for (k = 0; k < 16; k++)
                lvlstate[curstate][i][k] = (unsigned char)((i * 7 + k * 3 + j) % 9);
        rotateLeft();
        fz_res[j * 2 + 0] = somme();
        fz_emp[j * 2 + 0] = 0;
        rotateRight();
        rotateRight();
        fz_res[j * 2 + 1] = somme();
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
