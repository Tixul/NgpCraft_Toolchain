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
    {0x800042b0UL, 0x48bcUL, 0x12626UL, 0x4c13UL, 0x643cUL, 0x7fff28e0UL, 0x1d04UL, 0xcb95UL, 0xe1a7UL, 0xae9fUL, 0x4118UL, 0x1ac3eUL, 0x800062c5UL, 0x14871UL, 0x57a6UL, 0xf16cUL, 0x3bcdUL, 0xcc65UL, 0x71e8UL, 0x95a7UL, 0x6885UL, 0xdbf0UL, 0x465bUL, 0x13cc6UL, 0xf319UL, 0xf61bUL, 0x7fff5473UL, 0xe588UL, 0x1f0eUL, 0xd751UL},
    {0xa222UL, 0xd70fUL, 0x9e48UL, 0x2edUL, 0xdead399fUL, 0x75d8UL, 0x8004UL, 0x7fff2f0aUL, 0xc8c1UL, 0xda16UL, 0x97dfUL, 0x401dUL, 0xf58aUL, 0x6d36UL, 0xffff6b40UL, 0x41b4UL, 0x1ea44UL, 0x4b1aUL, 0xf3b6UL, 0xffff1beaUL, 0x11192UL, 0x8ab5UL, 0x1eb16UL, 0xed6dUL, 0x53d8UL, 0xffffb5d2UL, 0xae93UL, 0xa6a5UL, 0x137b2UL, 0x656UL},
    {0xdb97UL, 0xb945UL, 0xffff8931UL, 0xa9fdUL, 0xffff71d6UL, 0xc5f1UL, 0x1709UL, 0xe40UL, 0x580aUL, 0x7058UL, 0x181c4UL, 0x80000fdbUL, 0xfdf7UL, 0x3f04UL, 0x48e5UL, 0x124c7UL, 0xcbc6UL, 0xc0c5UL, 0xb492UL, 0xa5d5UL, 0x6635UL, 0xb41dUL, 0x7ffff6a7UL, 0x19437UL, 0x8163UL, 0xf529UL, 0x80f7UL, 0x726UL, 0xc392UL, 0xb6eeUL},
    {0x347eUL, 0x4fa3UL, 0xcaebUL, 0x7592UL, 0x713aUL, 0xe395UL, 0x350aUL, 0xacadUL, 0xa684UL, 0xf1f1UL, 0x48bcUL, 0x83ccUL, 0x7fd6UL, 0x1b3baUL, 0xdead47e3UL, 0x2fc3UL, 0x9585UL, 0xe771UL, 0x3f60UL, 0x8341UL, 0xffffdeb8UL, 0xffff7945UL, 0x30a5UL, 0xc2e7UL, 0x154fUL, 0x80007670UL, 0x4a65UL, 0x60e4UL, 0xf66bUL, 0x23c4UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xd8ecf22bUL, 0xfb0c75b8UL, 0xd6e6db50UL, 0x5d742a9eUL, 0x18472085UL, 0x8e8d9f20UL, 0x7349315eUL, 0xfef71954UL, 0xd17d14c7UL, 0xea7d4567UL, 0xa802f4aaUL, 0x7fb5e2f5UL, 0x441fdd00UL, 0x5fbc737dUL, 0x2aaded08UL, 0x1103bdaUL, 0xe2d8c4ffUL, 0x3d92895dUL, 0xced610a8UL, 0x43a17cc8UL, 0x6c185f6aUL, 0xbde9d109UL, 0xfaf721eeUL, 0x334abc95UL, 0x4a4c1a76UL, 0x3c41e4a4UL, 0x5cc5efaaUL, 0x8624f4d7UL, 0x3b5adf3cUL, 0x35ff3c10UL, 0xf787470aUL, 0x92607326UL, 0xa9bc853dUL, 0x8f68d4afUL, 0x5ceb05dfUL, 0x9037078cUL, 0xda26dcbbUL, 0x6de13365UL, 0x8f8c3b99UL, 0xcc9f2efUL, 0xeac6fbc6UL, 0xe94c63ffUL, 0x7df03cdeUL, 0x6111fc32UL, 0x591466a4UL, 0xec74e48cUL, 0xe6043a0UL, 0x2be37ab2UL},
    {0xcbc3d32dUL, 0x1e3555beUL, 0xd339fa4cUL, 0x290842ffUL, 0x97cdf8e5UL, 0xb502cac0UL, 0x36968dacUL, 0xb7aa5c8bUL, 0xd5ed08c3UL, 0x9b73a6c7UL, 0x2af44137UL, 0x7f9979eUL, 0xaf011b2bUL, 0x23518692UL, 0x3f07aa63UL, 0xeb18a36bUL, 0xf342cabbUL, 0xbdcbdf80UL, 0x382574f1UL, 0x48103a4cUL, 0xbeea2cb7UL, 0x2284b128UL, 0x68479369UL, 0x7a4f9222UL, 0xf6ea9056UL, 0x139c8728UL, 0x40efc4dbUL, 0xed95263eUL, 0x64c6f944UL, 0xdba78e55UL, 0xa324f492UL, 0x319f94f8UL, 0xd89eaedeUL, 0x9734c4afUL, 0x49069a7cUL, 0x57e3600eUL, 0x6524d683UL, 0xa0a16f18UL, 0x9e392b31UL, 0x2d34c48dUL, 0xc4940cd3UL, 0xd96a0b84UL, 0x33380369UL, 0xfa4ec7c8UL, 0x38becf15UL, 0xac422bdeUL, 0x529a4367UL, 0x57896d32UL},
    {0x635a5223UL, 0x3f762b07UL, 0xf92b3ac7UL, 0x132e8392UL, 0xc7518b52UL, 0x600a8c07UL, 0x46d58cd2UL, 0xfeb7e929UL, 0x4020e444UL, 0x12d99386UL, 0xa282e57bUL, 0x3ce05a73UL, 0x49ff258cUL, 0x204f7a82UL, 0xe4977f46UL, 0x46a78275UL, 0x3e40b2bfUL, 0x124c0440UL, 0x918aa5d9UL, 0x9626aaf3UL, 0x1e0b947aUL, 0xca205dcaUL, 0x1d29b0f0UL, 0xc216f2ffUL, 0xe57caac8UL, 0xb4f0dd66UL, 0xfcb825a4UL, 0x9b0949aUL, 0xcb4f8bf6UL, 0x63f2e49cUL, 0x2b0b9671UL, 0xc141ff7bUL, 0x985936b0UL, 0xd79c54e7UL, 0xdac6d0d4UL, 0xb69b958UL, 0x5fe440bbUL, 0x9079733fUL, 0x77b00a57UL, 0x30fdda92UL, 0xf7488853UL, 0xbecb04e2UL, 0x239ff9b8UL, 0x652741e5UL, 0xb6ba3c66UL, 0x2c32646dUL, 0x26f6471dUL, 0x9c3e1f75UL},
    {0x245e33dUL, 0xadb4405aUL, 0xde7db4adUL, 0xf564bdbUL, 0x93f7b1ebUL, 0x6bbb40cfUL, 0xa58702a8UL, 0xc9976cebUL, 0x73e54fedUL, 0xa7b88bdeUL, 0x8dd87f03UL, 0x9d389f2eUL, 0xf2d46a14UL, 0x438fc564UL, 0xd47dc7f8UL, 0xc6dbb12eUL, 0xf59777daUL, 0x68c5a291UL, 0xc3291a93UL, 0xe9768f4bUL, 0x9b2e93cfUL, 0xff4825e9UL, 0xa7f39836UL, 0x13339e28UL, 0x9ee842dUL, 0xe5c3eaa5UL, 0x6bd31a7bUL, 0x7240380bUL, 0x9573c5ffUL, 0xa64ea3f9UL, 0xe3cd1290UL, 0x3bc2890aUL, 0x65674e82UL, 0x48b327b7UL, 0x2590844cUL, 0xc3c4af7bUL, 0xc6ba24d6UL, 0x9372a0bcUL, 0x4d4a3eefUL, 0xbfe17a4cUL, 0x7b814016UL, 0x5e369b55UL, 0x8db483d8UL, 0x1d44f68dUL, 0xa190e0d1UL, 0xb3191695UL, 0x81834593UL, 0x146cba78UL},
};

static short f0(unsigned short a0, signed char a1, short a2);
static unsigned short f1(unsigned short a0, long a1, short a2);
static unsigned long f2(long a0, unsigned short a1, signed char a2);
static short f3(long a0, signed char a1, signed char a2);
static unsigned char f4(unsigned char a0, signed char a1, unsigned short a2);
static unsigned long f5(short a0, signed char a1, short a2);
static unsigned short f6(unsigned short a0, unsigned long a1, short a2);
static short f7(short a0, unsigned long a1, short a2);
static short f8(unsigned long a0, long a1, short a2);
static long f9(short a0, signed char a1, unsigned short a2);

static short f0(unsigned short a0, signed char a1, short a2)
{
    short v0 = (short)256;
    unsigned char i1, i2, i3, i4;
    t_u32[(0x8000U) & 3] = (unsigned long)(a0);
    a0 = (unsigned short)((*p_u32));
    if (32767) {
        v0 = (short)(((unsigned char)(((unsigned short)(256) & (unsigned short)(v0))) >> ((((signed char)(t_s32[(((short)(a2) >> ((0x80000000UL) & 15))) & 3]) != (unsigned short)(a2))) & 7)));
    } else {
        v0 = (short)(((unsigned short)(((short)(127) >> ((g_u16[1]) & 15)))));
    }
    return (short)(((unsigned long)(0x80000000UL) & (unsigned long)(v0)));
}

static unsigned short f1(unsigned short a0, long a1, short a2)
{
    unsigned char v0 = (unsigned char)0;
    unsigned char i1, i2, i3, i4;
    if (a2 == 2) return a0;
    return (unsigned short)(((unsigned long)(0xffffU) - (unsigned long)(t_s32[(v0) & 3])));
}

static unsigned long f2(long a0, unsigned short a1, signed char a2)
{
    unsigned char v0 = (unsigned char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned short)(((unsigned long)(((unsigned short)(v0) | (unsigned short)(a1))) & (unsigned long)((!(unsigned short)(255)))));
    t_s8[(((unsigned short)(g_u16[3]) ^ (unsigned short)(a0))) & 3] = (signed char)(((long)(((unsigned char)(t_s16[(((a0) ? (t_s32[(((signed char)((*p_u16)) >> ((7) & 7))) & 3]) : (0x8000U))) & 3]) <= (short)((*p_u8)))) >> ((((short)(a1))) & 31)));
    return (unsigned long)(g_u8[3]);
}

static short f3(long a0, signed char a1, signed char a2)
{
    long v0 = (long)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if (((unsigned char)(g_u8[0]) & (unsigned char)(a1))) {
        (*p_u8) = (unsigned char)(t_s32[(0x80000000UL) & 3]);
    }
    return (short)(((unsigned short)(g_u32[3]) * (unsigned short)(t_u32[(((g_u16[1]) ? (127) : (g_u16[1]))) & 3])));
}

static unsigned char f4(unsigned char a0, signed char a1, unsigned short a2)
{
    long v0 = (long)0xffffU;
    unsigned char i1, i2, i3, i4;
    a2 = (unsigned short)(((unsigned char)(((unsigned short)(32767) << ((a0) & 15)))));
    t_u8[(((unsigned short)(3) ^ (unsigned short)(a0))) & 3] = (unsigned char)(((((unsigned long)(a2))) ? (((unsigned short)(a2) == (unsigned long)(32767))) : (g_s32[0])));
    return (unsigned char)(((unsigned short)(t_s8[(((t_u32[(t_u16[((((*p_u32)) || (t_u16[(0x7fffffffUL) & 3]))) & 3]) & 3]) && (g_s32[2]))) & 3]) % ((unsigned short)(g_s32[3]) | 1)));
}

static unsigned long f5(short a0, signed char a1, short a2)
{
    long v0 = (long)256;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)(((unsigned short)(v0) * (unsigned short)(32767)));
}

static unsigned short f6(unsigned short a0, unsigned long a1, short a2)
{
    short v0 = (short)128;
    unsigned char i1, i2, i3, i4;
    if (a1 == 1) return t_u16[(t_u32[(3) & 3]) & 3];
    a0 = (unsigned short)(((unsigned short)(((unsigned short)(t_u8[(((t_s8[(((long)(t_s16[(a2) & 3]) > (unsigned short)(g_s32[1]))) & 3]) ? (g_u8[1]) : (g_u32[3]))) & 3]))) % ((unsigned short)(((unsigned short)(a2) % ((unsigned short)(g_s8[3]) | 1))) | 1)));
    return (unsigned short)(((32767) ? (t_s16[(0x80000000UL) & 3]) : (a0)));
}

static short f7(short a0, unsigned long a1, short a2)
{
    unsigned char v0 = (unsigned char)3;
    short v1 = (short)0x7fffffffUL;
    unsigned char v2 = (unsigned char)2;
    unsigned char i1, i2, i3, i4;
    (void)f5(g_s8[2], f4(100, 0, ((signed char)(0xffffffffUL) >> ((256) & 7))), f4(((unsigned char)(128)), 1, ((long)(t_s8[(((unsigned short)(0x10000UL) * (unsigned short)(v1))) & 3]) >> ((g_s16[3]) & 31))));
    if (((unsigned short)(f3(1, ((short)(128)), t_s8[(g_s8[0]) & 3])) / ((unsigned short)(((unsigned char)(0x12345UL) < (unsigned short)(0))) | 1))) {
        if (((unsigned char)(((unsigned char)(0x7fffffffUL) ^ (unsigned char)(0x80000000UL))) & (unsigned char)(f5(a2, v0, a2)))) {
            a0 = (short)(g_u8[2]);
            v1 = (short)(f5(3, ((unsigned char)(v0) >> ((32767) & 7)), ((unsigned char)(a0) >> ((3) & 7))));
            (*p_u8) = (unsigned char)(f6(((unsigned short)(g_u16[2]) > (unsigned long)(t_u32[(((unsigned short)(v0) - (unsigned short)(g_u32[3]))) & 3])), ((unsigned short)(t_u32[(((short)(g_s32[2]) != (unsigned long)((*p_u16)))) & 3]) + (unsigned short)(g_u8[0])), ((signed char)(g_s8[0]))));
        } else {
            v2 = (unsigned char)(f5(3, 1, 300));
            g_s32[1] = (long)(((unsigned long)(g_u32[3]) >> ((((unsigned char)(t_u16[(f1(0, 0x10000UL, 100)) & 3]) << ((v0) & 7))) & 31)));
        }
    } else {
        if (((f0(0, ((unsigned char)(v0) + (unsigned char)(g_u16[3])), 1)) || (f5(300, ((unsigned char)(g_s32[2]) * (unsigned char)((*p_u16))), 100)))) {
            g_u8[0] = (unsigned char)(f2(((long)(g_s8[0])), (*p_u16), 100));
            t_s32[(0xdeadbeefUL) & 3] = (long)(((unsigned short)((*p_u32)) | (unsigned short)(((unsigned char)(a1) << ((v0) & 7)))));
            a0 = (short)(v1);
        } else {
            v0 = (unsigned char)(((unsigned short)(((a2) && (g_u16[0]))) - (unsigned short)(((unsigned long)(t_s8[(((unsigned long)(v0) ^ (unsigned long)(3))) & 3]) | (unsigned long)(t_u32[(f6(((long)(t_s16[(g_u32[1]) & 3]) >> ((g_u32[1]) & 31)), 300, ((signed char)(a1)))) & 3])))));
            (*p_u32) = (unsigned long)(((unsigned char)(t_s8[(((unsigned long)(v0) ^ (unsigned long)(t_u32[(f1(1, g_u16[0], ((unsigned long)(t_u32[(0x7fffffffUL) & 3]) << ((128) & 31)))) & 3]))) & 3]) + (unsigned char)(((v0) ? ((*p_u32)) : (t_u8[(((unsigned short)(0x12345UL) & (unsigned short)(32767))) & 3])))));
        }
        for (i2 = 0; i2 < 1; i2++) {
            t_u32[(((long)(t_u32[(128) & 3]))) & 3] = (unsigned long)(f2(100, (*p_u32), 2));
            g_s8[3] = (signed char)(((unsigned long)(((unsigned short)(t_u8[(t_u32[(f3((*p_u16), v2, v1)) & 3]) & 3]) + (unsigned short)(a1))) + (unsigned long)(f2(g_u16[2], g_u32[0], t_s32[(((unsigned long)(g_s8[1]) & (unsigned long)(1))) & 3]))));
        }
    }
    t_u16[(f2(((signed char)(g_u16[0]) != (short)(0xffffffffUL)), ((unsigned long)(t_s32[(((unsigned char)(7) | (unsigned char)(a0))) & 3]) | (unsigned long)(2)), ((unsigned long)(a2) ^ (unsigned long)(g_u32[1])))) & 3] |= (unsigned short)(((unsigned short)(((long)(0))) + (unsigned short)(f2(1, 0, t_u16[(((signed char)(g_s32[3]) != (short)(t_s16[(((unsigned short)(a2) / ((unsigned short)(g_s8[2]) | 1))) & 3]))) & 3]))));
    g_s8[0] = (signed char)((unsigned char)g_s8[0] ^ (unsigned char)(((unsigned char)(((unsigned long)(t_u8[(f3(((unsigned short)((*p_u8)) - (unsigned short)(0xffffffffUL)), 3, ((a2) || (v0)))) & 3]) | (unsigned long)(0x80000000UL))) ^ (unsigned char)(((unsigned char)(0x8000U) + (unsigned char)(v0))))));
    v0 = (unsigned char)(f1(((unsigned char)(v1) < (unsigned char)(3)), ((unsigned short)(2) % ((unsigned short)((*p_u8)) | 1)), 100));
    return (short)(((unsigned char)(f5(100, 32768, 100)) * (unsigned char)(v1)));
}

static short f8(unsigned long a0, long a1, short a2)
{
    unsigned long v0 = (unsigned long)127;
    unsigned char v1 = (unsigned char)0xdeadbeefUL;
    short v2 = (short)32767;
    unsigned char i1, i2, i3, i4;
    if (f0(300, a1, ((unsigned short)(0xdeadbeefUL) % ((unsigned short)(v1) | 1)))) {
        a0 = (unsigned long)(((long)(((unsigned short)(v1) == (signed char)(a2))) != (unsigned short)(t_s32[(2) & 3])));
        if (t_s16[(g_u8[2]) & 3]) {
            g_u8[0] = (unsigned char)(0x8000U);
            t_u16[(f3(200, 32767, ((short)((*p_u8)) < (short)(t_s32[(((unsigned char)(t_s16[(t_s8[(((short)(0x80000000UL) >> ((g_s8[0]) & 15))) & 3]) & 3]) * (unsigned char)(g_u16[1]))) & 3])))) & 3] = (unsigned short)(((((unsigned long)(v1) + (unsigned long)(v1))) || ((((*p_u32)) && (5)))));
            v0 = (unsigned long)(f0(((unsigned long)(a1) >> (((*p_u16)) & 31)), 300, 2));
        } else {
            a1 = (long)(((unsigned long)(g_u8[2]) + (unsigned long)(((signed char)(a2)))));
            g_u16[0] = (unsigned short)(f5(((unsigned short)(g_s16[1]) - (unsigned short)(a0)), 100, g_s32[2]));
        }
    } else {
        (*p_u32) &= (unsigned long)((!(unsigned long)(((long)((*p_u8)) >> ((t_u8[(f3(g_u8[2], 200, ((unsigned short)(7) | (unsigned short)(g_u8[0])))) & 3]) & 31)))));
        a1 = (long)(t_u32[(256) & 3]);
    }
    if (((unsigned char)(f3(((short)(g_u16[2]) < (unsigned char)(t_u32[(((unsigned long)((*p_u8)) >= (short)((*p_u8)))) & 3])), ((unsigned char)(g_s32[3]) + (unsigned char)(v1)), 100)) - (unsigned char)(((unsigned short)(g_u8[1]) != (unsigned char)(128))))) {
        t_s8[(((g_s32[1]) || (g_u32[2]))) & 3] = (signed char)(f2(f2((((*p_u8)) || (t_s32[(t_s8[((*p_u8)) & 3]) & 3])), 200, ((short)(t_s8[(((long)(v2) > (long)(0x8000U))) & 3]))), (!(unsigned short)(v1)), ((unsigned char)((*p_u8)) * (unsigned char)(a1))));
        v1 = (unsigned char)((!(unsigned short)(((unsigned short)(128) % ((unsigned short)(t_s32[(((unsigned char)(v0) / ((unsigned char)(5) | 1))) & 3]) | 1)))));
    } else {
        if (f3(3, ((unsigned char)(t_s32[(((unsigned long)(0x10000UL))) & 3]) >= (signed char)(1)), ((unsigned long)(0xdeadbeefUL) | (unsigned long)(v1)))) {
            v2 = (short)(256);
            t_u8[(((unsigned short)(g_s32[2]) % ((unsigned short)(t_u16[(t_u16[((!(unsigned long)(v2))) & 3]) & 3]) | 1))) & 3] = (unsigned char)(((unsigned short)(g_s32[0]) | (unsigned short)(((unsigned long)(g_u32[3]) & (unsigned long)(t_u32[(((t_u8[(0) & 3]) || (0xffffU))) & 3])))));
            v1 = (unsigned char)(f1(v2, 0, ((short)((*p_u16)) >= (long)(t_u32[(((long)(0) != (unsigned short)(t_s8[(1) & 3]))) & 3]))));
        } else {
            g_s32[2] = (long)(a2);
            a0 = (unsigned long)(((unsigned short)(((unsigned long)(t_u16[(f1(1, (*p_u32), 0)) & 3]) + (unsigned long)(g_s16[3]))) > (unsigned short)(f6(g_s8[0], g_s32[3], a0))));
        }
        a1 = (long)(((unsigned short)(f5(3, v0, ((127) ? (a0) : (v2)))) & (unsigned short)(((v0) ? ((*p_u32)) : (127)))));
    }
    (void)f1(f4(g_s32[3], t_s32[(((unsigned short)(a0) & (unsigned short)(127))) & 3], a1), ((long)(a1)), ((long)((*p_u32)) != (unsigned short)(g_u32[2])));
    v1 -= (unsigned char)(((long)(((unsigned short)(128) + (unsigned short)(a0))) >> ((((127) ? (t_s32[(((unsigned char)(a2) / ((unsigned char)(32767) | 1))) & 3]) : (0xffffU))) & 31)));
    return (short)(((unsigned char)(((long)(g_s16[0]) == (long)(t_u32[(f6(((unsigned char)(256) * (unsigned char)(t_u32[(g_s32[2]) & 3])), ((unsigned short)(a2) + (unsigned short)(7)), 100)) & 3]))) >> ((((unsigned long)(t_s32[(((unsigned long)(t_s32[(f0(32768, ((signed char)(t_u8[(((signed char)(t_s16[(((signed char)((*p_u8)))) & 3]))) & 3]) >> ((t_u16[(((unsigned char)(t_s16[(((unsigned long)(g_u16[0]) << ((0x8000U) & 31))) & 3]) + (unsigned char)(g_u32[3]))) & 3]) & 7)), 32768)) & 3]) == (unsigned char)(v1))) & 3]) < (unsigned char)(g_s8[3]))) & 7)));
}

static long f9(short a0, signed char a1, unsigned short a2)
{
    long v0 = (long)0xffffffffUL;
    short v1 = (short)0;
    signed char v2 = (signed char)256;
    unsigned char i1, i2, i3, i4;
    p_u8 = &t_u8[(((signed char)(t_u32[(f5(((unsigned short)(128) == (short)(a1)), g_s16[1], (!(unsigned short)(t_s16[(g_u32[3]) & 3])))) & 3]) >> ((a0) & 7))) & 3];
    t_s32[(f6(2, 300, (*p_u32))) & 3] = (long)(f5(0, 1, 7));
    t_u8[(((long)(g_u32[0]))) & 3] = (unsigned char)(f0(2, ((t_u8[(0x7fffffffUL) & 3]) && (128)), ((t_s16[(((unsigned char)((*p_u8)) + (unsigned char)(v1))) & 3]) || (a1))));
    if (f6(((unsigned char)(t_s32[(((unsigned char)(v1) << ((3) & 7))) & 3]) << (((*p_u16)) & 7)), ((short)(t_s16[(((unsigned short)(t_u32[(((unsigned char)(a1) + (unsigned char)((*p_u8)))) & 3]) ^ (unsigned short)(t_u8[(g_u16[1]) & 3]))) & 3])), 7)) {
        p_u16 = &t_u16[(((unsigned char)(g_s32[3]))) & 3];
    } else {
        if ((~(unsigned long)((*p_u16)))) {
            g_u16[1] = (unsigned short)(((unsigned char)(((signed char)(5) >> ((g_u16[3]) & 7))) >> ((f3(g_u8[2], g_u8[1], 32768)) & 7)));
            v0 = (long)(((f6(200, v0, v2)) && (a1)));
            g_s16[0] = (short)(f0(g_s16[0], 0, ((unsigned short)(t_u16[(((signed char)((*p_u16)) != (unsigned long)(g_u32[0]))) & 3]) * (unsigned short)(g_u16[2]))));
        } else {
            g_s32[3] = (long)(((short)(f5(((unsigned char)(g_s8[1])), 100, ((7) || (2))))));
            (*p_u8) = (unsigned char)(((unsigned long)(((unsigned char)(v2) % ((unsigned char)(a2) | 1)))));
        }
    }
    return (long)(((unsigned short)(g_s32[1]) << ((((unsigned short)(5) % ((unsigned short)(v0) | 1))) & 15)));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (signed char)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (long)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((long)fz_in[j][6], (unsigned short)fz_in[j][7], (signed char)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((long)fz_in[j][9], (signed char)fz_in[j][10], (signed char)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (signed char)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((short)fz_in[j][15], (signed char)fz_in[j][16], (short)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (unsigned long)fz_in[j][19], (short)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((short)fz_in[j][21], (unsigned long)fz_in[j][22], (short)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned long)fz_in[j][24], (long)fz_in[j][25], (short)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((short)fz_in[j][27], (signed char)fz_in[j][28], (unsigned short)fz_in[j][29]);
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
