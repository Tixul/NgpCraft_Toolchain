/* JUSTESSE (253b, 01/12) : le compteur j est alloué dans E ; la conversion (u32)r8 rangée dans fz_res
   fait  ld XDE,0x0 ; ld E,(_r8) ; ld (XBC+WA),XDE  => XDE pris comme BROUILLON, j écrasé par r8.
   Attendu (thc2) : j = 0,1,2,3. Nous : j = 0, puis 2 (r8=1 +1), puis sortie. Même famille que
   « XWA brouillon constante u32 » et « init tableau de structs (E de XDE) ».
   Note : case 0 (rs16 = (sa|sa)+(sa-a)) = divergence de PROMOTION (thc2 0x0070, nous ANSI 0xFE70), pas la faute. */
#include "game.h"
unsigned long fz_res[24];
unsigned long fz_emp[24];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
static const u8 t[8] = {3, 250, 17, 128, 77, 200, 9, 160};
static const s8 s[4] = {-5, 100, -128, 37};
static u8 a, b, c;
static s8 sa, sb;
static u8 r8; static u16 r16; static s16 rs16;

typedef unsigned long u32;
static void fz_run(void)
{
    unsigned char j;
    static const u8 va[4] = {200, 17, 255, 90}, vb[4] = {130, 3, 254, 45}, vc[4] = {7, 250, 128, 33};
    static const s8 vsa[4] = {-100, 50, -1, 127}, vsb[4] = {-7, -128, 99, 3};
    for (j = 0; j < 4; j++) {
        a = va[j]; b = vb[j]; c = vc[j]; sa = vsa[j]; sb = vsb[j];
        rs16 = ((sa | sa) + (sa - a));
        fz_res[j * 6 + 0] = (u32)(u16)rs16; fz_emp[j * 6 + 0] = 0;
        r8 = (8 + sb);
        fz_res[j * 6 + 1] = (u32)r8; fz_emp[j * 6 + 1] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
