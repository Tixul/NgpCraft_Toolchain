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
    {0xbc80UL, 0xd8c4UL, 0x7768UL, 0xb420UL, 0xb643UL, 0x20b9UL, 0x32f4UL, 0x54b2UL, 0x18c0aUL, 0x70feUL, 0x706aUL, 0x9952UL, 0x1c51fUL, 0xd7a0UL, 0x531dUL, 0x5c06UL, 0xc4dbUL, 0x1a3e6UL, 0x18a2cUL, 0x15e33UL, 0x7fff00d2UL, 0x9535UL, 0x6865UL, 0x1c367UL},
    {0x11afUL, 0x7153UL, 0xb72dUL, 0xeaedUL, 0xdead418cUL, 0xbafdUL, 0x9826UL, 0x11f4fUL, 0xf2fcUL, 0x2028UL, 0x9207UL, 0xc40cUL, 0xf15cUL, 0x20d0UL, 0xa262UL, 0x7fff6c4dUL, 0xffff4eb9UL, 0xffff2689UL, 0x5e02UL, 0xdead3d9eUL, 0x2256UL, 0x1cc4fUL, 0x9be2UL, 0xb6b4UL},
    {0xffffe320UL, 0xc063UL, 0xd46aUL, 0x55b3UL, 0x4ab4UL, 0xdead1125UL, 0xf7d5UL, 0xffffca06UL, 0xdead648eUL, 0xf6ffUL, 0xdeadddbeUL, 0x1410bUL, 0x44deUL, 0x4fe3UL, 0x69efUL, 0x7122UL, 0x2633UL, 0xffff6dc9UL, 0x14903UL, 0xd8f8UL, 0xd0d3UL, 0xeab1UL, 0xffff7972UL, 0xffff6ad3UL},
    {0x4d38UL, 0x17ddUL, 0x8000aa80UL, 0x7fffb921UL, 0xe0e8UL, 0x5d99UL, 0xc838UL, 0x143f4UL, 0xc423UL, 0xffffbce7UL, 0x8000fa1fUL, 0x61ddUL, 0x203aUL, 0x7852UL, 0x1baa7UL, 0xdeada390UL, 0x19c1bUL, 0xdead12fdUL, 0x1588dUL, 0xa733UL, 0x7b55UL, 0xffff0b0aUL, 0x9057UL, 0x319fUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xd8d6940UL, 0x7dfaa83bUL, 0xc1f343cUL, 0x3435ab20UL, 0xe4c25321UL, 0x30e9de18UL, 0x599f829cUL, 0x3222738aUL, 0x6a29b016UL, 0x89ed48beUL, 0x34620228UL, 0x6d595b2eUL, 0xa80ad91eUL, 0xef80f357UL, 0x1e368c03UL, 0x6fd28319UL, 0x12a0d78fUL, 0xcfc6602cUL, 0x2d6af178UL, 0x61e4ddbeUL, 0x7c44daacUL, 0xb1b74cd5UL, 0xfd3fe3a9UL, 0xb05f9637UL, 0x2bb42375UL, 0xef2c8b65UL, 0x6511ef3cUL, 0x56083f31UL, 0x7f510a3UL, 0xd178da50UL, 0x140fd93UL, 0xd6ac194bUL, 0xf4344c4fUL, 0x91a123e2UL, 0x56f10ebeUL, 0x6b6a3571UL, 0xbdc68c09UL, 0x4807124dUL, 0x452cbfddUL, 0xe150f5aUL, 0xf9b26574UL, 0x4f5dbe3UL, 0x87a05a81UL, 0x1f56c695UL, 0x68196d2bUL, 0xd96034e2UL, 0x6d1afc7UL, 0xb9dc8b0aUL},
    {0x707b2873UL, 0x67586d6cUL, 0x3c5a817fUL, 0x7f96b3f4UL, 0x6c065d89UL, 0x776ecc1dUL, 0xee19d68fUL, 0x5d6eef0fUL, 0x12e05329UL, 0x87d4afffUL, 0x7cdce55eUL, 0x705a75b0UL, 0xf8e1426UL, 0xc16c3394UL, 0xaa12ab48UL, 0x49495f4UL, 0x4c994c36UL, 0xfae952e0UL, 0x17e6b769UL, 0x8f8a700eUL, 0x779de9efUL, 0xad53f355UL, 0xaefcf5f9UL, 0xb04d15b1UL, 0x54b5c78UL, 0x7fd05d53UL, 0xedcd2440UL, 0x5390b828UL, 0x1c9aa6bcUL, 0x757a575fUL, 0xe83adb16UL, 0xb2bfce58UL, 0x5276ec6dUL, 0xec5a3deeUL, 0x9c44ff62UL, 0x77893f41UL, 0xe1cffc5fUL, 0xbccdc4ceUL, 0x5abae10UL, 0xd0d83a76UL, 0xab75e61fUL, 0x49934d8eUL, 0xc8327408UL, 0xb75b5552UL, 0x88b9d17bUL, 0xa6a068a7UL, 0x54b229b0UL, 0x18c76e02UL},
    {0x2470e2d3UL, 0xf804d771UL, 0xed2c6039UL, 0x480bbaaUL, 0x9f0f5377UL, 0x9f316d95UL, 0xb7b00afcUL, 0xa92de5fcUL, 0x38bf36d2UL, 0x547173fUL, 0x66ca3264UL, 0x16f1c4dcUL, 0x8a6c886UL, 0x9598a075UL, 0x800e42eUL, 0xff15ba7aUL, 0x13b2a242UL, 0x5e36f5b4UL, 0xac376fadUL, 0x4661a1cfUL, 0xd702d3f0UL, 0x13d242cdUL, 0x602de7ceUL, 0xef35a304UL, 0x3abf7123UL, 0x5722843eUL, 0x911f6e45UL, 0xa560b487UL, 0xca5bc533UL, 0x7f2787aeUL, 0xf6d66ed3UL, 0x619d4301UL, 0x94e2905eUL, 0x8cf225eUL, 0x6e5956ecUL, 0x39623b7UL, 0xee1e8a0fUL, 0xfcc59059UL, 0x8f212494UL, 0xde10fd42UL, 0xed254d6cUL, 0x64e74577UL, 0x4cbd6dd4UL, 0xea60e7bbUL, 0x54be45b2UL, 0xad605c8cUL, 0x7e453536UL, 0x8f075ab5UL},
    {0x99ce161UL, 0x79d229abUL, 0x64ee8b44UL, 0xe8fef73fUL, 0xc8cd5bf9UL, 0xb9e01ec1UL, 0x3ea709c4UL, 0xb242763eUL, 0x147b8ca6UL, 0xc9b0eb76UL, 0xe7b5dfd4UL, 0xee71e6aaUL, 0xe7b92c82UL, 0x19224c3bUL, 0xa5107351UL, 0x7a40f969UL, 0x11fa8deUL, 0xe4b15995UL, 0x6f8d8b67UL, 0x60241843UL, 0xf2e5652dUL, 0xeb71cd28UL, 0xac7aa899UL, 0x63a65aeUL, 0xaf8185ebUL, 0xaef87e14UL, 0xa6a9b8cdUL, 0xbb054bdUL, 0xcab96434UL, 0x435a262bUL, 0x2256c325UL, 0x8a4c350eUL, 0xbd58d1e9UL, 0x91b9dbf7UL, 0xa3092387UL, 0xfc78c7dcUL, 0x86f771eUL, 0x2a9d92f9UL, 0x3311a1e3UL, 0x2442072dUL, 0xb46d2e80UL, 0x83d4019fUL, 0x6d30a279UL, 0xaea7f038UL, 0x1263e653UL, 0xf05467f9UL, 0xd57c8338UL, 0xa40b5b5fUL},
};

static unsigned char f0(unsigned long a0, unsigned long a1, unsigned short a2);
static signed char f2(unsigned long a0, short a1, unsigned char a2);
static unsigned char f3(short a0, unsigned short a1, unsigned long a2);
static signed char f4(long a0, signed char a1, unsigned long a2);
static unsigned char f5(short a0, unsigned short a1, short a2);
static unsigned char f6(unsigned long a0, unsigned char a1, unsigned char a2);

static unsigned char f0(unsigned long a0, unsigned long a1, unsigned short a2)
{
    short v0 = (short)0xffffU;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        (*p_u16) = 00;
    }
    return 00;
}

static signed char f2(unsigned long a0, short a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    if (g_u8[2]) {
        if (f0(a1, 0, a2)) {
        } else {
        }
    } else {
    }
    return 00;
}

static unsigned char f3(short a0, unsigned short a1, unsigned long a2)
{
    signed char v2 = (signed char)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if ((unsigned char)0 | 1) {
    } else {
    }
    for (i1 = 0; i1 < 4; i1++) {
    }
    return 00;
}

static signed char f4(long a0, signed char a1, unsigned long a2)
{
    long v0 = (long)0xffffffffUL;
    short v1 = (short)0x80000000UL;
    signed char v2 = (signed char)0x12345UL;
    unsigned char i1, i2, i3, i4;
    return (signed char)0;
}

static unsigned char f5(short a0, unsigned short a1, short a2)
{
    unsigned long v1 = (unsigned long)0x80000000UL;
    unsigned long v2 = (unsigned long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned char f6(unsigned long a0, unsigned char a1, unsigned char a2)
{
    short v0 = (short)0x7fffffffUL;
    unsigned short v1 = (unsigned short)0xffffU;
    short v2 = 032767;
    unsigned char i1, i2, i3, i4;
    g_u32[3] = (unsigned long)((unsigned short)(g_s32[0]) << ((*p_u32) & 15));
    p_u16 = &t_u16[(t_s16[((unsigned short)(g_s16[0]) | (unsigned short)(a0)) & 3]) & 3];
    (*p_u32) = (unsigned long)((f5(f3((short)g_u32[0], v2, 0x80000000UL), 00, f2(a2, (short)(*p_u16), (*p_u8)))) & 15);
    for (i1 = 0; i1 < 4; i1++) {
        (void)f4(0xffffffffUL, t_s8[0 & 3], (g_s8[3]));
    }
    p_u8 = &t_u8[((long)(t_u32[((unsigned long)0 >> ((t_u32[(g_u16[0]) & 3]) & 31)) & 3]) == (short)(t_u32[0 & 3])) & 3];
    return (unsigned char)((*p_u16) ? (-(unsigned long)(g_u32[2])) : ((unsigned long)((unsigned char)(g_s32[1]) | (unsigned char)(*p_u16)) >= (long)(t_s8[((unsigned long)(g_s32[3]) << ((g_s16[0]) & 31)) & 3])));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (unsigned long)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (short)fz_in[j][7], (unsigned char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (unsigned short)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((long)fz_in[j][12], (signed char)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((short)fz_in[j][15], (unsigned short)fz_in[j][16], (short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned long)fz_in[j][18], (unsigned char)fz_in[j][19], (unsigned char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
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
