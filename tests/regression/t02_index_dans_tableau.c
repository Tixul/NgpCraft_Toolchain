/* JUSTESSE (audit 01/12, style des projets de Thor, _v2_252_fige) : index lu dans un tableau : lane[car] + pos[ordre[car]], pos[ordre[i]] dans les arguments d'un appel
   reduire.resultat_execution => ÉCART ; valeur exacte calculée selon le C (int 16 bits) :
   exact = thc2 = a80c00003bd76785a80c00008b40b5cca80c00003bad4befa80c00008bd2de44
   nous         = a80c00003bd7a18ba80c00008b40bb6ca80c00003bad0577a80c00008bd26403 (k_out faux : arguments de put)
*/
#include "game.h"
unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
static unsigned long k_out;
static void put(u8 n, u16 t, u8 x, u8 y, u8 p, u8 prio)
{
    k_out = k_out * 31UL + ((unsigned long)t << 16) + ((unsigned long)p << 8) + (unsigned long)(u8)(n + x + y + prio);
}
static u8 un(u8 v) { return (u8)(v + 1); }

static const u8 ordre[8] = {3,1,7,0,2,6,4,5};
static const u8 pos[8] = {10,20,30,40,50,60,70,80};
static const u16 lane[8] = {100,200,300,400,500,600,700,800};
static u8 g_j;
static unsigned long f0(u8 j)
{
    u8 i; unsigned long s = 0;
    for (i = 0; i < 8; i++) {
        u8 car = ordre[(u8)(i + j) & 7];
        put(i, lane[car] + pos[ordre[car]], pos[car], un(pos[ordre[i]]), (u8)(car + 2), 0x10);
        s += (unsigned long)lane[ordre[car]] - pos[car];
    }
    return s;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        k_out = 7;
        g_j = j;
        fz_res[j * 2 + 0] = f0(j);
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = k_out;
        fz_emp[j * 2 + 1] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
