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
    {0x8000b61dUL, 0x1548cUL, 0xb7c0UL, 0x52a9UL, 0x1a6ffUL, 0xf717UL, 0x10297UL, 0xe0d5UL, 0x73b5UL, 0x2b22UL, 0xc6aaUL, 0xdead240dUL, 0x1edefUL, 0xc092UL, 0x4187UL, 0x1d0eUL, 0xadf3UL, 0xbdc6UL, 0xffff1341UL, 0xc7a2UL, 0x8162UL, 0xa7b7UL, 0x8ba5UL, 0xffff3945UL},
    {0xba94UL, 0x4ab3UL, 0x6f9UL, 0xb6a7UL, 0x92eeUL, 0x3a8aUL, 0x8599UL, 0xbb24UL, 0xffff98f8UL, 0x1565fUL, 0x358eUL, 0x1f12UL, 0xbf37UL, 0xe166UL, 0xd962UL, 0x19ba7UL, 0x8156UL, 0xa66UL, 0xf9aUL, 0xa429UL, 0x7fff9183UL, 0x92a9UL, 0x5487UL, 0xffffe868UL},
    {0x58a8UL, 0xadf1UL, 0xad3fUL, 0x7fffdfe5UL, 0x126a4UL, 0xaca4UL, 0xdeada15fUL, 0x825dUL, 0x100eaUL, 0x174aUL, 0xffffaddeUL, 0x89c5UL, 0xb1b6UL, 0x15ca8UL, 0x4149UL, 0x295dUL, 0x1013dUL, 0xa050UL, 0xffff2869UL, 0x8000a142UL, 0xa4a8UL, 0x6d47UL, 0xdead723bUL, 0x7fff09f3UL},
    {0x8000ca63UL, 0x1566UL, 0x43e9UL, 0xfe86UL, 0x800099f7UL, 0x1aef2UL, 0xba8bUL, 0xff1dUL, 0xc8feUL, 0x118b9UL, 0x3033UL, 0x7fff4cd7UL, 0xffff95e1UL, 0xdead8648UL, 0x398dUL, 0x1f734UL, 0xa0c1UL, 0x41b8UL, 0x54ddUL, 0x70a8UL, 0xffffa4ffUL, 0x725UL, 0x5d3fUL, 0x1dfecUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xb3928aadUL, 0x446afd72UL, 0xdcd05224UL, 0xf676396fUL, 0x89e09e5cUL, 0xbcea410UL, 0xfa2f37a3UL, 0x89393dceUL, 0x8e1e480UL, 0x59a1179bUL, 0x3e738444UL, 0x1ead0768UL, 0xc8cbcUL, 0x53f3b67bUL, 0xdff61a3cUL, 0x266de277UL, 0x1178fdc3UL, 0x1784b5d1UL, 0x97283633UL, 0x2acac6f0UL, 0xacc22ab0UL, 0x755e33bbUL, 0xeb8965b1UL, 0x73c3d46fUL, 0xb1065743UL, 0x2037b62cUL, 0xd7d25cb0UL, 0x1b844f1aUL, 0xd63358f0UL, 0x783d8e0fUL, 0x867ac4c1UL, 0xe46e0e95UL, 0x9f084d26UL, 0x44513879UL, 0x70178d08UL, 0xbcfb8439UL, 0x3728f7c1UL, 0xafbe323eUL, 0x804f290bUL, 0x88b29b7fUL, 0xa9b26e18UL, 0x483a20dfUL, 0x71df6a1eUL, 0xb02577bdUL, 0x5b339165UL, 0x6d003b1cUL, 0x8f6ed900UL, 0xa9612b84UL},
    {0x3c7c12ffUL, 0xf82f5813UL, 0xb29676adUL, 0x5a3e610fUL, 0xb56b17dcUL, 0xb8316326UL, 0x2f154a4eUL, 0xee693112UL, 0xb40a49e8UL, 0x327e2944UL, 0xb728d23fUL, 0xf0d5f1a8UL, 0xd5be9126UL, 0x50e54a63UL, 0x29eefca3UL, 0x5ff3634eUL, 0x74fd6381UL, 0x5cdf7b3cUL, 0x1029f6c6UL, 0xa2a8743eUL, 0xec3786ebUL, 0x473adcd3UL, 0x8f316595UL, 0x228ff2dbUL, 0xee1c11a5UL, 0x471391c2UL, 0xb6591bffUL, 0xe73d8cb3UL, 0xbae54bc6UL, 0x7ff493fcUL, 0x492f4984UL, 0xa9c9a195UL, 0x41f9f9f9UL, 0x76154511UL, 0x5865ab4eUL, 0x7de57813UL, 0xe94a7d1aUL, 0x33171b3bUL, 0xe027d123UL, 0x9cb1de33UL, 0xfbcd5190UL, 0x8093019cUL, 0xa4ba565bUL, 0x3111bca8UL, 0xeb8c677aUL, 0xd04e2192UL, 0x392149ddUL, 0xece6e2cfUL},
    {0xa099be50UL, 0x910279ceUL, 0xc667fdc1UL, 0x12322d12UL, 0x9aabbf6eUL, 0xc1d62bedUL, 0x22ebdaa4UL, 0xc1b6664dUL, 0xcf4e22c9UL, 0x18d34e24UL, 0xa05c5e2dUL, 0x5fa60fd3UL, 0x7baeb9fbUL, 0xf35467ecUL, 0x35447863UL, 0x2de53cafUL, 0xfda4e92fUL, 0x35afb680UL, 0x6583d6efUL, 0x9f09a0c6UL, 0x17bf26f1UL, 0x6afdc28dUL, 0x20befd43UL, 0xd7060549UL, 0xea66ef96UL, 0xc356317bUL, 0x629774dUL, 0x3f41cd51UL, 0x80df1273UL, 0x5f24f919UL, 0x8c38c324UL, 0x8b110a02UL, 0x7ac22b81UL, 0xb9587a30UL, 0xab9450c8UL, 0xf4ac6cf5UL, 0xfea495bUL, 0x1fbd3215UL, 0x8fc2d7b4UL, 0xbf87e451UL, 0xa9b65e7dUL, 0xe41bdd12UL, 0x3b85e767UL, 0xbbae037fUL, 0xe83cad3eUL, 0xc12c78b8UL, 0xcbf03011UL, 0x7e32ce85UL},
    {0x79f1f35dUL, 0x9bd958f4UL, 0xc019c6e4UL, 0xfee32fc2UL, 0x6c716ca7UL, 0xa6e47c60UL, 0x436f3fdUL, 0x5a7a247aUL, 0xf610ffc6UL, 0x4861de9UL, 0xf57efca9UL, 0xc0de1ae4UL, 0x41dc4a74UL, 0xc2ceb89aUL, 0x173801d6UL, 0x86a2e117UL, 0xc1ba13d5UL, 0x8ebbfac7UL, 0xac40cf5UL, 0x6adfe22eUL, 0x5ac23093UL, 0x93356131UL, 0x1e66341dUL, 0x1de1e4e2UL, 0x26afe829UL, 0x7242e35UL, 0xd8d86f81UL, 0xd41f682eUL, 0x4cbab6b9UL, 0x270e248fUL, 0x2ef993a7UL, 0x8298217dUL, 0x522fa71fUL, 0x35471a1fUL, 0x73f191f7UL, 0x971570e6UL, 0x7e633612UL, 0x16c74f41UL, 0x38f0013bUL, 0x74aa4f24UL, 0x1d5eabaaUL, 0x3b237d2fUL, 0xb6d95d16UL, 0xcebd30f5UL, 0x2b9d4001UL, 0xafcc5d0dUL, 0xaffca439UL, 0xd0e5b857UL},
};

static signed char f7(unsigned long a0, long a1, short a2);

static signed char f7(unsigned long a0, long a1, short a2)
{
    unsigned long v0 = (unsigned long)0x80000000UL;
    short v1 = (short)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    if (01 + 00) {
        t_s32[(1) & 3] = (long)((unsigned char)((long)(0x7fffffffUL)) << (((long)(t_s8[0 & 3]) == (unsigned short)(t_s8[0 & 3])) & 7));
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
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned long)fz_in[j][21], (long)fz_in[j][22], (short)fz_in[j][23]);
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
