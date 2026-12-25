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
    {0x12eeUL, 0xb49aUL, 0xa06bUL, 0x190e2UL, 0x81c1UL, 0xffff7e4bUL, 0xdeadc8a7UL, 0xffff57fdUL, 0x46d4UL, 0x7fff20d3UL, 0x27eaUL, 0x7fff5030UL, 0x67c1UL, 0xf49eUL, 0xff22UL, 0x27f2UL, 0xabddUL, 0x169b7UL, 0x7fffde19UL, 0x897bUL, 0xdead29c1UL, 0x7fff09deUL, 0xcce2UL, 0xb010UL, 0x95e1UL, 0x8000af8aUL, 0xc269UL, 0xdf4eUL, 0x8e48UL, 0xffffc2baUL},
    {0xb9f2UL, 0x1c0UL, 0xb0a6UL, 0x41d9UL, 0x8af9UL, 0xb4c1UL, 0xdead17caUL, 0x897eUL, 0x742fUL, 0x5e0dUL, 0xcd35UL, 0x80008d65UL, 0x94ccUL, 0x3606UL, 0xffffb9f6UL, 0xad1aUL, 0xd65dUL, 0x800050e2UL, 0x4f89UL, 0x5eaUL, 0x1a71bUL, 0xffffd027UL, 0x99a6UL, 0x800081b7UL, 0x1a8a0UL, 0x7fff601cUL, 0xdead5942UL, 0xcf76UL, 0xde8aUL, 0xd23dUL},
    {0x4284UL, 0xc513UL, 0xfbb7UL, 0x297bUL, 0x387fUL, 0xdead5aeeUL, 0x973fUL, 0x7fc5UL, 0xfd38UL, 0x3fa1UL, 0x5974UL, 0xdead0b37UL, 0xd407UL, 0xee2cUL, 0x800050eeUL, 0xc629UL, 0xf094UL, 0x879UL, 0x63b3UL, 0xdead8313UL, 0x5677UL, 0x177f0UL, 0x2917UL, 0x800042f3UL, 0x50f5UL, 0x7fff1efaUL, 0x3a15UL, 0xdb85UL, 0x3489UL, 0xdeadda1dUL},
    {0x949dUL, 0x1c466UL, 0x9f1eUL, 0x8ef7UL, 0x13814UL, 0x1ad1UL, 0x3a12UL, 0x8c99UL, 0x5fb6UL, 0x797dUL, 0x1a30UL, 0x7fffeaf2UL, 0x83b3UL, 0x13583UL, 0xffff77cfUL, 0x3909UL, 0xdead3a63UL, 0x9d87UL, 0xd647UL, 0xdead7d2bUL, 0x76fUL, 0xa487UL, 0x4b0fUL, 0x13411UL, 0x80003f5cUL, 0xbf2cUL, 0x7fffbc4cUL, 0x5488UL, 0x4da5UL, 0x321cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x82eefe53UL, 0xfb34c377UL, 0x74877cafUL, 0x41ade1dcUL, 0x228c881dUL, 0x67fc83a6UL, 0x71ac5542UL, 0x9ac03e00UL, 0x389ec662UL, 0xcc0bd3f7UL, 0xdc4e6f7bUL, 0xfd4d5a98UL, 0xefb4d912UL, 0xbb2c5df3UL, 0x7e811d62UL, 0x7e05b39cUL, 0x1d921fb1UL, 0x8480e53dUL, 0x54f3fa0eUL, 0xc72893b6UL, 0xb6c50adeUL, 0x64cd30a2UL, 0x28ba5ad7UL, 0x8c643ea6UL, 0x3e437d81UL, 0x2e5fd121UL, 0x3db82d5UL, 0x472a4fecUL, 0x7fdcab2UL, 0xb461e6b5UL, 0xcc05f822UL, 0xc604f6e5UL, 0x6ccb3839UL, 0x1aa552deUL, 0x3345f365UL, 0x1ffe164dUL, 0x1e4cc27eUL, 0x4d15d09bUL, 0xf0a3df80UL, 0x4595e2d0UL, 0xb55b534aUL, 0x189e31edUL, 0x3250e4eeUL, 0xfc4bd96bUL, 0x3f2a5e0cUL, 0x6f28d96bUL, 0x7901be9UL, 0xa88d7f73UL},
    {0xabe6b785UL, 0x89db21d8UL, 0x3701d540UL, 0x1bdd8d1aUL, 0xae035892UL, 0xd916b4ebUL, 0xb886c373UL, 0x95148f6cUL, 0x1e14405fUL, 0x4bb5ec53UL, 0x71a44b18UL, 0x31da2437UL, 0x91199cdaUL, 0xdbe272e4UL, 0xa6236870UL, 0x878c2c4cUL, 0x256952c9UL, 0xabc236cdUL, 0xe76df217UL, 0x65ca90c2UL, 0x8d4dbf17UL, 0x1414bbadUL, 0x3abdf0d9UL, 0x50ca9294UL, 0x9775d792UL, 0x9e0ea397UL, 0xfee52145UL, 0xfecfcc7UL, 0x2650d811UL, 0xf78f91fcUL, 0xacdaa82cUL, 0xd901a0fdUL, 0xc4ef066cUL, 0x8ecbaaa6UL, 0xe91fd1b0UL, 0xa1665a07UL, 0x4f9a3d12UL, 0xffded6feUL, 0x3693defeUL, 0x28659a82UL, 0x8bbdbc7dUL, 0xb6ab2443UL, 0x8df107aUL, 0x25f7a5e5UL, 0xf9062310UL, 0x1c95d907UL, 0xc1a64607UL, 0x15adb7a3UL},
    {0x3f950718UL, 0xdd921f63UL, 0x92fef5ecUL, 0x6e853dbdUL, 0x993e53daUL, 0x8b9a462fUL, 0xe05bf7d1UL, 0xb295d762UL, 0xf20c4eadUL, 0xc0322bb4UL, 0xaf59eff1UL, 0x758961bcUL, 0x4555d43cUL, 0xa0bea892UL, 0x85644ef1UL, 0x949604a5UL, 0x3cc4999bUL, 0x169e59f0UL, 0x86e9d15fUL, 0x883ffeedUL, 0xd140eb08UL, 0x687a268fUL, 0x6e570c17UL, 0x200677d5UL, 0x3b17ab32UL, 0xb9bf3430UL, 0x2100dfc1UL, 0x884c61a9UL, 0xc176263aUL, 0xd56ff111UL, 0xe2642bf1UL, 0xb8b16913UL, 0xc6c0bd71UL, 0xbec251e2UL, 0x91601dfeUL, 0x1ee4a3d6UL, 0x3f4bb57fUL, 0xf374e45fUL, 0xeb446f63UL, 0xcfbca1c1UL, 0xc3d52e9dUL, 0x38097fdbUL, 0x847dda2cUL, 0xfa55fbc5UL, 0x7bf7d14cUL, 0x131f81eeUL, 0x4b37ebc7UL, 0x33f30757UL},
    {0xe75eb048UL, 0xbaebe541UL, 0x9d9fffe4UL, 0x1367eabcUL, 0x369d6065UL, 0x59c844aaUL, 0xd733b1e6UL, 0xb21d31feUL, 0x740c74efUL, 0x8c121bb6UL, 0xd10835dcUL, 0x7235972dUL, 0xaa3986bbUL, 0xb121ecb7UL, 0xef7ca2d6UL, 0x9ba44003UL, 0x6e527751UL, 0xeaed55a2UL, 0xf131300cUL, 0xaea890cbUL, 0xa3438d3fUL, 0x22ef04c2UL, 0x34158df5UL, 0x9a66064cUL, 0x427e2b81UL, 0xcc74af46UL, 0x55842b55UL, 0x2d05cc09UL, 0x1c366259UL, 0x53d6003eUL, 0xfd7a59cUL, 0x5fbe1d14UL, 0xf1702fa4UL, 0xb67340e2UL, 0x26e0c046UL, 0x74c2bde0UL, 0x244fb7c3UL, 0x5113f908UL, 0xd1d67b18UL, 0xd9b92dd9UL, 0x413f6404UL, 0xcf823a0fUL, 0xf397ab80UL, 0x89aace76UL, 0x20f57e6UL, 0x7af8fde1UL, 0xcb2a82b3UL, 0x47e2a0eaUL},
};

static signed char f0(signed char a0, unsigned short a1, long a2);
static unsigned short f1(long a0, long a1, short a2);
static signed char f2(signed char a0, unsigned long a1, signed char a2);
static signed char f3(signed char a0, long a1, short a2);
static signed char f4(unsigned short a0, signed char a1, unsigned short a2);
static unsigned char f5(unsigned long a0, unsigned char a1, long a2);
static short f6(short a0, unsigned long a1, long a2);
static unsigned char f7(unsigned char a0, unsigned char a1, unsigned short a2);
static signed char f8(unsigned short a0, signed char a1, unsigned char a2);
static short f9(long a0, unsigned short a1, signed char a2);

static signed char f0(signed char a0, unsigned short a1, long a2)
{
    unsigned short v0 = (unsigned short)255;
    unsigned char i1, i2, i3, i4;
    t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_s32[((!(unsigned char)(t_s16[(((unsigned char)(v0) / ((unsigned char)(g_u16[3]) | 1))) & 3]))) & 3]) ^ (unsigned char)(256))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_u32[1]) * (unsigned short)(a1))) >> 2) & 255)]) & 3] = (signed char)(((unsigned char)(((unsigned short)(t_u16[(((short)(0xffffU) == (signed char)(0xffffffffUL))) & 3]) << ((a0) & 15))) | (unsigned char)(((unsigned long)(a2) >> ((128) & 31)))));
    return (signed char)(((unsigned char)(g_s16[2]) + (unsigned char)(a0)));
}

static unsigned short f1(long a0, long a1, short a2)
{
    unsigned long v0 = (unsigned long)3;
    unsigned char i1, i2, i3, i4;
    if (a2 == 0) return (*p_u8);
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(t_s8[(((unsigned char)((*p_u16)) - (unsigned char)(0xdeadbeefUL))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(t_u32[(((unsigned char)(t_s8[(((unsigned long)(g_u8[1]) + (unsigned long)(a1))) & 3]) % ((unsigned char)(3) | 1))) & 3]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(t_s8[(((unsigned short)(0xdeadbeefUL) >> ((g_s32[1]) & 15))) & 3]) | (unsigned long)(256))) >> 2) & 255)]) {
        (*p_u8) = (unsigned char)(((unsigned short)(((unsigned short)(a0) >> ((t_u8[(0xdeadbeefUL) & 3]) & 15))) | (unsigned short)(g_u16[0])));
    }
    return (unsigned short)(g_u16[2]);
}

static signed char f2(signed char a0, unsigned long a1, signed char a2)
{
    unsigned short v0 = (unsigned short)0xffffU;
    unsigned char i1, i2, i3, i4;
    if (((signed char)(g_u32[2]))) {
        a1 = (unsigned long)(g_u16[2]);
    } else {
        a1 = (unsigned long)(((unsigned long)(7) + (unsigned long)(((unsigned char)(t_s32[(g_u32[3]) & 3]) >> ((v0) & 7)))));
    }
    return (signed char)(g_s32[1]);
}

static signed char f3(signed char a0, long a1, short a2)
{
    unsigned long v0 = (unsigned long)2;
    unsigned char i1, i2, i3, i4;
    return (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((0xdeadbeefUL) ? (v0) : (a2))) >> 2) & 15) << 8) + (((unsigned short)(((0xffffffffUL) && (0x8000U))) >> 2) & 255)]);
}

static signed char f4(unsigned short a0, signed char a1, unsigned short a2)
{
    short v0 = (short)0;
    unsigned char i1, i2, i3, i4;
    return (signed char)(((unsigned short)(t_u8[(((long)(t_u8[(((unsigned long)(0x8000U) ^ (unsigned long)(g_s8[0]))) & 3]) < (unsigned short)(127))) & 3]) ^ (unsigned short)(t_u8[(((unsigned char)(v0) == (unsigned short)(7))) & 3])));
}

static unsigned char f5(unsigned long a0, unsigned char a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    return (unsigned char)(((unsigned long)(0xffffffffUL) ^ (unsigned long)(a1)));
}

static short f6(short a0, unsigned long a1, long a2)
{
    unsigned short v0 = (unsigned short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(a2) + (unsigned short)(g_s16[1]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)((*p_u32)) % ((unsigned short)((*p_u16)) | 1))) >> 2) & 255)]) {
        (*p_u8) = (unsigned char)(32767);
    }
    return (short)(((unsigned char)(0x10000UL) - (unsigned char)(a0)));
}

static unsigned char f7(unsigned char a0, unsigned char a1, unsigned short a2)
{
    long v0 = (long)0xffffU;
    signed char v1 = (signed char)255;
    unsigned char v2 = (unsigned char)127;
    unsigned char i1, i2, i3, i4;
    (void)f5(((unsigned long)(1) - (unsigned long)(g_u16[3])), ((unsigned short)(a1) & (unsigned short)(g_s8[0])), ((unsigned long)(a0) & (unsigned long)(g_s8[3])));
    v0 = (long)(0);
    t_s16[(f0(1, ((short)(a0) != (unsigned long)(g_u32[3])), t_s32[(((unsigned short)(t_s16[(((unsigned long)(g_u8[0]))) & 3]) >> ((t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_s8[0]) > (unsigned short)(a2))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v0) < (unsigned char)(t_s16[(((v2) ? (a0) : (a2))) & 3]))) >> 2) & 255)]) & 3]) & 15))) & 3])) & 3] = (short)(((signed char)(((0xffffffffUL) ? (t_u16[(((unsigned short)((*p_u32)))) & 3]) : (t_s8[(f5(5, ((0x80000000UL) || (255)), 0)) & 3]))) > (short)(f3(1, 0, 1))));
    return (unsigned char)(((unsigned long)(f4(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)(0) + (((unsigned short)(((t_u16[(t_s8[(((short)(v0) >> ((4660) & 15))) & 3]) & 3]) ? ((*p_u32)) : (128))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(g_u16[2]) >> ((g_u32[1]) & 7))) >> 2) & 255)], 100, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_s8[(((unsigned char)(v1) / ((unsigned char)(a2) | 1))) & 3]) | (unsigned char)(a2))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_s16[(((unsigned char)(g_s16[0]) / ((unsigned char)(g_s8[0]) | 1))) & 3]) / ((unsigned char)(a1) | 1))) >> 2) & 255)])) >> ((f0(((long)(t_u8[(((unsigned long)(7))) & 3]) == (long)(g_u8[3])), 2, 32768)) & 31)));
}

static signed char f8(unsigned short a0, signed char a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)5;
    unsigned short v1 = (unsigned short)128;
    unsigned long v2 = (unsigned long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    if (g_s8[3]) {
        g_s8[3] = (signed char)((unsigned char)g_s8[3] - (unsigned char)(v0));
        v2 &= (unsigned long)(((signed char)(((unsigned long)(0x7fffffffUL) - (unsigned long)(t_s8[(f4(((127) ? ((*p_u8)) : (t_u8[(((unsigned char)((*p_u8)) * (unsigned char)(g_u32[0]))) & 3])), g_u16[0], 7)) & 3])))));
    } else {
        g_u8[3] = (unsigned char)(((unsigned long)(((long)(g_u16[0]) >> ((3) & 31))) >= (signed char)(f2(g_s16[1], v0, t_s32[(((3) || ((*p_u32)))) & 3]))));
        for (i2 = 0; i2 < 2; i2++) {
            t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((g_u32[0]) ? ((*p_u16)) : ((*p_u32)))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(g_s8[3]) < (unsigned short)(a0))) >> 2) & 255)]) & 3] = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(g_s16[2]) >> ((v2) & 7))) >> 2) & 15) << 8) + (((unsigned short)(4660) >> 2) & 255)]);
            g_u32[0] = (unsigned long)(((unsigned short)(((unsigned short)(g_s16[0]) << ((t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(256) - (unsigned long)(v0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(0x12345UL) | (unsigned char)(0))) >> 2) & 255)]) & 3]) & 15))) * (unsigned short)(f2(0, 1, ((unsigned long)(4660) - (unsigned long)(g_s16[1]))))));
        }
    }
    return (signed char)(g_u16[1]);
}

static short f9(long a0, unsigned short a1, signed char a2)
{
    unsigned short v0 = (unsigned short)127;
    short v1 = (short)127;
    unsigned char v2 = (unsigned char)0x8000U;
    unsigned char i1, i2, i3, i4;
    g_s8[0] = (signed char)((unsigned char)g_s8[0] & (unsigned char)(((unsigned char)((!(unsigned short)(v2))) * (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((g_u32[3]) || (5))) >> 2) & 15) << 8) + (((unsigned short)(g_u32[1]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(0x12345UL) & (unsigned char)(255))) >> 2) & 255)]) & 3]) >> ((g_u16[2]) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(0xffffffffUL))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)((((*p_u32)) ? (a0) : (a1))) >> 2) & 255)]))));
    if (f1(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((g_u32[2]) ? (t_u16[(t_u32[(a2) & 3]) & 3]) : (v2))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0x80000000UL) >> 2) & 15) << 8) + (((unsigned short)(t_s16[(v2) & 3]) >> 2) & 255)]) >> 2) & 255)], 200, 2)) {
        g_u8[1] = (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((~(unsigned long)(g_s32[3]))) >> 2) & 15) << 8) + (((unsigned short)(t_s32[(((unsigned long)(0x80000000UL) << ((1) & 31))) & 3]) >> 2) & 255)]);
        t_u32[(((0x8000U) || (g_s16[3]))) & 3] = (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s32[1]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(0xdeadbeefUL) >> ((a2) & 15))) >> 2) & 15) << 8) + (((unsigned short)(g_u8[1]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)((*p_u32)) == (long)((*p_u8)))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(0x80000000UL) >> 2) & 255)]) >> 2) & 255)]);
        a1 = (unsigned short)(0xdeadbeefUL);
    } else {
        (*p_u16) = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_s32[(v1) & 3]) >= (signed char)((*p_u32)))) >> 2) & 15) << 8) + (((unsigned short)(((long)(t_u8[(v1) & 3]))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(0x7fffffffUL) ^ (unsigned char)(t_u32[(((unsigned long)(v1) + (unsigned long)(t_u8[(((4660) ? (t_s32[(((a1) ? (0xffffU) : (0xffffU))) & 3]) : (g_u32[1]))) & 3]))) & 3]))) >> 2) & 255)]);
    }
    t_s16[(((signed char)(0xffffU) >> ((t_s32[(((unsigned char)(g_s16[0]) << ((g_s8[2]) & 7))) & 3]) & 7))) & 3] = (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((0x12345UL) ? (a0) : (3))) >> 2) & 15) << 8) + (((unsigned short)(((long)(a2) != (unsigned char)(g_u8[0]))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v1) | (unsigned char)(v1))) >> 2) & 255)]);
    (*p_u16) = (unsigned short)(((unsigned short)(f0(0x10000UL, ((long)((*p_u32))), 32768)) - (unsigned short)(((t_s16[((((*p_u8)) ? (7) : (a0))) & 3]) ? ((*p_u8)) : (g_u8[0])))));
    return (short)(a2);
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
        fz_res[j * 10 + 0] = (unsigned long)f0((signed char)fz_in[j][0], (unsigned short)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((long)fz_in[j][3], (long)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (unsigned long)fz_in[j][7], (signed char)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (long)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned short)fz_in[j][12], (signed char)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (unsigned char)fz_in[j][16], (long)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((short)fz_in[j][18], (unsigned long)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (unsigned char)fz_in[j][22], (unsigned short)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned short)fz_in[j][24], (signed char)fz_in[j][25], (unsigned char)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((long)fz_in[j][27], (unsigned short)fz_in[j][28], (signed char)fz_in[j][29]);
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
