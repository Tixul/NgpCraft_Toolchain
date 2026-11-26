/* Genere par scripts/fuzz/gen.py, ne pas editer. */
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
    {0xb22dUL, 0x9910UL, 0xdeada0e1UL, 0xdead7869UL, 0x7fffa952UL, 0x6e8UL, 0x4fcUL, 0x642bUL, 0xe5e1UL, 0x7e8cUL, 0x169b1UL, 0x6c50UL, 0xbfd6UL, 0x123cUL, 0x8000a032UL, 0xb55fUL, 0xcddcUL, 0x5e3cUL, 0x1faUL, 0x5c30UL, 0x397cUL, 0xa008UL, 0xe26fUL, 0xdead7e3aUL},
    {0xdaf0UL, 0xcb6aUL, 0x6660UL, 0xfc03UL, 0x1c64fUL, 0x11958UL, 0x449bUL, 0xedfaUL, 0x283bUL, 0x1d47UL, 0x7fffef86UL, 0x1a6aUL, 0x3975UL, 0x6ce7UL, 0x14d9UL, 0x80006704UL, 0xbcb9UL, 0x5255UL, 0xe0abUL, 0xdead9d4fUL, 0x19d07UL, 0x802UL, 0x82c3UL, 0x36c1UL},
    {0x1fbbdUL, 0x16201UL, 0x8000e861UL, 0x1327fUL, 0x18a4UL, 0x18b3UL, 0xdead4eb6UL, 0x9d1fUL, 0xdead195dUL, 0x4a04UL, 0xf6d5UL, 0x1366eUL, 0x7fff6a67UL, 0x100aUL, 0x6424UL, 0xecd5UL, 0x721fUL, 0x952dUL, 0x8302UL, 0xb46UL, 0x7f28UL, 0x8000bb1bUL, 0x688fUL, 0xb82dUL},
    {0x7fff05a8UL, 0x18d6UL, 0xc931UL, 0x7fff148aUL, 0x52aUL, 0x3d57UL, 0xdead977bUL, 0xe8a5UL, 0x34c9UL, 0xfe87UL, 0xffff726cUL, 0xb46UL, 0x6320UL, 0x5761UL, 0x51ecUL, 0x2daeUL, 0x6bb0UL, 0x1d275UL, 0x6e9eUL, 0x695fUL, 0xaea0UL, 0x65fbUL, 0x7935UL, 0x955fUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xadd66533UL, 0xda44c9b9UL, 0xeafff15UL, 0x32d4c167UL, 0x29e68185UL, 0x7f679d20UL, 0x8b9bccd8UL, 0x7ab521b0UL, 0xd07a0d69UL, 0xf99ebad0UL, 0xd9ca485cUL, 0xfd402abaUL, 0x5d88d4daUL, 0x14f15178UL, 0x612d1c8UL, 0xcb5067dcUL, 0x81a6e824UL, 0x57de278UL, 0xf2bc9360UL, 0xa45f497dUL, 0xf5b965f2UL, 0x46accc49UL, 0xfe7d0879UL, 0x6accc03eUL, 0x7e494657UL, 0x99d950c7UL, 0x3ff52ef8UL, 0x91547b26UL, 0x8294ac3fUL, 0xb05b6e30UL, 0x49c6325dUL, 0xa187544bUL, 0xe08d2ed5UL, 0xb8f33010UL, 0x69c4431bUL, 0x3d6dc3f9UL, 0xfa62c94aUL, 0xef4b38e3UL, 0xb0e1a3c2UL, 0xfe5b6f90UL, 0xeb68184aUL, 0x470149e5UL, 0x8fe491aaUL, 0x131289a7UL, 0x763fbbf4UL, 0xf2bb65ebUL, 0xcb1fd0a8UL, 0x1230ead7UL},
    {0xb8b3fa9dUL, 0xc846cd4UL, 0x64e17223UL, 0xdf702a81UL, 0x7829878dUL, 0x762b7e8UL, 0x53f7a2e1UL, 0x52f92df1UL, 0x7e44d387UL, 0x8c31d37bUL, 0x4b578aeeUL, 0x1b11941dUL, 0xb24a1c4bUL, 0x5e3c9ecaUL, 0xc4683984UL, 0x8fbaf95aUL, 0x2fce1fa0UL, 0xc49327e7UL, 0x3335e56UL, 0x879edb2eUL, 0x44e73440UL, 0x1c5691e7UL, 0xb33d2902UL, 0x86b81ef7UL, 0x4cad347aUL, 0x904e6486UL, 0x39456551UL, 0x90cdb9c4UL, 0xfc9fa4c1UL, 0xfa68aae2UL, 0x6b0f770bUL, 0x89805364UL, 0xb1d7d39UL, 0xd875b95eUL, 0xa90958eeUL, 0x8d7d433eUL, 0x50d867bUL, 0x66b80d7aUL, 0xa8ea5d31UL, 0x6c2e5f27UL, 0xf77ed221UL, 0xad09bdebUL, 0x7f08e570UL, 0x2190eb5dUL, 0x9ff6f6b0UL, 0x32cce3e7UL, 0x91d5b7d5UL, 0xa62726d6UL},
    {0x6a5cde5cUL, 0xef6b3ad9UL, 0x106a16d0UL, 0x3b56bac1UL, 0x810763acUL, 0x81154ab4UL, 0x17905d5cUL, 0x8076e60bUL, 0xf1307d6aUL, 0x2d6d20d8UL, 0xe1eb7bdfUL, 0x1d1a032UL, 0xb7169e4eUL, 0x7b1f734bUL, 0x273701e6UL, 0x4290611bUL, 0xf921f0e8UL, 0x482b54ecUL, 0x3eb6fd5dUL, 0x210dba8UL, 0x31314b1eUL, 0x6d0d9807UL, 0xed3a0498UL, 0x99a01afUL, 0xeb168ae3UL, 0xf98878ffUL, 0x3911d8deUL, 0x35ab5f95UL, 0xb8262360UL, 0x3f7b61bUL, 0x122621cbUL, 0x47a3faabUL, 0x2cebbe01UL, 0x909f992aUL, 0x5fdec3f8UL, 0x67febefUL, 0x34ceed64UL, 0xf98318efUL, 0x51e0f2b6UL, 0x782e50b4UL, 0x41a0867aUL, 0xabc0b6d2UL, 0x7f5dde1UL, 0x354af181UL, 0x88fd2ac4UL, 0xb24ed93fUL, 0x4434bc04UL, 0xacf24b80UL},
    {0x74f2105bUL, 0xfd4cc4beUL, 0x4e7e3ebcUL, 0x7d0c6bb9UL, 0x3d60af6fUL, 0x345b92dcUL, 0xb86a1a0dUL, 0x7f47d60dUL, 0xb38f0021UL, 0xb8a38e49UL, 0xb812090fUL, 0xeeb520d1UL, 0x717ae95dUL, 0x156797d7UL, 0x93b07e0eUL, 0x4f831f44UL, 0xa508063fUL, 0x588f5364UL, 0x49b20773UL, 0x28392146UL, 0xb4a01909UL, 0xa8504cd1UL, 0x2e5624eeUL, 0xa1199240UL, 0x4f0a604cUL, 0x22a002eaUL, 0x69871e5UL, 0x9655a4a9UL, 0x82c7b9e5UL, 0xafc5dde7UL, 0xfb1b03fbUL, 0xec3816aaUL, 0xbe9dc990UL, 0xcc5ca0d4UL, 0x6f703635UL, 0xae8a6951UL, 0x68e94d04UL, 0x3c9d4f42UL, 0x5f72aea1UL, 0x99306c12UL, 0xab23d680UL, 0x2319f6d5UL, 0x551d66UL, 0xc87b2f1UL, 0x48f21725UL, 0x9de2d76eUL, 0x7f8b264aUL, 0x1cfe88c9UL},
};

static unsigned char f3(short a0, short a1, short a2);

static unsigned char f3(short a0, short a1, short a2)
{
    short v1 = (short)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    return (unsigned char)((signed char)(0 && (*p_u8)) > (short)((unsigned char)(0xffffffffUL)));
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
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (short)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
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
