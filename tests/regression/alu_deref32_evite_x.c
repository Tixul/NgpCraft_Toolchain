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
    {0x7fff5525UL, 0x3b10UL, 0x355UL, 0xadacUL, 0x34daUL, 0xcfd8UL, 0x6ffeUL, 0xc6ecUL, 0x802UL, 0x2a4cUL, 0x110UL, 0x5de2UL, 0xc534UL, 0xaa0eUL, 0x3bf9UL, 0x24fdUL, 0x3490UL, 0x8174UL, 0xfa5UL, 0x4429UL, 0xa54cUL, 0x91cfUL, 0x7114UL, 0x3372UL},
    {0xffffc36cUL, 0xdeadce7bUL, 0x8000eb37UL, 0xffffa30fUL, 0x5e57UL, 0xb654UL, 0x1149cUL, 0xe25fUL, 0x7fffe1b7UL, 0x8757UL, 0x4bc7UL, 0xd0aeUL, 0xa85eUL, 0x7fff26f7UL, 0xffff0207UL, 0xd5cbUL, 0x3df3UL, 0x88e6UL, 0x2c2UL, 0x398fUL, 0xdead014bUL, 0x6181UL, 0x10544UL, 0x78ebUL},
    {0xfd00UL, 0x1ee1UL, 0x1590UL, 0xedafUL, 0x9c68UL, 0x6395UL, 0xf0e7UL, 0x800008b4UL, 0xfb7cUL, 0x4e6fUL, 0x80008385UL, 0x77b2UL, 0x7a51UL, 0x1006bUL, 0x9596UL, 0x6605UL, 0x120b3UL, 0xdeadc611UL, 0x899dUL, 0x80005689UL, 0x1cc7bUL, 0x7fff4f9fUL, 0xb33dUL, 0xe74fUL},
    {0x7fff9897UL, 0x13ccaUL, 0x9b2dUL, 0xe9UL, 0x2f10UL, 0x409bUL, 0x8b96UL, 0xcd45UL, 0x10151UL, 0x57beUL, 0xd905UL, 0x6055UL, 0x6fc7UL, 0x537dUL, 0xdcdfUL, 0xc196UL, 0x44d4UL, 0x571UL, 0x1a4acUL, 0x7071UL, 0x19d55UL, 0x6098UL, 0x33a0UL, 0x7fff1847UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x349893ddUL, 0x186d982aUL, 0x8f76b204UL, 0x23c188a3UL, 0x446e6898UL, 0xd89e9edUL, 0x2823bf9dUL, 0x78ff1aceUL, 0xc739d8b6UL, 0x3f349cb5UL, 0x1f3a4245UL, 0xbd8aabf3UL, 0x66a32e67UL, 0x95559b94UL, 0xf46dae03UL, 0x5eb4d5efUL, 0x50d57cb1UL, 0xcc41d9cUL, 0x62b96339UL, 0x9331b055UL, 0xd47149e1UL, 0xc55ea272UL, 0x326d5c01UL, 0x23478cdbUL, 0x94f339ccUL, 0x6698e827UL, 0xc7e060fbUL, 0x7c133b5eUL, 0x7ce5f1faUL, 0xbc03b627UL, 0xc4ca44a8UL, 0xe021dc61UL, 0x56abf1bdUL, 0x7ac5b06eUL, 0xad7fec23UL, 0x982b9657UL, 0xe00cb87cUL, 0x9fc2b439UL, 0x27760b4bUL, 0x68294be9UL, 0x59b7bb3cUL, 0x588eb0e7UL, 0x939f93a1UL, 0x2d5b1417UL, 0x7653ba2eUL, 0xd2c200bcUL, 0xf2504c48UL, 0x9e09c7ecUL},
    {0x4d17ff97UL, 0x4eaa728bUL, 0xdeee6f09UL, 0xdaa91a54UL, 0xb9d459b4UL, 0xbee52371UL, 0x684272f9UL, 0x2514567aUL, 0xad5cb587UL, 0x192337a2UL, 0x36784207UL, 0x4c15c048UL, 0xcdf776c9UL, 0x927e0881UL, 0xc63bfebdUL, 0x78d7e912UL, 0x42292b2bUL, 0x57e983c4UL, 0x6e3f5355UL, 0x5b766b92UL, 0xafada88cUL, 0x622a401UL, 0x4ab25513UL, 0x2cfe3798UL, 0xff9e5cbfUL, 0x10023a31UL, 0xa482b316UL, 0xe8ae5de7UL, 0x7b3098f2UL, 0x448ffde8UL, 0x5ee6973eUL, 0xea693e6fUL, 0x1569a661UL, 0xf346ac7eUL, 0xf8efddadUL, 0x3c4c4e95UL, 0x75fc8708UL, 0xda16d3f2UL, 0x9e415a5dUL, 0x661b8c8dUL, 0xa2564076UL, 0xc7b1e3fdUL, 0xe8bf9df1UL, 0x6e6c58e5UL, 0xf20b84d7UL, 0x25554f47UL, 0x1ad2ea44UL, 0x8968e3bbUL},
    {0x64290ab4UL, 0x70296a82UL, 0x713e6aeUL, 0xde8c48eaUL, 0x52d63e57UL, 0xa1411d1UL, 0x6adb629bUL, 0x8fe69069UL, 0xca57299UL, 0x80d49b50UL, 0x24755134UL, 0x20ebc8ccUL, 0x24e1c09eUL, 0xd8d73132UL, 0x5d0885d6UL, 0x6446e728UL, 0x9fdc3c95UL, 0x747ec7f3UL, 0x8182b4ebUL, 0xb923d88aUL, 0x4231eb2fUL, 0x2ee8e36fUL, 0xbba4f476UL, 0xa80ec960UL, 0xd30e4e12UL, 0x7523bd7fUL, 0x126e7c02UL, 0xfc098436UL, 0x42332d43UL, 0xc411f384UL, 0x1518e68cUL, 0x404a8507UL, 0xc82d928bUL, 0x35e179aaUL, 0x803b2f4cUL, 0xd8f15e6eUL, 0x44c8eafcUL, 0x30d38ae2UL, 0x16af0dabUL, 0x9516d0fbUL, 0x4d5272a4UL, 0x36a274b7UL, 0x42583f6aUL, 0x40719ad5UL, 0x7d3632a1UL, 0xd6a4746eUL, 0x9b1efbf4UL, 0xd1dd9beUL},
    {0x305f9439UL, 0x5ae80415UL, 0xecc453ddUL, 0xc98a6f2aUL, 0xf5262adaUL, 0xa707d955UL, 0x4f18d3d7UL, 0x687594bbUL, 0x424ea21cUL, 0x1d3aa922UL, 0x9c65bbafUL, 0xc51d5001UL, 0x919d5b81UL, 0xfc525ed5UL, 0x6c261735UL, 0xd6ca52c8UL, 0x6b2616dbUL, 0x32baa452UL, 0xa957d1adUL, 0x252433ffUL, 0xd02f2d80UL, 0xa29c22a0UL, 0x1249ce92UL, 0xeee581bfUL, 0x161c119fUL, 0xa67cc30fUL, 0x336d0b1cUL, 0x3090decaUL, 0xd77518ccUL, 0xbe430416UL, 0x8ac9c831UL, 0x7faa3255UL, 0xf25e9b5fUL, 0xfbcc61f9UL, 0xbdb7e8bUL, 0xe85a7a95UL, 0x4a782311UL, 0x8a0e507UL, 0xd72d4dd0UL, 0x5fd80059UL, 0xa95bcff3UL, 0x690be659UL, 0x11b639a7UL, 0xa8956cc7UL, 0x4b23125aUL, 0x17248414UL, 0x4e5d10f6UL, 0x28a0998aUL},
};

static long f0(short a0, unsigned long a1, signed char a2);
static long f1(unsigned long a0, long a1, unsigned char a2);
static unsigned char f2(unsigned short a0, signed char a1, unsigned char a2);
static long f3(long a0, unsigned char a1, unsigned char a2);
static unsigned short f4(signed char a0, unsigned long a1, short a2);
static unsigned char f5(signed char a0, short a1, short a2);
static long f6(signed char a0, unsigned short a1, signed char a2);
static unsigned short f7(unsigned short a0, unsigned long a1, signed char a2);

static long f0(short a0, unsigned long a1, signed char a2)
{
    long v0 = (long)0x8000U;
    unsigned char v1 = (unsigned char)127;
    signed char v2 = (signed char)5;
    short v3 = (short)4660;
    unsigned char i1, i2, i3, i4;
    g_s32[1] = (long)((*p_u16));
    g_s16[2] = (short)((unsigned short)g_s16[2] | (unsigned short)(0x12345UL));
    return (long)0;
}

static long f1(unsigned long a0, long a1, unsigned char a2)
{
    short v0 = (short)2;
    unsigned long v1 = (unsigned long)128;
    short v2 = (short)1;
    unsigned char i1, i2, i3, i4;
    if (t_u8[((unsigned long)(t_u32[(((unsigned char)(g_s8[0]) - (unsigned char)(v2))) & 3]) - (unsigned long)(g_u32[3])) & 3]) {
        if (v2) {
            (*p_u8) = (unsigned char)(((long)((*p_u16))));
        } else {
            (*p_u16) = (unsigned short)((unsigned char)(((long)(((unsigned char)(g_u32[2]) >> ((0x7fffffffUL) & 7))))) % ((unsigned char)((unsigned short)(((unsigned long)(a1) >= (short)(v2))) - (unsigned short)(t_s16[(g_s32[0]) & 3])) | 1));
            t_s32[((unsigned long)(t_s16[((unsigned short)(t_s32[(t_s32[(((unsigned long)((*p_u8)) + (unsigned long)(2))) & 3]) & 3]) ^ (unsigned short)(v1)) & 3]) ^ (unsigned long)(v2)) & 3] = (long)(~(unsigned short)(((unsigned char)(t_u8[(f0(t_s8[(f0(a1, (*p_u16), 0x80000000UL)) & 3], g_s16[2], (*p_u16))) & 3]) << ((g_s32[2]) & 7))));
        }
    } else {
        a2 = (unsigned char)(f0(0, 0, 32767));
    }
    if ((unsigned long)(((unsigned short)(3) & (unsigned short)(g_s32[0]))) + (unsigned long)(((short)(g_u32[1])))) {
    } else {
        g_u16[2] = (unsigned short)0;
        (void)f0(((unsigned long)(32767) > (signed char)(5)), (*p_u32), ((short)(v0) >> ((3) & 15)));
    }
    p_u32 = &t_u32[((-(unsigned short)(g_u8[3]))) & 3];
    for (i1 = 0; i1 < 1; i1++) {
        a2 = (unsigned char)0;
        t_u32[(g_u32[0]) & 3] = (unsigned long)(0x12345UL);
    }
    v1 -= (unsigned long)0;
    if (0) {
        if (((unsigned short)(5) % ((unsigned short)(t_s16[(1) & 3]) | 1))) {
        } else {
        }
    } else {
    }
    return (long)((*p_u16));
}

static unsigned char f2(unsigned short a0, signed char a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    if (t_u8[(((unsigned short)((*p_u16)) + (unsigned short)(g_s32[1]))) & 3]) {
    } else {
        for (i2 = 0; i2 < 3; i2++) {
            g_u8[3] = (unsigned char)(a1);
            t_u8[((*p_u32)) & 3] = (unsigned char)(f1(0, 0, 0));
            g_u32[1] = (unsigned long)0;
        }
    }
    if (((unsigned char)(g_u8[1]) % ((unsigned char)(g_u16[2]) | 1))) {
        t_s32[(((unsigned short)(g_s16[2]) + (unsigned short)((*p_u32)))) & 3] = (long)(t_s32[(((long)(t_u8[(((a1) ? (g_u8[1]) : (0xffffU))) & 3]))) & 3]);
        for (i2 = 0; i2 < 5; i2++) {
        }
    } else {
        t_u16[((unsigned long)(a1) + (unsigned long)0) & 3] = (unsigned short)((unsigned char)(((unsigned long)(a2) >= (unsigned short)(t_u8[(127) & 3]))) ^ (unsigned char)(((unsigned short)(a0))));
    }
    return (unsigned char)1;
}

static long f3(long a0, unsigned char a1, unsigned char a2)
{
    long v0 = (long)3;
    unsigned char i1, i2, i3, i4;
    t_u16[(((unsigned short)(a2) * (unsigned short)(g_u8[2]))) & 3] = (unsigned short)((unsigned char)(a2) / ((unsigned char)((unsigned char)(((long)(a1) >> ((g_u8[1]) & 31))) / ((unsigned char)((unsigned short)(t_u32[(f2(a2, a0, 128)) & 3]) | (unsigned short)(0x10000UL)) | 1)) | 1));
    (*p_u32) = (unsigned long)(((unsigned short)(0x12345UL)));
    for (i1 = 0; i1 < 2; i1++) {
        for (i2 = 0; i2 < 5; i2++) {
            t_s8[0 & 3] = (signed char)(f2(t_s8[(f2(g_u16[2], t_u32[(t_u8[(t_u8[(t_s32[(a1) & 3]) & 3]) & 3]) & 3], t_s16[(((unsigned long)(a2) | (unsigned long)((*p_u16)))) & 3])) & 3], v0, t_u16[(((short)(g_s32[2]) != (unsigned long)(a0))) & 3]));
        }
    }
    for (i1 = 0; i1 < 1; i1++) {
    }
    return (long)0;
}

static unsigned short f4(signed char a0, unsigned long a1, short a2)
{
    signed char v0 = (signed char)7;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)(f1(((((unsigned short)((*p_u16)) ^ (unsigned short)(a0))) ? 0 : (f0(128, g_u8[0], a2))), 5, ((unsigned short)(((short)(0x12345UL) >> ((a1) & 15))) >> ((((signed char)(g_s32[1]))) & 15))));
    p_u16 = &t_u16[(((unsigned long)(v0) | (unsigned long)((*p_u32)))) & 3];
    return (unsigned short)(t_s32[(((t_s16[(v0) & 3]) ? (a1) : ((*p_u16)))) & 3]);
}

static unsigned char f5(signed char a0, short a1, short a2)
{
    long v0 = (long)0x10000UL;
    short v1 = (short)0xffffU;
    unsigned short v2 = (unsigned short)256;
    unsigned char i1, i2, i3, i4;
    g_s32[3] = (long)(((unsigned char)(g_u8[3]) << ((v1) & 7)));
    if ((unsigned long)(((unsigned short)(128) % ((unsigned short)((*p_u16)) | 1))) | (unsigned long)(f2(0, 0x12345UL, v2))) {
        p_u16 = &t_u16[(((unsigned short)(g_u16[3]) / ((unsigned short)((*p_u8)) | 1))) & 3];
    } else {
    }
    v0 = (long)((unsigned long)((*p_u16)) + (unsigned long)(f4(((unsigned short)(g_s8[1]) >> ((t_u32[(((unsigned short)(a1) / ((unsigned short)(a0) | 1))) & 3]) & 15)), ((v2) ? ((*p_u32)) : (v2)), (-(unsigned long)(g_s32[0])))));
    (void)f3((*p_u8), t_u8[(0) & 3], ((signed char)(a0) < (signed char)((*p_u8))));
    for (i1 = 0; i1 < 3; i1++) {
        t_u16[((((*p_u16)) ? (v1) : (t_s8[(((short)(v2) >> ((v0) & 15))) & 3]))) & 3] = (unsigned short)0;
    }
    return (unsigned char)0;
}

static long f6(signed char a0, unsigned short a1, signed char a2)
{
    unsigned char v0 = (unsigned char)4660;
    signed char v1 = (signed char)256;
    short v2 = (short)0xffffffffUL;
    unsigned short v3 = (unsigned short)0xffffU;
    unsigned char i1, i2, i3, i4;
    return (long)0;
}

static unsigned short f7(unsigned short a0, unsigned long a1, signed char a2)
{
    long v0 = (long)0xdeadbeefUL;
    unsigned char v1 = (unsigned char)0x12345UL;
    unsigned short v2 = (unsigned short)256;
    signed char v3 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    if (0) {
    }
    if (((t_u32[(((unsigned char)(g_s8[0]) / ((unsigned char)(v3) | 1))) & 3]) && (t_u8[(t_s32[((*p_u8)) & 3]) & 3]))) {
        (*p_u16) = (unsigned short)(((long)(f5(g_u32[3], a2, g_s16[3]))));
        if (((unsigned short)(g_s8[1]) & (unsigned short)(g_s8[0]))) {
        } else {
        }
    } else {
    }
    return (unsigned short)((unsigned char)((unsigned short)((unsigned short)(0xffffU) | (unsigned short)(t_s8[(0xffffffffUL) & 3])) / ((unsigned short)(((signed char)(g_s32[3]))) | 1)) % ((unsigned char)((*p_u32)) | 1));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (unsigned long)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (long)fz_in[j][4], (unsigned char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (signed char)fz_in[j][7], (unsigned char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((long)fz_in[j][9], (unsigned char)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((signed char)fz_in[j][12], (unsigned long)fz_in[j][13], (short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (short)fz_in[j][16], (short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (unsigned short)fz_in[j][19], (signed char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned short)fz_in[j][21], (unsigned long)fz_in[j][22], (signed char)fz_in[j][23]);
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
