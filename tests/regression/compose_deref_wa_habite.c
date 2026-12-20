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
    {0x3541UL, 0x164fUL, 0xead8UL, 0x6b56UL, 0xc0cdUL, 0x16882UL, 0x2dedUL, 0x773cUL, 0x8db5UL, 0x7e4eUL, 0x84ffUL, 0x7fff2961UL, 0x83b7UL, 0xd5c9UL, 0xf915UL, 0x85deUL, 0xc03cUL, 0x4c5cUL, 0x9d06UL, 0x80000892UL, 0x33UL, 0xffffc427UL, 0xbaecUL, 0x147d6UL},
    {0x5f7cUL, 0x9fd9UL, 0xffffcbb5UL, 0x8866UL, 0xad69UL, 0xdd14UL, 0xa219UL, 0x412cUL, 0x6c12UL, 0x583aUL, 0x7bd9UL, 0x121UL, 0xfd7fUL, 0x3b08UL, 0x9cb1UL, 0x3a76UL, 0x7181UL, 0xdead52abUL, 0x3f7eUL, 0xf398UL, 0xffffa952UL, 0x1cf8UL, 0x773UL, 0x7fff4137UL},
    {0xdeadad64UL, 0x9aabUL, 0x91f5UL, 0x7fff33f7UL, 0xf0c2UL, 0x415fUL, 0x1727UL, 0xb72dUL, 0xc8c1UL, 0x9dd9UL, 0x78abUL, 0x3fc8UL, 0x3c52UL, 0x2283UL, 0xaed0UL, 0x1e07eUL, 0x5862UL, 0x7fff6409UL, 0x287aUL, 0x1ede8UL, 0x5dc9UL, 0x77f7UL, 0xb808UL, 0x58aaUL},
    {0x7132UL, 0xdead11e6UL, 0xaca1UL, 0xb8b6UL, 0x4129UL, 0x80003bf8UL, 0x1adb4UL, 0x947fUL, 0xccc9UL, 0x6109UL, 0x2daUL, 0x44b4UL, 0x1cc74UL, 0x9c6dUL, 0x72e1UL, 0x70e1UL, 0xc750UL, 0x5907UL, 0xfbcdUL, 0x2679UL, 0x873bUL, 0x1008aUL, 0x7fff84ceUL, 0x573cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xc18897e7UL, 0xd5795d34UL, 0xec79fa5UL, 0xa72d6bdfUL, 0x26e7d25UL, 0x5c77e1afUL, 0x67e8dcf1UL, 0x84409f6fUL, 0x616bf2e5UL, 0x5f150978UL, 0x22df6b0UL, 0x82cc811fUL, 0xf33b924cUL, 0xcd7e8c97UL, 0x2b0992f0UL, 0xa966ee80UL, 0x47315d6eUL, 0xc52b3093UL, 0xa5bc8637UL, 0xa27498c9UL, 0x2834932UL, 0xabbf9e9dUL, 0x17feace9UL, 0xdff5ea01UL, 0x673358bUL, 0x2788ab52UL, 0x2b11423eUL, 0xf37f9dd0UL, 0xa5120b15UL, 0x6db5ae06UL, 0xa6f7a44dUL, 0x69085492UL, 0x8311c567UL, 0x747dcdb4UL, 0xe414b051UL, 0x4aa238c7UL, 0xfa183f7cUL, 0xee5299a5UL, 0x34ea949eUL, 0xe8cdfa96UL, 0x3a0cfaafUL, 0xf03fe115UL, 0x5b361d0eUL, 0x3e6059b3UL, 0x9ed77deeUL, 0x9e70fc12UL, 0x39940c4aUL, 0x8a3b98bUL},
    {0xac1f73c6UL, 0x1cc5c2e4UL, 0x59cf9adfUL, 0xb7e61845UL, 0xd45feeeUL, 0xa617627bUL, 0x42d7d053UL, 0x39a83334UL, 0xd5ccabbcUL, 0x62899fa4UL, 0x2b5f663bUL, 0xaccc8156UL, 0x130bf64bUL, 0x20681e48UL, 0x57c32adeUL, 0xa7c9a2b6UL, 0xdf4da5f7UL, 0xf6968df0UL, 0x57892629UL, 0x3e0e3c89UL, 0xcd92b2a6UL, 0x47151330UL, 0x85073b9bUL, 0xa7240486UL, 0x9f565b63UL, 0x653858f7UL, 0x1f033a62UL, 0x5d126a02UL, 0x79d1f6e4UL, 0x1a4c8b43UL, 0xf19b5c71UL, 0xa6adb5acUL, 0x8c35b0c4UL, 0xe207bb10UL, 0xcab4b98cUL, 0x93c13838UL, 0xc471dad9UL, 0xacf00457UL, 0xfc5d3d2UL, 0x232d206aUL, 0xadd7aa72UL, 0xca5717a0UL, 0x5b5c9eacUL, 0x5f23f54eUL, 0x28ffe01dUL, 0xc8c71583UL, 0x11b59f45UL, 0xa8cc2ed8UL},
    {0xc59c5055UL, 0xd7c0a37cUL, 0x4b8249a8UL, 0x23a04185UL, 0xce68b429UL, 0x2f9f838eUL, 0xb080bf14UL, 0xf24cd943UL, 0xebea1b4fUL, 0x32c4c300UL, 0xdc18931eUL, 0xfddaf5cfUL, 0xb7594a42UL, 0x77ad5229UL, 0x9e9713b9UL, 0x14f40892UL, 0x3108403bUL, 0x7621f14dUL, 0x7be47f65UL, 0x3aa69b74UL, 0xc46c405aUL, 0xa2812e27UL, 0xf40b2aa2UL, 0xd375198UL, 0x1470fadcUL, 0x12d28555UL, 0x60775a29UL, 0x252f6913UL, 0xe1284e15UL, 0x1f704628UL, 0x47d307d9UL, 0xd4dab142UL, 0xd898b3f1UL, 0x9c805919UL, 0xa5ecc984UL, 0xba10d934UL, 0x4bd96de1UL, 0x852a9276UL, 0x689f0114UL, 0xa141b9cdUL, 0xca3eaf93UL, 0xfb56a614UL, 0x4aa1894bUL, 0x30ede154UL, 0x227cf72cUL, 0xaf4f9b2aUL, 0x630d7598UL, 0x370287f1UL},
    {0x7717adc4UL, 0xffcf3541UL, 0xd7efbf42UL, 0x56d2badfUL, 0x9d3c047cUL, 0xdf718e1aUL, 0x705d4d86UL, 0xa2315ae2UL, 0x84196b6aUL, 0x7f35b124UL, 0x4ba047d1UL, 0xd18e9f1UL, 0xde1a003aUL, 0x6d038e27UL, 0xcf3c4bc8UL, 0xeef5dd4UL, 0x3e4835eeUL, 0x2752494fUL, 0x487ca45fUL, 0x80a955a3UL, 0x97d0cf60UL, 0x4d772cfUL, 0xf94aa7a3UL, 0x87b66149UL, 0xb06bb03dUL, 0x56d99e00UL, 0xa7d25cf6UL, 0xb6189df1UL, 0x44e16cfUL, 0xd746e50fUL, 0xe4e46fc9UL, 0x45cf81efUL, 0x6cf977d1UL, 0xe1a5aa80UL, 0x493bf5a8UL, 0xf669f74fUL, 0x4b3ab674UL, 0x61b1c838UL, 0xe6d004c6UL, 0x432ddb23UL, 0x5cb7049fUL, 0x8afc609UL, 0x285fb12eUL, 0xdd5216b4UL, 0x525e3be5UL, 0xdcf19444UL, 0x83b45721UL, 0x3ff0ea34UL},
};

static unsigned long f0(short a0, unsigned char a1, unsigned short a2);
static short f3(short a0, signed char a1, unsigned short a2);
static signed char f6(long a0, signed char a1, long a2);
static unsigned short f7(unsigned char a0, short a1, unsigned char a2);

static unsigned long f0(short a0, unsigned char a1, unsigned short a2)
{
    unsigned char v1 = (unsigned char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static short f3(short a0, signed char a1, unsigned short a2)
{
    unsigned char i1, i2, i3, i4;
    (*p_u8) ^= (unsigned char)(a1);
    return 00;
}

static signed char f6(long a0, signed char a1, long a2)
{
    unsigned char v0 = 0255;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned char)(f3(a1, (*p_u8), a2));
    return (signed char)(5);
}

static unsigned short f7(unsigned char a0, short a1, unsigned char a2)
{
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
        (*p_u8) += (unsigned char)(*p_u8);
    }
    a1 = (short)(f0(a1, g_s16[2], t_u8[0 & 3]));
    return (unsigned short)(0);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (unsigned char)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (signed char)fz_in[j][10], (unsigned short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((long)fz_in[j][18], (signed char)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (short)fz_in[j][22], (unsigned char)fz_in[j][23]);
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
