#include "game.h"
unsigned long fz_res[72];
unsigned long fz_emp[72];
unsigned char fz_fait;
unsigned short g16[8];
unsigned char g8[8];
unsigned char g_u8;
signed char g_s8;
unsigned short g_u16;
short g_s16;
unsigned long g_u32;
long g_s32;
/* ('u16', 'u8', '|=', 'param', 'loc') */
static unsigned long f0(unsigned short s, unsigned short y0)
{
    unsigned short y = (unsigned short)(y0 * 3); unsigned short v = (unsigned short)(y0 + s); unsigned short *p = &g_u16; unsigned char w; unsigned char i;
    g_u16 = (unsigned short)(y0 ^ 0x1234);
    if (y0 > 3000) w = (unsigned char)g16[s & 7]; else w = 1;
    g8[y0 & 7]++;
    y |= w;
    g_u16 = (unsigned short)(g_u16 + w);
    return (unsigned long)(y ^ v) + (unsigned long)y + (unsigned char)w;
}
/* ('u16', 'u8', '|=', 'param', 'par') */
static unsigned long f1(unsigned short s, unsigned short y0)
{
    unsigned short y = (unsigned short)(y0 * 3); unsigned short v = (unsigned short)(y0 + s); unsigned short *p = &g_u16; unsigned char w; unsigned char i;
    g_u16 = (unsigned short)(y0 ^ 0x1234);
    w = (unsigned char)(y0 >> 3); g16[s & 7] ^= y0;
    y |= w;
    y |= w;
    g_u16 = (unsigned short)(g_u16 + w);
    return (unsigned long)(y ^ v) + (unsigned long)y + (unsigned char)w;
}
/* ('u16', 'u8', '|=', 'param', 'boucle') */
static unsigned long f2(unsigned short s, unsigned short y0)
{
    unsigned short y = (unsigned short)(y0 * 3); unsigned short v = (unsigned short)(y0 + s); unsigned short *p = &g_u16; unsigned char w; unsigned char i;
    g_u16 = (unsigned short)(y0 ^ 0x1234);
    w = 5;
    for (i = 0; i < 3; i++) { if (s & 1) y |= w; w = (unsigned char)(g16[(s + i) & 7] + y0); }
    g_u16 = (unsigned short)(g_u16 + w);
    return (unsigned long)(y ^ v) + (unsigned long)y + (unsigned char)w;
}
/* ('u16', 'u8', '|=', 'loc', 'loc') */
static unsigned long f3(unsigned short s, unsigned short y0)
{
    unsigned short y = (unsigned short)(y0 * 3); unsigned short v = (unsigned short)(y0 + s); unsigned short *p = &g_u16; unsigned char w; unsigned char i;
    g_u16 = (unsigned short)(y0 ^ 0x1234);
    if (y0 > 3000) w = (unsigned char)g16[s & 7]; else w = 1;
    g8[y0 & 7]++;
    v |= w;
    g_u16 = (unsigned short)(g_u16 + w);
    return (unsigned long)(y ^ v) + (unsigned long)v + (unsigned char)w;
}
/* ('u16', 'u8', '|=', 'loc', 'par') */
static unsigned long f4(unsigned short s, unsigned short y0)
{
    unsigned short y = (unsigned short)(y0 * 3); unsigned short v = (unsigned short)(y0 + s); unsigned short *p = &g_u16; unsigned char w; unsigned char i;
    g_u16 = (unsigned short)(y0 ^ 0x1234);
    w = (unsigned char)(y0 >> 3); g16[s & 7] ^= y0;
    v |= w;
    v |= w;
    g_u16 = (unsigned short)(g_u16 + w);
    return (unsigned long)(y ^ v) + (unsigned long)v + (unsigned char)w;
}
/* ('u16', 'u8', '|=', 'loc', 'boucle') */
static unsigned long f5(unsigned short s, unsigned short y0)
{
    unsigned short y = (unsigned short)(y0 * 3); unsigned short v = (unsigned short)(y0 + s); unsigned short *p = &g_u16; unsigned char w; unsigned char i;
    g_u16 = (unsigned short)(y0 ^ 0x1234);
    w = 5;
    for (i = 0; i < 3; i++) { if (s & 1) v |= w; w = (unsigned char)(g16[(s + i) & 7] + y0); }
    g_u16 = (unsigned short)(g_u16 + w);
    return (unsigned long)(y ^ v) + (unsigned long)v + (unsigned char)w;
}
/* ('u16', 'u8', '|=', 'glob', 'loc') */
static unsigned long f6(unsigned short s, unsigned short y0)
{
    unsigned short y = (unsigned short)(y0 * 3); unsigned short v = (unsigned short)(y0 + s); unsigned short *p = &g_u16; unsigned char w; unsigned char i;
    g_u16 = (unsigned short)(y0 ^ 0x1234);
    if (y0 > 3000) w = (unsigned char)g16[s & 7]; else w = 1;
    g8[y0 & 7]++;
    g_u16 |= w;
    g_u16 = (unsigned short)(g_u16 + w);
    return (unsigned long)(y ^ v) + (unsigned long)g_u16 + (unsigned char)w;
}
/* ('u16', 'u8', '|=', 'glob', 'par') */
static unsigned long f7(unsigned short s, unsigned short y0)
{
    unsigned short y = (unsigned short)(y0 * 3); unsigned short v = (unsigned short)(y0 + s); unsigned short *p = &g_u16; unsigned char w; unsigned char i;
    g_u16 = (unsigned short)(y0 ^ 0x1234);
    w = (unsigned char)(y0 >> 3); g16[s & 7] ^= y0;
    g_u16 |= w;
    g_u16 |= w;
    g_u16 = (unsigned short)(g_u16 + w);
    return (unsigned long)(y ^ v) + (unsigned long)g_u16 + (unsigned char)w;
}
/* ('u16', 'u8', '|=', 'glob', 'boucle') */
static unsigned long f8(unsigned short s, unsigned short y0)
{
    unsigned short y = (unsigned short)(y0 * 3); unsigned short v = (unsigned short)(y0 + s); unsigned short *p = &g_u16; unsigned char w; unsigned char i;
    g_u16 = (unsigned short)(y0 ^ 0x1234);
    w = 5;
    for (i = 0; i < 3; i++) { if (s & 1) g_u16 |= w; w = (unsigned char)(g16[(s + i) & 7] + y0); }
    g_u16 = (unsigned short)(g_u16 + w);
    return (unsigned long)(y ^ v) + (unsigned long)g_u16 + (unsigned char)w;
}
/* ('u16', 'u8', '|=', 'deref', 'loc') */
static unsigned long f9(unsigned short s, unsigned short y0)
{
    unsigned short y = (unsigned short)(y0 * 3); unsigned short v = (unsigned short)(y0 + s); unsigned short *p = &g_u16; unsigned char w; unsigned char i;
    g_u16 = (unsigned short)(y0 ^ 0x1234);
    if (y0 > 3000) w = (unsigned char)g16[s & 7]; else w = 1;
    g8[y0 & 7]++;
    (*p) |= w;
    g_u16 = (unsigned short)(g_u16 + w);
    return (unsigned long)(y ^ v) + (unsigned long)(*p) + (unsigned char)w;
}
/* ('u16', 'u8', '|=', 'deref', 'par') */
static unsigned long f10(unsigned short s, unsigned short y0)
{
    unsigned short y = (unsigned short)(y0 * 3); unsigned short v = (unsigned short)(y0 + s); unsigned short *p = &g_u16; unsigned char w; unsigned char i;
    g_u16 = (unsigned short)(y0 ^ 0x1234);
    w = (unsigned char)(y0 >> 3); g16[s & 7] ^= y0;
    (*p) |= w;
    (*p) |= w;
    g_u16 = (unsigned short)(g_u16 + w);
    return (unsigned long)(y ^ v) + (unsigned long)(*p) + (unsigned char)w;
}
/* ('u16', 'u8', '|=', 'deref', 'boucle') */
static unsigned long f11(unsigned short s, unsigned short y0)
{
    unsigned short y = (unsigned short)(y0 * 3); unsigned short v = (unsigned short)(y0 + s); unsigned short *p = &g_u16; unsigned char w; unsigned char i;
    g_u16 = (unsigned short)(y0 ^ 0x1234);
    w = 5;
    for (i = 0; i < 3; i++) { if (s & 1) (*p) |= w; w = (unsigned char)(g16[(s + i) & 7] + y0); }
    g_u16 = (unsigned short)(g_u16 + w);
    return (unsigned long)(y ^ v) + (unsigned long)(*p) + (unsigned char)w;
}
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 8; j++) { g8[j] = (unsigned char)(j * 77 + 130); g16[j] = (unsigned short)(j * 9111 + 0x7F80); }
    for (j = 0; j < 6; j++) {
        fz_res[j * 12 + 0] = f0(j, (unsigned short)(j * 9763 + 200));
        fz_emp[j * 12 + 0] = g_u16;
        fz_res[j * 12 + 1] = f1(j, (unsigned short)(j * 9763 + 200));
        fz_emp[j * 12 + 1] = g_u16;
        fz_res[j * 12 + 2] = f2(j, (unsigned short)(j * 9763 + 200));
        fz_emp[j * 12 + 2] = g_u16;
        fz_res[j * 12 + 3] = f3(j, (unsigned short)(j * 9763 + 200));
        fz_emp[j * 12 + 3] = g_u16;
        fz_res[j * 12 + 4] = f4(j, (unsigned short)(j * 9763 + 200));
        fz_emp[j * 12 + 4] = g_u16;
        fz_res[j * 12 + 5] = f5(j, (unsigned short)(j * 9763 + 200));
        fz_emp[j * 12 + 5] = g_u16;
        fz_res[j * 12 + 6] = f6(j, (unsigned short)(j * 9763 + 200));
        fz_emp[j * 12 + 6] = g_u16;
        fz_res[j * 12 + 7] = f7(j, (unsigned short)(j * 9763 + 200));
        fz_emp[j * 12 + 7] = g_u16;
        fz_res[j * 12 + 8] = f8(j, (unsigned short)(j * 9763 + 200));
        fz_emp[j * 12 + 8] = g_u16;
        fz_res[j * 12 + 9] = f9(j, (unsigned short)(j * 9763 + 200));
        fz_emp[j * 12 + 9] = g_u16;
        fz_res[j * 12 + 10] = f10(j, (unsigned short)(j * 9763 + 200));
        fz_emp[j * 12 + 10] = g_u16;
        fz_res[j * 12 + 11] = f11(j, (unsigned short)(j * 9763 + 200));
        fz_emp[j * 12 + 11] = g_u16;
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
