#include "game.h"
unsigned long fz_res[6];
unsigned long fz_emp[6];
unsigned char fz_fait;
unsigned short g16[8];
unsigned char g8[8];
unsigned char g_u8;
signed char g_s8;
unsigned short g_u16;
short g_s16;
unsigned long g_u32;
long g_s32;
static unsigned long f0(unsigned short s, unsigned short y0)
{
    unsigned short y = (unsigned short)(y0 * 3); unsigned short v = (unsigned short)(y0 + s); unsigned short *p = &g_u16; signed char w; unsigned char i;
    g_u16 = (unsigned short)(y0 ^ 0x1234);
    if (y0 > 3000) w = (signed char)g16[s & 7]; else w = 1;
    g8[y0 & 7]++;
    (*p) += w;
    g_u16 = (unsigned short)(g_u16 + w);
    return (unsigned long)(y ^ v) + (unsigned long)(*p) + (unsigned char)w;
}
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 8; j++) { g8[j] = (unsigned char)(j * 77 + 130); g16[j] = (unsigned short)(j * 9111 + 0x7F80); }
    for (j = 0; j < 6; j++) {
        fz_res[j * 1 + 0] = f0(j, (unsigned short)(j * 9763 + 200));
        fz_emp[j * 1 + 0] = g_u16;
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
