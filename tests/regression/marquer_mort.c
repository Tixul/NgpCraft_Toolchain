#include "game.h"
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
#define LIBRE 0xFFu
typedef struct { u16 a, b, c, d, e2, f, g; u8 obj; u8 pad; } Enn;
static u8 s_mort[8], s_renait[8], s_attend[8];
static u8 s_nb_attend;
static Enn s_e[4];
static void marquer_mort(Enn *e)
{
    if (e->obj == LIBRE) return;
    s_mort[e->obj >> 3] |= (u8)(1u << (e->obj & 7u));
    if (s_renait[e->obj >> 3] & (u8)(1u << (e->obj & 7u))) {
        s_attend[e->obj >> 3] |= (u8)(1u << (e->obj & 7u));
        s_nb_attend++;
    }
}
static void sale(void)
{
    __ASM("  LD      XIY, 0x5A5A5A5A");
}
static void fz_run(void)
{
    u8 j, k;
    for (j = 0; j < 8; j++) { s_mort[j] = 0; s_attend[j] = 0; s_renait[j] = (u8)(0x55u << (j & 1u)); }
    s_nb_attend = 0;
    for (j = 0; j < 4; j++) {
        s_e[j].obj = (u8)(j * 13u + 5u);
        if (j == 2) s_e[j].obj = LIBRE;
        sale();
        marquer_mort(&s_e[j]);
        fz_res[j * 8 + 0] = s_mort[0] | ((u32)s_mort[1] << 8) | ((u32)s_mort[2] << 16) | ((u32)s_mort[3] << 24);
        fz_res[j * 8 + 1] = s_mort[4] | ((u32)s_mort[5] << 8) | ((u32)s_mort[6] << 16) | ((u32)s_mort[7] << 24);
        fz_res[j * 8 + 2] = s_attend[0] | ((u32)s_attend[1] << 8) | ((u32)s_attend[2] << 16) | ((u32)s_attend[3] << 24);
        fz_res[j * 8 + 3] = s_attend[4] | ((u32)s_attend[5] << 8) | ((u32)s_attend[6] << 16) | ((u32)s_attend[7] << 24);
        fz_res[j * 8 + 4] = s_nb_attend;
        fz_res[j * 8 + 5] = 0; fz_res[j * 8 + 6] = 0; fz_res[j * 8 + 7] = 0;
        for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
