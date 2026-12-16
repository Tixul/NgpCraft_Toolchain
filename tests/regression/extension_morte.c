/* Byte values extended to 16 bits (calls, sums, stores, returns, signed and unsigned), checked against the vendor build. */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
static u8 g_a, g_b, g_c;
static s8 g_s;
static u16 g_w;
static u8 h(u8 x) { return (u8)(x * 3u + 1u); }
static s8 hs(s8 x) { return (s8)(x - 100); }
static u16 w(u8 x) { return x; }
static s16 ws(s8 x) { return x; }
static u8 k(void) { return (u8)(h(g_a) + h(g_b)); }
static s16 ks(void) { return (s16)(hs(g_s) + hs((s8)g_c)); }
static void fz_run(void)
{
    static u8 j;
    for (j = 0; j < 4; j++) {
        g_a = (u8)(j * 77u + 200u); g_b = (u8)(j * 51u + 9u); g_c = (u8)(j * 90u); g_s = (s8)(j * 40 - 70);
        g_w = (u16)(h(g_a) + w(g_b));
        fz_res[j * 4 + 0] = k(); fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = (u16)ks(); fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = g_w; fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = (u16)(ws(g_s) + w(g_c)); fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
