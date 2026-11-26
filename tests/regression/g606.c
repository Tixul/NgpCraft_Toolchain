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
    {0x6827UL, 0x8000bf60UL, 0x1ab18UL, 0x2427UL, 0x8ecfUL, 0x9348UL, 0x10b6fUL, 0x5088UL, 0x7fff5bccUL, 0x5655UL, 0x253dUL, 0x84cbUL, 0xffff21f4UL, 0x10d7UL, 0x92f5UL, 0x732UL, 0x3ea8UL, 0xdeadccdeUL, 0x9d8fUL, 0x8debUL, 0xa7b6UL, 0x90cbUL, 0xffff6f0cUL, 0x64baUL},
    {0x8643UL, 0xdc66UL, 0x7878UL, 0x1480UL, 0x7fffb9f9UL, 0xdead2a5aUL, 0xd653UL, 0x80007679UL, 0xffff6402UL, 0x1d2a5UL, 0x2e01UL, 0x7fff9262UL, 0x832eUL, 0xa633UL, 0x80009a56UL, 0x2a4bUL, 0x7fffc34eUL, 0xa9b9UL, 0x39f9UL, 0x99b6UL, 0xcacdUL, 0xf2c6UL, 0x1b99UL, 0xf0b6UL},
    {0xffffa530UL, 0xdeadd0e5UL, 0x57a2UL, 0xbb7UL, 0x685aUL, 0x1df46UL, 0x9e80UL, 0xdefcUL, 0x4336UL, 0x1e823UL, 0x8277UL, 0xc39aUL, 0xb620UL, 0xffff37a6UL, 0xfb42UL, 0x334dUL, 0xa963UL, 0x65f2UL, 0x2c58UL, 0x645bUL, 0xa03eUL, 0xbef1UL, 0xb450UL, 0x2aa8UL},
    {0x1a0fUL, 0x8be0UL, 0xa26fUL, 0xf7cUL, 0xf462UL, 0x2e30UL, 0xc95UL, 0x6bedUL, 0x80004b31UL, 0x86caUL, 0x382fUL, 0x7fff4580UL, 0xaae7UL, 0x1a4f4UL, 0x8738UL, 0xdeada947UL, 0xabe5UL, 0x80000a4aUL, 0x66a0UL, 0xdc79UL, 0x1c162UL, 0xa059UL, 0x1253UL, 0x1143aUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x1ac08ee6UL, 0xaf65a022UL, 0xba17836fUL, 0x6b27ceebUL, 0xbfeebb6fUL, 0x3ad63d6bUL, 0x1588f749UL, 0x82b2d5efUL, 0xaaf3c10UL, 0xa656227cUL, 0x37e7755bUL, 0x15a3c70bUL, 0x9fc47d4aUL, 0x4a49177fUL, 0x5a53e290UL, 0x97a6604fUL, 0x52fba4fdUL, 0x1122ed19UL, 0x5e618670UL, 0xd1447ce7UL, 0x7a4b15c6UL, 0x9637e268UL, 0x3a5fb47eUL, 0x7dc0a3c3UL, 0x6e14e4UL, 0x5b36edbeUL, 0x486ea083UL, 0x23d7c3e0UL, 0x8a5d9d1cUL, 0x4243b300UL, 0x655a908bUL, 0xbf7703f5UL, 0x8f9a8a61UL, 0x5019dc08UL, 0xa5330578UL, 0x135972feUL, 0xab2a19a2UL, 0x1452a6f7UL, 0xce62e913UL, 0xf99880b3UL, 0xaef07bbdUL, 0xd4f10da0UL, 0x1a5c06f3UL, 0xe5e3ff45UL, 0xd3da3e28UL, 0xe440215UL, 0x5ac93dcUL, 0xd2792c8bUL},
    {0x347ba44eUL, 0xe338c3f9UL, 0x3085e075UL, 0x9806a3bdUL, 0x1154d06dUL, 0xb3de615cUL, 0x21bc3bb3UL, 0xe64b0980UL, 0xd50930cUL, 0x50fc1396UL, 0x4c0e52ebUL, 0x80449065UL, 0xd4a5e01dUL, 0x1031d877UL, 0xf0af1fd5UL, 0x7a630142UL, 0x4b4122e8UL, 0x36439f50UL, 0x5b57690bUL, 0x6bf3ca0cUL, 0x3a02a8f5UL, 0x3bb8e470UL, 0xfdbaa48UL, 0x7bc0ea9aUL, 0x3723313aUL, 0x8b387913UL, 0xdd673996UL, 0x2f1eb3e7UL, 0x10c09f15UL, 0x51c063cdUL, 0x45b2c114UL, 0x71e1d514UL, 0x21771bc4UL, 0x671e0fa2UL, 0x70999f97UL, 0xf09e80a9UL, 0x212a6d75UL, 0x275ddf5bUL, 0xb806647UL, 0x80d076d0UL, 0x44098cbeUL, 0x9f13ae10UL, 0x6e1041d4UL, 0x7148101fUL, 0x147264e1UL, 0xa1b75634UL, 0x7712275dUL, 0x5ef5e512UL},
    {0xcbb8584aUL, 0xd42f13e1UL, 0x17e19899UL, 0x33975936UL, 0xf5b84610UL, 0x94ac3d6dUL, 0xb9c11479UL, 0x8499b6d4UL, 0xbf5bd1b9UL, 0x98017b30UL, 0x600126d9UL, 0x3e8af22fUL, 0x65e9e9e6UL, 0xa49abae4UL, 0xdc887f12UL, 0x883ac345UL, 0x3aa5d306UL, 0xa9909e1cUL, 0xac1ad7f9UL, 0x5ed2a9deUL, 0xf5435f8UL, 0x8c0c7169UL, 0x84ef723dUL, 0x7ed31187UL, 0xb982b2d4UL, 0xa44a2a3bUL, 0x857327e7UL, 0xa0bda248UL, 0xf0f58655UL, 0xc16560d0UL, 0xec10e4b6UL, 0xf69039cdUL, 0x42bbfc99UL, 0x26072ae2UL, 0x958764feUL, 0xbaada674UL, 0x2d65b1dfUL, 0x5959a9c1UL, 0x17242947UL, 0x9f6a4aa8UL, 0x28d98e66UL, 0x88d7526UL, 0xd78e8952UL, 0xa630db0eUL, 0x2a9fd7f0UL, 0xa345c140UL, 0x5461c737UL, 0x265c1b80UL},
    {0xc49baf0bUL, 0x452c1e69UL, 0x128d66f0UL, 0x67d34e55UL, 0x9bb5af63UL, 0xb96f04edUL, 0xd3f25168UL, 0x42ccc157UL, 0x4bb32c00UL, 0x7e29eb50UL, 0xd7f8d5d4UL, 0x22217baaUL, 0x43ae00d7UL, 0x34a09d55UL, 0x4e42980eUL, 0x9b9fe67fUL, 0x38b9a8d1UL, 0x5911d9a8UL, 0xc2a5ca69UL, 0x17bb6cbfUL, 0x340c67e5UL, 0xf9197928UL, 0x64554968UL, 0x24f75e04UL, 0x66387040UL, 0x55b44e58UL, 0x1224ffaaUL, 0xbc70d6aeUL, 0x60d50fdeUL, 0xecbd6d95UL, 0x89806108UL, 0x6868cf88UL, 0xe0930328UL, 0x6ad360cbUL, 0x67237b4bUL, 0xbced8a43UL, 0x680c8a62UL, 0x96059345UL, 0xdd3ce0e1UL, 0x770f9932UL, 0xd461fea4UL, 0xbcd7555dUL, 0x9b3939c6UL, 0x6406ef17UL, 0x5f05dc64UL, 0x2d96be1dUL, 0x2268f16eUL, 0x4180f21fUL},
};

static short f3(unsigned char a0, unsigned short a1, short a2);

static short f3(unsigned char a0, unsigned short a1, short a2)
{
    unsigned char v3 = (unsigned char)0x8000U;
    unsigned char i1, i2, i3, i4;
    t_s32[0 & 3] = (long)((unsigned long)t_s32[0 & 3] - (unsigned long)(g_u32[3]));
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
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned char)fz_in[j][9], (unsigned short)fz_in[j][10], (short)fz_in[j][11]);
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
