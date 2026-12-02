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
    {0xbec7UL, 0x8dadUL, 0x15d0UL, 0xe06cUL, 0xea4cUL, 0x1361eUL, 0xce00UL, 0x6bf6UL, 0x1ad0bUL, 0x80001566UL, 0xfe09UL, 0xdead429bUL, 0x194d7UL, 0x1e58UL, 0x258cUL, 0x19cacUL, 0x18c24UL, 0xc768UL, 0x7f16UL, 0x9428UL, 0x8969UL, 0xdead659dUL, 0xbd2cUL, 0x80002bcfUL},
    {0x6c2aUL, 0xe3eeUL, 0x4ec9UL, 0xb9a9UL, 0x136f4UL, 0x9cacUL, 0x53c6UL, 0x4ad3UL, 0x5823UL, 0xe28aUL, 0x10916UL, 0x9a5cUL, 0xb553UL, 0x94aUL, 0x578dUL, 0x80007fc4UL, 0xfccbUL, 0x8000eda2UL, 0x14ef3UL, 0x1ded3UL, 0x1e158UL, 0x5a2UL, 0x1a05UL, 0x95e2UL},
    {0xc687UL, 0x429fUL, 0x9be6UL, 0xe460UL, 0x8000f8d0UL, 0xdead2be8UL, 0x4068UL, 0xca26UL, 0x7fff8380UL, 0x1a82UL, 0x67f7UL, 0x25d5UL, 0xcd30UL, 0x2632UL, 0x861eUL, 0x11797UL, 0x88beUL, 0x9500UL, 0x157b1UL, 0x7b5dUL, 0xac59UL, 0x2a54UL, 0xda72UL, 0xb2d1UL},
    {0xfffffa4dUL, 0xa980UL, 0x80000cdbUL, 0x12a2aUL, 0x28ecUL, 0x117f6UL, 0x6c6bUL, 0x8000a7aeUL, 0x4780UL, 0x977cUL, 0x790fUL, 0x6d80UL, 0x7fff7b40UL, 0xab87UL, 0xdeadb024UL, 0xbdafUL, 0x213eUL, 0x3033UL, 0x2271UL, 0xda31UL, 0x6552UL, 0x1139bUL, 0xed6dUL, 0x8480UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xf7b5bceeUL, 0x6402ec60UL, 0x69b3ba08UL, 0xe3e189deUL, 0xd3b5477cUL, 0xfb7900d8UL, 0x4f9b944fUL, 0x65c8a599UL, 0xb8d18ae3UL, 0xab05a7c6UL, 0x6a39610bUL, 0xfbcc4cbcUL, 0x856f058cUL, 0xada53d00UL, 0x9a7a10c6UL, 0xb820095dUL, 0x78e77cc0UL, 0x42548332UL, 0xf6f4b635UL, 0x49dfafe8UL, 0xb89e343cUL, 0x6673bbdUL, 0x3104764UL, 0xc41d2b1UL, 0xf5d2e67eUL, 0xa2f18be8UL, 0xaf8dfdd5UL, 0xe0d92bbeUL, 0x91ba64fdUL, 0x89200beaUL, 0x3d26f913UL, 0x4c439f58UL, 0xc45cc40fUL, 0x71fbc471UL, 0x973fe02bUL, 0x55d7d61fUL, 0x97f92346UL, 0xbaa333bbUL, 0x60d2cd79UL, 0x54495cbfUL, 0x2afb8af8UL, 0x5b6138abUL, 0x230aa351UL, 0x4d0b6c1aUL, 0x7081c3a5UL, 0x56890b06UL, 0xa7f16244UL, 0xe0078372UL},
    {0xb5f128ffUL, 0x43802517UL, 0xfe99b104UL, 0xfde51107UL, 0x8158ec65UL, 0x29e6edfeUL, 0x53a2ce9eUL, 0xbde5811eUL, 0x5db73659UL, 0x44447e9aUL, 0x3af49dd6UL, 0x85f331b9UL, 0x2e69cab6UL, 0xffd19582UL, 0x68ef1af5UL, 0x62502725UL, 0xb8583bbfUL, 0x7abe4453UL, 0x4a6dceb0UL, 0xc7cf2fdaUL, 0xe23725bcUL, 0x8fd6e832UL, 0x2dc9a1c6UL, 0x552ce783UL, 0xec4e8f8UL, 0xb7745b36UL, 0x3f7f5f9aUL, 0x8c0e7029UL, 0x2064b469UL, 0x297d7080UL, 0xb06665adUL, 0x3be1f818UL, 0xccaa78a3UL, 0x9145b3d7UL, 0x862b38ecUL, 0xbd6f627aUL, 0xfe76ec40UL, 0xfc3cd58dUL, 0x2b56d5c2UL, 0xc3036803UL, 0xb1bc0e58UL, 0x6e110210UL, 0x864b0531UL, 0x8cc42774UL, 0x597f2198UL, 0xf550cb06UL, 0x2de2354bUL, 0x5b0593bUL},
    {0xf2a9339cUL, 0x6f94fc9UL, 0xcec61a93UL, 0xdf540819UL, 0xabd34edfUL, 0xc92e673fUL, 0x142ce0a8UL, 0xa27a12e9UL, 0xf093b6a9UL, 0x6ab26f8dUL, 0xb02920dbUL, 0x89bc776dUL, 0xbdaba38UL, 0x70c4049UL, 0x3d301e9eUL, 0x47cfa68fUL, 0xbef3f621UL, 0x88544a4eUL, 0x7e3ecf2dUL, 0x7b5957fcUL, 0x26b7767fUL, 0xc37b72ffUL, 0x9adc5ac1UL, 0x29d6a58bUL, 0xb8332fdcUL, 0xa75c36f8UL, 0x86f59951UL, 0x17f338d8UL, 0xc5409d3dUL, 0xde022ba7UL, 0x3f025f55UL, 0x1dae8075UL, 0x2ce46214UL, 0x60483d90UL, 0x826f7560UL, 0x9cbb4d44UL, 0x556be01dUL, 0x25db066bUL, 0xd623b6baUL, 0x6b59951cUL, 0x9765af39UL, 0xd129db3dUL, 0xbb0834adUL, 0x65a5e1bdUL, 0x37181bf6UL, 0xb679ffaeUL, 0x64a462c9UL, 0x9359ba2UL},
    {0x383ba667UL, 0xe0ad14d7UL, 0x17f52c96UL, 0xcc7eed36UL, 0x3865498cUL, 0xe12c1fb2UL, 0xeed96a29UL, 0xe1c53ebfUL, 0x29365625UL, 0x34aa72c7UL, 0x71d9181eUL, 0x86c0ee09UL, 0x2529c7b0UL, 0xb8ff90f1UL, 0x98575084UL, 0xd9692e5dUL, 0x9e168442UL, 0x35e864a4UL, 0x766686e7UL, 0xa1604596UL, 0x2b886351UL, 0x3095590dUL, 0x9470ee62UL, 0x684bec79UL, 0xe58d8ebdUL, 0x7c658caeUL, 0xdd928e3UL, 0xabea51d1UL, 0x9c049281UL, 0x47324a11UL, 0x780b59baUL, 0xcf391ad0UL, 0x41e193adUL, 0x788a8ac9UL, 0x4d9ebfa5UL, 0xfeee1f12UL, 0xd93305b2UL, 0xd3b2dfb3UL, 0x31df01e0UL, 0xb9f18138UL, 0xcba49015UL, 0xfc23e7aUL, 0x22cf282dUL, 0x1d1f39aaUL, 0x16aa279UL, 0x1a65e344UL, 0x71df9fccUL, 0x91767dcUL},
};

static unsigned short f0(short a0, unsigned char a1, short a2);
static signed char f1(signed char a0, unsigned short a1, short a2);
static unsigned short f2(unsigned long a0, signed char a1, long a2);
static signed char f3(unsigned char a0, unsigned char a1, short a2);
static signed char f4(unsigned char a0, unsigned long a1, unsigned long a2);
static signed char f5(short a0, unsigned short a1, unsigned long a2);
static unsigned char f6(short a0, unsigned long a1, unsigned short a2);
static short f7(unsigned long a0, unsigned char a1, short a2);

static unsigned short f0(short a0, unsigned char a1, short a2)
{
    unsigned char v0 = (unsigned char)4660;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        a1 ^= (unsigned char)((!(unsigned short)(256)));
    }
    (*p_u32) = (unsigned long)(((unsigned char)(((unsigned char)(g_u16[2]) < (unsigned char)(((unsigned long)((*p_u16)) + (unsigned long)(a1))))) / ((unsigned char)(((unsigned char)(((long)(t_s8[(((unsigned char)(g_u8[3]) + (unsigned char)(256))) & 3]) >> ((a0) & 31))) ^ (unsigned char)(((unsigned short)(v0) + (unsigned short)(t_s8[(((unsigned char)(t_u32[(0) & 3]) + (unsigned char)((*p_u32)))) & 3]))))) | 1)));
    return (unsigned short)(a0);
}

static signed char f1(signed char a0, unsigned short a1, short a2)
{
    short v0 = (short)0xffffU;
    unsigned long v1 = (unsigned long)1;
    short v2 = (short)0xffffU;
    short v3 = (short)32767;
    unsigned char i1, i2, i3, i4;
    (void)f0(((short)(t_u8[(((unsigned char)(32767) | (unsigned char)(v1))) & 3])), ((unsigned long)(127) >> ((v3) & 31)), ((unsigned char)((*p_u8)) / ((unsigned char)(v3) | 1)));
    p_u8 = &t_u8[((-(unsigned long)(0xffffU))) & 3];
    p_u32 = &t_u32[(t_s16[(((a1) ? (a0) : (v3))) & 3]) & 3];
    (void)f0(t_s16[(g_s32[2]) & 3], ((unsigned short)(t_s16[(((g_u8[2]) && (5))) & 3]) % ((unsigned short)(g_s32[1]) | 1)), f0(t_u8[(((unsigned char)(32767) | (unsigned char)((*p_u16)))) & 3], v2, a1));
    if (g_s8[0]) {
        v3 = (short)((unsigned short)v3 + (unsigned short)(g_s32[0]));
        t_u8[(((short)(g_s8[1]) > (unsigned char)(3))) & 3] = (unsigned char)(v2);
    } else {
        (*p_u8) = (unsigned char)(((signed char)(a2) == (unsigned short)(((unsigned short)(((4660) || (v3))) | (unsigned short)(((256) || (0x7fffffffUL)))))));
    }
    return (signed char)(f0(((unsigned short)(((signed char)(0x7fffffffUL))) & (unsigned short)(((unsigned long)(v1) & (unsigned long)(256)))), ((unsigned char)(((short)(127))) - (unsigned char)((~(unsigned short)(7)))), ((long)(((unsigned short)((*p_u32)) + (unsigned short)(t_s16[(((unsigned long)(t_s8[(((signed char)(g_u8[3]) >> ((g_s32[0]) & 7))) & 3]) - (unsigned long)(3))) & 3]))) >= (short)(((unsigned long)(t_s16[(f0(v3, 0xffffffffUL, t_u32[(((unsigned char)(3) >= (unsigned long)(0x80000000UL))) & 3])) & 3]) & (unsigned long)(t_u8[(f0(g_s16[2], 32767, 0x8000U)) & 3]))))));
}

static unsigned short f2(unsigned long a0, signed char a1, long a2)
{
    long v0 = (long)0xffffffffUL;
    signed char v1 = (signed char)0x80000000UL;
    unsigned short v2 = (unsigned short)255;
    unsigned char i1, i2, i3, i4;
    p_u8 = &t_u8[(f0(g_s16[0], g_u8[3], a1)) & 3];
    g_u8[2] = (unsigned char)(((unsigned char)(32767) * (unsigned char)(g_s8[2])));
    t_s8[((*p_u32)) & 3] = (signed char)((unsigned char)t_s8[((*p_u32)) & 3] - (unsigned char)(((f0(g_u8[3], t_u16[((*p_u16)) & 3], g_s32[3])) || (((unsigned char)(g_u16[0]) - (unsigned char)(g_u32[1]))))));
    a2 = (long)(g_u32[1]);
    a2 = (long)(((((unsigned long)(v1) + (unsigned long)(((unsigned char)(t_u32[((~(unsigned char)(v1))) & 3]) + (unsigned char)(a1))))) ? (((t_u8[(((unsigned char)(a1) / ((unsigned char)(v0) | 1))) & 3]) ? (((unsigned short)(g_s16[3]) + (unsigned short)(v2))) : (((unsigned char)(g_s8[2]) >= (short)(t_s8[(((unsigned char)(v1) - (unsigned char)(5))) & 3]))))) : ((((*p_u8)) || (((unsigned short)((*p_u16)) ^ (unsigned short)(t_u16[(g_u32[3]) & 3])))))));
    for (i1 = 0; i1 < 3; i1++) {
        (void)f1(((short)(t_u16[(((unsigned short)(0x7fffffffUL) * (unsigned short)(t_s8[((((*p_u16)) || (t_s8[(t_u32[(f1(v2, 255, a1)) & 3]) & 3]))) & 3]))) & 3]) >> ((g_s8[3]) & 15)), ((short)(t_u32[(((short)(3) != (short)((*p_u32)))) & 3]) >> ((t_u32[(((unsigned char)((*p_u8)) == (unsigned short)((*p_u32)))) & 3]) & 15)), 32767);
        v0 = (long)(((unsigned char)(0x7fffffffUL)));
        g_u8[3] = (unsigned char)(f1(t_u8[(128) & 3], ((((unsigned short)((*p_u32)) - (unsigned short)(v2))) || (((unsigned short)((*p_u16)) - (unsigned short)(a0)))), ((((unsigned short)(t_s8[(((127) ? (v1) : (0xffffU))) & 3]) * (unsigned short)(5))) ? (((short)(v0) == (signed char)(a2))) : (((unsigned short)(a1) | (unsigned short)(v1))))));
    }
    if (g_s8[0]) {
        g_u32[1] = (unsigned long)(((unsigned char)(((unsigned short)(g_s32[0]) << ((((unsigned long)(v1) | (unsigned long)(g_u32[3]))) & 15))) * (unsigned char)(((unsigned short)(g_s32[1]) - (unsigned short)(0x12345UL)))));
        if (((unsigned char)(1) % ((unsigned char)(((short)(a2))) | 1))) {
            a0 = (unsigned long)(((unsigned long)(((((unsigned long)(g_s32[3]) ^ (unsigned long)(g_s32[2]))) || (4660))) > (unsigned short)(((signed char)(((short)((*p_u8)) >> ((g_s16[2]) & 15))) > (unsigned long)(t_s16[(((unsigned char)(127) >> (((*p_u16)) & 7))) & 3])))));
        } else {
            g_s16[3] = (short)(((unsigned char)(a1) ^ (unsigned char)(((unsigned short)(((unsigned long)(v2) != (unsigned short)(256)))))));
        }
        for (i2 = 0; i2 < 4; i2++) {
            g_s16[1] = (short)(((unsigned char)(g_s16[1]) * (unsigned char)(((long)(((unsigned long)(v2) >> ((255) & 31))) >= (short)(((unsigned long)(g_s32[0]) <= (signed char)(g_s16[1])))))));
        }
    } else {
        for (i2 = 0; i2 < 2; i2++) {
            a2 = (long)(((((unsigned char)(((unsigned char)(g_u8[1]))) << ((((unsigned short)(g_s32[1]) / ((unsigned short)(v2) | 1))) & 7))) ? (((signed char)(((unsigned long)(g_u8[1]) == (unsigned short)(2))))) : (((unsigned char)(32767) - (unsigned char)(((unsigned char)(t_u8[(((unsigned long)(g_s16[2]) & (unsigned long)(t_u16[(t_s32[(((unsigned short)((*p_u8)) >> (((*p_u32)) & 15))) & 3]) & 3]))) & 3]) * (unsigned char)(a0)))))));
            t_u8[(((long)(g_s16[0]) >> ((255) & 31))) & 3] = (unsigned char)(((((long)(a2))) && (((long)(((unsigned long)(3) - (unsigned long)(g_s8[2]))) < (unsigned char)(1)))));
        }
    }
    return (unsigned short)(((unsigned long)(((long)(g_s8[2]) <= (unsigned long)(((unsigned char)(g_s32[2]) * (unsigned char)(255))))) >> ((((unsigned short)(((unsigned long)(g_u8[1]) - (unsigned long)(v1))) >> ((((unsigned short)(a0) + (unsigned short)(0xffffU))) & 15))) & 31)));
}

static signed char f3(unsigned char a0, unsigned char a1, short a2)
{
    short v0 = (short)0xffffffffUL;
    signed char v1 = (signed char)127;
    unsigned char i1, i2, i3, i4;
    t_s8[(((unsigned short)(0x12345UL) | (unsigned short)((*p_u16)))) & 3] = (signed char)(g_u16[0]);
    t_u8[(v0) & 3] ^= (unsigned char)(f0(g_s32[1], ((signed char)(g_s16[3]) >= (long)(3)), ((unsigned short)(a0) - (unsigned short)(g_s8[1]))));
    (void)f0(127, ((unsigned char)(a1) << ((0xffffU) & 7)), f0(g_u16[1], t_s8[(((long)(g_s8[2]) >> ((t_s32[(g_s16[0]) & 3]) & 31))) & 3], t_u32[(((unsigned char)(128) / ((unsigned char)(1) | 1))) & 3]));
    (*p_u16) = (unsigned short)(((unsigned short)(f0(((unsigned long)(g_u16[1]) << ((v1) & 31)), t_u8[(((signed char)(a1) > (signed char)(t_s32[(((unsigned short)(0x12345UL) << ((t_u16[(((unsigned char)(g_s16[2]) + (unsigned char)(a0))) & 3]) & 15))) & 3]))) & 3], f0(128, (*p_u16), t_u32[(0) & 3]))) ^ (unsigned short)(f0(g_s16[2], ((v0) ? (g_s16[1]) : (a2)), ((signed char)(t_u8[((*p_u32)) & 3]) < (long)(t_u16[(f1(t_s8[((-(unsigned short)(a2))) & 3], g_s8[2], g_u8[2])) & 3]))))));
    v1 = (signed char)((*p_u16));
    t_s16[(((unsigned long)(g_s16[2]) >> ((t_u32[(2) & 3]) & 31))) & 3] = (short)(((unsigned long)(t_u8[(v0) & 3]) ^ (unsigned long)(((unsigned char)(a0) + (unsigned char)(a1)))));
    return (signed char)(((unsigned short)(t_s32[(((unsigned long)(t_u32[(((t_u16[(((a2) && (v1))) & 3]) ? (t_u8[(((unsigned short)(t_u32[(((unsigned long)(a2) >> ((t_s32[(((unsigned short)(g_s8[1]))) & 3]) & 31))) & 3]) | (unsigned short)(v1))) & 3]) : (g_s8[1]))) & 3]) != (long)(0x12345UL))) & 3]) * (unsigned short)(((((unsigned short)(0x10000UL) | (unsigned short)(g_s32[1]))) ? (((unsigned char)(32767))) : (f1(a2, t_s16[(((unsigned long)(0xdeadbeefUL) != (unsigned char)(0x7fffffffUL))) & 3], 0))))));
}

static signed char f4(unsigned char a0, unsigned long a1, unsigned long a2)
{
    short v0 = (short)32767;
    short v1 = (short)3;
    short v2 = (short)255;
    unsigned long v3 = (unsigned long)127;
    unsigned char i1, i2, i3, i4;
    v3 |= (unsigned long)(((unsigned short)(((unsigned long)(t_u32[(((unsigned short)(g_u16[0]) + (unsigned short)(v1))) & 3]) + (unsigned long)(a0))) << ((((unsigned char)(0) | (unsigned char)(a2))) & 15)));
    for (i1 = 0; i1 < 3; i1++) {
        g_u8[2] = (unsigned char)(((long)(((unsigned long)(((0) ? (0xffffU) : (v1))) < (signed char)(((unsigned long)(t_s16[(0x12345UL) & 3]) >> (((*p_u16)) & 31))))) == (short)(((unsigned long)(v2) & (unsigned long)(((unsigned char)(v1) == (unsigned short)(32767)))))));
        t_u8[(((unsigned char)(a2) / ((unsigned char)(g_u8[0]) | 1))) & 3] = (unsigned char)(((unsigned short)(v1) + (unsigned short)(((signed char)(((short)(g_u8[2]) >> ((v2) & 15)))))));
    }
    t_u16[(((unsigned short)(t_u16[(((unsigned char)(v1) | (unsigned char)(255))) & 3]) - (unsigned short)(3))) & 3] = (unsigned short)(((unsigned long)(((unsigned char)(((unsigned short)(t_u16[(f3(g_s16[1], a0, v3)) & 3]) >> ((v0) & 15))) | (unsigned char)(((unsigned short)(0x7fffffffUL) / ((unsigned short)(0x80000000UL) | 1))))) & (unsigned long)(((short)(((unsigned short)(v3) >> (((*p_u8)) & 15))) >> (((*p_u16)) & 15)))));
    g_u8[2] = (unsigned char)(((short)(((unsigned char)(((unsigned char)(v2) | (unsigned char)(2))) >> (((~(unsigned long)((*p_u16)))) & 7))) != (signed char)(((unsigned long)(((short)(32767) > (unsigned short)(7))) - (unsigned long)(256)))));
    (*p_u32) = (unsigned long)(v1);
    (*p_u16) = (unsigned short)(((unsigned long)(((unsigned char)(((unsigned char)(32767) + (unsigned char)(7))) % ((unsigned char)(f3(g_s8[2], (*p_u32), g_u32[1])) | 1))) << ((((unsigned long)(0x10000UL))) & 31)));
    return (signed char)(((unsigned char)(((unsigned long)(((unsigned short)(g_s16[2]) - (unsigned short)(g_s32[0]))) + (unsigned long)(0))) / ((unsigned char)(1) | 1)));
}

static signed char f5(short a0, unsigned short a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)5;
    unsigned char i1, i2, i3, i4;
    if (((short)(f2(a1, a0, t_s8[(((unsigned short)(0x10000UL) / ((unsigned short)(t_u16[(((unsigned short)(256) & (unsigned short)(t_s8[((*p_u8)) & 3]))) & 3]) | 1))) & 3])) != (unsigned char)(a1))) {
        p_u8 = &t_u8[(((short)((*p_u32)))) & 3];
        a2 = (unsigned long)(((unsigned long)(((unsigned char)(((unsigned short)(t_u8[(t_u8[(((unsigned char)(g_u8[1]) * (unsigned char)(0x8000U))) & 3]) & 3]) & (unsigned short)(g_s16[1]))) >= (long)(((unsigned char)(a1) << ((g_s16[2]) & 7))))) | (unsigned long)(((unsigned long)(((v0) ? (v0) : (g_u32[3]))) & (unsigned long)(((long)(0xdeadbeefUL) >> ((a0) & 31)))))));
        (*p_u8) = (unsigned char)(f1(((unsigned long)(((unsigned short)((*p_u8)) <= (unsigned short)(0x80000000UL))) != (short)(((long)(t_u8[(((signed char)(t_s32[(((unsigned char)((*p_u16)) >> ((g_s16[3]) & 7))) & 3]) >= (unsigned long)(g_s32[1]))) & 3])))), ((unsigned short)(((unsigned long)((*p_u32)) <= (long)(5))) * (unsigned short)(f4(a1, 127, v0))), ((unsigned char)(((long)(g_s8[3]) >> ((t_u8[(((signed char)(128) > (signed char)((*p_u16)))) & 3]) & 31))) - (unsigned char)(g_s16[2]))));
    } else {
        (*p_u8) = (unsigned char)(f4(((unsigned long)((!(unsigned char)(5))) - (unsigned long)((~(unsigned short)(t_u16[(((unsigned char)(g_u16[0]) % ((unsigned char)(t_s32[(((unsigned short)(v0) - (unsigned short)(g_s32[1]))) & 3]) | 1))) & 3])))), ((unsigned long)(((unsigned char)(g_s32[3]) + (unsigned char)((*p_u32)))) - (unsigned long)(((unsigned char)(g_u32[3]) | (unsigned char)(t_s8[(((g_s16[3]) ? (g_s16[2]) : (g_s8[2]))) & 3])))), ((unsigned short)(a1) / ((unsigned short)(((t_u8[(((unsigned long)(0xffffU) >> ((g_u8[2]) & 31))) & 3]) ? (1) : (g_s8[1]))) | 1))));
        for (i2 = 0; i2 < 3; i2++) {
            g_u8[1] = (unsigned char)(((g_u8[2]) ? (((long)(((unsigned char)(g_u32[2]) == (unsigned long)(128))) < (unsigned long)(((unsigned char)(g_s8[0]))))) : (((unsigned short)((*p_u8)) >> ((((long)(a2) < (unsigned long)(a0))) & 15)))));
            g_u8[3] = (unsigned char)(32767);
            t_u16[(t_s8[(((unsigned char)(a0) + (unsigned char)(t_s16[(((unsigned long)(g_s16[3]) >> ((a2) & 31))) & 3]))) & 3]) & 3] = (unsigned short)(((unsigned long)(((unsigned char)(255) - (unsigned char)(t_s32[(v0) & 3]))) | (unsigned long)(((unsigned char)(t_u32[(((unsigned short)(255) | (unsigned short)(a1))) & 3]) * (unsigned char)(g_s16[2])))));
        }
    }
    a0 = (short)(((short)(((((unsigned short)(0x80000000UL) * (unsigned short)(g_u32[3]))) && ((~(unsigned long)(v0))))) >> (((-(unsigned short)((!(unsigned long)((*p_u32)))))) & 15)));
    if (((unsigned char)(f4(a1, t_u32[(((unsigned char)(g_u16[3]) | (unsigned char)(t_s8[(((unsigned char)(t_s16[(((signed char)(255) >> ((7) & 7))) & 3]) ^ (unsigned char)(1))) & 3]))) & 3], a1)) - (unsigned char)(((signed char)(a0))))) {
        if (g_s16[2]) {
            t_s8[(2) & 3] = (signed char)(((signed char)(g_s16[2])));
            g_u8[2] = (unsigned char)(((unsigned char)(((unsigned short)(((unsigned char)(t_u16[(g_s32[1]) & 3]) * (unsigned char)(t_s16[(((unsigned char)(a0) * (unsigned char)(t_u8[(((signed char)(g_u16[2]) >> ((t_s32[(((t_s8[(((unsigned long)(t_u16[(((short)(a1) >= (signed char)(a2))) & 3]) + (unsigned long)(a2))) & 3]) ? (t_u16[(a2) & 3]) : (a0))) & 3]) & 7))) & 3]))) & 3]))) * (unsigned short)(((signed char)(g_s16[3]) < (unsigned char)((*p_u32)))))) > (short)(a2)));
            g_u8[2] = (unsigned char)(t_s16[(f2((*p_u32), 256, (*p_u8))) & 3]);
        } else {
            g_u8[0] = (unsigned char)(((unsigned char)(((unsigned long)(((unsigned char)(2) % ((unsigned char)(g_u8[2]) | 1))) << (((*p_u16)) & 31))) | (unsigned char)(t_s8[(0xdeadbeefUL) & 3])));
        }
    } else {
        a2 = (unsigned long)(g_s16[3]);
        (*p_u16) = (unsigned short)(0x80000000UL);
    }
    return (signed char)(((unsigned char)(((signed char)(((unsigned char)(t_u8[(a0) & 3]) / ((unsigned char)(g_s8[3]) | 1))) >> ((g_u32[3]) & 7))) | (unsigned char)(((g_s8[3]) ? (((unsigned long)(a1) - (unsigned long)((*p_u32)))) : (((signed char)(a0) >> ((a1) & 7)))))));
}

static unsigned char f6(short a0, unsigned long a1, unsigned short a2)
{
    short v0 = (short)4660;
    unsigned long v1 = (unsigned long)255;
    unsigned char i1, i2, i3, i4;
    a0 = (short)(((unsigned short)(((((unsigned long)(0xdeadbeefUL) & (unsigned long)(v0))) ? (((long)(v0))) : (128))) - (unsigned short)(((unsigned short)(t_s8[(((unsigned char)(a1) % ((unsigned char)(5) | 1))) & 3]) << ((((unsigned long)(0xffffU) ^ (unsigned long)((*p_u32)))) & 15)))));
    t_u32[(3) & 3] = (unsigned long)(v0);
    return (unsigned char)(((unsigned char)(((unsigned short)(3) % ((unsigned short)((*p_u16)) | 1))) / ((unsigned char)((*p_u32)) | 1)));
}

static short f7(unsigned long a0, unsigned char a1, short a2)
{
    signed char v0 = (signed char)0xffffffffUL;
    unsigned char v1 = (unsigned char)7;
    unsigned char i1, i2, i3, i4;
    (*p_u8) = (unsigned char)(f0(((((unsigned char)(v0) * (unsigned char)(7))) ? (((unsigned char)(g_u16[1]) * (unsigned char)(a1))) : (0x7fffffffUL)), ((((unsigned char)((*p_u8)) < (short)((*p_u32)))) ? (((unsigned char)(t_u8[(((unsigned long)(g_s8[0]) != (unsigned short)(t_u16[(((unsigned short)(t_s8[(f2((*p_u16), a0, t_s8[(((short)((*p_u32)) >> (((*p_u16)) & 15))) & 3])) & 3]) / ((unsigned short)(v1) | 1))) & 3]))) & 3]) * (unsigned char)(a1))) : (0x12345UL)), ((long)(a1) <= (signed char)(f5(a1, v0, g_u8[3])))));
    return (short)(t_u32[(a2) & 3]);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (unsigned char)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (unsigned short)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (signed char)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned char)fz_in[j][9], (unsigned char)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (unsigned long)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((short)fz_in[j][15], (unsigned short)fz_in[j][16], (unsigned long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((short)fz_in[j][18], (unsigned long)fz_in[j][19], (unsigned short)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned long)fz_in[j][21], (unsigned char)fz_in[j][22], (short)fz_in[j][23]);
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
