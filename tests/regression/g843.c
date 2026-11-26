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
    {0x80004274UL, 0xececUL, 0x486fUL, 0x7061UL, 0x80008ce4UL, 0x536aUL, 0x5d00UL, 0x2e6cUL, 0xc272UL, 0x3061UL, 0xdead6a40UL, 0xc0eUL, 0x1ceceUL, 0x6a8cUL, 0xe7a0UL, 0x2fa4UL, 0xfdc1UL, 0x8000269aUL, 0xffff40feUL, 0xffffd6bfUL, 0x308bUL, 0x74acUL, 0xbd20UL, 0x4c59UL},
    {0xa26fUL, 0x5182UL, 0x3eeeUL, 0x12ecUL, 0x3ba2UL, 0xe1fUL, 0x28d4UL, 0x80009da8UL, 0x2abUL, 0x65b2UL, 0x35a6UL, 0x8ccfUL, 0xb58eUL, 0x80000aacUL, 0x44bUL, 0x4512UL, 0x2ea7UL, 0x5a60UL, 0x1db3aUL, 0xbd74UL, 0x603bUL, 0x196dcUL, 0x8000c2eeUL, 0x578cUL},
    {0xa416UL, 0xffffde82UL, 0xe4f6UL, 0x4289UL, 0x75e2UL, 0x933fUL, 0xdead9009UL, 0x141eUL, 0x7a37UL, 0x9e76UL, 0xc456UL, 0x8000790dUL, 0xdc9aUL, 0xec75UL, 0x80009c99UL, 0x1c973UL, 0x1bb2UL, 0x7fff28aeUL, 0x9c79UL, 0xffff6c72UL, 0x28beUL, 0xb74UL, 0x8eafUL, 0x7fff6460UL},
    {0x249cUL, 0xffffe468UL, 0x69abUL, 0x4b0cUL, 0x6c3dUL, 0x97b4UL, 0x2275UL, 0x4841UL, 0x1612UL, 0xdeadf1aaUL, 0xdeadea56UL, 0x8528UL, 0x19de0UL, 0x186afUL, 0x52adUL, 0x11856UL, 0xcf8bUL, 0x760UL, 0xffff582fUL, 0xd95eUL, 0xc1acUL, 0x62d7UL, 0x169bbUL, 0xdead2970UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x9c778bd7UL, 0x3b343859UL, 0x9e07f65fUL, 0xe31046e1UL, 0x35c5b439UL, 0x88321dd6UL, 0x999d2b09UL, 0x9b24dd7bUL, 0x72b43e98UL, 0x1422e839UL, 0x519ef3a2UL, 0xeebf50b0UL, 0x3aa9af3cUL, 0x21fe3dabUL, 0x38a5f4c2UL, 0x7016ced0UL, 0xa4ef8e40UL, 0x3d48f6eUL, 0xca5175f9UL, 0x96d67944UL, 0xd80b481cUL, 0xe558c25aUL, 0x1983f5c2UL, 0x26e13defUL, 0xf9d2bb55UL, 0xeaa7ce4fUL, 0x3516d873UL, 0x2bdb01bcUL, 0x67c51727UL, 0x9f131d36UL, 0xfe1567eUL, 0x94bef5cUL, 0x80f9a76dUL, 0x1328a3b5UL, 0x6730e139UL, 0x6cf6ec5UL, 0xa62d6019UL, 0x64b5b7dcUL, 0x66a58fc6UL, 0xb550c0d3UL, 0xbf19aaf2UL, 0x92d7cabaUL, 0xbcace8a3UL, 0x665ba4e9UL, 0x23eece8cUL, 0x779c8ec5UL, 0x1a0f4e0eUL, 0x89971a9cUL},
    {0xfa2a77aaUL, 0x10ae78d6UL, 0xc35d1c39UL, 0x1cb487c9UL, 0xe8aa3f8UL, 0xca34a8a7UL, 0x74de6abdUL, 0xe9660e95UL, 0xab4d258dUL, 0x36f191b2UL, 0x1a3a34f3UL, 0x985e025aUL, 0x916c017UL, 0x39364c11UL, 0x571b9f2eUL, 0x79d4eb70UL, 0x601c1122UL, 0xaafa1afUL, 0xc4718e5dUL, 0xcdb5e6f7UL, 0x5ba4b316UL, 0x283a0a4UL, 0x8d43b0eUL, 0xcadfd251UL, 0xa28aebbbUL, 0x9175db83UL, 0x3b4bb025UL, 0x937ddc21UL, 0x302461dUL, 0xfc3c3dccUL, 0xdd6285beUL, 0xd83c7d8dUL, 0xf52bd0f0UL, 0x26374516UL, 0x1544fc2aUL, 0x38708dffUL, 0x57f8fa9aUL, 0xd85ae2e6UL, 0x491d24a9UL, 0x71cf811eUL, 0x87dede4fUL, 0x1b922577UL, 0x1a80e38dUL, 0xbadc1c66UL, 0xf7dc294aUL, 0x3575a255UL, 0x403229e1UL, 0x39039a97UL},
    {0xbdd6ff10UL, 0x94fd3a60UL, 0xa6087e6fUL, 0x82350043UL, 0x845e8b66UL, 0xfa068816UL, 0xa674dbbaUL, 0x6d96f91dUL, 0x1f11d2d3UL, 0x23a83fe2UL, 0xc18ae089UL, 0x4276236aUL, 0x32176b20UL, 0x42bed917UL, 0xb3d9f95UL, 0xa061d15cUL, 0xe5cc00beUL, 0xbe6065cfUL, 0x98bef199UL, 0x8416468dUL, 0x1317f251UL, 0x37900923UL, 0x6ca01421UL, 0x82584542UL, 0xe27cc47dUL, 0x68062e09UL, 0x43c6beecUL, 0x183fdb95UL, 0x293c291fUL, 0x7e49f76UL, 0xdebe958UL, 0xe8954e15UL, 0x335fbdc3UL, 0x90a3207cUL, 0xb0486935UL, 0xb48558bbUL, 0xcfcf78e1UL, 0x8d1d0e21UL, 0xeb45be70UL, 0x18c1da8bUL, 0xa3769288UL, 0xf59d5cdcUL, 0xe0311ac2UL, 0x7dd3ab16UL, 0x8a34720dUL, 0x8a14a562UL, 0xb387a5d0UL, 0xaf805c5fUL},
    {0xc445dc33UL, 0x9a8a2098UL, 0x37e2bfc5UL, 0xbc9eb119UL, 0x5db3c6b0UL, 0x91dd4735UL, 0x64685bcaUL, 0xbbdb1b04UL, 0x1805cc97UL, 0xdcde2086UL, 0x1bda15b7UL, 0x7e0fefadUL, 0x8458c49UL, 0x810ec0feUL, 0x4e274813UL, 0x30a4c06dUL, 0x13b1fe6UL, 0x57a72356UL, 0xa66daf98UL, 0xc799c882UL, 0x1e8bfc65UL, 0xbc94949fUL, 0x5c2d0c79UL, 0x4d430951UL, 0xbd1964UL, 0x96baa443UL, 0x3694a521UL, 0xf7413631UL, 0x21d6bf87UL, 0xcdaf84a7UL, 0x42693af4UL, 0xc54013d3UL, 0xcea0cdcfUL, 0xea75ccf6UL, 0x42cb84f4UL, 0x268d7d35UL, 0xf5ab70e6UL, 0xdfcf5ffeUL, 0x199da1d1UL, 0xe7d08b4eUL, 0xf302efabUL, 0xdad4bc49UL, 0x53fed536UL, 0x10ef31c0UL, 0xed498a3bUL, 0xdb03159fUL, 0x8cda3e30UL, 0x63d52fccUL},
};

static long f1(unsigned short a0, short a1, unsigned short a2);

static long f1(unsigned short a0, short a1, unsigned short a2)
{
    unsigned char i1, i2, i3, i4;
    if (1) {
        t_u32[0 & 3] = (unsigned long)(1 ? (t_s8[1 & 3]) : ((unsigned char)0 >> 0));
    } else {
    }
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
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (short)fz_in[j][4], (unsigned short)fz_in[j][5]);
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
