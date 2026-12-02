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
    {0x80005fe7UL, 0x1f48cUL, 0x1e4a5UL, 0x9b86UL, 0x9393UL, 0xeb18UL, 0x813UL, 0xfe5fUL, 0x101a3UL, 0xe74eUL, 0x39b5UL, 0x7ffffda3UL, 0xdead6ce7UL, 0x8000b9dcUL, 0xfb77UL, 0xdead75cdUL, 0xe75bUL, 0xdeadeac1UL, 0xee58UL, 0x3abUL, 0xcf4bUL, 0x9d1cUL, 0xbd00UL, 0x1e837UL},
    {0x1a7e8UL, 0x18aa2UL, 0x1571dUL, 0x3370UL, 0xdd59UL, 0x6861UL, 0x12744UL, 0xec2dUL, 0xe19fUL, 0x18c0UL, 0x2cd0UL, 0x802cUL, 0x7fe7UL, 0x77a8UL, 0x80003889UL, 0x1f230UL, 0xb7abUL, 0x26ceUL, 0x69eaUL, 0xd25aUL, 0x1ad53UL, 0x1ef05UL, 0x1a23cUL, 0xb795UL},
    {0xc322UL, 0x4fedUL, 0xb9fUL, 0xecc6UL, 0xffff077aUL, 0x35d7UL, 0x1834dUL, 0x59f7UL, 0x800084a3UL, 0x3297UL, 0x7bd0UL, 0x7fff5de3UL, 0x8000bebaUL, 0xc113UL, 0x7fff2675UL, 0x7fff5431UL, 0x1ca98UL, 0x6971UL, 0x4f30UL, 0xffff5019UL, 0xd12aUL, 0x5913UL, 0xce94UL, 0xfffff793UL},
    {0x80003b3eUL, 0x1beaUL, 0xece5UL, 0x8046UL, 0x1967UL, 0x2c9fUL, 0xacd3UL, 0xbeb0UL, 0x91UL, 0x7fffe35eUL, 0x7fffbe7fUL, 0x1281bUL, 0x1e1ddUL, 0xec16UL, 0x1ce9bUL, 0xdead3668UL, 0xabe5UL, 0x7fffc2faUL, 0x2b7cUL, 0xe7deUL, 0x7fffcc4bUL, 0x9322UL, 0x8fd4UL, 0xb919UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xe247fcc4UL, 0x1314b8b9UL, 0xdb0083a6UL, 0xd9b43f0bUL, 0xee3a32d1UL, 0x13b5bfc1UL, 0xc7235798UL, 0x9a1eb946UL, 0x7bc2a7d0UL, 0xcb7afc90UL, 0x8bebd118UL, 0x74d115d1UL, 0xbce00dc6UL, 0x86875db6UL, 0x9657b986UL, 0xe1b4432UL, 0xbc745db7UL, 0x5035ebfbUL, 0x3dac1dbeUL, 0x7de01484UL, 0x16272256UL, 0x61fe0e33UL, 0x894a3baaUL, 0x1d43f5e8UL, 0xb999bd42UL, 0x7dc25014UL, 0xfdbe155cUL, 0x1833a438UL, 0xbd199348UL, 0xa234f2feUL, 0x836d4bb2UL, 0x88c7135dUL, 0x7fc9bf79UL, 0xb031b48bUL, 0xf4fd041cUL, 0x5791e137UL, 0x9c5d93c4UL, 0x2e8edd13UL, 0x19371c14UL, 0xdbb07928UL, 0xa97b5b8fUL, 0xc190d6a0UL, 0xc8ad0b1aUL, 0x9bb6557fUL, 0xc05f244aUL, 0xfb5d280cUL, 0xe9457f28UL, 0x8e1e577cUL},
    {0x6acbc663UL, 0x3c0ea466UL, 0xb68c816UL, 0x2ed38678UL, 0x3d5d505aUL, 0x103d8267UL, 0x28580bb4UL, 0xd386ba1aUL, 0xc3dbbec9UL, 0xd33f2f58UL, 0x5caf5964UL, 0x2d3b78f1UL, 0xd618e485UL, 0xe5a8da14UL, 0xff7b05f1UL, 0xdb432d54UL, 0xc5be79afUL, 0xcd0980c2UL, 0xdae7fd8bUL, 0xfa0189daUL, 0xf3ec3970UL, 0xc5f07bdcUL, 0x57602ccbUL, 0x4a99db40UL, 0xd775d72aUL, 0x8829349eUL, 0xf4b3ffcfUL, 0xb7413df4UL, 0x78e1aa41UL, 0x44165c0bUL, 0xe861d96dUL, 0x7e8af990UL, 0x7e217eddUL, 0xe8069bb9UL, 0x90f1c9bcUL, 0x28f1ded3UL, 0xa195db4cUL, 0x829c1cc5UL, 0x8032417fUL, 0x789488eUL, 0xd1f414d1UL, 0x145184b3UL, 0x8d84747dUL, 0xd839008bUL, 0x8b9fbf80UL, 0xe75235fbUL, 0x3c7b3908UL, 0x384c9c78UL},
    {0x2a254582UL, 0x9f5ce0bbUL, 0x69cd0428UL, 0x3309b64UL, 0x8c450c2aUL, 0x2d29094dUL, 0xa9c5c95bUL, 0xf77326d5UL, 0xfeec6fbdUL, 0xecaa49c1UL, 0x530f35c5UL, 0xfdd729e1UL, 0x55051abeUL, 0x96f6c375UL, 0xf08a57UL, 0x4eb5e81fUL, 0xaca64ae8UL, 0x71f91c44UL, 0x8ee66da3UL, 0x33838d40UL, 0x3e351623UL, 0xd95b1633UL, 0x78459aa1UL, 0xc60bcac4UL, 0x68c7098cUL, 0x3db54534UL, 0xaa3190bUL, 0x5877a08bUL, 0xea99d809UL, 0x6f7711acUL, 0xc4a86f78UL, 0x3b61c38UL, 0x78c600c4UL, 0x1468934eUL, 0x326a6d88UL, 0xafa456d0UL, 0x8a1d67beUL, 0x280d2e3dUL, 0x9a099155UL, 0xd43bf55eUL, 0xdd5045d8UL, 0xe5ad8f63UL, 0x9510b5faUL, 0x2fb5ba28UL, 0x1275a6d8UL, 0xc8d601c7UL, 0x6c80405eUL, 0xe25efb0fUL},
    {0xdae5b627UL, 0xfa5b7fa7UL, 0x55c31fe8UL, 0xe6b25429UL, 0xa41e02a1UL, 0x67fa37feUL, 0x44418ba9UL, 0xae4dc61eUL, 0x16e1115UL, 0x3f4b96b6UL, 0x1e9a571bUL, 0xed62db31UL, 0xd0d28937UL, 0x5f977842UL, 0x28595396UL, 0x4e5cfb36UL, 0x945a3875UL, 0x1f1d4279UL, 0x678415fUL, 0xaf6af8e2UL, 0xf8112e84UL, 0xb11b554eUL, 0x821ebb1aUL, 0x436b616fUL, 0x9ab0c4aeUL, 0xd10096a5UL, 0x97d234e0UL, 0x7dae96acUL, 0xcca1dbc5UL, 0xc79891ebUL, 0x9b7e79bbUL, 0xb126d07UL, 0xeda49525UL, 0x64c167aUL, 0x9f4e1972UL, 0x505212c0UL, 0xfb143ee0UL, 0xd7c5fe76UL, 0x1a94d39UL, 0x995ae577UL, 0xabb41cf0UL, 0x95b42665UL, 0x1ed93ffeUL, 0xdc4caee2UL, 0x3fb58ceeUL, 0x74da266eUL, 0xf1e0d182UL, 0x738fbe5UL},
};

static unsigned long f0(unsigned short a0, signed char a1, unsigned long a2);
static unsigned short f1(long a0, unsigned short a1, short a2);
static unsigned char f2(unsigned short a0, long a1, short a2);
static unsigned long f3(short a0, unsigned char a1, unsigned char a2);
static unsigned long f4(unsigned char a0, long a1, unsigned char a2);
static long f5(short a0, unsigned char a1, unsigned short a2);
static short f6(long a0, short a1, unsigned char a2);
static short f7(short a0, unsigned char a1, unsigned long a2);

static unsigned long f0(unsigned short a0, signed char a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)4660;
    unsigned char i1, i2, i3, i4;
    a2 = (unsigned long)(((unsigned long)(t_s16[((*p_u32)) & 3]) - (unsigned long)(g_u16[2])));
    v0 = (unsigned char)(((unsigned char)(((unsigned short)(((unsigned short)(5) < (unsigned long)((*p_u32)))) % ((unsigned short)(((unsigned long)(a1) ^ (unsigned long)((*p_u8)))) | 1))) << ((((unsigned char)(0xffffU) + (unsigned char)(((unsigned char)((*p_u16)) << ((t_s16[(((unsigned short)(3) * (unsigned short)(a2))) & 3]) & 7))))) & 7)));
    g_s16[3] = (short)(t_s32[(g_s16[0]) & 3]);
    v0 = (unsigned char)(((unsigned char)(((short)(((unsigned short)(a2) & (unsigned short)(g_s8[0]))) >> ((((v0) ? (g_u32[3]) : (a0))) & 15))) == (short)(((unsigned short)(((unsigned short)(g_s32[1]) >> ((1) & 15))) >> ((((unsigned short)(128))) & 15)))));
    t_u8[(((unsigned short)(v0) / ((unsigned short)((*p_u16)) | 1))) & 3] = (unsigned char)(((unsigned char)(((unsigned long)(((t_u8[(((short)(v0))) & 3]) ? ((*p_u32)) : (t_s16[(((unsigned short)(7) * (unsigned short)(v0))) & 3]))) & (unsigned long)(((short)(7))))) / ((unsigned char)((!(unsigned long)(((unsigned short)(g_u32[0]) - (unsigned short)(g_u8[3]))))) | 1)));
    return (unsigned long)(((unsigned short)(((unsigned short)(t_u16[(((unsigned char)(a1) * (unsigned char)(g_u32[3]))) & 3]) & (unsigned short)(((unsigned char)(g_u8[2]))))) / ((unsigned short)(5) | 1)));
}

static unsigned short f1(long a0, unsigned short a1, short a2)
{
    unsigned short v0 = (unsigned short)4660;
    long v1 = (long)4660;
    long v2 = (long)0x7fffffffUL;
    unsigned long v3 = (unsigned long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    t_s16[(127) & 3] = (short)(0x8000U);
    if (((((long)(0xffffffffUL) >= (short)(t_s16[(((unsigned char)(a2) - (unsigned char)(0xdeadbeefUL))) & 3]))) || (((unsigned long)(3) & (unsigned long)(0x12345UL))))) {
        a2 = (short)(((unsigned short)(((((short)(0xffffU) >> ((g_s16[0]) & 15))) && (((unsigned char)(v2) << ((a1) & 7))))) + (unsigned short)(((unsigned long)(((unsigned short)(4660) | (unsigned short)(g_s16[3]))) | (unsigned long)(((unsigned long)(t_s8[(((unsigned short)(v2) * (unsigned short)(0))) & 3]) << ((g_u32[0]) & 31)))))));
    } else {
        t_u8[(f0(0, g_s16[1], g_u16[3])) & 3] = (unsigned char)(((unsigned char)(((long)(((unsigned short)(t_u16[(((unsigned short)(v2) >> ((256) & 15))) & 3]))) < (signed char)(f0(g_s8[0], g_u16[1], t_s16[(((a2) ? (a2) : (a0))) & 3])))) - (unsigned char)(g_u8[0])));
        t_s8[(((a1) || (t_u32[(((unsigned char)((*p_u16)) >> ((t_s8[(5) & 3]) & 7))) & 3]))) & 3] = (signed char)(((unsigned short)(((unsigned short)(((signed char)(g_u32[2]))) ^ (unsigned short)(((unsigned short)(g_s16[1]) % ((unsigned short)(0xdeadbeefUL) | 1)))))));
    }
    t_s8[(f0(t_s8[(((long)(g_s32[0]) > (short)((*p_u8)))) & 3], t_s8[(((unsigned long)(v3) & (unsigned long)(t_u8[(f0(5, t_u16[(t_s32[(((unsigned long)((*p_u8)))) & 3]) & 3], 0xffffU)) & 3]))) & 3], v0)) & 3] = (signed char)(((((unsigned short)(((unsigned char)(g_s8[0]) >> ((g_u16[0]) & 7))) & (unsigned short)(128))) ? (g_s32[0]) : (((signed char)(((long)(t_u8[(((signed char)(v2) >> ((0x7fffffffUL) & 7))) & 3]) > (signed char)(v0))) != (unsigned long)(v2)))));
    return (unsigned short)((-(unsigned long)(((unsigned char)(((unsigned char)(g_u8[0]) | (unsigned char)(g_u16[1]))) >> ((t_s8[(((unsigned char)(4660) != (unsigned long)(2))) & 3]) & 7)))));
}

static unsigned char f2(unsigned short a0, long a1, short a2)
{
    signed char v0 = (signed char)4660;
    unsigned char v1 = (unsigned char)5;
    unsigned char i1, i2, i3, i4;
    if (((signed char)(g_s16[1]) >> ((((unsigned short)(255) + (unsigned short)(v0))) & 7))) {
        if (t_u16[(((long)(a0) >> ((256) & 31))) & 3]) {
            g_u8[2] = (unsigned char)(((unsigned char)(t_s32[(2) & 3])));
        } else {
            g_s8[1] = (signed char)(((unsigned short)(((signed char)(((unsigned long)(t_s8[(0xdeadbeefUL) & 3]) | (unsigned long)(g_u8[0]))) == (unsigned char)(((signed char)(t_s8[(f0(g_u8[3], t_u8[(f0(g_s16[2], 0xffffU, t_s32[(0) & 3])) & 3], g_s8[0])) & 3]))))) % ((unsigned short)(((unsigned char)(a1) >> ((((g_s32[1]) ? (g_u8[2]) : (t_u32[(((unsigned short)(g_u8[3]) != (unsigned long)(a2))) & 3]))) & 7))) | 1)));
            a1 = (long)(g_s16[3]);
        }
        t_u16[(((unsigned char)(t_s16[(0x80000000UL) & 3]) * (unsigned char)(128))) & 3] ^= (unsigned short)(((unsigned short)(g_u16[0])));
        v0 = (signed char)(((long)((*p_u8)) <= (unsigned long)(4660)));
    } else {
        g_u16[2] = (unsigned short)((-(unsigned short)(((((unsigned char)(t_s8[((*p_u32)) & 3]) ^ (unsigned char)(0))) ? (t_s16[(((unsigned char)((*p_u32)) ^ (unsigned char)(32767))) & 3]) : (((0xdeadbeefUL) ? (v1) : (g_u32[2])))))));
    }
    (*p_u8) = (unsigned char)((*p_u8));
    (void)f0(((unsigned char)(t_s8[(((unsigned short)(a0) / ((unsigned short)(32767) | 1))) & 3]) < (short)(t_u8[(0x8000U) & 3])), ((unsigned char)(g_s8[1]) % ((unsigned char)(a1) | 1)), ((unsigned short)(t_u32[((*p_u16)) & 3]) / ((unsigned short)(256) | 1)));
    if (((short)(((long)(t_u8[(((unsigned short)(g_s8[2]) * (unsigned short)(g_u16[3]))) & 3]) >> ((127) & 31))) == (unsigned char)(((unsigned char)(5) & (unsigned char)(g_s8[2]))))) {
        g_s8[3] = (signed char)(4660);
        t_u8[(a2) & 3] = (unsigned char)(((unsigned short)(((unsigned short)(((unsigned short)(t_s16[(((unsigned short)(g_s8[3]) << (((*p_u16)) & 15))) & 3]) * (unsigned short)(0xdeadbeefUL))) * (unsigned short)(((unsigned char)(127) * (unsigned char)(g_s16[3]))))) << ((((unsigned long)(((unsigned char)(0x7fffffffUL) * (unsigned char)(a2))) | (unsigned long)(((unsigned char)(t_u16[(((unsigned short)(g_s16[3]) ^ (unsigned short)(32767))) & 3]) * (unsigned char)(g_u8[1]))))) & 15)));
    } else {
        g_u32[1] += (unsigned long)(((unsigned long)(((unsigned char)(g_s32[0]) << (((*p_u32)) & 7))) + (unsigned long)(((unsigned long)(a0) - (unsigned long)(t_u32[(((unsigned long)(4660))) & 3])))));
        v1 |= (unsigned char)((*p_u32));
    }
    t_s16[((*p_u8)) & 3] = (short)(((unsigned char)(((long)(((unsigned short)(t_s8[(f1(0xffffffffUL, t_s8[(255) & 3], t_u8[(a0) & 3])) & 3]) & (unsigned short)(t_u32[(g_s32[0]) & 3]))) >> ((127) & 31))) << ((((unsigned long)(((unsigned char)(g_u32[3]) + (unsigned char)(a1))) | (unsigned long)(((signed char)(t_s8[(g_u32[1]) & 3]) >> (((*p_u16)) & 7))))) & 7)));
    for (i1 = 0; i1 < 5; i1++) {
        p_u32 = &t_u32[(((2) ? (g_u8[0]) : (g_s32[0]))) & 3];
    }
    return (unsigned char)(g_s32[0]);
}

static unsigned long f3(short a0, unsigned char a1, unsigned char a2)
{
    signed char v0 = (signed char)0x12345UL;
    signed char v1 = (signed char)0x8000U;
    unsigned char v2 = (unsigned char)0xffffffffUL;
    signed char v3 = (signed char)127;
    unsigned char i1, i2, i3, i4;
    (void)f1(((unsigned long)(t_s8[(((t_s32[(f2(v2, v0, (*p_u16))) & 3]) ? (t_u32[(a0) & 3]) : (5))) & 3]) << (((*p_u16)) & 31)), 0xffffffffUL, ((unsigned long)(7) << ((g_u32[1]) & 31)));
    a0 = (short)((unsigned short)a0 | (unsigned short)(((unsigned char)(0xdeadbeefUL) * (unsigned char)(((g_u16[2]) || (v0))))));
    g_s8[1] = (signed char)(((short)(t_u16[(a2) & 3]) != (short)(((unsigned char)(t_s16[(f1(t_u16[(((unsigned long)(a0) <= (signed char)(t_u32[(((unsigned char)(1) & (unsigned char)(v1))) & 3]))) & 3], v2, v1)) & 3]) % ((unsigned char)(((unsigned long)((*p_u8)) ^ (unsigned long)((*p_u8)))) | 1)))));
    g_u16[1] = (unsigned short)(f1(((((unsigned long)(t_s16[(((t_s32[(t_s32[(((unsigned long)(t_u16[((((*p_u8)) ? (128) : ((*p_u16)))) & 3]) - (unsigned long)(v3))) & 3]) & 3]) ? (g_u32[3]) : (t_u16[(((unsigned short)(g_u8[2]) >> ((t_s16[(a1) & 3]) & 15))) & 3]))) & 3]) << (((*p_u8)) & 31))) ? (((unsigned long)(v3) + (unsigned long)(t_u16[(((long)(2))) & 3]))) : (a0)), ((unsigned long)(((short)(t_u32[(v2) & 3]) >> ((g_u32[0]) & 15))) | (unsigned long)(((unsigned long)(g_u8[3]) ^ (unsigned long)((*p_u32))))), g_s8[1]));
    return (unsigned long)(((short)(g_u8[1]) == (unsigned long)(((unsigned long)(((unsigned short)(a2) == (signed char)(v2))) - (unsigned long)(((unsigned short)(g_s8[2]) >> ((5) & 15)))))));
}

static unsigned long f4(unsigned char a0, long a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)128;
    unsigned long v1 = (unsigned long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    g_s8[2] = (signed char)((*p_u8));
    a0 = (unsigned char)(((f1(((short)(g_u16[1]) < (short)(t_s32[(a1) & 3])), f2(3, 0xdeadbeefUL, 0xffffU), ((unsigned long)(g_u16[1]) < (signed char)(g_s8[3])))) && (((unsigned short)(g_u32[3])))));
    v0 &= (unsigned short)(32767);
    for (i1 = 0; i1 < 5; i1++) {
        v0 = (unsigned short)(a2);
    }
    g_u8[1] &= (unsigned char)(((unsigned short)(((unsigned short)(127) << ((g_u32[3]) & 15))) % ((unsigned short)(f1(t_u32[(((short)((*p_u8)) >> ((t_u16[(g_u32[2]) & 3]) & 15))) & 3], g_s8[2], v0)) | 1)));
    return (unsigned long)(((((short)((*p_u8)) >> ((((unsigned char)(1) << ((t_s16[(127) & 3]) & 7))) & 15))) ? (t_s8[(((unsigned long)((*p_u16)) << ((t_u32[(((t_u8[(f0(t_s32[(f2(0, (*p_u8), t_u8[(((unsigned long)(7) >> ((a1) & 31))) & 3])) & 3], t_s8[(t_s32[(((unsigned char)(0x10000UL) - (unsigned char)(v1))) & 3]) & 3], v0)) & 3]) ? (a0) : (a2))) & 3]) & 31))) & 3]) : (((signed char)(((long)(v1) != (short)(a0))) > (signed char)(((long)(0x12345UL)))))));
}

static long f5(short a0, unsigned char a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)5;
    unsigned char i1, i2, i3, i4;
    t_u8[(((signed char)(4660) > (unsigned char)(v0))) & 3] = (unsigned char)(((((unsigned short)(((unsigned short)(a0) + (unsigned short)(a1))) >> ((((unsigned char)(t_s32[(((unsigned long)(5))) & 3]) * (unsigned char)(g_s8[2]))) & 15))) ? (((unsigned short)(g_u8[1]) % ((unsigned short)(((unsigned char)(g_u16[3]) % ((unsigned char)(g_s32[0]) | 1))) | 1))) : ((*p_u16))));
    a1 = (unsigned char)(((long)(((unsigned long)(((unsigned short)(g_u8[1]) + (unsigned short)(0xffffffffUL))) << ((g_u8[0]) & 31)))));
    g_s32[0] = (long)((unsigned long)g_s32[0] & (unsigned long)(v0));
    (void)f0(g_s16[1], ((unsigned long)(t_u32[((!(unsigned short)(v0))) & 3]) - (unsigned long)(g_s8[1])), ((unsigned short)(g_u32[3]) << ((g_s16[3]) & 15)));
    v0 = (unsigned long)(t_u8[(((long)(g_s8[2]) != (unsigned short)((*p_u32)))) & 3]);
    return (long)(((unsigned char)(((unsigned short)((~(unsigned short)(t_u8[(g_u16[3]) & 3]))) & (unsigned short)(((unsigned short)(2) + (unsigned short)((*p_u8)))))) / ((unsigned char)(((((unsigned char)(0x80000000UL) % ((unsigned char)(a0) | 1))) ? (t_s8[(v0) & 3]) : (((unsigned long)(256) >> ((a2) & 31))))) | 1)));
}

static short f6(long a0, short a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)32767;
    unsigned char v1 = (unsigned char)0x80000000UL;
    unsigned long v2 = (unsigned long)128;
    short v3 = (short)1;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[(((unsigned char)(g_u16[0]) ^ (unsigned char)((*p_u32)))) & 3];
    return (short)(((unsigned short)(t_u32[((-(unsigned long)(a0))) & 3]) << ((a0) & 15)));
}

static short f7(short a0, unsigned char a1, unsigned long a2)
{
    short v0 = (short)3;
    unsigned short v1 = (unsigned short)5;
    unsigned short v2 = (unsigned short)4660;
    unsigned char i1, i2, i3, i4;
    g_s32[2] = (long)(((unsigned char)(((unsigned short)(((unsigned char)(0x8000U) + (unsigned char)(t_u32[(((short)(0x8000U))) & 3]))))) > (unsigned short)((-(unsigned short)(((unsigned long)((*p_u8)) & (unsigned long)(t_u32[(3) & 3])))))));
    if (((unsigned short)(((unsigned long)((*p_u16)) + (unsigned long)(g_s8[1]))) & (unsigned short)(((unsigned char)((*p_u8)) - (unsigned char)(0x10000UL))))) {
        g_s8[1] = (signed char)(((unsigned char)(((unsigned char)(f1(t_u8[(0x7fffffffUL) & 3], 3, a1)) % ((unsigned char)(g_s16[3]) | 1))) ^ (unsigned char)((*p_u32))));
        for (i2 = 0; i2 < 3; i2++) {
            t_s32[(f5(a2, g_u32[1], 5)) & 3] = (long)(f4(((((signed char)(2) >> ((255) & 7))) ? (g_u16[0]) : (((unsigned char)(3) ^ (unsigned char)(g_s16[0])))), ((unsigned short)(f6(32767, 0, 4660)) == (short)((*p_u16))), ((unsigned long)(((unsigned long)(g_s8[2]) << ((a1) & 31))) < (unsigned short)(((unsigned char)(a0) - (unsigned char)((*p_u16)))))));
            a1 = (unsigned char)(((signed char)(((unsigned short)(((unsigned short)(g_u16[3]) - (unsigned short)((*p_u32)))) - (unsigned short)(((signed char)(0) == (short)(0x8000U))))) >> ((((((unsigned long)(a2) - (unsigned long)(v2))) ? (((unsigned short)(a0) + (unsigned short)(128))) : (g_s8[2]))) & 7)));
        }
    } else {
        for (i2 = 0; i2 < 4; i2++) {
            (*p_u16) = (unsigned short)(((unsigned char)(((unsigned char)(((unsigned short)(t_s8[(a1) & 3]) % ((unsigned short)(3) | 1))) % ((unsigned char)(((a1) ? (a1) : (a2))) | 1))) ^ (unsigned char)(((unsigned char)(a2) % ((unsigned char)(f5(g_u32[0], v0, g_s16[0])) | 1)))));
            t_u16[(((unsigned short)((*p_u16)) | (unsigned short)(t_s16[(((unsigned short)(256) + (unsigned short)(t_s16[(((unsigned long)(g_s32[2]) & (unsigned long)((*p_u8)))) & 3]))) & 3]))) & 3] = (unsigned short)(((long)(a1) >> ((((signed char)(((unsigned long)(v0) | (unsigned long)(255))) >> (((!(unsigned char)(v2))) & 7))) & 31)));
        }
    }
    g_u16[0] = (unsigned short)(((unsigned char)(((signed char)(((unsigned short)(t_u16[(((unsigned short)(0))) & 3]) / ((unsigned short)(g_s16[0]) | 1))))) + (unsigned char)(((unsigned short)(v0) | (unsigned short)(((unsigned short)(t_s8[(((unsigned long)(32767) | (unsigned long)(0x10000UL))) & 3]) / ((unsigned short)(a2) | 1)))))));
    g_u16[2] = (unsigned short)(((unsigned char)(((signed char)(g_u16[1]) >= (signed char)(4660))) & (unsigned char)(255)));
    return (short)((-(unsigned short)(((unsigned short)(((unsigned long)(g_u32[1]) & (unsigned long)(g_s16[0]))) * (unsigned short)((!(unsigned char)(t_u32[(((unsigned long)(1) ^ (unsigned long)(127))) & 3])))))));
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
    for (j = 0; j < 1; j++) {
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (signed char)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((long)fz_in[j][3], (unsigned short)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (long)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (unsigned char)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (long)fz_in[j][13], (unsigned char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte(); if (j == 0) break;
        fz_res[j * 8 + 5] = (unsigned long)f5((short)fz_in[j][15], (unsigned char)fz_in[j][16], (unsigned short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((long)fz_in[j][18], (short)fz_in[j][19], (unsigned char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((short)fz_in[j][21], (unsigned char)fz_in[j][22], (unsigned long)fz_in[j][23]);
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
