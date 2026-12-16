/* 253b 01/12, vague gen_octets graine 1 (j statique). comparaison : (b+sa) calcule en 16 bits mais (2+sa) en 8 bits (inc 2,A ; exts DE) -> promotion MIXTE ; ni thc2 ni ANSI. */
#include "game.h"
unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
static const u8 t[8] = {3, 250, 17, 128, 77, 200, 9, 160};
static const s8 s[4] = {-5, 100, -128, 37};
static u8 a, b, c; static s8 sa, sb;
static u8 r8; static u16 r16; static s16 rs16;
static void fz_run(void)
{
    static unsigned char j;
    static const u8 va[4] = {200, 17, 255, 90}, vb[4] = {130, 3, 254, 45}, vc[4] = {7, 250, 128, 33};
    static const s8 vsa[4] = {-100, 50, -1, 127}, vsb[4] = {-7, -128, 99, 3};
    for (j = 0; j < 4; j++) {
        a = va[j]; b = vb[j]; c = vc[j]; sa = vsa[j]; sb = vsb[j];
        rs16 = (((b + sa) ^ (2 + sa)) <= ((c * 16) & (b / 16)));
        fz_res[j * 2 + 0] = (unsigned long)(u16)rs16; fz_emp[j * 2 + 0] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
