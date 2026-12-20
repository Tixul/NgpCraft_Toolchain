#include "game.h"

unsigned char g_u8[4];
unsigned char t_u8[4];
signed char g_s8[4];
signed char t_s8[4];
unsigned short g_u16[4];
unsigned short t_u16[4];
short g_s16[4];
short t_s16[4];
unsigned long g_u32[4];
unsigned long t_u32[4];
long g_s32[4];
long t_s32[4];
unsigned char *p_u8;
unsigned short *p_u16;
unsigned long *p_u32;
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;

static const unsigned long fz_in[4][24] = {
    {0x2245UL, 0x5e9bUL, 0x143c7UL, 0xdead7d5eUL, 0x2a09UL, 0x454eUL, 0x14c9eUL, 0x25b9UL, 0xae26UL, 0xb94dUL, 0x108bUL, 0xef39UL, 0x169dUL, 0x80006cb4UL, 0x442UL, 0xa1faUL, 0xb658UL, 0x7fffd35eUL, 0xdead801aUL, 0x1cfb3UL, 0x1c8fUL, 0xef76UL, 0xc934UL, 0x6d93UL},
    {0x13a57UL, 0x3f35UL, 0x27b9UL, 0x2f28UL, 0xe220UL, 0x97a5UL, 0xb32dUL, 0xdead5690UL, 0x1476UL, 0xb896UL, 0xe6d2UL, 0x751cUL, 0x7ffff281UL, 0xa285UL, 0xeab1UL, 0xffff3559UL, 0x9e81UL, 0x1adUL, 0x3b9UL, 0x6b58UL, 0x27c5UL, 0x5bc9UL, 0xa9bbUL, 0x1171fUL},
    {0xf306UL, 0x8000919aUL, 0x69d5UL, 0x69fdUL, 0x17a81UL, 0xc292UL, 0x7fffed92UL, 0x8c5aUL, 0x4b6fUL, 0x84a2UL, 0xaa46UL, 0x2758UL, 0x9556UL, 0x7fff6f74UL, 0x8000265cUL, 0xe2caUL, 0xc0e4UL, 0x1b75UL, 0x1e843UL, 0x2116UL, 0xe0d7UL, 0xb787UL, 0x11b60UL, 0xba49UL},
    {0x115deUL, 0x6fb8UL, 0xffffdd6bUL, 0xc3c9UL, 0xad9bUL, 0x903bUL, 0x15b5fUL, 0x394aUL, 0xf7ccUL, 0xdf27UL, 0x7fff5276UL, 0x1769UL, 0x80004e9fUL, 0x7fff6ec5UL, 0x7fffb785UL, 0x6ea9UL, 0xb25eUL, 0x7fff5570UL, 0x17c15UL, 0xdead2566UL, 0xffffbd7eUL, 0xdeadfa9fUL, 0x3582UL, 0x94c2UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x8f47b73eUL, 0x705dc9f3UL, 0x895294c9UL, 0xa3420d2UL, 0xdccd566cUL, 0x66acb195UL, 0xbf52434UL, 0x4b80bcc2UL, 0xc6ef4cf3UL, 0xbdbc9a4bUL, 0x2847174UL, 0xcd7b153UL, 0xd9a78823UL, 0x2bb89a88UL, 0xdb688c4fUL, 0x12db41eUL, 0x26cdc765UL, 0xd43eadebUL, 0x2c058423UL, 0x45c08dafUL, 0xee5ee9f5UL, 0x7cb3d438UL, 0x323dbbedUL, 0xe9c4ba6dUL, 0x61f22670UL, 0xb7980099UL, 0xae97088eUL, 0x6f408b38UL, 0xc6225765UL, 0x4031560aUL, 0x64e575a2UL, 0xa4694b99UL, 0x2181bc17UL, 0x246404edUL, 0x43e3779aUL, 0x7a05b997UL, 0xe92ab906UL, 0xb467ff30UL, 0x578daf6cUL, 0x6d1c7fb0UL, 0x598b5bbfUL, 0x9b3d83d0UL, 0xec2ab78eUL, 0x37097ba1UL, 0x14c479aUL, 0x41ce3814UL, 0x7ca6dd85UL, 0xb4fc30c6UL},
    {0x9570abdeUL, 0x9adc5897UL, 0xd9798119UL, 0xb2cc3caUL, 0xae94dcaUL, 0xdce896eaUL, 0xfd9cc325UL, 0x394d60e6UL, 0xeb3c49fcUL, 0x289a9180UL, 0x465b1218UL, 0x88fbbdb2UL, 0x68150456UL, 0x5dab26c5UL, 0xf9515e4aUL, 0x235827deUL, 0xc6416dcaUL, 0xc66e4d09UL, 0xa7dcdff4UL, 0xbe636344UL, 0x7b262ce3UL, 0xd47e6c6dUL, 0x609a1bbcUL, 0x9ffcc8f0UL, 0x9c00f541UL, 0x9158dadUL, 0x381ee68dUL, 0xaa8dcd91UL, 0x14f19d8fUL, 0x45fe43c7UL, 0x8e80dfb3UL, 0x4e0e393fUL, 0xfd7530e1UL, 0x940a8eb0UL, 0x8ab58c86UL, 0xc44277e4UL, 0x82decff2UL, 0xe3e9715eUL, 0x9de153c8UL, 0xc3852a2cUL, 0x1313fa22UL, 0x4fdac974UL, 0xd33cae86UL, 0x8d2b5427UL, 0xed78460bUL, 0xf01caa74UL, 0x1f1e9de2UL, 0xf551caeaUL},
    {0xb0288f3aUL, 0x84b0c5f6UL, 0x764bc0a7UL, 0xb9a6dc94UL, 0xb2ab771dUL, 0x80d66d4dUL, 0x3f2db612UL, 0x7cacf354UL, 0x74880187UL, 0x9afad3f4UL, 0xc3f35b9bUL, 0x1ea9cab9UL, 0x518a9ad8UL, 0x48039c53UL, 0x1fe50a0eUL, 0x17a2a721UL, 0x9dacb83UL, 0x364af3a2UL, 0xd3bf93cfUL, 0xc18bf611UL, 0x10103d29UL, 0x796a463fUL, 0x4770e4bUL, 0x71e20e9UL, 0x6a975329UL, 0x26033aacUL, 0x42992829UL, 0x5cd4277fUL, 0x430ae7a0UL, 0xd579a170UL, 0x83350e1bUL, 0xaaab9a8dUL, 0x12e671f9UL, 0x3ef8bc83UL, 0xb271ecc2UL, 0x51601363UL, 0x4ecd138dUL, 0x7306dad2UL, 0xe7351e30UL, 0xc5a82c03UL, 0xcd590781UL, 0x662549bfUL, 0xa9b05eeeUL, 0xbd50f02cUL, 0x3c157367UL, 0xbd3c3594UL, 0x4d3ea43fUL, 0xa14cc4f3UL},
    {0x8b36b16cUL, 0xd7a19d71UL, 0x47dda185UL, 0x620c2ed1UL, 0xbc9cd57cUL, 0x8b06e7e2UL, 0x1fa2f133UL, 0x1ee78a71UL, 0xe7d489cfUL, 0xfc781f82UL, 0x9a0a87deUL, 0x5c6dc8b1UL, 0x2878bc44UL, 0x6a5be743UL, 0x39af0fbcUL, 0xf6e80a60UL, 0x551ee911UL, 0x8df17356UL, 0x29de6d7aUL, 0x77cd5aeaUL, 0xcc17be53UL, 0x810b4ff5UL, 0x968e5964UL, 0xab3925f7UL, 0xf004ac22UL, 0x72087637UL, 0x8759ca84UL, 0x3a245f9bUL, 0x8b3d7f33UL, 0x41477c5eUL, 0x7df0ac2UL, 0x22506fceUL, 0xb5f129bUL, 0xf1bf2fc6UL, 0xf933a3aUL, 0x6360a600UL, 0x8e4095efUL, 0x7772b2aeUL, 0x3bf1924bUL, 0x6ab56afcUL, 0x381468e7UL, 0xff836a0dUL, 0xd4fd1affUL, 0xf87bede3UL, 0x1069a93eUL, 0x79af2f20UL, 0xbdca127aUL, 0x6f19f5dcUL},
};

static short f1(long a0, short a1, unsigned long a2);

static short f1(long a0, short a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)0x8000U;
    unsigned short v1 = (unsigned short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    g_u32[1] = (unsigned long)((signed char)0 < (unsigned char)((unsigned char)(0) - (unsigned char)(2)));
    g_u16[2] = (unsigned short)(g_s8[0] < (unsigned char)((unsigned char)(0) - (unsigned char)(2)));
    g_u16[3] = (unsigned short)(g_u8[0] < (unsigned char)((unsigned char)(0) - (unsigned char)(2)));
    g_s16[2] = (short)(g_u8[1] != (unsigned char)((unsigned char)(0) - (unsigned char)(2)));
    g_s16[3] = (short)((unsigned char)((unsigned char)(0) - (unsigned char)(2)) > g_s8[1]);
    if (g_s8[2] > (unsigned char)((unsigned char)(200) + (unsigned char)(100))) g_u32[2] ^= 0x10UL;
    if (g_s8[3] < (unsigned char)((unsigned char)(0) - (unsigned char)(2))) g_u32[2] ^= 0x20UL;
    if ((signed char)1 == (unsigned char)((unsigned char)(0) - (unsigned char)(255))) g_u32[2] ^= 0x40UL;
    return 00;
}

static unsigned long fz_empreinte(void)
{
    unsigned long h = 0UL;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u8[0] + ((unsigned long)t_u8[0] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s8[0] + ((unsigned long)t_s8[0] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u16[0] + ((unsigned long)t_u16[0] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s16[0] + ((unsigned long)t_s16[0] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u32[0] + ((unsigned long)t_u32[0] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s32[0] + ((unsigned long)t_s32[0] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u8[1] + ((unsigned long)t_u8[1] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s8[1] + ((unsigned long)t_s8[1] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u16[1] + ((unsigned long)t_u16[1] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s16[1] + ((unsigned long)t_s16[1] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u32[1] + ((unsigned long)t_u32[1] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s32[1] + ((unsigned long)t_s32[1] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u8[2] + ((unsigned long)t_u8[2] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s8[2] + ((unsigned long)t_s8[2] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u16[2] + ((unsigned long)t_u16[2] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s16[2] + ((unsigned long)t_s16[2] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u32[2] + ((unsigned long)t_u32[2] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s32[2] + ((unsigned long)t_s32[2] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u8[3] + ((unsigned long)t_u8[3] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s8[3] + ((unsigned long)t_s8[3] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u16[3] + ((unsigned long)t_u16[3] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s16[3] + ((unsigned long)t_s16[3] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u32[3] + ((unsigned long)t_u32[3] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s32[3] + ((unsigned long)t_s32[3] << 3);
    if (p_u8 == &t_u8[0]) h ^= 1UL << 0;
    if (p_u8 == &t_u8[1]) h ^= 2UL << 0;
    if (p_u8 == &t_u8[2]) h ^= 3UL << 0;
    if (p_u8 == &t_u8[3]) h ^= 4UL << 0;
    if (p_u16 == &t_u16[0]) h ^= 1UL << 4;
    if (p_u16 == &t_u16[1]) h ^= 2UL << 4;
    if (p_u16 == &t_u16[2]) h ^= 3UL << 4;
    if (p_u16 == &t_u16[3]) h ^= 4UL << 4;
    if (p_u32 == &t_u32[0]) h ^= 1UL << 8;
    if (p_u32 == &t_u32[1]) h ^= 2UL << 8;
    if (p_u32 == &t_u32[2]) h ^= 3UL << 8;
    if (p_u32 == &t_u32[3]) h ^= 4UL << 8;
    return h;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        g_u8[0] = (unsigned char)fz_gl[j][0];
        t_u8[0] = (unsigned char)fz_gl[j][4];
        g_u8[1] = (unsigned char)fz_gl[j][1];
        t_u8[1] = (unsigned char)fz_gl[j][5];
        g_u8[2] = (unsigned char)fz_gl[j][2];
        t_u8[2] = (unsigned char)fz_gl[j][6];
        g_u8[3] = (unsigned char)fz_gl[j][3];
        t_u8[3] = (unsigned char)fz_gl[j][7];
        g_s8[0] = (signed char)fz_gl[j][8];
        t_s8[0] = (signed char)fz_gl[j][12];
        g_s8[1] = (signed char)fz_gl[j][9];
        t_s8[1] = (signed char)fz_gl[j][13];
        g_s8[2] = (signed char)fz_gl[j][10];
        t_s8[2] = (signed char)fz_gl[j][14];
        g_s8[3] = (signed char)fz_gl[j][11];
        t_s8[3] = (signed char)fz_gl[j][15];
        g_u16[0] = (unsigned short)fz_gl[j][16];
        t_u16[0] = (unsigned short)fz_gl[j][20];
        g_u16[1] = (unsigned short)fz_gl[j][17];
        t_u16[1] = (unsigned short)fz_gl[j][21];
        g_u16[2] = (unsigned short)fz_gl[j][18];
        t_u16[2] = (unsigned short)fz_gl[j][22];
        g_u16[3] = (unsigned short)fz_gl[j][19];
        t_u16[3] = (unsigned short)fz_gl[j][23];
        g_s16[0] = (short)fz_gl[j][24];
        t_s16[0] = (short)fz_gl[j][28];
        g_s16[1] = (short)fz_gl[j][25];
        t_s16[1] = (short)fz_gl[j][29];
        g_s16[2] = (short)fz_gl[j][26];
        t_s16[2] = (short)fz_gl[j][30];
        g_s16[3] = (short)fz_gl[j][27];
        t_s16[3] = (short)fz_gl[j][31];
        g_u32[0] = (unsigned long)fz_gl[j][32];
        t_u32[0] = (unsigned long)fz_gl[j][36];
        g_u32[1] = (unsigned long)fz_gl[j][33];
        t_u32[1] = (unsigned long)fz_gl[j][37];
        g_u32[2] = (unsigned long)fz_gl[j][34];
        t_u32[2] = (unsigned long)fz_gl[j][38];
        g_u32[3] = (unsigned long)fz_gl[j][35];
        t_u32[3] = (unsigned long)fz_gl[j][39];
        g_s32[0] = (long)fz_gl[j][40];
        t_s32[0] = (long)fz_gl[j][44];
        g_s32[1] = (long)fz_gl[j][41];
        t_s32[1] = (long)fz_gl[j][45];
        g_s32[2] = (long)fz_gl[j][42];
        t_s32[2] = (long)fz_gl[j][46];
        g_s32[3] = (long)fz_gl[j][43];
        t_s32[3] = (long)fz_gl[j][47];
        p_u8 = t_u8; p_u16 = t_u16; p_u32 = t_u32;
        fz_res[j * 8 + 1] = (unsigned long)f1((long)fz_in[j][3], (short)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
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
