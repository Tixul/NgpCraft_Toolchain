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
    {0x9c03UL, 0x419eUL, 0xa3bfUL, 0x2956UL, 0x3bafUL, 0xdead8ffaUL, 0xaa78UL, 0xb0aaUL, 0x14af9UL, 0x774eUL, 0x194d7UL, 0x1d2a2UL, 0x5c66UL, 0xc62aUL, 0x1137UL, 0x9707UL, 0xffffcaceUL, 0x8f7bUL, 0xc31dUL, 0xed0bUL, 0x3f5eUL, 0x7430UL, 0x95d8UL, 0xf5f4UL},
    {0xdbbfUL, 0xd833UL, 0xa3caUL, 0x88caUL, 0x7fff3c63UL, 0x664fUL, 0xb0a5UL, 0x7a46UL, 0xfcadUL, 0x12f0UL, 0xd7dcUL, 0x308aUL, 0x12888UL, 0x80f7UL, 0xdeadb92bUL, 0x5e2dUL, 0xffff1ed2UL, 0xd33bUL, 0x23c3UL, 0x7980UL, 0xffff76e3UL, 0xb8bfUL, 0xc108UL, 0x62a9UL},
    {0x6f15UL, 0x8a1aUL, 0xdeadfdb5UL, 0xc2eeUL, 0x80001ad1UL, 0x4d11UL, 0x472eUL, 0xf9afUL, 0x92b2UL, 0x8ae5UL, 0x3052UL, 0xffc8UL, 0x3eefUL, 0xabe8UL, 0x5acbUL, 0xdeadad51UL, 0xd2f6UL, 0x8c2aUL, 0x12751UL, 0x1237UL, 0xe60bUL, 0x1a852UL, 0x1d197UL, 0xb5f0UL},
    {0xad93UL, 0x14108UL, 0x4ea7UL, 0x415bUL, 0xfaf5UL, 0xffff6ca5UL, 0x159aUL, 0x62d5UL, 0x64e0UL, 0x7fff2725UL, 0x37c7UL, 0xc161UL, 0x14279UL, 0x90e4UL, 0xaa5eUL, 0x80007e2eUL, 0xdead7c01UL, 0x7f8aUL, 0xdb9bUL, 0x9676UL, 0xbd03UL, 0xca7UL, 0x906UL, 0xb067UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x94142843UL, 0x1d93a93aUL, 0xd0fe2cafUL, 0xdd5e81d0UL, 0xbdd5e54cUL, 0x336d07caUL, 0x6659ce3aUL, 0x9e70abb8UL, 0x4b15b55aUL, 0xc3b60ceUL, 0x1b0bb169UL, 0xddab8875UL, 0x71751a6aUL, 0xc02d8587UL, 0xa8ebd6c8UL, 0x50b11d5aUL, 0x6f60d714UL, 0x55fcf335UL, 0x1de91828UL, 0x67c19155UL, 0xbd92ee53UL, 0xf1dccba9UL, 0xb681abb1UL, 0x1818f393UL, 0x80a1c6b8UL, 0x4f0d1ec5UL, 0x82008992UL, 0xfa90c7e8UL, 0xfdd5cdacUL, 0xd537354eUL, 0x6c83291aUL, 0xb391122eUL, 0x16d23ed5UL, 0xe21ba19UL, 0x3222d74UL, 0xf9e3f4e0UL, 0x2818933aUL, 0x8ac181ecUL, 0x421d77e1UL, 0x4dcc1f5fUL, 0x6bca6cbcUL, 0xd89c5cf9UL, 0xdfdaa63dUL, 0x3dfcdeeaUL, 0x70c00accUL, 0xb864f278UL, 0x45b77d89UL, 0x3bc17aa0UL},
    {0xffe2f9e8UL, 0x7d128f69UL, 0xb508ff61UL, 0xd28e44dfUL, 0xaaa23ffUL, 0xecbf9228UL, 0xe13ee800UL, 0x5d7d3696UL, 0x60ee358fUL, 0xef2dd295UL, 0x8bd32400UL, 0xdb525092UL, 0xb2e4f3c2UL, 0xe7b64069UL, 0x539870e3UL, 0xa7a7507cUL, 0xb54e72aeUL, 0x2364aa9bUL, 0xed96ee86UL, 0xd5a38591UL, 0x3801b76aUL, 0xbfdf7e4fUL, 0xe58a630aUL, 0x87f9beaeUL, 0x27097742UL, 0x582b3706UL, 0xf744a554UL, 0x26bbd9c4UL, 0xc15d1eecUL, 0xdd6c6a96UL, 0x18776f44UL, 0xd8d2de13UL, 0x9e22bb56UL, 0xe1e9465cUL, 0x85da080aUL, 0x70314d5fUL, 0x92d14675UL, 0xc558dfc5UL, 0x8cac704bUL, 0x701a8e92UL, 0x33d5c946UL, 0x67a0d857UL, 0x82c072f9UL, 0x4443f78dUL, 0xe0883321UL, 0xc55cea9aUL, 0x7a536277UL, 0x48fa2244UL},
    {0x9b99d000UL, 0x8bc5f4caUL, 0x1b298f3bUL, 0x2c795596UL, 0xc3e6ab98UL, 0xaf864c59UL, 0xe541c077UL, 0x75cf84c7UL, 0xac25af12UL, 0x5bef5ae1UL, 0xb0cadabfUL, 0xcf3c5642UL, 0x512eaccaUL, 0xf7c76729UL, 0x4cd444faUL, 0x21f051d1UL, 0x5a8cbd56UL, 0xb3662833UL, 0xd1a444d7UL, 0xefa95331UL, 0x49f5997bUL, 0xce853d2UL, 0xeff90238UL, 0x20f68c2UL, 0xd5794e18UL, 0xec03187eUL, 0xb87795e8UL, 0x39fd7cdUL, 0xe844911fUL, 0xcab2ddUL, 0x7241726bUL, 0x8b1b80a1UL, 0x623a0ffUL, 0xb7c5f6faUL, 0xe1487decUL, 0x43ac28c1UL, 0x17ad9b70UL, 0x4ea87627UL, 0x80ea7e0fUL, 0x8f530f3cUL, 0xddda65c1UL, 0xd3dc60b9UL, 0x4c4cb96aUL, 0x5edf019eUL, 0x23201ccUL, 0x3b6773d1UL, 0x4040600aUL, 0xfb6a7eb2UL},
    {0x759d2820UL, 0xa9e70abeUL, 0x52e68b2bUL, 0xc8e94dceUL, 0xc87e420cUL, 0xd9e004a5UL, 0x821c3646UL, 0xbede3d2UL, 0xd1b9929fUL, 0xe2803094UL, 0xae2a953eUL, 0x228ad160UL, 0xe9045574UL, 0x84eed916UL, 0x5f22953UL, 0xb8f3c600UL, 0x1388aef9UL, 0x8fa64930UL, 0xabe97454UL, 0xe5cd2d90UL, 0xdef318e5UL, 0x382dee2eUL, 0x5596ded7UL, 0xabfd10dcUL, 0xb19d4613UL, 0x578b217aUL, 0x5f0fe67UL, 0x69030158UL, 0x2b623c49UL, 0xa5b5d2c9UL, 0xd619658aUL, 0xa959af08UL, 0x9842614eUL, 0x5187f739UL, 0x1c38223cUL, 0x1f994b6eUL, 0xad340e30UL, 0x820c9239UL, 0x4041377UL, 0xcd494326UL, 0xea16f73bUL, 0x15e185a5UL, 0xec2b7cc4UL, 0x453f0a90UL, 0x35c85432UL, 0x99e57c52UL, 0x2f3ee51UL, 0x911768d0UL},
};

static unsigned short f0(long a0, signed char a1, short a2);
static long f1(long a0, unsigned short a1, long a2);

static unsigned short f0(long a0, signed char a1, short a2)
{
    signed char v0 = (signed char)0xffffffffUL;
    long v2 = 04660;
    short v3 = 0255;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        t_s32[(t_s16[0 & 3]) & 3] = (long)(t_s16[((long)(a0) >> ((v3) & 31)) & 3]);
        if (((signed char)(v0) >= (unsigned long)0) & 7) {
            v3 = (short)(((short)((unsigned long)(0) ^ (unsigned long)(v0)) >> 0) ? (t_s8[1 & 3]) : (127));
        } else {
            g_s32[0] = (long)((v2) & 7);
        }
    }
    return (unsigned short)(0);
}

static long f1(long a0, unsigned short a1, long a2)
{
    signed char v2 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    g_u32[2] -= (unsigned long)(f0(t_u32[0 & 3], a1, g_s8[3]));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (signed char)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((long)fz_in[j][3], (unsigned short)fz_in[j][4], (long)fz_in[j][5]);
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
