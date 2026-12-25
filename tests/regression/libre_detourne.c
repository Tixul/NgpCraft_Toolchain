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
unsigned long fz_res[40];
unsigned long fz_emp[40];
unsigned char fz_fait;

static const unsigned long fz_in[4][30] = {
    {0x2fdcUL, 0x194f6UL, 0xffffee63UL, 0x830dUL, 0x80008873UL, 0x23aUL, 0x3127UL, 0xdead5dc8UL, 0x973bUL, 0xdeadc1d2UL, 0xd956UL, 0x8833UL, 0x7833UL, 0x7fff3932UL, 0xcfc1UL, 0x77e0UL, 0xffffe9e3UL, 0x362fUL, 0xc78fUL, 0x272UL, 0x5244UL, 0xbdeaUL, 0x3cc1UL, 0x973dUL, 0xdeadb458UL, 0xcc8dUL, 0x9e36UL, 0x101aUL, 0xe05fUL, 0x8fe5UL},
    {0xe495UL, 0xbd22UL, 0xf26aUL, 0x4796UL, 0xd591UL, 0xd593UL, 0xffffe274UL, 0x5210UL, 0xdead6f06UL, 0x879fUL, 0xaaffUL, 0xefbcUL, 0xe842UL, 0x111aeUL, 0xd8b2UL, 0x80003a18UL, 0x51bdUL, 0x800086faUL, 0x9157UL, 0x534bUL, 0xbf2eUL, 0x10e89UL, 0xffff18a2UL, 0xdead9fd2UL, 0x18d20UL, 0xef36UL, 0x420cUL, 0x7fff129bUL, 0x7fff21c2UL, 0xdead6662UL},
    {0x1742UL, 0x5406UL, 0x3167UL, 0xd1d3UL, 0xc601UL, 0x690UL, 0xdead6973UL, 0x7074UL, 0x133aUL, 0xc485UL, 0x15faaUL, 0xdfb1UL, 0xba4eUL, 0x69a5UL, 0x800046ecUL, 0xa27dUL, 0x1fc9UL, 0x843eUL, 0x2b52UL, 0x26feUL, 0xe800UL, 0x7385UL, 0x18d8UL, 0xf792UL, 0x7cedUL, 0x8e24UL, 0x7fffc8e8UL, 0x2c69UL, 0xe614UL, 0x1df0UL},
    {0xbd7bUL, 0x9696UL, 0x98d6UL, 0x9edfUL, 0x191eUL, 0x741dUL, 0x17b98UL, 0xbf42UL, 0x5a29UL, 0xb3daUL, 0x160b6UL, 0xdeadb4c2UL, 0x83f6UL, 0xc7f6UL, 0xfe2UL, 0x3bcUL, 0xffff5ef8UL, 0xdeaddbbcUL, 0xe95UL, 0x329cUL, 0x4d17UL, 0xdead172eUL, 0x5ed1UL, 0x3818UL, 0x5ea4UL, 0x1d12UL, 0x14717UL, 0xdeadef2eUL, 0xffff215dUL, 0xe605UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xd66bdeebUL, 0xb1f1a8d9UL, 0x37a80eb3UL, 0x1d32e581UL, 0xa49be762UL, 0xd8628045UL, 0x164ac081UL, 0xa3900c8bUL, 0xdb726666UL, 0x66ca7163UL, 0xac9cc48aUL, 0xea1a5ff5UL, 0x5ae41ceUL, 0x5b8e589dUL, 0xbb4342faUL, 0xa1bc6663UL, 0x4b37a71fUL, 0x142a5961UL, 0xfca0303eUL, 0x4d212023UL, 0x27f2b68dUL, 0x85eb5658UL, 0x6214fb00UL, 0x4928da32UL, 0xf6afb234UL, 0x85617532UL, 0xd6c01ec2UL, 0x27846b53UL, 0xfb2f54e9UL, 0x3e78032aUL, 0x78c36cb4UL, 0x803b865aUL, 0xc2c5230bUL, 0x9249873bUL, 0xecc0d42UL, 0xdc6d4d5bUL, 0x9e1f8ab4UL, 0xbec6f40dUL, 0xf029ecdcUL, 0x9e9d278eUL, 0x2d1611b1UL, 0xc6336b74UL, 0x87bf7d41UL, 0xc6a42f5fUL, 0x50c787b0UL, 0x485a0983UL, 0x8f4e66feUL, 0x1e5d089fUL},
    {0x4295858cUL, 0xa359a255UL, 0x1df6de66UL, 0x59646f27UL, 0x93707f76UL, 0x63605e93UL, 0x319c71d6UL, 0x4b7cbefdUL, 0x224ccf27UL, 0x1eb88d3UL, 0x9dc734caUL, 0xfd4ace37UL, 0xffe4664UL, 0x6c393633UL, 0x670145ccUL, 0x97cfdc01UL, 0x65fef55UL, 0x94078277UL, 0x78a5a954UL, 0xb98ea73bUL, 0xc6428209UL, 0x36ef0fdeUL, 0x12ee6652UL, 0xcb5664dcUL, 0x671c0c6UL, 0x800b443cUL, 0x62fa4de1UL, 0x630b8f13UL, 0xff08e690UL, 0x78addabcUL, 0x8e06b96dUL, 0x9e201a70UL, 0xd8745743UL, 0x546ff784UL, 0xbd848d77UL, 0xcae80e42UL, 0x3496e0f8UL, 0xb7ad7e07UL, 0x84fbf1dbUL, 0xe68112ceUL, 0x3047e749UL, 0xbf723e1cUL, 0xd03cb600UL, 0x39063a70UL, 0xbdc6de20UL, 0x87040c3aUL, 0x387b5e74UL, 0x3d62952eUL},
    {0x43c98630UL, 0xab8df9d4UL, 0xa314062UL, 0xe1075c5dUL, 0x629b3eb3UL, 0x45cbb3b6UL, 0x482a55b6UL, 0x3b1318afUL, 0x1ac51851UL, 0xcc3d6b8cUL, 0x8b0d498eUL, 0xcc845b73UL, 0x6bb4b249UL, 0x60d3b7c4UL, 0xa71684b6UL, 0x98c5b9dUL, 0x2bbbee98UL, 0x36c66179UL, 0x796f00ecUL, 0x55265c43UL, 0x89b479caUL, 0xd7b3e4edUL, 0x3a1adf3bUL, 0xcde95271UL, 0xcc3cf0acUL, 0x241202d4UL, 0xd38a1693UL, 0x1318f18UL, 0xfb7155aaUL, 0xdd127f17UL, 0x9bb0835aUL, 0xf6bbe7efUL, 0xe97e444eUL, 0xe476c2d9UL, 0x660068bUL, 0xf1820026UL, 0xf35a6996UL, 0x32d7a82aUL, 0x19fa57dfUL, 0xbdd80884UL, 0x9bf736f7UL, 0x4acfbca1UL, 0x2aa0f4b6UL, 0x499bdb3bUL, 0x6733024bUL, 0x53ca31afUL, 0x98b593fbUL, 0x20f23a4aUL},
    {0xec1dfddfUL, 0xb81a7e7eUL, 0x4d166b7cUL, 0xdf1d5bb0UL, 0x8823431eUL, 0x10edadaeUL, 0xae76b406UL, 0x60f81645UL, 0xb15693dcUL, 0xb7b89addUL, 0x62bb54f9UL, 0x3aa171f2UL, 0x4583e63aUL, 0xeae53addUL, 0x12c43fdUL, 0xf5aadc76UL, 0x5dc421a4UL, 0x7d5ce4eaUL, 0x43768ce3UL, 0x3bc61d96UL, 0xc6eb3264UL, 0x3ed52b04UL, 0x9781fe91UL, 0x1eee390fUL, 0x68a65d1fUL, 0x42cffe47UL, 0x81bf9a96UL, 0x8f0747fdUL, 0x1f2480b3UL, 0x4e8799f5UL, 0x3abd3fc9UL, 0x8596ca49UL, 0x7ff574aaUL, 0xb520b434UL, 0x88eeb1f8UL, 0x37813770UL, 0x5a71d807UL, 0xf254f12fUL, 0x1c1059d3UL, 0xb933ff04UL, 0x3b1ed57cUL, 0x8ca94f2bUL, 0xc1754b32UL, 0x6029b11cUL, 0x2fa03f3UL, 0x2772539dUL, 0x9d8accfbUL, 0xb13bfe97UL},
};

static signed char f0(unsigned char a0, unsigned short a1, signed char a2);
static unsigned short f1(long a0, unsigned char a1, long a2);
static short f2(short a0, long a1, unsigned short a2);
static signed char f3(unsigned char a0, signed char a1, unsigned char a2);
static unsigned char f4(short a0, long a1, unsigned char a2);
static signed char f5(signed char a0, long a1, long a2);
static long f6(short a0, signed char a1, unsigned long a2);
static signed char f7(long a0, short a1, unsigned long a2);
static unsigned char f8(unsigned short a0, unsigned char a1, unsigned short a2);
static unsigned short f9(unsigned short a0, unsigned long a1, signed char a2);

static signed char f0(unsigned char a0, unsigned short a1, signed char a2)
{
    unsigned char v0 = (unsigned char)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    return (signed char)(((long)(1) >> ((g_s16[1]) & 31)));
}

static unsigned short f1(long a0, unsigned char a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    return (unsigned short)(a1);
}

static short f2(short a0, long a1, unsigned short a2)
{
    unsigned char i1, i2, i3, i4;
    return (short)(0);
}

static signed char f3(unsigned char a0, signed char a1, unsigned char a2)
{
    unsigned char i1, i2, i3, i4;
    if (a1 == 0) return g_u16[1];
    return (signed char)(0);
}

static unsigned char f4(short a0, long a1, unsigned char a2)
{
    unsigned char i1, i2, i3, i4;
    return (unsigned char)(0);
}

static signed char f5(signed char a0, long a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    return (signed char)(1);
}

static long f6(short a0, signed char a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    return (long)(((unsigned long)(t_s16[(0) & 3]) ^ (unsigned long)(1)));
}

static signed char f7(long a0, short a1, unsigned long a2)
{
    unsigned short v0 = (unsigned short)0x7fffffffUL;
    signed char v1 = (signed char)4660;
    unsigned long v2 = (unsigned long)128;
    unsigned char i1, i2, i3, i4;
    t_u32[(((unsigned char)(g_u16[0]) - (unsigned char)(t_s32[(((unsigned long)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(1) >> 2) & 15) << 8) + (((unsigned short)(0x12345UL) >> 2) & 255)]) & 3]) ^ (unsigned long)(0xdeadbeefUL))) & 3]))) & 3] = (unsigned long)(((unsigned char)(((unsigned short)(t_u8[(f5((*p_u16), t_u16[(((unsigned short)(v2) / ((unsigned short)((*p_u16)) | 1))) & 3], t_u16[(f0(((unsigned long)(g_u16[2]) == (unsigned short)(0x80000000UL)), v2, 0)) & 3])) & 3]) << ((g_u8[2]) & 15))) ^ (unsigned char)(f0(3, ((0x10000UL) && (g_s16[1])), 0x7fffffffUL))));
    v0 = (unsigned short)(f6(32768, 2, 32768));
    return (signed char)(f1(g_u8[0], ((unsigned char)(1) != (long)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((a1) ? (t_u8[(((unsigned char)(t_u32[(((unsigned short)(v2) >> (((*p_u16)) & 15))) & 3]) - (unsigned char)(g_s8[3]))) & 3]) : (g_s16[1]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a1) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(0x10000UL))) >> 2) & 15) << 8) + (((unsigned short)(((0x8000U) ? (255) : (a2))) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 255)]) & 3])), 7));
}

static unsigned char f8(unsigned short a0, unsigned char a1, unsigned short a2)
{
    short v0 = (short)0x12345UL;
    signed char v1 = (signed char)3;
    unsigned long v2 = (unsigned long)0;
    unsigned char i1, i2, i3, i4;
    t_u32[(f1(t_u32[(((unsigned short)(4660) & (unsigned short)(t_s8[(g_s16[3]) & 3]))) & 3], 300, ((unsigned char)(a1) * (unsigned char)(t_s16[(g_u16[1]) & 3])))) & 3] = (unsigned long)(f6(a0, f6((0), ((g_s32[1]) && (a2)), 0), f4(2, ((unsigned char)(t_s16[(((unsigned long)(v2))) & 3]) * (unsigned char)(g_u16[2])), ((long)(a1)))));
    t_s32[(f2((0), 1, 200)) & 3] = (long)((unsigned long)t_s32[(f2(((unsigned short)((*p_u8)) / ((unsigned short)(v0) | 1)), 1, 200)) & 3] | (unsigned long)(f6((*p_u8), 200, 0)));
    v1 = (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(t_u16[(((unsigned char)(t_s16[((~(unsigned long)(t_s16[(0x7fffffffUL) & 3]))) & 3]) * (unsigned char)(0x12345UL))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(a2) | (unsigned long)(t_u32[(((unsigned short)(a1) & (unsigned short)(g_s8[2]))) & 3]))) >> 2) & 255)]);
    if (((t_s16[(0) & 3]) ? (1) : (((unsigned long)(v2) & (unsigned long)((*p_u16)))))) {
        if (((unsigned char)(((signed char)(a1) < (long)((*p_u32)))) ^ (unsigned char)(f5(3, (*p_u32), 1)))) {
            a1 = (unsigned char)(((unsigned char)(f3(3, (0), ((unsigned short)(0) - (unsigned short)(t_s32[(((unsigned long)(v2) | (unsigned long)(v0))) & 3]))))));
        } else {
            t_u8[(f3(((unsigned long)((*p_u32)) | (unsigned long)((*p_u8))), v1, 100)) & 3] = (unsigned char)(0);
        }
    } else {
    }
    return (unsigned char)(a2);
}

static unsigned short f9(unsigned short a0, unsigned long a1, signed char a2)
{
    short v0 = (short)7;
    unsigned short v1 = (unsigned short)0xffffU;
    unsigned long v2 = (unsigned long)0x8000U;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        g_s16[0] = (short)(((short)(((unsigned char)(v2) << ((v2) & 7))) >> ((f4(g_u32[1], 256, t_s32[(g_s8[3]) & 3])) & 15)));
    }
    (*p_u32) &= (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((-(unsigned short)(g_s8[2]))) >> 2) & 15) << 8) + (((unsigned short)(((short)(v1) != (signed char)(t_u32[(((unsigned char)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((255) ? (g_u32[1]) : ((*p_u32)))) >> 2) & 15) << 8) + (((unsigned short)(a0) >> 2) & 255)]) & 3]) >> (((*p_u32)) & 7))) & 3]))) >> 2) & 255)]);
    v0 = (short)((unsigned short)v0 | (unsigned short)(((unsigned long)((*p_u32)) ^ (unsigned long)(f4(((short)(g_u32[3])), t_u16[(((long)(t_s32[(((unsigned short)(v0) - (unsigned short)((*p_u32)))) & 3]) == (unsigned long)(t_u8[(t_s16[(a1) & 3]) & 3]))) & 3], ((unsigned char)(g_u16[1]) | (unsigned char)((*p_u32))))))));
    for (i1 = 0; i1 < 2; i1++) {
        if (((unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(2) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(0) % ((unsigned char)(g_u8[1]) | 1))) >> 2) & 255)]) ^ (unsigned long)(((signed char)(g_u32[3]))))) {
            g_s8[0] = (signed char)(((unsigned short)(f1(((unsigned char)(a1) ^ (unsigned char)(t_s32[(((unsigned char)(127))) & 3])), ((unsigned char)(4660) ^ (unsigned char)(v1)), ((unsigned char)(128) ^ (unsigned char)(a0)))) > (long)(f0(((long)(a0) >> ((t_u8[(((g_u8[0]) ? (a2) : ((*p_u8)))) & 3]) & 31)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)((*p_u8)) > (unsigned short)(t_u16[(((128) ? (g_u32[0]) : (g_s16[3]))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(v2) >> 2) & 255)], ((unsigned char)(0) * (unsigned char)((*p_u8)))))));
        } else {
            v0 = (short)(((signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_s8[2]) ^ (unsigned long)(g_s32[0]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(v2) << ((v0) & 31))) >> 2) & 255)]) <= (unsigned long)((!(unsigned long)(t_u32[(f1(1, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)((*p_u8)) | (unsigned short)(g_u32[0]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(t_u32[(((unsigned short)(a2) ^ (unsigned short)(t_u16[(g_s16[0]) & 3]))) & 3]))) >> 2) & 255)]) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)((*p_u16)) % ((unsigned char)((*p_u32)) | 1))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(v0) >> 2) & 255)], ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(v0) & (unsigned long)(1))) >> 2) & 15) << 8) + (((unsigned short)((-(unsigned char)(t_s16[(((unsigned long)(a2) & (unsigned long)(g_s16[0]))) & 3]))) >> 2) & 255)])) & 3])))));
            (*p_u16) = (unsigned short)(((unsigned long)(((g_s32[2]) ? (g_u8[0]) : (256))) << ((((unsigned char)(t_u16[(((unsigned char)(0xffffffffUL) << ((a0) & 7))) & 3]) * (unsigned char)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(7) == (unsigned char)(a1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0xdeadbeefUL) >> 2) & 15) << 8) + (((unsigned short)(32767) >> 2) & 255)]) >> 2) & 255)]) & 3]))) & 31)));
        }
        t_u16[(((long)(a1))) & 3] = (unsigned short)(f4(f6(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s32[(((unsigned char)(0x7fffffffUL) - (unsigned char)(2))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)((*p_u8)) >> (((*p_u16)) & 15))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(v2) - (unsigned char)(a0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)((*p_u32)) | (unsigned char)(v1))) >> 2) & 255)]) >> 2) & 255)], 200, 7), f5(t_u32[(((short)(0x10000UL) >> ((a2) & 15))) & 3], 0x8000U, 32767), f4(200, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(t_s32[(((unsigned char)((*p_u8)))) & 3]) & (unsigned long)(v1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(255) | (unsigned char)(a1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(v0) + (unsigned short)(2))) >> 2) & 255)]) >> 2) & 255)], 0)));
        g_s8[1] = (signed char)(f1(300, 3, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u16[0]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(0x12345UL))) >> 2) & 255)]));
    }
    (void)f6(f5((*p_u16), 0xffffU, 0x12345UL), 128, a2);
    t_u8[(((unsigned char)(t_u16[(((unsigned short)(127) | (unsigned short)((*p_u16)))) & 3]) * (unsigned char)(0x80000000UL))) & 3] += (unsigned char)(f6(300, 0, ((long)(g_u8[1]) >> ((g_u32[3]) & 31))));
    return (unsigned short)(g_s8[2]);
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
    for (j = 0; j < 40; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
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
        fz_res[j * 10 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (unsigned short)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((long)fz_in[j][3], (unsigned char)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((short)fz_in[j][6], (long)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((unsigned char)fz_in[j][9], (signed char)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((short)fz_in[j][12], (long)fz_in[j][13], (unsigned char)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (long)fz_in[j][16], (long)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((short)fz_in[j][18], (signed char)fz_in[j][19], (unsigned long)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((long)fz_in[j][21], (short)fz_in[j][22], (unsigned long)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned short)fz_in[j][24], (unsigned char)fz_in[j][25], (unsigned short)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((unsigned short)fz_in[j][27], (unsigned long)fz_in[j][28], (signed char)fz_in[j][29]);
        fz_emp[j * 10 + 9] = fz_empreinte();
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
