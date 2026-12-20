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
    {0xb35aUL, 0x4dcUL, 0x3bf0UL, 0x7fff489bUL, 0x39ffUL, 0xae91UL, 0x74b6UL, 0x7fff4009UL, 0x561bUL, 0x5b14UL, 0x8755UL, 0x9b0cUL, 0x3ebfUL, 0xca94UL, 0xfa1fUL, 0x2ae4UL, 0x80000672UL, 0x269aUL, 0xb55fUL, 0x2e00UL, 0xdead1b0bUL, 0x6af1UL, 0x15ce0UL, 0x1ae61UL},
    {0xdead3f9dUL, 0x51eUL, 0xdeada023UL, 0xf414UL, 0x6c5eUL, 0x4587UL, 0x78d8UL, 0x4845UL, 0xf434UL, 0xdeadc57aUL, 0xb60cUL, 0xb0d4UL, 0x7fff4f0dUL, 0x7fff7702UL, 0x9db8UL, 0xe977UL, 0x136daUL, 0x1c1fUL, 0xffffde24UL, 0xf734UL, 0xdeadc742UL, 0x9128UL, 0x6410UL, 0xffffdd56UL},
    {0x270bUL, 0x875cUL, 0x7fff9386UL, 0x4713UL, 0xdead6b06UL, 0x3d97UL, 0x6890UL, 0x7fffb590UL, 0xe1afUL, 0x7fff368cUL, 0x44f9UL, 0x709cUL, 0xf4c1UL, 0x71f1UL, 0xffff8308UL, 0xc9cbUL, 0x6285UL, 0xdead9c4cUL, 0xf8c6UL, 0x1c4fUL, 0xe45fUL, 0x15793UL, 0x7a2eUL, 0xdead8533UL},
    {0x2c0dUL, 0x23f3UL, 0x2897UL, 0x94bcUL, 0xea6UL, 0x80008ec2UL, 0x5122UL, 0xf6efUL, 0x6373UL, 0x7fff1ecdUL, 0x8887UL, 0xc0c9UL, 0xe23fUL, 0xff06UL, 0x4129UL, 0x1836eUL, 0x134UL, 0xdeaddaafUL, 0x80000493UL, 0xb02eUL, 0x8cb6UL, 0xcdaaUL, 0x7bb8UL, 0x7fffb5bfUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xf48eb948UL, 0x31e77714UL, 0x20ed483aUL, 0x72fe3b81UL, 0x37e229e8UL, 0xee695d5UL, 0x726d14b9UL, 0xd285654aUL, 0x7dabf104UL, 0xa4774825UL, 0x9cf7b74bUL, 0xee0764e5UL, 0xcc97318eUL, 0x1a98b20fUL, 0xcfdd5b21UL, 0xc559a5c0UL, 0xc6700bd5UL, 0x784a7e71UL, 0xfc8ca8edUL, 0x8d21a503UL, 0x35373190UL, 0x7a9f7cb2UL, 0xcea859b1UL, 0xa89f40bdUL, 0x10634a5UL, 0xacd91e87UL, 0x86e6f560UL, 0xf2c6624fUL, 0xa58f5672UL, 0xe638b6cUL, 0xbb29257cUL, 0xe59941c4UL, 0xecd5249UL, 0xfb64e7c5UL, 0x83ef2cddUL, 0xcb79c777UL, 0x31c8e64dUL, 0x1f46bc96UL, 0x1d33bd8eUL, 0x52670d5UL, 0xf3be0074UL, 0x834c418fUL, 0xf6ce1bbbUL, 0x6284928dUL, 0xf1e2d01dUL, 0x41dad370UL, 0xf6d8acabUL, 0x10c17019UL},
    {0x552202b6UL, 0x629b3810UL, 0xfc7fa2fdUL, 0xa9485f3fUL, 0xf9e449b7UL, 0x32588682UL, 0xb8648765UL, 0xfd86607aUL, 0xb2996f98UL, 0xf6e2caaaUL, 0x48d70da0UL, 0x4ad219cdUL, 0x67af544aUL, 0xa9e7a2f3UL, 0xadf0ad43UL, 0x76ad0163UL, 0xfaa635bUL, 0x22f9ed25UL, 0x13280100UL, 0x29df8f9fUL, 0xed5991cfUL, 0xf72eec27UL, 0x2f92311UL, 0x5d735e76UL, 0x9df4a28bUL, 0x806c99d6UL, 0x7971c196UL, 0x36c5c38fUL, 0x37d2402fUL, 0xf6bc239bUL, 0xe1dbb603UL, 0x8f4efa7bUL, 0x556a4e60UL, 0x82c26425UL, 0x71ec7e74UL, 0x94e3761UL, 0xe381ebd7UL, 0xe383e756UL, 0xf3fd292aUL, 0x791da63eUL, 0x25776f41UL, 0x3d608d91UL, 0xd40fc4a0UL, 0xe46d1cc6UL, 0x8947f3d9UL, 0x373b4daaUL, 0x65c13da7UL, 0xc3d7a8aaUL},
    {0xe139f07UL, 0x286bc113UL, 0x5e250ba7UL, 0x943494fbUL, 0x538a10b6UL, 0xb9b476ddUL, 0xef902ee8UL, 0xeb7bb78aUL, 0xaac26e13UL, 0x942234b2UL, 0xf7ee60c4UL, 0xbad6416eUL, 0xec4eb9f0UL, 0x3adb3b4fUL, 0x29a24cacUL, 0x4249b0a1UL, 0xb8f3b839UL, 0x68cdddb4UL, 0xabbaa2d3UL, 0x735345dbUL, 0x94258b37UL, 0x56e351daUL, 0x85b74d82UL, 0x1fdc3bf6UL, 0x5a78d3d2UL, 0x15d81b02UL, 0x9446bd4dUL, 0x5dc2c085UL, 0x10e6411eUL, 0xed163807UL, 0xe15fd177UL, 0xb9aa9f30UL, 0xc0f21efbUL, 0xec482f2cUL, 0xaad127fcUL, 0x9b49606UL, 0x2da7eb16UL, 0x401292d7UL, 0x6ac408f9UL, 0xb1883b39UL, 0xf6cc0a1UL, 0x352a76fUL, 0xbb64ff9bUL, 0xd81b0832UL, 0x8199cdc6UL, 0x5969e1eaUL, 0xfa76e32eUL, 0xf108f6d1UL},
    {0xc27f1087UL, 0xa902df95UL, 0x273b7978UL, 0xbdc76502UL, 0x10294421UL, 0xd2e98297UL, 0x5b1bab0eUL, 0x45503215UL, 0x729f36f0UL, 0x7fe32706UL, 0x156998ddUL, 0x6887a17dUL, 0xc45d34e7UL, 0x99664ceaUL, 0xab695b2dUL, 0x4334b02UL, 0x286e93abUL, 0x2932baefUL, 0x3221e703UL, 0xfa0700a2UL, 0xd423ea41UL, 0xc6007d55UL, 0x8b0e324aUL, 0x921e7e15UL, 0x4dd0072cUL, 0x3009438cUL, 0x7f88e556UL, 0x4b842edeUL, 0x3d85d201UL, 0x5982037eUL, 0xde7e49c8UL, 0x1ea2dd83UL, 0xb19de0c4UL, 0xe6b21a93UL, 0xc904ae7fUL, 0x505f190eUL, 0xc01eb64fUL, 0xc572db8cUL, 0x8b3707f0UL, 0xdc138bf3UL, 0xa87aebbUL, 0xdf7d4ec8UL, 0x88f3d035UL, 0x102f472fUL, 0x6d9ebb16UL, 0x13eb0389UL, 0x718cecb3UL, 0xe99d94f0UL},
};

static signed char f0(unsigned long a0, short a1, long a2);
static unsigned long f1(signed char a0, short a1, unsigned short a2);
static unsigned long f2(unsigned short a0, unsigned char a1, short a2);
static long f3(short a0, signed char a1, unsigned char a2);
static signed char f4(unsigned long a0, signed char a1, unsigned short a2);
static unsigned short f5(long a0, unsigned char a1, unsigned long a2);
static signed char f6(unsigned short a0, short a1, unsigned long a2);

static signed char f0(unsigned long a0, short a1, long a2)
{
    long v0 = (long)0xffffU;
    signed char v1 = (signed char)256;
    signed char v2 = (signed char)4660;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = 00;
    (*p_u16) |= 00;
    if (0) {
    } else {
        if (g_u32[0]) {
        } else {
        }
    }
    return (signed char)((signed char)(t_s8[(t_u8[(~00) & 3]) & 3]) >> ((g_s16[1]) & 7));
}

static unsigned long f1(signed char a0, short a1, unsigned short a2)
{
    signed char v0 = (signed char)32767;
    short v1 = (short)127;
    unsigned char i1, i2, i3, i4;
    if ((unsigned char)((*p_u8)) ^ (unsigned char)(v0)) {
        if (v1) {
        } else {
        }
        if (a0) {
            t_u8[0 & 3] = (unsigned char)(v0);
            (*p_u8) = (unsigned char)(g_u8[1]);
        } else {
        }
    } else {
    }
    return (unsigned long)0;
}

static unsigned long f2(unsigned short a0, unsigned char a1, short a2)
{
    unsigned char v0 = (unsigned char)32767;
    unsigned char v1 = (unsigned char)0xffffU;
    short v2 = (short)1;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned char)0;
    g_s8[2] = (signed char)1;
    return (unsigned long)0;
}

static long f3(short a0, signed char a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)0x12345UL;
    unsigned long v1 = (unsigned long)0;
    long v2 = (long)0;
    unsigned char i1, i2, i3, i4;
    if (0 || 1) {
        if (f0(0, ((short)(a1)), 0)) {
            (*p_u8) = (unsigned char)(g_s32[3]);
            v2 = (long)((unsigned short)((((short)(t_u8[(t_u16[((unsigned short)(t_s16[0 & 3]) << ((g_s32[0]) & 15)) & 3]) & 3]) >= (unsigned long)(((unsigned short)(a1) != (short)(g_u32[3])))) & 7)) / ((unsigned short)((long)(t_u8[((t_u8[((unsigned char)(v0) & (unsigned char)((*p_u32))) & 3])) & 3]) >> (((unsigned long)(a0) ^ (unsigned long)(a1)) & 31)) | 1));
            a0 = (short)(t_u8[((g_s32[1]) & 15) & 3]);
        } else {
        }
        if ((*p_u16)) {
        } else {
            g_s8[3] = (signed char)0;
        }
        v0 = 01;
    } else {
        if ((unsigned char)0 * (unsigned char)0) {
            v1 = (unsigned long)0;
        } else {
        }
    }
    t_s16[(f1(v2, (*p_u16), g_s32[0])) & 3] = (short)(0);
    v1 |= (unsigned long)0;
    t_u8[0 & 3] -= (unsigned char)(0);
    return (long)(a1);
}

static signed char f4(unsigned long a0, signed char a1, unsigned short a2)
{
    unsigned short v0 = 07;
    unsigned char v1 = (unsigned char)0xffffU;
    short v2 = (short)5;
    unsigned char v3 = (unsigned char)2;
    unsigned char i1, i2, i3, i4;
    t_u8[((unsigned short)(0xffffU) & (unsigned short)(g_s32[2])) & 3] = (unsigned char)0;
    return (signed char)(0);
}

static unsigned short f5(long a0, unsigned char a1, unsigned long a2)
{
    long v0 = (long)127;
    unsigned char v1 = (unsigned char)0;
    signed char v2 = (signed char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    (*p_u8) -= (unsigned char)(t_u32[0 & 3]);
    p_u32 = &t_u32[0 & 3];
    return (unsigned short)(128);
}

static signed char f6(unsigned short a0, short a1, unsigned long a2)
{
    short v0 = (short)2;
    signed char v1 = (signed char)0x80000000UL;
    long v2 = (long)127;
    unsigned char i1, i2, i3, i4;
    a1 = (short)0;
    if (0) {
    }
    a2 = (unsigned long)((unsigned char)(f3(0x8000U, 0, 0)) | (unsigned char)0);
    if (0) {
    } else {
    }
    return (signed char)(0x10000UL);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (short)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (short)fz_in[j][4], (unsigned short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (unsigned char)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (signed char)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (signed char)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((long)fz_in[j][15], (unsigned char)fz_in[j][16], (unsigned long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (short)fz_in[j][19], (unsigned long)fz_in[j][20]);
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
