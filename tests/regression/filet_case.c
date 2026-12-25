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
    {0x6e21UL, 0x331UL, 0x8e74UL, 0x8000eb41UL, 0x2e8bUL, 0x8a66UL, 0xb30UL, 0x1c9ceUL, 0x1073dUL, 0xce41UL, 0xe9f8UL, 0x676bUL, 0xee35UL, 0xf24bUL, 0x19ed1UL, 0x2c79UL, 0xa5ccUL, 0x7fffe13fUL, 0x917cUL, 0xdead4e21UL, 0xae49UL, 0x10e73UL, 0x5966UL, 0xdeade565UL, 0x7fff39d8UL, 0x490UL, 0xd567UL, 0x686cUL, 0xe40dUL, 0xeb08UL},
    {0x458fUL, 0x1702UL, 0x57b8UL, 0x7e95UL, 0x1afc8UL, 0x7fffac5aUL, 0x3a54UL, 0x6378UL, 0x5363UL, 0xc051UL, 0x7fff5027UL, 0x5dceUL, 0x78c2UL, 0x7e0cUL, 0x23b5UL, 0xffffe837UL, 0x9474UL, 0xdeadc169UL, 0xc79bUL, 0x83dfUL, 0x1afd2UL, 0x800091e0UL, 0x46eeUL, 0xffff0a22UL, 0x115a8UL, 0x1431UL, 0xb39eUL, 0xe93fUL, 0xf434UL, 0x6407UL},
    {0x1286UL, 0x2903UL, 0x29d4UL, 0xac81UL, 0x95b5UL, 0x800011fbUL, 0xa05UL, 0xfaebUL, 0x620fUL, 0xbdfUL, 0x69daUL, 0xf9e7UL, 0x205UL, 0x6869UL, 0xffff4551UL, 0xbfb3UL, 0x1b20aUL, 0xc3f5UL, 0x1e035UL, 0xdeaddae0UL, 0x87eeUL, 0xd13aUL, 0xffff19ceUL, 0xc4bbUL, 0xffff37b0UL, 0x17685UL, 0x8000088bUL, 0x629cUL, 0x9e3eUL, 0x8e74UL},
    {0x1ced3UL, 0x7fff8cfcUL, 0x9a56UL, 0xdead5686UL, 0x8a69UL, 0x49abUL, 0x66f1UL, 0x80003b86UL, 0xa520UL, 0x9c4UL, 0x7fff6ffdUL, 0x2fb5UL, 0xca14UL, 0xecfUL, 0x516bUL, 0xbdd7UL, 0x8000f223UL, 0x108f1UL, 0x25f8UL, 0x1c3cUL, 0xba41UL, 0x218dUL, 0xb106UL, 0x1ed33UL, 0x1d5adUL, 0xd305UL, 0x84e6UL, 0xe137UL, 0x4ad0UL, 0x36UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xa8699cbdUL, 0xb5f7c6a3UL, 0xe6cc4a76UL, 0xb8b97688UL, 0x85159225UL, 0x69eeb53bUL, 0x96604969UL, 0x68f0a4a6UL, 0x2bb2a24aUL, 0x5f6337d7UL, 0xee7b7f31UL, 0xbb0b0a54UL, 0x10d43f01UL, 0x6c0685caUL, 0xb3f81937UL, 0xa1209d4bUL, 0x5a132e80UL, 0xc5f0841aUL, 0x367df97dUL, 0xf8bf5b04UL, 0xcb271f1dUL, 0xdf4c1315UL, 0x654cf6f7UL, 0xd582e4beUL, 0x770ac267UL, 0xa89b9614UL, 0x82ad02daUL, 0x7be5c533UL, 0xdcab427dUL, 0x147a08cUL, 0x23aa1c9fUL, 0xe402c1faUL, 0xd976d9cUL, 0xc7f8cc59UL, 0xfba3f556UL, 0x35827cadUL, 0x67fff444UL, 0x80538241UL, 0xbf0fde41UL, 0xcf35214eUL, 0xda569602UL, 0x73d5ffdaUL, 0x82aac85dUL, 0x93cedf5UL, 0x8ebf5ed4UL, 0x98716948UL, 0x578cb20dUL, 0xd45bccf4UL},
    {0x4d562042UL, 0x497b0434UL, 0x9f95acbbUL, 0xfac283e2UL, 0x98aabaf3UL, 0x311c95cUL, 0x372397ddUL, 0xe26ce222UL, 0x6bbacd1fUL, 0xd5fd34f5UL, 0x44a89199UL, 0x5689a76fUL, 0x5a8979bdUL, 0x483c0e1fUL, 0x9a628f94UL, 0x130b6deUL, 0x416ea186UL, 0x3ed6f2caUL, 0x98ee8dc4UL, 0x384ce7c4UL, 0x5deb790aUL, 0xbf7c9d9aUL, 0x3145e63bUL, 0xafe37e70UL, 0x26049ba3UL, 0x52b641e4UL, 0x107f7f6eUL, 0xe5ca0936UL, 0xfaa937efUL, 0x47b33d7fUL, 0xd17eca3dUL, 0xb3abfe2fUL, 0xc00d49e8UL, 0xff845e3aUL, 0x59428b97UL, 0xe57a7306UL, 0xb342a998UL, 0x9a2b45f8UL, 0x7deecfb4UL, 0xf82cf2cbUL, 0x5c19f812UL, 0x7d5853a2UL, 0x57367c2fUL, 0x9999d7d4UL, 0xc352b1b1UL, 0x4e07421fUL, 0x773a59bUL, 0x3cf1e86eUL},
    {0xeebb31a5UL, 0x402275daUL, 0x8509fa0UL, 0xa1f14748UL, 0x777fe3c5UL, 0x548301f8UL, 0xb7f1f1c8UL, 0x5203f05bUL, 0x6b48f27fUL, 0x42c93874UL, 0x73bf2b3eUL, 0x8648574UL, 0xb6d02644UL, 0x9da86458UL, 0x1758a5b6UL, 0xcf0737c7UL, 0x992f70c0UL, 0xf2d28237UL, 0x103194d8UL, 0x7683c16UL, 0x83f1197cUL, 0xe0f9f7daUL, 0x9bc61520UL, 0xd01863efUL, 0x3f3f7400UL, 0xe579cebdUL, 0xc01a47c7UL, 0xabfd5762UL, 0x565c690bUL, 0x7bb1c627UL, 0x735aaf04UL, 0xcfc6764cUL, 0xe05087d3UL, 0x6914ada6UL, 0xd5480169UL, 0x15a8d19cUL, 0x8f93e258UL, 0x4fea9977UL, 0xb7087020UL, 0xe8d7a3b1UL, 0xef3fa5c0UL, 0x6f4de7a2UL, 0x6212482aUL, 0xa30fa7f5UL, 0x267556bUL, 0xee3db263UL, 0xb8924020UL, 0xda192420UL},
    {0x8eb6b1f6UL, 0xa451e535UL, 0xf2d88184UL, 0x432ea83cUL, 0x1bc4f329UL, 0x83472e2eUL, 0xe7898036UL, 0x41e219cUL, 0x2eef28fcUL, 0x3ce9c352UL, 0xddf601d6UL, 0xa791ac34UL, 0x7c7e31c7UL, 0x40030e8cUL, 0x6782032dUL, 0x7b5e0069UL, 0x9ba4991eUL, 0x6009c40cUL, 0xa605507cUL, 0x591921bbUL, 0xaa8d0740UL, 0x1fefc927UL, 0x89cc64f5UL, 0x823b9f98UL, 0x3b2cf6b6UL, 0x1e196d3eUL, 0xa1059f1aUL, 0x5f94eeafUL, 0x5e1437aUL, 0x36894ba4UL, 0x1b050339UL, 0xf90b5829UL, 0x6a7786beUL, 0xf73bbc4cUL, 0x510fffd5UL, 0x636b78afUL, 0x8395a545UL, 0xf320c019UL, 0x478b2a78UL, 0x612e76a6UL, 0xaf693828UL, 0xd51cc0c0UL, 0x6be45967UL, 0xa7ffd1fdUL, 0x9ce5d543UL, 0x3c696283UL, 0xd9a8728dUL, 0x328177a9UL},
};

static unsigned short f0(unsigned long a0, signed char a1, unsigned long a2);
static unsigned short f1(unsigned long a0, unsigned short a1, signed char a2);
static short f2(signed char a0, unsigned long a1, unsigned char a2);
static short f3(unsigned char a0, signed char a1, unsigned long a2);
static unsigned short f4(long a0, signed char a1, unsigned long a2);
static short f5(unsigned long a0, unsigned char a1, unsigned short a2);
static unsigned long f6(long a0, short a1, signed char a2);
static long f7(unsigned char a0, short a1, unsigned long a2);
static unsigned long f8(short a0, unsigned short a1, signed char a2);
static unsigned long f9(long a0, unsigned short a1, unsigned short a2);

static unsigned short f0(unsigned long a0, signed char a1, unsigned long a2)
{
    signed char v0 = (signed char)128;
    unsigned char i1, i2, i3, i4;
    if (((unsigned short)(a0) >> ((t_s32[(a1) & 3]) & 15))) {
        t_s16[(((unsigned short)(t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_u32[2]) - (unsigned short)(0x10000UL))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a0) / ((unsigned char)(0x8000U) | 1))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(0x80000000UL) % ((unsigned short)(g_u8[1]) | 1))) >> 2) & 255)]) & 3]) * (unsigned short)(g_s16[2]))) & 3] = (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(3) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a0) - (unsigned short)(t_s8[(((unsigned short)(0x12345UL) * (unsigned short)(t_s16[(((unsigned short)(g_u8[3]) + (unsigned short)((*p_u16)))) & 3]))) & 3]))) >> 2) & 255)]);
    }
    return (unsigned short)(((unsigned short)((*p_u16))));
}

static unsigned short f1(unsigned long a0, unsigned short a1, signed char a2)
{
    unsigned long v0 = (unsigned long)128;
    unsigned char i1, i2, i3, i4;
    if (a1 == 2) return 0xffffffffUL;
    a0 = (unsigned long)(((unsigned long)(4660) == (unsigned short)(((long)(g_u8[2])))));
    g_u8[0] = (unsigned char)(((long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((a1) ? (t_u16[(((unsigned short)(g_u32[1]))) & 3]) : (t_s8[(((unsigned short)(g_s16[0]) ^ (unsigned short)(t_u16[(((unsigned short)((*p_u32)) ^ (unsigned short)(0xffffU))) & 3]))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(4660) * (unsigned char)(a2))) >> 2) & 255)]) >> ((t_u32[(0x8000U) & 3]) & 31)));
    if (t_u8[(((a0) || (g_s32[3]))) & 3]) {
        g_s8[1] = (signed char)(g_u8[1]);
    }
    return (unsigned short)(((unsigned char)(t_s16[(((unsigned short)(g_s16[3]) + (unsigned short)(g_s32[0]))) & 3]) ^ (unsigned char)(4660)));
}

static short f2(signed char a0, unsigned long a1, unsigned char a2)
{
    short v0 = (short)127;
    unsigned char i1, i2, i3, i4;
    g_u16[1] = (unsigned short)(((unsigned short)(0x7fffffffUL) >= (unsigned short)(((short)(g_u32[1])))));
    return (short)(((unsigned short)(a2) & (unsigned short)(g_s32[2])));
}

static short f3(unsigned char a0, signed char a1, unsigned long a2)
{
    short v0 = (short)256;
    unsigned char i1, i2, i3, i4;
    if (a1 == 0) return a0;
    g_s16[2] = (short)(((unsigned char)(((short)(g_u8[1]) < (long)((*p_u8)))) / ((unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(a0) >> ((t_u8[(((unsigned short)(a1) / ((unsigned short)(3) | 1))) & 3]) & 7))) >> 2) & 15) << 8) + (((unsigned short)(t_u8[(((unsigned char)(v0) / ((unsigned char)(g_s16[0]) | 1))) & 3]) >> 2) & 255)]) | 1)));
    t_s16[(((unsigned short)(a2) >> ((t_u32[((-(unsigned short)(a1))) & 3]) & 15))) & 3] = (short)((*p_u16));
    if (a2) {
        a1 = (signed char)(((unsigned short)(((unsigned long)(a0) | (unsigned long)(t_u8[(g_s16[1]) & 3]))) > (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u32[3]) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(3) >> (((*p_u32)) & 7))) >> 2) & 255)])));
    } else {
        a1 = (signed char)(((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((a1) ? (a2) : ((*p_u8)))) >> 2) & 15) << 8) + (((unsigned short)(128) >> 2) & 255)]) / ((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0x8000U) >> 2) & 15) << 8) + (((unsigned short)(4660) >> 2) & 255)]) | 1)));
    }
    return (short)(((unsigned short)((*p_u32)) >> ((a2) & 15)));
}

static unsigned short f4(long a0, signed char a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)0x12345UL;
    unsigned char i1, i2, i3, i4;
    t_s32[(((unsigned short)(a0) ^ (unsigned short)(a1))) & 3] = (long)(((g_u8[0]) ? (((unsigned long)((*p_u16)) - (unsigned long)((*p_u16)))) : (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(0x10000UL) / ((unsigned char)(a0) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((g_s8[1]) ? (a2) : (g_u32[1]))) >> 2) & 255)])));
    (*p_u16) = (unsigned short)(0x80000000UL);
    if (a1) {
        g_u16[1] = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(0xffffU) < (short)((*p_u32)))) >> 2) & 15) << 8) + (((unsigned short)(a1) >> 2) & 255)]);
    }
    return (unsigned short)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s32[(a1) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(0x12345UL) % ((unsigned char)(1) | 1))) >> 2) & 255)]) & 3]);
}

static short f5(unsigned long a0, unsigned char a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)7;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned char)(((unsigned long)(((g_s8[3]) || (v0))) ^ (unsigned long)(((long)(g_s32[3]) == (unsigned long)(127)))));
    a1 = (unsigned char)(((unsigned long)(g_s16[2]) << ((((unsigned short)(g_u16[1]) + (unsigned short)(v0))) & 31)));
    if ((~(unsigned short)(g_s32[3]))) {
        t_s16[(((short)(v0))) & 3] = (short)(((unsigned short)(g_u8[0]) * (unsigned short)(((unsigned char)(a0) * (unsigned char)(a1)))));
    }
    return (short)(((unsigned char)(3) ^ (unsigned char)(7)));
}

static unsigned long f6(long a0, short a1, signed char a2)
{
    unsigned char v0 = (unsigned char)4660;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)(((unsigned short)(0x7fffffffUL) >> (((-(unsigned char)(t_u16[(t_u16[((*p_u16)) & 3]) & 3]))) & 15)));
    g_u16[2] = (unsigned short)(t_u8[(g_u32[3]) & 3]);
    return (unsigned long)(((short)(g_s16[0]) >> ((g_u32[2]) & 15)));
}

static long f7(unsigned char a0, short a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)0x8000U;
    unsigned char v1 = (unsigned char)0xffffU;
    unsigned short v2 = (unsigned short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    a0 = (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(7) >> 2) & 15) << 8) + (((unsigned short)(((long)((*p_u8)) == (signed char)(t_u8[((*p_u8)) & 3]))) >> 2) & 255)]);
    for (i1 = 0; i1 < 3; i1++) {
        g_s8[2] = (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0x8000U) >> 2) & 15) << 8) + (((unsigned short)(((short)(t_u32[(a1) & 3]))) >> 2) & 255)]);
        if (f6((!(unsigned long)(v0)), v0, ((g_s16[2]) || (a0)))) {
            g_s16[1] = (short)(((signed char)(f2(((unsigned long)(a0) & (unsigned long)(g_u8[2])), 3, ((unsigned char)(g_u16[0]) >> ((t_s16[(v0) & 3]) & 7)))) >> ((f6(3, ((unsigned short)(0x10000UL) < (long)(1)), 300)) & 7)));
            g_u16[2] = (unsigned short)(f3(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(a0) > (signed char)(a1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a1) / ((unsigned short)(0) | 1))) >> 2) & 255)], ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a1) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a2) * (unsigned short)(t_u8[(((unsigned short)(a1) >= (unsigned long)(0x10000UL))) & 3]))) >> 2) & 255)], ((short)(v2))));
            a0 = (unsigned char)(f0((~(unsigned long)(255)), ((unsigned char)(g_u32[2]) - (unsigned char)(g_u32[1])), 1));
        } else {
            g_u8[0] = (unsigned char)(0xffffU);
            t_s8[(t_u8[(f6(1, g_u32[0], 3)) & 3]) & 3] = (signed char)(((unsigned short)((-(unsigned char)(t_s16[(((unsigned short)(t_u32[((*p_u16)) & 3]) * (unsigned short)(g_u16[0]))) & 3]))) << ((((unsigned long)(v0) << (((*p_u8)) & 31))) & 15)));
        }
        if ((-(unsigned char)((-(unsigned long)(5))))) {
            v2 = (unsigned short)(f3(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(g_u16[1]) >> ((v2) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s16[0]) >> 2) & 15) << 8) + (((unsigned short)(t_u16[(((unsigned long)(v2) & (unsigned long)(t_s8[(((unsigned char)(255) % ((unsigned char)((*p_u8)) | 1))) & 3]))) & 3]) >> 2) & 255)]) >> 2) & 255)], ((unsigned char)(v1) / ((unsigned char)(127) | 1)), (-(unsigned char)(g_s32[3]))));
            (*p_u8) = (unsigned char)((!(unsigned long)(f4(32768, ((unsigned long)(g_u8[0]) <= (short)(g_u8[3])), 0x80000000UL))));
            t_u32[(0xdeadbeefUL) & 3] = (unsigned long)(((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((-(unsigned short)(g_u16[0]))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(t_u8[(((g_u32[3]) && (t_u32[(((unsigned long)((*p_u16)))) & 3]))) & 3]) >> ((t_s32[(((unsigned char)(v0) << ((t_u16[(((short)(0x10000UL) <= (long)(t_s16[(((unsigned short)(g_u16[3]) + (unsigned short)(g_u8[2]))) & 3]))) & 3]) & 7))) & 3]) & 7))) >> 2) & 255)]) % ((unsigned short)(f2(200, a0, ((signed char)(v1) <= (long)(v0)))) | 1)));
        } else {
            g_s16[0] = (short)(f4(((unsigned char)(128) - (unsigned char)((*p_u8))), 3, 0));
            g_u16[0] = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v0) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_u8[2]) ^ (unsigned short)(a1))) >> 2) & 255)]);
        }
    }
    t_s16[((!(unsigned char)(0x12345UL))) & 3] = (short)(v0);
    g_u32[3] ^= (unsigned long)(((long)(f3(((unsigned short)(g_s16[3]) > (short)(v1)), ((unsigned char)(t_u8[(((unsigned char)(t_s32[(((unsigned short)(t_s8[(((unsigned char)(g_u16[1]) | (unsigned char)(g_u16[1]))) & 3]))) & 3]) - (unsigned char)(t_u16[(((signed char)(g_s8[0]))) & 3]))) & 3]) != (unsigned short)(t_u32[(t_u16[(((unsigned long)((*p_u16)) != (signed char)(g_s16[0]))) & 3]) & 3])), ((unsigned char)(t_s8[(g_s8[2]) & 3]) == (unsigned char)(t_u8[(((unsigned short)(t_s32[(((unsigned short)(g_u32[3]) - (unsigned short)(0xffffffffUL))) & 3]) + (unsigned short)(g_s32[3]))) & 3])))) >> ((g_u8[3]) & 31)));
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)((*p_u16)) + (unsigned long)(1))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(0xffffffffUL))) >> 2) & 255)]) {
    } else {
    }
    return (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s8[3]) >> 2) & 15) << 8) + (((unsigned short)(a2) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)((~(unsigned long)(t_s8[(((unsigned short)(v1) % ((unsigned short)((*p_u8)) | 1))) & 3]))) >> 2) & 255)]);
}

static unsigned long f8(short a0, unsigned short a1, signed char a2)
{
    signed char v0 = (signed char)0x7fffffffUL;
    unsigned short v1 = (unsigned short)4660;
    unsigned long v2 = (unsigned long)1;
    unsigned char i1, i2, i3, i4;
    if (f3(((long)(255) >> ((1) & 31)), 1, ((short)(g_u8[0]) >> ((3) & 15)))) {
        g_s32[0] = (long)((unsigned long)g_s32[0] | (unsigned long)(((((short)(g_u16[1]) >> ((127) & 15))) ? (f6(g_u32[1], ((unsigned short)(a1) | (unsigned short)(t_u8[(((unsigned short)(a1) + (unsigned short)((*p_u32)))) & 3])), 3)) : (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s16[(((unsigned short)(g_u16[2]) == (short)(t_s8[(((unsigned short)(t_u32[(a1) & 3]) >> ((t_s8[(a0) & 3]) & 15))) & 3]))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)((*p_u8)) >> ((v2) & 31))) >> 2) & 15) << 8) + (((unsigned short)((*p_u16)) >> 2) & 255)]) >> 2) & 255)]))));
        (*p_u16) = (unsigned short)(4660);
        t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(0xffffffffUL) >> ((t_s8[(((unsigned short)(g_s16[3]) > (unsigned short)(g_u16[0]))) & 3]) & 31))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_u8[0]) * (unsigned short)(t_s32[(((unsigned char)(5))) & 3]))) >> 2) & 255)]) & 3] += (unsigned char)(((((unsigned char)(g_s32[2]) > (unsigned char)(g_u8[0]))) || (f4(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(v0) - (unsigned long)(32767))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(256) / ((unsigned char)(0xdeadbeefUL) | 1))) >> 2) & 255)], ((unsigned char)(32767) + (unsigned char)(g_u16[3])), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(256) - (unsigned long)(t_s16[(g_u32[0]) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(2) >> ((127) & 15))) >> 2) & 255)]))));
    } else {
        t_s8[(((short)(a0))) & 3] = (signed char)(v1);
        g_u16[3] = (unsigned short)(f2(f6(a0, g_s16[2], 0x8000U), ((unsigned char)(v1) >> ((t_u16[(((unsigned long)(127) < (unsigned short)(g_u16[0]))) & 3]) & 7)), f5(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(v2) == (short)((*p_u16)))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(32767) >> ((a2) & 7))) >> 2) & 255)], ((unsigned long)(v2) + (unsigned long)(a0)), 7)));
    }
    (*p_u8) = (unsigned char)(((unsigned char)(f0(0, ((signed char)((*p_u32)) > (unsigned long)(0x12345UL)), ((32767) && (a2)))) / ((unsigned char)(((unsigned char)(t_u16[(f2(t_u16[(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(t_s16[(v0) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(0xffffU) & (unsigned short)(v1))) >> 2) & 255)]) & 3]) & 3], (!(unsigned long)(4660)), 2)) & 3]) + (unsigned char)(g_u8[3]))) | 1)));
    g_s32[0] = (long)(f5(((unsigned char)(a0) ^ (unsigned char)(v1)), 0, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v0) >> 2) & 15) << 8) + (((unsigned short)(g_u16[3]) >> 2) & 255)]));
    a2 = (signed char)(((short)(f6(32768, 0x12345UL, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s32[(((unsigned short)((*p_u8)) * (unsigned short)((*p_u32)))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_s16[(((unsigned char)(v1) == (unsigned char)(t_s16[((~(unsigned long)(t_u16[(g_s8[0]) & 3]))) & 3]))) & 3]) | (unsigned short)(g_s16[0]))) >> 2) & 15) << 8) + (((unsigned short)(g_s8[1]) >> 2) & 255)]) >> 2) & 255)])) >> (((*p_u32)) & 15)));
    v0 = (signed char)(((short)(((unsigned short)(v1) + (unsigned short)(0x12345UL))) > (long)(((short)(a2) > (long)(g_u32[1])))));
    for (i1 = 0; i1 < 3; i1++) {
        p_u32 = &t_u32[((*p_u16)) & 3];
        t_s32[(((short)(0xffffU) >> ((t_s16[(((long)(g_s8[0]))) & 3]) & 15))) & 3] = (long)((unsigned long)t_s32[(((short)(0xffffU) >> ((t_s16[(((long)(g_s8[0]))) & 3]) & 15))) & 3] + (unsigned long)(f4(((unsigned short)((*p_u32)) < (unsigned char)(128)), 300, 100)));
        g_u16[3] = (unsigned short)(0x8000U);
    }
    return (unsigned long)(a0);
}

static unsigned long f9(long a0, unsigned short a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)5;
    unsigned short v1 = (unsigned short)0x7fffffffUL;
    short v2 = (short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    g_u8[3] = (unsigned char)(((unsigned short)(f1(((unsigned char)(0x7fffffffUL) ^ (unsigned char)(v0)), 32768, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((-(unsigned short)(v0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_u32[((-(unsigned long)(1))) & 3]) & (unsigned char)(t_u8[(a0) & 3]))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u8[(((unsigned short)(g_s16[3]) * (unsigned short)(a2))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a2) <= (unsigned char)(t_u16[(((t_u32[(((unsigned short)(3) * (unsigned short)(a0))) & 3]) || ((*p_u16)))) & 3]))) >> 2) & 255)]) >> 2) & 255)])) / ((unsigned short)(((unsigned short)(7) + (unsigned short)(0xffffU))) | 1)));
    a1 = (unsigned short)(f6(5, 200, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(v0) - (unsigned long)(g_u16[0]))) >> 2) & 15) << 8) + (((unsigned short)(a0) >> 2) & 255)]));
    for (i1 = 0; i1 < 3; i1++) {
        g_u32[3] = (unsigned long)(v1);
        if (f6(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((0) ? (t_s16[(((unsigned long)(0) | (unsigned long)(a1))) & 3]) : (v2))) >> 2) & 15) << 8) + (((unsigned short)(t_u32[(((unsigned short)(v1) * (unsigned short)((*p_u8)))) & 3]) >> 2) & 255)], t_u32[((*p_u16)) & 3], ((unsigned short)(a2) % ((unsigned short)((*p_u8)) | 1)))) {
            v2 = (short)(f1(((unsigned short)(t_u16[((*p_u32)) & 3])), ((unsigned short)(g_u8[2])), (*p_u32)));
            a0 = (long)(f2(0, 2, ((unsigned short)(g_u8[0]) / ((unsigned short)(t_s32[(((unsigned short)(t_s32[(((short)(g_s32[3]))) & 3]) * (unsigned short)(2))) & 3]) | 1))));
            v1 = (unsigned short)(((unsigned char)(f2(((unsigned char)(t_u8[((-(unsigned long)(v1))) & 3]) << ((g_u16[1]) & 7)), 200, 1)) / ((unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(0x10000UL) >> (((*p_u32)) & 31))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(v0) * (unsigned short)(t_u16[(((unsigned char)(t_u8[(((unsigned short)(g_s16[3]) % ((unsigned short)((*p_u32)) | 1))) & 3]) == (unsigned long)(256))) & 3]))) >> 2) & 255)]) | 1)));
        } else {
            t_s16[(((unsigned char)(g_u32[0]) & (unsigned char)(g_s8[3]))) & 3] = (short)(((unsigned short)(((unsigned long)(t_s16[(((unsigned long)(0x80000000UL) - (unsigned long)(v2))) & 3]) ^ (unsigned long)(a1))) ^ (unsigned short)(f1((*p_u32), 256, ((unsigned char)(a0) << (((*p_u8)) & 7))))));
            t_u32[((-(unsigned short)(7))) & 3] = (unsigned long)(((signed char)(((long)(0xdeadbeefUL))) >> ((((long)(g_s16[0]) >> ((v2) & 31))) & 7)));
        }
    }
    t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_u16[1]) - (unsigned long)(v0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(5) >= (short)(t_s32[(((short)(t_u16[(4660) & 3]) == (unsigned short)((*p_u8)))) & 3]))) >> 2) & 255)]) & 3] = (signed char)((unsigned char)t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_u16[1]) - (unsigned long)(v0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(5) >= (short)(t_s32[(((short)(t_u16[(4660) & 3]) == (unsigned short)((*p_u8)))) & 3]))) >> 2) & 255)]) & 3] | (unsigned char)(((signed char)(((short)(v1))) >> ((f2(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_s16[3]) / ((unsigned short)(32767) | 1))) >> 2) & 15) << 8) + (((unsigned short)(t_u8[(t_u8[(((long)(v0) <= (short)(g_u16[0]))) & 3]) & 3]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(g_u16[1]) >> 2) & 255)], g_u32[1], ((unsigned short)(t_u16[(((0xffffU) ? (t_u8[(255) & 3]) : ((*p_u32)))) & 3]) + (unsigned short)(g_u16[1])))) & 7))));
    return (unsigned long)(((unsigned short)(((unsigned char)((*p_u16)) >> ((g_u16[0]) & 7))) << ((f5(32768, ((unsigned char)(g_u32[3])), ((unsigned long)((*p_u32))))) & 15)));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (signed char)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (unsigned short)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (unsigned long)fz_in[j][7], (unsigned char)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((unsigned char)fz_in[j][9], (signed char)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((long)fz_in[j][12], (signed char)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (unsigned char)fz_in[j][16], (unsigned short)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((long)fz_in[j][18], (short)fz_in[j][19], (signed char)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (short)fz_in[j][22], (unsigned long)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((short)fz_in[j][24], (unsigned short)fz_in[j][25], (signed char)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((long)fz_in[j][27], (unsigned short)fz_in[j][28], (unsigned short)fz_in[j][29]);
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
