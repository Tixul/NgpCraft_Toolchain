/* &tab[k] (constant) through a cast, then indexed by a variable: the base address is loaded as sym + k. */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16;
static u8 g_gb2[2u + 8u * 0x22u];
#define g_b2 ((u8 (*)[0x22])&g_gb2[2])
static u8 g_v;
static u16 w[40];
#define W5 ((u16 *)&w[5])
static void f(u8 i, u8 v)
{
    g_b2[i][3] = v;
    g_b2[i][5] = (u8)(v + 1u);
    if (g_b2[i][7]) g_b2[i][9] = g_v;
}
static void fz_run(void)
{
    static u8 j;
    u16 k;
    for (k = 0; k < sizeof g_gb2; k++) g_gb2[k] = (u8)(k * 3u);
    for (k = 0; k < 40u; k++) w[k] = (u16)(k * 257u);
    g_v = 0x77;
    for (j = 0; j < 4; j++) {
        f((u8)(j * 2u), (u8)(j + 10u));
        W5[j * 3u] = (u16)(W5[j * 3u] + j);
        fz_res[j * 4 + 0] = g_b2[j * 2u][3] | ((u16)g_b2[j * 2u][5] << 8); fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = g_b2[j * 2u][9]; fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = W5[j * 3u]; fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = g_gb2[2u + 0x22u * (j * 2u) + 7u]; fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
