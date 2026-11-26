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
    {0xb5aeUL, 0xffff7e8cUL, 0xc3f6UL, 0xc5b3UL, 0x100eeUL, 0xed57UL, 0x8000e506UL, 0x70a1UL, 0x3f7dUL, 0x3b67UL, 0x2702UL, 0x4210UL, 0x8000e16aUL, 0xf32eUL, 0x7dc9UL, 0xcacbUL, 0x9067UL, 0x922bUL, 0xb40dUL, 0xffff3006UL, 0xdc20UL, 0x7fff4a23UL, 0x4d3dUL, 0x53bfUL},
    {0x8425UL, 0x9f32UL, 0x80002520UL, 0x9c5cUL, 0xf94eUL, 0x3199UL, 0x1286UL, 0x28b3UL, 0x1b2bUL, 0x1e0bUL, 0xe588UL, 0x28d7UL, 0x73b0UL, 0xcb75UL, 0x9f5aUL, 0x5bd0UL, 0x10667UL, 0x72a9UL, 0xed0bUL, 0x9a06UL, 0x2cf5UL, 0xd4f5UL, 0x531aUL, 0xa5b3UL},
    {0xa076UL, 0xd77dUL, 0x7fffce51UL, 0x24afUL, 0xb6f3UL, 0x800063e2UL, 0xecdaUL, 0xd7abUL, 0xf2b5UL, 0x14548UL, 0x28c1UL, 0x4578UL, 0xf86UL, 0xdc21UL, 0x6178UL, 0xf25fUL, 0xffffe429UL, 0x2b1aUL, 0x4ad5UL, 0xdead9cdeUL, 0x14e3dUL, 0x141d7UL, 0xdead9f30UL, 0xdead9998UL},
    {0x1ddecUL, 0x3dd9UL, 0xc6c0UL, 0xaf97UL, 0xe88fUL, 0xdead38d0UL, 0x1470UL, 0x1bec0UL, 0x2b2bUL, 0xffff3796UL, 0xcc02UL, 0x1471aUL, 0xdead32cdUL, 0x1b628UL, 0xa239UL, 0x165bUL, 0x6eb3UL, 0xb2e7UL, 0xb2d9UL, 0x8000c50dUL, 0x80001d08UL, 0x9a4fUL, 0x74ccUL, 0x1043UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x5ad67629UL, 0xdcf6c0UL, 0x7c2fa835UL, 0x57d7b6caUL, 0x4b2032c3UL, 0xe593278UL, 0xf1a32f97UL, 0x65282d8bUL, 0x427cc7acUL, 0x8d90eac9UL, 0xca1bdde8UL, 0x35eafe95UL, 0x454195c1UL, 0x76af6ca6UL, 0x7ad636dcUL, 0x91a96199UL, 0xb519898aUL, 0x9557648fUL, 0x73b6a5ffUL, 0xb3b6522bUL, 0xab872a38UL, 0x8482f084UL, 0xd6bcf03eUL, 0xa96127a6UL, 0x5f7638ceUL, 0xadde85feUL, 0x7bb23de4UL, 0x6be65d27UL, 0x854f6096UL, 0xc4b1f0f3UL, 0xeb53a1b2UL, 0x9cceaf77UL, 0xdb9df9b2UL, 0x25f6dfb7UL, 0x799cfcbfUL, 0x31264e26UL, 0xe2934a80UL, 0x5e424aefUL, 0x91c50ffaUL, 0x91bc7795UL, 0xde57481dUL, 0x267fb0f0UL, 0x5f8960aeUL, 0x455eccdeUL, 0xf0835692UL, 0x776e7270UL, 0x2de1d3b9UL, 0x9e5ca957UL},
    {0xe262af13UL, 0x23625b08UL, 0x26da2c06UL, 0x253e9883UL, 0x3693c52eUL, 0x145e92ceUL, 0xa12be650UL, 0xc3c3aa45UL, 0x77fd93fUL, 0x50773d8cUL, 0xc793d4e3UL, 0xa34bc89dUL, 0x558f807dUL, 0xec4a2b00UL, 0x47143414UL, 0xcbb2c34eUL, 0x4630cb04UL, 0x5aa507eeUL, 0x2f4ab679UL, 0x335077bbUL, 0xa05eddb0UL, 0x40010617UL, 0xabdcafccUL, 0x9be271c1UL, 0x5f6daffbUL, 0xc17867a3UL, 0xc0c10a1bUL, 0x6d332dd5UL, 0x7586146bUL, 0xa1388c17UL, 0x4d36a673UL, 0x2d55a059UL, 0x8c84249cUL, 0xff7f389cUL, 0x820d85c4UL, 0x4a33e5eaUL, 0x2ce85130UL, 0x401acd3fUL, 0x2bc72753UL, 0xc6d704ccUL, 0x58f04344UL, 0x881b2c69UL, 0x4ca21c5bUL, 0xb6e73ce7UL, 0xb111483aUL, 0xef925867UL, 0x9d4b3ebeUL, 0x4e2c0366UL},
    {0xf0b07390UL, 0x3e670e0bUL, 0x6bba251bUL, 0x26299d85UL, 0x696b51d2UL, 0x9f32483UL, 0xc35adb65UL, 0x79a4c118UL, 0x8a907c19UL, 0x10cb2af6UL, 0x236c094aUL, 0x297cca0cUL, 0x2e58da2dUL, 0x78d971e3UL, 0x580c9c53UL, 0x46ee7b86UL, 0x6c5bd8acUL, 0xd716dd81UL, 0x2860eac1UL, 0xdb94e44cUL, 0x1e619ac7UL, 0xd66556e4UL, 0x36a57b77UL, 0xfbda409UL, 0xdabe4c19UL, 0x7dfb9afUL, 0x57c813e7UL, 0x2055fbUL, 0xd2d8ed10UL, 0x7f402a4dUL, 0xc468fe45UL, 0xb62838f3UL, 0xf4046ed2UL, 0xcbd83f6fUL, 0xd08d13d7UL, 0x8d4bc587UL, 0x46b0b5eaUL, 0xcbb8cf59UL, 0x62cb6f01UL, 0xd38298abUL, 0x5c89058dUL, 0x3384914eUL, 0x5942d91UL, 0x16d1e5c0UL, 0xe4626b1UL, 0x7e16ab08UL, 0x3f097bb4UL, 0x86a3a72aUL},
    {0xcf099ebcUL, 0x2f660ca2UL, 0x419b616fUL, 0xc952a147UL, 0xfa6ddbcbUL, 0xd90bc75cUL, 0xff861622UL, 0x2f5daf8eUL, 0x81637382UL, 0xab0bd1beUL, 0x4fc968b5UL, 0x3ace7fa6UL, 0xfd3ac608UL, 0x4489fa7aUL, 0x7276df64UL, 0x99791981UL, 0x81160684UL, 0x6101f824UL, 0x8f15d857UL, 0x6fc81d2fUL, 0xa389476eUL, 0xa4d15f0eUL, 0x6e56b14aUL, 0xfeb5bb3eUL, 0xce7c69d9UL, 0x8dabc55fUL, 0x912248abUL, 0x2c987133UL, 0x746e27bfUL, 0xc810cda5UL, 0x61974c42UL, 0xe7c0ba44UL, 0x4aa29e7aUL, 0x5df2d53aUL, 0x3abf51abUL, 0x137e490aUL, 0xdaa302a4UL, 0xbc536648UL, 0x9659026cUL, 0xed8f857cUL, 0xa7f09d3eUL, 0xd8dc38eUL, 0xce96be10UL, 0x675292b5UL, 0x1f4c0464UL, 0x278604a8UL, 0x60d6ee34UL, 0xe94f9d67UL},
};

static unsigned char f1(long a0, signed char a1, signed char a2);
static unsigned long f4(unsigned long a0, signed char a1, signed char a2);
static unsigned short f5(unsigned char a0, short a1, unsigned char a2);

static unsigned char f1(long a0, signed char a1, signed char a2)
{
    unsigned char i1, i2, i3, i4;
    if (a1) {
    } else {
    }
    return 00;
}

static unsigned long f4(unsigned long a0, signed char a1, signed char a2)
{
    long v1 = (long)0x80000000UL;
    short v2 = (short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (a2) {
        if ((unsigned char)((unsigned char)(v1) << 0) / ((unsigned char)((signed char)(a2) >> ((g_s8[3]) & 7)) | 1)) {
            (*p_u32) = (unsigned long)(0);
        } else {
        }
    } else {
        if ((unsigned char)0 != (signed char)0) {
        } else {
            (*p_u8) = (unsigned char)(((00 - (unsigned long)(f1(v2, g_s16[0], a2)))) & 15);
        }
        (*p_u16) = (unsigned short)(~(unsigned long)(*p_u32));
    }
    return (unsigned long)0;
}

static unsigned short f5(unsigned char a0, short a1, unsigned char a2)
{
    unsigned char i1, i2, i3, i4;
    (void)f4(t_s32[0 & 3], g_s32[1], g_u8[2]);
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
        fz_res[j * 8 + 1] = (unsigned long)f1((long)fz_in[j][3], (signed char)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (signed char)fz_in[j][13], (signed char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (short)fz_in[j][16], (unsigned char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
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
