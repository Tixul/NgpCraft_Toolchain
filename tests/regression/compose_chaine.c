#include "game.h"

unsigned long fz_res[24];
unsigned long fz_emp[24];
unsigned char fz_fait;
static short act_bounds[112];
unsigned long act_x[28];
unsigned long act_y[28];
short plat_delta_y;
short plat_vel_y;
short plat_grav;
unsigned long plat_temp_y;
unsigned char plat_next_state;
unsigned char plat_is_actor_attached;

static void collision(unsigned char hit_actor)
{
    if (plat_temp_y + act_bounds[2] >
        act_y[hit_actor] + act_bounds[((unsigned short)hit_actor << 2) + 3u])
    {
        plat_delta_y += (act_y[hit_actor] - act_y[0]) +
                        (-act_bounds[2] + act_bounds[((unsigned short)hit_actor << 2) + 3u]) + 32;
        plat_vel_y = plat_grav;
        if (plat_next_state == 2 || plat_is_actor_attached)
            plat_next_state = 3;
    }
    else if (act_x[0] != act_x[hit_actor])
    {
        plat_delta_y -= (short)(act_x[hit_actor] - act_x[0]) + act_bounds[1];
    }
}

static unsigned long essai(unsigned short j, unsigned short k)
{
    unsigned short i;
    for (i = 0; i < 28; i++) {
        act_x[i] = (unsigned long)(i * 37 + j * 5) << 5;
        act_y[i] = (unsigned long)(i * 23 + k * 11 + 300) << 5;
    }
    for (i = 0; i < 112; i++)
        act_bounds[i] = (short)(i * 3 - 40 + j);
    plat_temp_y = act_y[k * 4 + j + 1] + (unsigned long)(k * 40) + 180 - (unsigned long)(j * 70);
    plat_delta_y = (short)(j * 100 - 150);
    plat_grav = (short)(k * 9 + 1);
    plat_next_state = (unsigned char)(j & 3);
    plat_is_actor_attached = (unsigned char)(k & 1);
    collision((unsigned char)(k * 4 + j + 1));
    return ((unsigned long)(unsigned short)plat_delta_y << 16) | ((unsigned long)plat_next_state << 8)
        | (unsigned char)plat_vel_y;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        fz_res[j * 6 + 0] = essai(j, 0);
        fz_res[j * 6 + 1] = essai(j, 1);
        fz_res[j * 6 + 2] = essai(j, 2);
        fz_res[j * 6 + 3] = essai(j, 3);
        fz_res[j * 6 + 4] = essai(j, 4);
        fz_res[j * 6 + 5] = essai(j, 5);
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
