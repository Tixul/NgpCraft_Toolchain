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
    {0x3af5UL, 0x8299UL, 0x7fff4c77UL, 0x8a3eUL, 0xb715UL, 0x80009cfbUL, 0x551dUL, 0xc554UL, 0x4893UL, 0xa4cUL, 0x7fff2f13UL, 0x2051UL, 0xad14UL, 0xe902UL, 0x274fUL, 0x7fff5cb8UL, 0xffffb0b8UL, 0x1d07UL, 0xffff056cUL, 0x3f61UL, 0x1dabUL, 0x1b867UL, 0xa201UL, 0x38a4UL},
    {0x1cb63UL, 0xe89dUL, 0xffff1b6eUL, 0x6a03UL, 0xbdc8UL, 0x35a0UL, 0xffff522eUL, 0x147dcUL, 0x9b66UL, 0x2ec0UL, 0x7fcfUL, 0x477aUL, 0xffffb7c6UL, 0xdeadc20dUL, 0x6d1eUL, 0x177fbUL, 0x16d76UL, 0x6f96UL, 0x7fddUL, 0xcd49UL, 0x8000f274UL, 0x7411UL, 0xfffff788UL, 0xaad0UL},
    {0xc2ddUL, 0x9b3cUL, 0x16011UL, 0x1e0eUL, 0x31a1UL, 0xd660UL, 0x3d2eUL, 0x4369UL, 0x6a26UL, 0x34a3UL, 0x3744UL, 0x1725cUL, 0x15954UL, 0x5182UL, 0x7ca5UL, 0x1965UL, 0x14efUL, 0xdead8b47UL, 0x10477UL, 0x6650UL, 0x6be5UL, 0xdeadd6aaUL, 0x16d1cUL, 0x58e3UL},
    {0xdeadb224UL, 0x2e61UL, 0xa75dUL, 0xbe89UL, 0x5a1aUL, 0xffffa7a8UL, 0xdead6e8cUL, 0x92feUL, 0x1c040UL, 0x3636UL, 0xdead3bb1UL, 0x52ecUL, 0x2eaaUL, 0x800005f2UL, 0xf6b9UL, 0x7fff22b7UL, 0x6fdcUL, 0x889cUL, 0x84b3UL, 0xb050UL, 0x6dd2UL, 0x6246UL, 0x5b44UL, 0x8ff6UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x205ab884UL, 0xd57009fcUL, 0x7930371cUL, 0xcb6c719cUL, 0xba027ee5UL, 0x4dec9be2UL, 0x34610d96UL, 0xb2b28534UL, 0xcbcda740UL, 0x8821e691UL, 0xdf611e12UL, 0x3a891638UL, 0x7e59452fUL, 0x4669582UL, 0x69e19589UL, 0x2c125d8fUL, 0xe8f7b163UL, 0x53ffc957UL, 0x867c68a9UL, 0x4c52bbf1UL, 0x41b8e255UL, 0xe4760e98UL, 0x5bde9f16UL, 0xa570557fUL, 0x64a72b6cUL, 0x89740931UL, 0xf47145ebUL, 0x361882d7UL, 0x7297a3d6UL, 0x9e2d4e81UL, 0xdaacb155UL, 0x493feb67UL, 0xdabd5c27UL, 0xd0bf991dUL, 0xa819227fUL, 0xa09deacaUL, 0x7e315a40UL, 0xdc6333f8UL, 0x6db1efb4UL, 0x44d9699bUL, 0x67ac0495UL, 0xcc914314UL, 0xcd97fda8UL, 0x9f76bea7UL, 0xa467b5f9UL, 0xe7cb6795UL, 0x6d263aeUL, 0x90f16fb0UL},
    {0xfe121129UL, 0xfd42f62dUL, 0xe26aaf0fUL, 0x6c887088UL, 0xc6cd34ebUL, 0xe1a3ddecUL, 0x45fe175cUL, 0xe70b17beUL, 0x1abd487aUL, 0xc0eb4d3cUL, 0xe09622fUL, 0xdc2151b7UL, 0x1c6dc5bfUL, 0x6a47dbf1UL, 0x3bbc3903UL, 0x86e25dcfUL, 0x3acc3274UL, 0x54dfda70UL, 0xf065197eUL, 0xc96cac3dUL, 0x174224bfUL, 0xb0ef9f2aUL, 0xa163f77bUL, 0x76ead155UL, 0x882d51UL, 0x82fb6bd5UL, 0x45a62619UL, 0xaf63d8f4UL, 0x29573e30UL, 0x618f0034UL, 0x7eb24d54UL, 0xed174da9UL, 0x6407f13fUL, 0xe33e39e4UL, 0x4a73058aUL, 0x8ce56bc7UL, 0x509e4f2fUL, 0xd7d2abcaUL, 0xe2ad3dc5UL, 0xdebf1ac2UL, 0xbf13c225UL, 0xce6484d6UL, 0x5f8b2f08UL, 0xd53e95edUL, 0xbcdd6f9UL, 0xeefe8757UL, 0xaa750af8UL, 0xb977fa24UL},
    {0x7cac1501UL, 0x447a35f4UL, 0xc0ee5b76UL, 0x8494f57UL, 0x42b8a396UL, 0x58a0b190UL, 0xdeb308dUL, 0xcc701d35UL, 0xa2d08896UL, 0xc7e43116UL, 0x37e66915UL, 0x627d2077UL, 0xec32a0baUL, 0x1e5f893cUL, 0xd42f5975UL, 0x240a5961UL, 0xb725031aUL, 0x4696161aUL, 0x535c2dcdUL, 0x4d8f316aUL, 0x359edd01UL, 0x8687edbdUL, 0x4536f453UL, 0xafd12750UL, 0x597505c3UL, 0xeb1c328fUL, 0x1ef08080UL, 0x2633c3a0UL, 0x18673148UL, 0xadcb6945UL, 0x7690fa65UL, 0x25bf8225UL, 0x6e24541dUL, 0x12efc6f8UL, 0x73177d37UL, 0xa8c635b0UL, 0x6cfedebeUL, 0xf9ed638fUL, 0x6d1bda40UL, 0xcb867e58UL, 0x3820129cUL, 0xc6a9e1c8UL, 0x1f520b7dUL, 0x3966b8d3UL, 0x1f76d0dfUL, 0x717de19dUL, 0x1eefeeedUL, 0x6ec0ee8UL},
    {0x4c410b78UL, 0xd3cc19bdUL, 0xc9d5dd12UL, 0x35d8e5f5UL, 0x6f0266daUL, 0xa1ee0db9UL, 0x97dea47fUL, 0x2e634028UL, 0x4d6dba2fUL, 0x5d270907UL, 0x59698b06UL, 0x5e79d72eUL, 0xd059c32dUL, 0x964de042UL, 0x40bba37bUL, 0x705e1decUL, 0x3bc7a035UL, 0xea45b485UL, 0xb50f9b43UL, 0xf84bf881UL, 0x71ef6469UL, 0xb08bea43UL, 0x486d3c1UL, 0xf5973d80UL, 0x9a786342UL, 0xd31deec8UL, 0xfffdfa1fUL, 0x5d771191UL, 0xadd0d144UL, 0x1888353cUL, 0x2a71cff7UL, 0x8d327e21UL, 0xf748d4fUL, 0xa28f1925UL, 0xec29f329UL, 0x2b1b0142UL, 0xe5f93291UL, 0x3470165cUL, 0xb1f32d5eUL, 0x385d7cf4UL, 0xecd60d0bUL, 0x1f96ab6cUL, 0x61595df9UL, 0xbf669f42UL, 0x57abc461UL, 0x551a5c8dUL, 0xd52335f7UL, 0xd5e1233cUL},
};

static unsigned char f0(unsigned short a0, unsigned long a1, unsigned long a2);
static unsigned short f1(unsigned short a0, long a1, signed char a2);
static long f2(unsigned char a0, short a1, unsigned short a2);
static long f3(signed char a0, short a1, long a2);
static unsigned long f4(unsigned char a0, short a1, unsigned char a2);
static unsigned short f5(signed char a0, long a1, unsigned long a2);
static unsigned long f6(signed char a0, signed char a1, unsigned short a2);
static unsigned short f7(unsigned long a0, short a1, unsigned long a2);

static unsigned char f0(unsigned short a0, unsigned long a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)0x12345UL;
    unsigned short v1 = 0256;
    short v2 = (short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (v0) {
        t_u32[0 & 3] = 00;
    } else {
    }
    return 01;
}

static unsigned short f1(unsigned short a0, long a1, signed char a2)
{
    unsigned long v0 = 07;
    short v1 = (short)2;
    signed char v2 = (signed char)0xffffU;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
    }
    for (i1 = 0; i1 < 2; i1++) {
        for (i2 = 0; i2 < 1; i2++) {
        }
    }
    if (0) {
        if (00 | (unsigned char)(v2)) {
        } else {
        }
    } else {
        v0 ^= (unsigned long)(f0(0, (((*p_u8)) ? (3) : (127)), ((unsigned char)(a0) * (unsigned char)(a2))));
    }
    return 00;
}

static long f2(unsigned char a0, short a1, unsigned short a2)
{
    unsigned long v0 = 02;
    short v1 = (short)32767;
    short v2 = (short)0xffffU;
    unsigned char i1, i2, i3, i4;
    g_u8[3] = (unsigned char)(((unsigned short)(00 ^ (unsigned short)(g_s8[3])) + (unsigned short)((t_u32[((short)(a0) > (unsigned long)(a2)) & 3]))));
    return (long)1;
}

static long f3(signed char a0, short a1, long a2)
{
    short v0 = (short)0x8000U;
    unsigned char v1 = 04660;
    unsigned char i1, i2, i3, i4;
    t_s8[0 & 3] = (signed char)((f2(g_s8[3], g_s16[3], 0)) & 7);
    for (i1 = 0; i1 < 5; i1++) {
        for (i2 = 0; i2 < 2; i2++) {
            g_s8[2] = 00;
        }
    }
    if (0) {
        if (0 & 31) {
        } else {
        }
    } else {
    }
    (*p_u16) = (unsigned short)0;
    return (long)0;
}

static unsigned long f4(unsigned char a0, short a1, unsigned char a2)
{
    unsigned short v0 = 03;
    unsigned short v1 = 0127;
    unsigned long v2 = (unsigned long)0x7fffffffUL;
    long v3 = (long)0x10000UL;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned short f5(signed char a0, long a1, unsigned long a2)
{
    unsigned char v0 = 1128;
    unsigned short v1 = (unsigned short)0x80000000UL;
    unsigned short v2 = 04660;
    short v3 = (short)0xffffU;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned long f6(signed char a0, signed char a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)0x8000U;
    unsigned short v1 = 00;
    unsigned char i1, i2, i3, i4;
    if (0 & 15) {
    } else {
    }
    if (0) {
        for (i2 = 0; i2 < 2; i2++) {
        }
    } else {
        p_u16 = &t_u16[(0) & 3];
    }
    return 00;
}

static unsigned short f7(unsigned long a0, short a1, unsigned long a2)
{
    unsigned char v0 = 00;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        if (1) {
            g_u16[1] = (unsigned short)((unsigned short)(f2(0x10000UL, a1, 0)) * (unsigned short)((unsigned char)(((unsigned char)(a2) + (unsigned char)(3))) & (unsigned char)(g_u8[3])));
            g_s16[2] = (short)(g_s32[0], a2, f3(t_s16[0 & 3], t_u16[0 & 3], v0));
        } else {
        }
    }
    for (i1 = 0; i1 < 2; i1++) {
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (unsigned long)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (long)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (short)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (short)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (short)fz_in[j][13], (unsigned char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (long)fz_in[j][16], (unsigned long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (signed char)fz_in[j][19], (unsigned short)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned long)fz_in[j][21], (short)fz_in[j][22], (unsigned long)fz_in[j][23]);
        fz_emp[j * 8 + 7] = fz_empreinte();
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
