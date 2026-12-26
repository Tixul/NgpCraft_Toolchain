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
    {0xe197UL, 0x5becUL, 0x9313UL, 0x1ce9cUL, 0x1d38UL, 0x9e23UL, 0xdead7517UL, 0xefaeUL, 0x2fefUL, 0x58a9UL, 0x8487UL, 0x1ba9UL, 0x4e0eUL, 0x6e8bUL, 0x877UL, 0x1303dUL, 0x6d96UL, 0xdeadf07cUL, 0x78c7UL, 0x3d01UL, 0x9ff8UL, 0x2b52UL, 0xd51UL, 0x200cUL, 0xdeadaeeeUL, 0xec1eUL, 0x29cfUL, 0x7fffca6fUL, 0x67f5UL, 0xe2dbUL},
    {0x9d6aUL, 0xdead448fUL, 0xee20UL, 0x80005db0UL, 0x99f7UL, 0xdeadc291UL, 0xb7e8UL, 0x7fffcfd1UL, 0x341UL, 0x146c1UL, 0xb303UL, 0xe6eUL, 0x3ccfUL, 0x857UL, 0xffffce48UL, 0xded6UL, 0x1269UL, 0xe3d2UL, 0xdead981fUL, 0x128fdUL, 0x8d24UL, 0x4d4cUL, 0xebd3UL, 0x455cUL, 0x14283UL, 0xcb3eUL, 0x7822UL, 0x28c4UL, 0xfe80UL, 0xbe7dUL},
    {0x160bUL, 0x8000d3c0UL, 0x486dUL, 0xfbf5UL, 0xaf5eUL, 0x7f9UL, 0xdeadfe3bUL, 0xe199UL, 0xf79aUL, 0x1534UL, 0xffff0ac4UL, 0xee41UL, 0x7fff4f44UL, 0xc52UL, 0x7486UL, 0xffffa523UL, 0x7fffe067UL, 0x9e54UL, 0x53bcUL, 0xdf07UL, 0x7e37UL, 0x8ecfUL, 0xd22bUL, 0xc342UL, 0xa6bcUL, 0xdeaded31UL, 0x6fabUL, 0x569bUL, 0x1021UL, 0x4c7eUL},
    {0x709dUL, 0xad3aUL, 0x958dUL, 0x1e0eUL, 0xbc5fUL, 0x56fdUL, 0xffffa8c3UL, 0xcb86UL, 0x1bd22UL, 0x4ebfUL, 0x1a31eUL, 0xd020UL, 0xdeadc74aUL, 0x80007b25UL, 0x9e1dUL, 0x1bbfdUL, 0xff48UL, 0x1f0f8UL, 0xaad6UL, 0xa69cUL, 0xf738UL, 0x1e9bUL, 0x1194UL, 0x800035fbUL, 0xffff6037UL, 0x282eUL, 0x16764UL, 0xdb3bUL, 0x8103UL, 0xffff4a46UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x931faef9UL, 0x96739dffUL, 0x49e3ccfbUL, 0x16311ff3UL, 0xf48128a0UL, 0xc47dd57cUL, 0x6899f6a4UL, 0x640e39b1UL, 0x5f7a169eUL, 0xd5820840UL, 0x5a774157UL, 0xb9e38c7fUL, 0x4731d1f6UL, 0x705628f5UL, 0x44fbfaf8UL, 0x6c78b12UL, 0x591c151fUL, 0xc02cfb95UL, 0x20a0cb8aUL, 0xa73414adUL, 0x619dd64eUL, 0xfd49bc05UL, 0x39b1663bUL, 0x1e5b7d32UL, 0x9c91f8caUL, 0xd40342c5UL, 0x9416650cUL, 0xa2a88ec5UL, 0xeb51d6bfUL, 0x468f484dUL, 0x6bd849acUL, 0xcef06fb7UL, 0xc001ad1eUL, 0x30ded9a8UL, 0x78e9de64UL, 0xfd600054UL, 0xf859484bUL, 0x44233feUL, 0x3b87c881UL, 0x6507abb8UL, 0x3ec46dffUL, 0xe9272100UL, 0x3de3efc3UL, 0x69f088c1UL, 0xb6e3803dUL, 0x15520f08UL, 0xdbc1b6eaUL, 0xe7404f48UL},
    {0xb6ecfedfUL, 0x571c99c8UL, 0xb857e710UL, 0x21fbde63UL, 0x6cd4057eUL, 0xca984afdUL, 0x4ba920cUL, 0xe0df35baUL, 0xb04b5a9UL, 0xb83d235eUL, 0x628b35b9UL, 0x2d76aa89UL, 0x874157b6UL, 0x614a5fd4UL, 0xe2ecdd4cUL, 0x40a5ee45UL, 0x2d6ff85dUL, 0xe65bfe7eUL, 0x2d60caaaUL, 0xd075856eUL, 0x8fa11b71UL, 0x625b591bUL, 0x73562674UL, 0xfdcbb1a5UL, 0xe75ae857UL, 0x45ff7b43UL, 0x3551893fUL, 0x280725bbUL, 0x69837d8UL, 0x3f7ad640UL, 0x87932b03UL, 0x2220da2aUL, 0xb13fc115UL, 0xca4f27eaUL, 0xac7ac886UL, 0x272b23a4UL, 0x52a33fe5UL, 0xc8fed20aUL, 0xa101c917UL, 0xfdd603c3UL, 0xfa8c5770UL, 0xe8007c72UL, 0xf8d6bdffUL, 0x700a47f3UL, 0x40bd0b8UL, 0xc6ee6999UL, 0xe03063adUL, 0xdffb066eUL},
    {0xe7baaad3UL, 0x79f8a7cdUL, 0x855122e0UL, 0xcc15cf53UL, 0x3084b703UL, 0xf4c8804dUL, 0x6504f848UL, 0xbe1a9d28UL, 0x413ea19fUL, 0x6387e2b7UL, 0x1639acfdUL, 0x98a572fcUL, 0x3f3581dcUL, 0x67751dffUL, 0x779cf9a0UL, 0x535d12b6UL, 0x429caf46UL, 0x26ab03f3UL, 0xd5c2cd4eUL, 0xe828f17UL, 0x5adeddd6UL, 0xacfc7481UL, 0x6520f323UL, 0xfe703fcUL, 0x6b39292fUL, 0x4ece5f4fUL, 0x8f796785UL, 0xaedf7834UL, 0x50a3563fUL, 0xcb187760UL, 0xba210659UL, 0x4322638cUL, 0x23c0f8dUL, 0x5befcf7aUL, 0x7c4fbd9bUL, 0x3eba1ae4UL, 0xffe956e9UL, 0xa808d9c1UL, 0x9d7241c2UL, 0xd01afaa7UL, 0x1439a8ebUL, 0x3840b32dUL, 0xa71bd743UL, 0xbe9ab652UL, 0xa675e0abUL, 0x64bb1e33UL, 0x84030a9bUL, 0xf75d105dUL},
    {0x8a22c7f5UL, 0xcca85bacUL, 0xe1b15cacUL, 0xfbe852d6UL, 0x3a2ccd34UL, 0x6178fafeUL, 0xf1d6354fUL, 0xc58970bfUL, 0x98073e2eUL, 0x4c1d8bc3UL, 0xc24360afUL, 0x4084ebdbUL, 0x48fcc299UL, 0x926c7d5bUL, 0x7b560d78UL, 0xee42b9d0UL, 0x13c7ff03UL, 0xec4a3c15UL, 0x88d70bb3UL, 0x33e5952eUL, 0x6a468a4cUL, 0xe92684e9UL, 0x9c728559UL, 0xd5a4da50UL, 0x2f259f88UL, 0x1258ea85UL, 0xc333fb24UL, 0x4dfcdce6UL, 0x28187e69UL, 0x299ab678UL, 0x3edbe7bbUL, 0x7db086e7UL, 0x81bc6c23UL, 0x7e84e7feUL, 0xa02020a3UL, 0x6754d72bUL, 0x15435f00UL, 0x39ea05eaUL, 0x8c6b3a6UL, 0x9b9872f8UL, 0xb197c28cUL, 0x6aa7ecddUL, 0xd0b919deUL, 0x7971c9ecUL, 0x7f7a462fUL, 0xbb33298fUL, 0x44d373bbUL, 0xff3ae895UL},
};

static unsigned long f0(long a0, signed char a1, short a2);
static signed char f1(unsigned short a0, long a1, unsigned char a2);
static unsigned char f2(unsigned short a0, unsigned char a1, unsigned short a2);
static short f3(unsigned char a0, unsigned long a1, short a2);
static unsigned long f4(short a0, unsigned char a1, unsigned char a2);
static unsigned long f5(short a0, unsigned char a1, unsigned short a2);
static short f6(unsigned char a0, unsigned char a1, signed char a2);
static signed char f7(unsigned char a0, unsigned long a1, signed char a2);
static unsigned long f8(signed char a0, unsigned char a1, short a2);
static signed char f9(signed char a0, unsigned long a1, signed char a2);

static unsigned long f0(long a0, signed char a1, short a2)
{
    unsigned long v0 = (unsigned long)32767;
    unsigned char i1, i2, i3, i4;
    if (a2 == 1) return t_s16[(((unsigned short)(t_u16[(((long)(g_s8[3]))) & 3]) * (unsigned short)(a1))) & 3];
    (*p_u32) = (unsigned long)(((unsigned char)(((unsigned short)(v0) / ((unsigned short)(g_s16[0]) | 1))) - (unsigned char)((!(unsigned char)(g_u16[3])))));
    a1 = (signed char)(((unsigned char)((*p_u32)) | (unsigned char)(((g_s8[1]) && (g_s8[3])))));
    if (((unsigned char)(v0) + (unsigned char)(0xffffU))) {
        a0 = (long)(((signed char)(((unsigned char)(a1) ^ (unsigned char)(t_s8[(256) & 3])))));
    }
    return (unsigned long)(t_s32[(t_s8[(((t_u8[(((unsigned long)((*p_u8)) >= (short)(0xdeadbeefUL))) & 3]) ? (7) : (0x12345UL))) & 3]) & 3]);
}

static signed char f1(unsigned short a0, long a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)128;
    unsigned char i1, i2, i3, i4;
    if (((unsigned char)(a1) ^ (unsigned char)(0x12345UL))) {
        (*p_u32) = (unsigned long)(((unsigned short)(((32767) ? (t_s16[(((v0) ? (v0) : (v0))) & 3]) : (128))) * (unsigned short)(((unsigned long)(t_u32[(((unsigned short)(a0) != (unsigned long)(t_u32[(2) & 3]))) & 3]) ^ (unsigned long)(t_u8[((*p_u32)) & 3])))));
    } else {
        g_u16[1] = (unsigned short)(a0);
    }
    return (signed char)(((unsigned short)(0xffffU)));
}

static unsigned char f2(unsigned short a0, unsigned char a1, unsigned short a2)
{
    long v0 = (long)256;
    unsigned char i1, i2, i3, i4;
    if (a2 == 0) return g_s8[1];
    a1 = (unsigned char)((*p_u8));
    return (unsigned char)(((unsigned short)((*p_u8)) - (unsigned short)((*p_u16))));
}

static short f3(unsigned char a0, unsigned long a1, short a2)
{
    short v0 = (short)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    if (a0 == 2) return a0;
    if (((unsigned long)(t_s16[(a1) & 3]) != (long)((*p_u16)))) {
        v0 = (short)(((unsigned char)(((long)(a1))) * (unsigned char)(((unsigned char)(t_s8[(((unsigned long)(0x8000U))) & 3]) > (unsigned long)(t_u8[((~(unsigned long)((*p_u16)))) & 3])))));
    }
    return (short)(((t_u16[(((unsigned long)(a0) >> (((*p_u8)) & 31))) & 3]) || (7)));
}

static unsigned long f4(short a0, unsigned char a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    if (a2 == 2) return g_u16[0];
    if (((unsigned long)(a1) ^ (unsigned long)(a1))) {
        a2 = (unsigned char)(256);
    } else {
        g_u8[3] = (unsigned char)(2);
    }
    return (unsigned long)(((unsigned long)(g_u8[1]) - (unsigned long)(g_s16[0])));
}

static unsigned long f5(short a0, unsigned char a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)(g_u8[3]);
    if (((unsigned char)((*p_u8)) & (unsigned char)(a0))) {
        (*p_u32) = (unsigned long)(((signed char)(((a1) ? (t_s16[(((unsigned short)(a1) - (unsigned short)(t_u8[(((unsigned long)(g_s32[0]) > (short)(5))) & 3]))) & 3]) : (0xffffffffUL)))));
    } else {
        (*p_u8) = (unsigned char)(256);
    }
    return (unsigned long)(7);
}

static short f6(unsigned char a0, unsigned char a1, signed char a2)
{
    unsigned long v0 = (unsigned long)7;
    unsigned char i1, i2, i3, i4;
    return (short)(((signed char)(g_u32[3])));
}

static signed char f7(unsigned char a0, unsigned long a1, signed char a2)
{
    unsigned long v0 = (unsigned long)0xdeadbeefUL;
    signed char v1 = (signed char)0x10000UL;
    signed char v2 = (signed char)5;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        g_s16[3] = (short)((unsigned short)g_s16[3] ^ (unsigned short)(((unsigned long)(256) ^ (unsigned long)(f5((!(unsigned short)(7)), 2, ((unsigned short)(g_s8[2]) >= (signed char)(g_s16[1])))))));
        (void)f2(5, ((unsigned char)(t_u16[(((unsigned long)(g_s32[1]) & (unsigned long)((*p_u8)))) & 3]) >> ((g_s16[0]) & 7)), f0(g_s16[3], 0x7fffffffUL, 0x10000UL));
        t_u8[(((unsigned short)(g_u8[1]) / ((unsigned short)(5) | 1))) & 3] = (unsigned char)(((unsigned long)(((unsigned char)(0x80000000UL) | (unsigned char)(v1)))));
    }
    for (i1 = 0; i1 < 4; i1++) {
        if (((unsigned char)(((unsigned char)(t_u16[(t_s8[(((t_u16[(f5(1, ((unsigned char)(g_s16[2]) >> ((t_u8[(((unsigned char)(g_s8[1]) ^ (unsigned char)(t_s16[(((unsigned char)((*p_u32)) % ((unsigned char)(1) | 1))) & 3]))) & 3]) & 7)), 0)) & 3]) || (t_s16[(0) & 3]))) & 3]) & 3]) << ((g_s8[3]) & 7))) ^ (unsigned char)(((unsigned short)(a2) != (unsigned char)((*p_u32)))))) {
            g_u32[1] = (unsigned long)(((unsigned char)(((unsigned short)(g_u8[3]) * (unsigned short)(0xffffU)))));
            v0 = (unsigned long)(((256) && (((0x12345UL) || (1)))));
        } else {
            t_s8[(((unsigned short)(0) | (unsigned short)(g_s8[0]))) & 3] = (signed char)(((unsigned char)(f6(t_s16[(g_s32[2]) & 3], (((*p_u32)) ? (0xffffU) : (2)), 32768))));
            v1 = (signed char)(((unsigned short)(7)));
        }
        (void)f1(f2(300, ((unsigned short)(0xffffffffUL) == (unsigned char)(v0)), 7), f5(3, 0xdeadbeefUL, ((short)(32767))), ((g_s16[1]) || (255)));
    }
    t_u32[(f0(((unsigned char)((*p_u16))), 100, g_u32[1])) & 3] = (unsigned long)(((unsigned long)(f3(200, ((unsigned long)(g_u16[1]) - (unsigned long)(0xdeadbeefUL)), 7)) ^ (unsigned long)(((unsigned short)(v0) % ((unsigned short)(g_u8[3]) | 1)))));
    g_s8[2] = (signed char)(f0(((long)(4660)), ((unsigned long)(t_u8[(((unsigned long)(t_u8[(((unsigned short)(t_s8[((!(unsigned long)(256))) & 3]) >> ((v1) & 15))) & 3]) - (unsigned long)(v1))) & 3]) >> ((t_s8[(((a0) ? (a2) : (g_s16[3]))) & 3]) & 31)), 200));
    g_s8[2] = (signed char)(f3(t_s16[(a2) & 3], t_s32[(0) & 3], ((signed char)(t_u32[(((unsigned short)(t_u16[(((unsigned short)(g_s16[3]) * (unsigned short)(a2))) & 3]) % ((unsigned short)(v2) | 1))) & 3]))));
    return (signed char)(f2(300, t_u8[(v0) & 3], ((unsigned long)(a2) + (unsigned long)(a0))));
}

static unsigned long f8(signed char a0, unsigned char a1, short a2)
{
    unsigned short v0 = (unsigned short)0;
    signed char v1 = (signed char)127;
    unsigned long v2 = (unsigned long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    t_s16[(f3(t_s32[(((long)(a2) >> ((v0) & 31))) & 3], t_s32[(((short)(t_u32[(((t_s16[(((unsigned long)(255) & (unsigned long)(g_s8[2]))) & 3]) ? (v1) : (t_u16[((-(unsigned short)(t_s32[(((a2) ? (t_u8[(((unsigned char)((*p_u32)))) & 3]) : (g_s32[1]))) & 3]))) & 3]))) & 3]) < (short)(256))) & 3], ((unsigned char)(0x7fffffffUL) & (unsigned char)(a0)))) & 3] = (short)((unsigned short)t_s16[(f3(t_s32[(((long)(a2) >> ((v0) & 31))) & 3], t_s32[(((short)(t_u32[(((t_s16[(((unsigned long)(255) & (unsigned long)(g_s8[2]))) & 3]) ? (v1) : (t_u16[((-(unsigned short)(t_s32[(((a2) ? (t_u8[(((unsigned char)((*p_u32)))) & 3]) : (g_s32[1]))) & 3]))) & 3]))) & 3]) < (short)(256))) & 3], ((unsigned char)(0x7fffffffUL) & (unsigned char)(a0)))) & 3] + (unsigned short)(f2(((unsigned short)(32767) / ((unsigned short)(v0) | 1)), a1, ((unsigned short)(g_u8[3]) ^ (unsigned short)(255)))));
    for (i1 = 0; i1 < 3; i1++) {
        for (i2 = 0; i2 < 2; i2++) {
            a2 = (short)((-(unsigned long)(f5(100, ((unsigned short)(v1) * (unsigned short)(v1)), ((short)(a2))))));
        }
        g_s16[0] = (short)(((unsigned short)(((unsigned char)(t_s16[(f5(((unsigned char)(t_s32[(((unsigned long)(2) & (unsigned long)(t_u32[(g_s16[1]) & 3]))) & 3]) / ((unsigned char)(t_s16[(((long)((*p_u8)) >> ((a0) & 31))) & 3]) | 1)), ((short)(t_s16[(((unsigned short)(g_s8[1]) << ((g_u32[2]) & 15))) & 3]) >> (((*p_u32)) & 15)), 200)) & 3]) << ((0x8000U) & 7)))));
        p_u16 = &t_u16[(f5((*p_u16), ((g_s8[0]) || ((*p_u32))), 300)) & 3];
    }
    (void)f1(((unsigned short)(t_s8[(f4(a2, ((unsigned char)(0x7fffffffUL) >> ((t_u32[(((unsigned short)(0xffffU) * (unsigned short)(g_s32[0]))) & 3]) & 7)), ((unsigned char)(t_s8[(((unsigned short)(a0) ^ (unsigned short)(0x7fffffffUL))) & 3]) & (unsigned char)(t_s16[(((unsigned short)((*p_u16)) < (unsigned long)(a2))) & 3])))) & 3]) & (unsigned short)(32767)), ((unsigned short)(g_s32[0]) < (unsigned short)(t_s16[((*p_u32)) & 3])), f2(((g_u16[3]) && (a0)), 2, ((unsigned long)(t_u8[(((unsigned long)(g_s32[3]) ^ (unsigned long)(a1))) & 3]))));
    g_s16[1] = (short)(f5((*p_u32), t_s32[(((unsigned char)(g_u8[1]) != (unsigned char)(t_s16[(t_s16[(((signed char)(4660) < (unsigned long)(0x8000U))) & 3]) & 3]))) & 3], t_u8[(g_u16[0]) & 3]));
    for (i1 = 0; i1 < 2; i1++) {
        p_u32 = &t_u32[(((signed char)(g_s32[3]) >> ((a2) & 7))) & 3];
    }
    (void)f6(((short)(t_s16[(((unsigned short)(2) + (unsigned short)((*p_u16)))) & 3]) >> ((g_u32[1]) & 15)), ((unsigned long)(7) ^ (unsigned long)(g_s16[1])), (~(unsigned long)(0x10000UL)));
    return (unsigned long)((~(unsigned short)(((unsigned short)((*p_u8)) / ((unsigned short)(t_u16[(f1(a1, t_s32[(((signed char)(t_s32[(f0(100, ((signed char)(v1)), ((t_u8[(((long)((*p_u32)) >> ((0x10000UL) & 31))) & 3]) ? (v0) : (g_u16[1])))) & 3]) >> ((t_u16[(((unsigned char)(t_s32[(t_s8[(t_s32[(a2) & 3]) & 3]) & 3]) ^ (unsigned char)(g_u8[2]))) & 3]) & 7))) & 3], t_u8[(((unsigned char)(v0) & (unsigned char)(g_s32[2]))) & 3])) & 3]) | 1)))));
}

static signed char f9(signed char a0, unsigned long a1, signed char a2)
{
    short v0 = (short)1;
    unsigned short v1 = (unsigned short)4660;
    unsigned short v2 = (unsigned short)1;
    unsigned char i1, i2, i3, i4;
    g_u8[3] = (unsigned char)(f5(200, t_u8[(((v2) ? (0xffffffffUL) : (128))) & 3], ((unsigned char)(a0) & (unsigned char)(256))));
    (void)f3(f2(200, ((unsigned char)(a0) << ((v1) & 7)), t_s8[(((unsigned short)(127) | (unsigned short)(255))) & 3]), v2, a0);
    return (signed char)(f3(a1, ((short)(a2) >> ((v0) & 15)), g_s32[0]));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((long)fz_in[j][0], (signed char)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (long)fz_in[j][4], (unsigned char)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (unsigned char)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((unsigned char)fz_in[j][9], (unsigned long)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((short)fz_in[j][12], (unsigned char)fz_in[j][13], (unsigned char)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((short)fz_in[j][15], (unsigned char)fz_in[j][16], (unsigned short)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (unsigned char)fz_in[j][19], (signed char)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (unsigned long)fz_in[j][22], (signed char)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((signed char)fz_in[j][24], (unsigned char)fz_in[j][25], (short)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((signed char)fz_in[j][27], (unsigned long)fz_in[j][28], (signed char)fz_in[j][29]);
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
