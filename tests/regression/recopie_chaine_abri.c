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
    {0x7fff9d41UL, 0xffffcd7aUL, 0x122aeUL, 0x2beaUL, 0xe816UL, 0x535aUL, 0x1738bUL, 0xb07eUL, 0x51a1UL, 0x7fff844aUL, 0x7fff2940UL, 0xdead6250UL, 0xf34UL, 0x1e05UL, 0x8000a11bUL, 0x7fff7ee5UL, 0xffff1401UL, 0xf1b1UL, 0xd1b4UL, 0x7fff6570UL, 0x3db9UL, 0x9275UL, 0x1a7UL, 0x9446UL},
    {0xbc47UL, 0x37caUL, 0x9711UL, 0xaeccUL, 0xc02dUL, 0x859fUL, 0x7265UL, 0xdead7a98UL, 0x8941UL, 0x9a3dUL, 0xdead554aUL, 0x4db2UL, 0x230aUL, 0x12be5UL, 0xe760UL, 0xc592UL, 0x3709UL, 0x9700UL, 0xffff447cUL, 0x61e9UL, 0x7fff7a15UL, 0x1dbeUL, 0x2fe8UL, 0x24e7UL},
    {0xffffd10dUL, 0x8f05UL, 0x1af53UL, 0xf5f1UL, 0x165f7UL, 0xdeadbe93UL, 0xf36fUL, 0xa44aUL, 0x4085UL, 0x800062d7UL, 0x3d81UL, 0x536fUL, 0x712bUL, 0xbcdaUL, 0xcc61UL, 0x6bc1UL, 0xc757UL, 0x3d59UL, 0x7705UL, 0x3a61UL, 0xdead56a6UL, 0x1be13UL, 0xa632UL, 0xde94UL},
    {0x19663UL, 0x5697UL, 0x99e7UL, 0xf0c3UL, 0x5e82UL, 0xdead7835UL, 0x109edUL, 0x1cc80UL, 0xafc5UL, 0xdead2d76UL, 0xa46cUL, 0xffff7688UL, 0xffffeec4UL, 0x1740fUL, 0xdeadc5b7UL, 0x3bfaUL, 0x1ce63UL, 0x8da6UL, 0xf1f3UL, 0x338dUL, 0x8ddcUL, 0xff10UL, 0xdeadbb92UL, 0xe098UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x79a9f333UL, 0x78ff48d3UL, 0x1af0b064UL, 0x52e88f30UL, 0x4394c4f3UL, 0xcfc06e6fUL, 0x6d75f561UL, 0x37df038aUL, 0xd6dfd139UL, 0x1f236742UL, 0x6fd96acUL, 0x7e6a3ba5UL, 0x53864ba2UL, 0x5992e4f2UL, 0xbc893bb4UL, 0x286bc9ffUL, 0xb5375394UL, 0x1c9efce3UL, 0x45454ec0UL, 0xbef9ab14UL, 0x7d41ddf2UL, 0x80a9500UL, 0xe945fa4fUL, 0x84ac9f62UL, 0x353f23b7UL, 0x7186ef8UL, 0x9483d150UL, 0x9dfa3d0bUL, 0x571eb912UL, 0xa4dbe3dfUL, 0x5e8d5288UL, 0x3a0390ecUL, 0x31b0796dUL, 0x9a0daf2cUL, 0xa3491ab0UL, 0xb4e3ed03UL, 0x1768feffUL, 0x6ab91082UL, 0xba078a23UL, 0xf43eb1c9UL, 0xc69e7678UL, 0x9582d15dUL, 0x875ebcfcUL, 0x3383c60fUL, 0x598bdfc1UL, 0x2a5643c2UL, 0xc3d1d876UL, 0xcd76a07eUL},
    {0xc910a374UL, 0xbffb5afdUL, 0xd4e5ad19UL, 0xe1478276UL, 0xfe1b9caaUL, 0x67c8841eUL, 0x3e962f2dUL, 0xd6a26240UL, 0x414f0741UL, 0x3aa2744eUL, 0x1fb2f33dUL, 0xcc2402ebUL, 0x3326d713UL, 0x77e5cf64UL, 0xa97c2b4aUL, 0xb2b1a9f0UL, 0xa2260271UL, 0xd85fac78UL, 0xc397d996UL, 0x1af78e8eUL, 0xc6ca9aa8UL, 0xf32468d5UL, 0x2176f72eUL, 0x82855cf1UL, 0x7e19aca8UL, 0x9e1f46fUL, 0xf2beaad7UL, 0xfc720905UL, 0x1d0700cbUL, 0x9f6259f3UL, 0xe43eedc4UL, 0x520261d6UL, 0x3c8d16c6UL, 0x2be9badcUL, 0xfd71d751UL, 0x2a9ca4c7UL, 0xddb0303UL, 0x711de25fUL, 0x9f2b1c5cUL, 0x5166c86eUL, 0xd768e44cUL, 0x3be699f4UL, 0x957e460fUL, 0x8893d33cUL, 0x53ff1ec3UL, 0xe4dc541cUL, 0xb9115dffUL, 0xdaa96ac3UL},
    {0xa687da54UL, 0xf2db951aUL, 0x9b60c5b3UL, 0x70a94204UL, 0x4e42830eUL, 0x3e993654UL, 0x4c2a718cUL, 0x2243f050UL, 0xe4180d67UL, 0x95c77a3aUL, 0x46f4e6e7UL, 0x29de7dccUL, 0x24dd116UL, 0xabb49dddUL, 0x74546845UL, 0x3610691dUL, 0x254ae123UL, 0x76463fb8UL, 0x374b86c8UL, 0x4d654c4eUL, 0xe976c805UL, 0x8b20afc2UL, 0xca3710cUL, 0x20027c4fUL, 0x6afe843dUL, 0xc64e5de9UL, 0x1ee36d9aUL, 0xe8e57253UL, 0x6e096090UL, 0x6aa9dc0dUL, 0x732da3b3UL, 0xee150186UL, 0x8becb06dUL, 0x4494e2b6UL, 0x138420d4UL, 0x92f2cfe8UL, 0xb5b25c3dUL, 0x5d9cddbaUL, 0x2e4b7f2bUL, 0x8eb7f02cUL, 0x94e355cbUL, 0x1b5652aUL, 0xa5bfce3eUL, 0x3ecf2216UL, 0x9181e431UL, 0x6d63adfeUL, 0x34994edUL, 0x318b4470UL},
    {0x8f78f7e6UL, 0xb019c239UL, 0x43251368UL, 0x9abe387eUL, 0xd880b0fcUL, 0xe8e81e8fUL, 0x8b304c1eUL, 0x5307f269UL, 0xd963a03fUL, 0x1de5922dUL, 0x674b18d9UL, 0x9bd7be5UL, 0xdc995b65UL, 0xab649ed8UL, 0x5856e2f3UL, 0x55e820eUL, 0xf7287db0UL, 0x6b537e94UL, 0xebe2f848UL, 0x27028e29UL, 0x14e09114UL, 0x2feb8064UL, 0x2320c1b4UL, 0xfafeb8adUL, 0xdc77d2d1UL, 0x7b6f41d5UL, 0x6ccd2c93UL, 0x5e683d90UL, 0xb09de3bUL, 0x4769c9c2UL, 0x1f16432aUL, 0x2ffe76UL, 0x85cc63b6UL, 0xee8b6fd2UL, 0xfcd287d8UL, 0xbc086190UL, 0xa6866e3fUL, 0x70e9bb3dUL, 0x2e763051UL, 0x83aff651UL, 0x99ba23f5UL, 0xbb52e653UL, 0xccd6d662UL, 0xee30c861UL, 0x40769bb1UL, 0x2ef9baa8UL, 0xc5b7618bUL, 0xa6f04bfcUL},
};

static signed char f0(unsigned char a0, unsigned long a1, signed char a2);
static unsigned long f1(long a0, long a1, unsigned long a2);
static signed char f2(long a0, signed char a1, unsigned char a2);
static unsigned long f3(unsigned long a0, unsigned long a1, short a2);
static unsigned short f4(unsigned long a0, unsigned char a1, signed char a2);
static unsigned short f5(unsigned long a0, unsigned long a1, signed char a2);

static signed char f0(unsigned char a0, unsigned long a1, signed char a2)
{
    short v0 = (short)0xffffU;
    unsigned char i1, i2, i3, i4;
    return (signed char)0;
}

static unsigned long f1(long a0, long a1, unsigned long a2)
{
    short v0 = (short)255;
    unsigned short v1 = (unsigned short)0x7fffffffUL;
    short v2 = (short)0;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = 00;
    if (0 & 31) {
        for (i2 = 0; i2 < 2; i2++) {
        }
    } else {
        if (5) {
        } else {
        }
    }
    return 00;
}

static signed char f2(long a0, signed char a1, unsigned char a2)
{
    unsigned char v0 = 01;
    unsigned char i1, i2, i3, i4;
    return (signed char)(1);
}

static unsigned long f3(unsigned long a0, unsigned long a1, short a2)
{
    signed char v0 = 00;
    unsigned long v1 = 00;
    unsigned short v2 = 05;
    unsigned short v3 = 00;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)(7);
}

static unsigned short f4(unsigned long a0, unsigned char a1, signed char a2)
{
    unsigned long v0 = 0256;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned short f5(unsigned long a0, unsigned long a1, signed char a2)
{
    short v0 = (short)0x12345UL;
    short v1 = (short)3;
    unsigned long v2 = (unsigned long)0x10000UL;
    signed char v3 = 00;
    unsigned char i1, i2, i3, i4;
    if ((unsigned long)(v0) >> (((short)(t_u32[(*p_u32) & 3]) >> 0) & 31)) {
        for (i2 = 0; i2 < 5; i2++) {
            v0 = (short)((unsigned char)(a1) == (unsigned char)((unsigned long)0 ^ (unsigned long)(v3)));
        }
        g_u16[1] = (unsigned short)((unsigned char)((unsigned short)(t_u32[((unsigned char)(t_s32[((short)(v2) >> ((g_u16[2]) & 15)) & 3]) + (unsigned char)(0xffffU)) & 3]) % ((unsigned short)(t_u32[(g_u8[2]) & 3]) | 1)) % ((unsigned char)(t_u8[((unsigned long)(a2) << ((v1) & 31)) & 3]) | 1));
        t_u16[((unsigned char)(t_s16[((g_u8[2]) ? (t_u8[(256) & 3]) : (0x80000000UL)) & 3]) * (unsigned char)(v1)) & 3] = (unsigned short)((unsigned short)(g_s8[1]) & (unsigned short)(((unsigned short)(t_s8[((unsigned long)(a0) << ((g_u32[0]) & 31)) & 3]) * (unsigned short)((*p_u8))) && ((*p_u16))));
    } else {
        v1 = (short)(((unsigned short)(5) | (unsigned short)(v0)) & 15);
    }
    if (00 < (unsigned char)(((unsigned short)(a2) | (unsigned short)(v2)))) {
    } else {
    }
    for (i1 = 0; i1 < 5; i1++) {
    }
    return (unsigned short)(f3(((unsigned char)(v1) ^ (unsigned char)(255)), 0, ((long)0 > (unsigned short)(f2(2, g_u8[2], 1)))));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (unsigned long)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((long)fz_in[j][3], (long)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (signed char)fz_in[j][7], (unsigned char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (unsigned long)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (unsigned char)fz_in[j][13], (signed char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (unsigned long)fz_in[j][16], (signed char)fz_in[j][17]);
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
