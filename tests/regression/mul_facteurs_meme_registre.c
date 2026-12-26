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
    {0xa303UL, 0x769fUL, 0x7fff993aUL, 0x7fffb8c7UL, 0x8000aaeaUL, 0xd613UL, 0x8000841bUL, 0x8000fdc1UL, 0xf35aUL, 0x519UL, 0xa6fUL, 0x16350UL, 0x1f40UL, 0x7fffcd92UL, 0xf36cUL, 0x1e6f7UL, 0x1d1d6UL, 0xcb53UL, 0x8000a266UL, 0xe8b5UL, 0x7fff7003UL, 0xbd8UL, 0xbbf0UL, 0xdead6462UL, 0x2666UL, 0x80001704UL, 0xdead0b8cUL, 0x9309UL, 0x1fa11UL, 0xa3bcUL},
    {0xffffe4e0UL, 0xdead1a96UL, 0xa42eUL, 0xcafbUL, 0xd1ecUL, 0x3181UL, 0x45b8UL, 0x2731UL, 0xdf0fUL, 0x465dUL, 0x1e13UL, 0x7fffc15eUL, 0x8b2dUL, 0x9cb0UL, 0x93beUL, 0xd4ecUL, 0x2859UL, 0x1e3c2UL, 0x54cdUL, 0x58b5UL, 0x1daf8UL, 0xd889UL, 0x14443UL, 0xb147UL, 0xac45UL, 0x718cUL, 0xffff45b0UL, 0x7fff4abbUL, 0xd2eUL, 0xffffe7f0UL},
    {0x3114UL, 0xc25aUL, 0x1455fUL, 0x9477UL, 0xc6e6UL, 0xdead5879UL, 0x7125UL, 0x7fff67dfUL, 0x5016UL, 0xb32fUL, 0x2ca3UL, 0x8e32UL, 0xe598UL, 0xdcb8UL, 0xdeadb27eUL, 0x9fb9UL, 0x19cafUL, 0xffffd20aUL, 0x2e56UL, 0xab5bUL, 0xa65bUL, 0x78abUL, 0x7fbaUL, 0xf1UL, 0xdead2158UL, 0x41caUL, 0xf92eUL, 0x8522UL, 0xf53dUL, 0x9080UL},
    {0x8000d67fUL, 0xf5c9UL, 0x4335UL, 0x5b8dUL, 0xe9e0UL, 0x245dUL, 0x8ff0UL, 0x9c58UL, 0x7fff1018UL, 0x1648eUL, 0x25a3UL, 0x3e0eUL, 0x5c9dUL, 0xf549UL, 0xdf8fUL, 0x11315UL, 0xc9fdUL, 0xb862UL, 0x3c51UL, 0x1ab82UL, 0x27e2UL, 0x8000243dUL, 0x7fffffffUL, 0x8000bafcUL, 0xdead1b1aUL, 0xaaa8UL, 0x6104UL, 0x7fff8426UL, 0x5e15UL, 0xdb03UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x5e70e39cUL, 0x28bd5ae9UL, 0xa3a3119dUL, 0x1eeea512UL, 0x1e92e96dUL, 0xb2537ed5UL, 0x88c0db40UL, 0x4a519778UL, 0xb6592e85UL, 0x9537219eUL, 0x717546f9UL, 0x47e9235aUL, 0x274687dcUL, 0x7898987fUL, 0x9fb9e609UL, 0xef96035dUL, 0x31066119UL, 0x1d07fc4bUL, 0x8acece49UL, 0x7cea699cUL, 0x266c23f9UL, 0xd2ed823UL, 0x547eeb72UL, 0x83d9ac54UL, 0xfd33613cUL, 0xf96d229aUL, 0xf29e860cUL, 0x95dc81bUL, 0x7342cd57UL, 0xaa3e52afUL, 0x55d7aaa7UL, 0xf0d6170cUL, 0x1d6df799UL, 0xf46a9bdaUL, 0x89d8b5afUL, 0x2d5083eUL, 0x92d4702dUL, 0x173aaca6UL, 0x336dce73UL, 0x9b9bc05cUL, 0x1660cf29UL, 0xe8507862UL, 0xf7543768UL, 0x9bcadc08UL, 0xe2a5e813UL, 0x3643cd44UL, 0x344dbebcUL, 0x720867e0UL},
    {0x581fe97eUL, 0x5b8d125bUL, 0x54d221a0UL, 0x94162295UL, 0x40074089UL, 0x347e4750UL, 0xf80627cfUL, 0x680a12acUL, 0x4fe091b7UL, 0xcdc16577UL, 0xf77431a3UL, 0xc3c3f019UL, 0xb2ddfc44UL, 0x90bc19abUL, 0x9b13b478UL, 0x45ebc844UL, 0x7660f2dfUL, 0x4c877a79UL, 0x87d48d9UL, 0x238458dUL, 0x3e1c554aUL, 0xc0c61ea4UL, 0xac8d9d20UL, 0xa9a882c5UL, 0xb3874deaUL, 0xfcbcb297UL, 0xf0e2dedeUL, 0x3adc2640UL, 0xbdf131a5UL, 0x14fc8519UL, 0x233fd8aaUL, 0x61edbb35UL, 0x33cb0030UL, 0x6f24284UL, 0xac89bd71UL, 0x7b6fe35bUL, 0xe847153bUL, 0xbda38232UL, 0xdcb76ec9UL, 0x9cf662b8UL, 0xcf6ec794UL, 0xfeaab3a1UL, 0x5086ea50UL, 0x1300fa9eUL, 0x3f35e888UL, 0xe5f1f6ccUL, 0xa3a5299eUL, 0x7391572cUL},
    {0x22a03434UL, 0x116d4897UL, 0x84798efcUL, 0xfb7317a9UL, 0xfff9c856UL, 0x13a2cbc1UL, 0x1284d1c0UL, 0x3436f3e9UL, 0xdaaaacddUL, 0x55207c59UL, 0xee7400c2UL, 0x7f94bca4UL, 0x91330c35UL, 0xf7839252UL, 0x23560841UL, 0xfbb3ea39UL, 0x5e9ab61cUL, 0xaf6e22aeUL, 0x243aa3f0UL, 0x32e32ea4UL, 0x13e9a844UL, 0xfa497b37UL, 0x2f27470UL, 0x3a9d233fUL, 0xb0126144UL, 0xafe64cfaUL, 0x9d2037beUL, 0x5df55ed0UL, 0xf1c66a88UL, 0xaa06e1f9UL, 0xa0d0cecbUL, 0x9d55b8f5UL, 0x96c76ee3UL, 0xdf785a2UL, 0xc25d5f62UL, 0xd60c12cdUL, 0xd76df706UL, 0x22213753UL, 0x47839bbUL, 0xb50ef43cUL, 0xb51cda18UL, 0x3f10df21UL, 0x666d1a36UL, 0xc732e7f3UL, 0xd3f7d588UL, 0x591da9eeUL, 0x663dae62UL, 0x8cfdce58UL},
    {0x2e96e044UL, 0x845d5d4cUL, 0x9f89a025UL, 0xab97dbafUL, 0xdcbccaefUL, 0xc64a615eUL, 0x2c1ad0d0UL, 0x4d38e504UL, 0x31b15bbbUL, 0x1de535a3UL, 0xbd95551fUL, 0x7a652e0dUL, 0x380f7212UL, 0xa4c1fce6UL, 0xd44f4ea1UL, 0x849aae0aUL, 0xaa646b49UL, 0xd2212290UL, 0x8499874cUL, 0x2ec26ff2UL, 0x6406e107UL, 0x81b4ac40UL, 0x4116f2f1UL, 0x379cdbf2UL, 0x5b4455ccUL, 0x3f0f580bUL, 0xfce93ec8UL, 0x8af56ce2UL, 0x939ccc4bUL, 0xaf0ab0ffUL, 0x7a40e9c2UL, 0xc0353d1aUL, 0x4dad39d7UL, 0x2ac95a9eUL, 0xad0fddb3UL, 0xd2464e9aUL, 0x45886321UL, 0xa098c520UL, 0xa2ffb409UL, 0x98fa7fcbUL, 0x79c1c7e6UL, 0x3a2f99b1UL, 0x44b8cb6fUL, 0x3added0dUL, 0xe1c9920UL, 0x987f3a59UL, 0x30fe5d1dUL, 0xfe063798UL},
};

static unsigned short f0(unsigned long a0, short a1, unsigned short a2);
static unsigned char f1(unsigned char a0, short a1, signed char a2);
static signed char f2(signed char a0, signed char a1, unsigned short a2);
static long f3(long a0, unsigned long a1, unsigned long a2);
static unsigned char f4(signed char a0, short a1, long a2);
static unsigned long f5(unsigned char a0, long a1, signed char a2);
static unsigned char f6(long a0, long a1, unsigned short a2);
static unsigned short f7(signed char a0, long a1, signed char a2);
static unsigned char f8(signed char a0, short a1, unsigned char a2);
static signed char f9(signed char a0, short a1, unsigned short a2);

static unsigned short f0(unsigned long a0, short a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)32767;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = (unsigned long)(g_s16[0]);
    g_u16[2] = (unsigned short)((-(unsigned short)(((short)((*p_u8))))));
    return (unsigned short)(((short)(g_s32[3])));
}

static unsigned char f1(unsigned char a0, short a1, signed char a2)
{
    long v0 = (long)255;
    unsigned char i1, i2, i3, i4;
    return (unsigned char)(((unsigned char)(256) * (unsigned char)(7)));
}

static signed char f2(signed char a0, signed char a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    t_u16[(((long)(t_u32[(((1) ? (5) : (3))) & 3]) >> ((32767) & 31))) & 3] = (unsigned short)(((((signed char)(t_u8[(((long)(5) >> ((t_s16[(((unsigned short)((*p_u8)))) & 3]) & 31))) & 3]) >> ((t_u32[(((unsigned char)(a2) / ((unsigned char)(t_u16[(((unsigned char)(t_u32[((~(unsigned char)(0x80000000UL))) & 3]) ^ (unsigned char)(g_s16[0]))) & 3]) | 1))) & 3]) & 7))) ? ((!(unsigned long)(0x80000000UL))) : (((short)(7)))));
    g_u8[2] = (unsigned char)(((unsigned char)(((unsigned short)(g_s16[0]) << ((g_s32[0]) & 15))) * (unsigned char)(a2)));
    return (signed char)(v0);
}

static long f3(long a0, unsigned long a1, unsigned long a2)
{
    unsigned short v0 = (unsigned short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (((v0) && (g_u32[1]))) {
        (*p_u8) = (unsigned char)(g_u8[1]);
    } else {
        g_u32[1] = (unsigned long)(((unsigned char)(((unsigned char)(t_s16[(((unsigned char)(256) == (signed char)(127))) & 3]) - (unsigned char)(t_s32[(((unsigned long)(0xffffU) - (unsigned long)(0x12345UL))) & 3]))) + (unsigned char)(((unsigned char)(t_s16[(((unsigned char)(g_u32[3]))) & 3]) >> ((t_s32[(((short)(3))) & 3]) & 7)))));
    }
    return (long)(((t_u8[((*p_u32)) & 3]) ? (a2) : (g_s8[0])));
}

static unsigned char f4(signed char a0, short a1, long a2)
{
    unsigned char v0 = (unsigned char)255;
    unsigned char i1, i2, i3, i4;
    g_u16[3] = (unsigned short)(((unsigned short)(((g_s8[2]) ? (3) : (g_s8[2]))) & (unsigned short)((*p_u16))));
    return (unsigned char)(((long)(t_u16[(((unsigned short)(0x7fffffffUL) + (unsigned short)(2))) & 3]) > (unsigned char)(t_u32[(t_s8[(a2) & 3]) & 3])));
}

static unsigned long f5(unsigned char a0, long a1, signed char a2)
{
    unsigned char v0 = (unsigned char)7;
    unsigned char i1, i2, i3, i4;
    if (a2 == 0) return g_u16[3];
    if (a0) {
        a0 = (unsigned char)(t_s16[(((unsigned char)(2) - (unsigned char)(v0))) & 3]);
    }
    return (unsigned long)(((unsigned short)(t_s32[(((unsigned char)(g_s8[0]) << ((t_s8[(((unsigned short)(0) ^ (unsigned short)(0x8000U))) & 3]) & 7))) & 3]) | (unsigned short)(255)));
}

static unsigned char f6(long a0, long a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)0xffffU;
    unsigned char i1, i2, i3, i4;
    g_u32[3] = (unsigned long)(((unsigned short)(((unsigned char)(t_s16[(g_s32[2]) & 3]) / ((unsigned char)((*p_u32)) | 1))) >> ((128) & 15)));
    g_s8[3] = (signed char)(((unsigned char)(((short)(128) >= (signed char)(a2)))));
    if (((unsigned long)(g_u32[2]) >> ((0xffffffffUL) & 31))) {
        g_u32[3] = (unsigned long)((*p_u32));
    } else {
        a1 = (long)(((unsigned char)(((signed char)(t_u16[(((unsigned short)(g_s16[1]) ^ (unsigned short)(2))) & 3]) != (long)(g_u8[0]))) <= (unsigned long)(((unsigned char)((*p_u32)) << ((a0) & 7)))));
    }
    return (unsigned char)(((short)(a1) >> ((t_u8[(((unsigned short)(0xdeadbeefUL))) & 3]) & 15)));
}

static unsigned short f7(signed char a0, long a1, signed char a2)
{
    long v0 = (long)2;
    signed char v1 = (signed char)0x12345UL;
    short v2 = (short)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    v0 = (long)(((unsigned short)(((t_u8[(((unsigned long)(v1) > (unsigned short)(0xffffU))) & 3]) ? (4660) : (3))) >> ((0) & 15)));
    t_s32[(((unsigned long)(t_u16[(((signed char)(t_u32[(((unsigned long)(t_s8[(((unsigned char)(v1) == (unsigned char)(v2))) & 3]))) & 3]) > (signed char)(0))) & 3]) & (unsigned long)(128))) & 3] = (long)(f4(2, 0, ((t_u8[(((0xdeadbeefUL) && (g_u16[0]))) & 3]) ? (32767) : ((*p_u8)))));
    p_u32 = &t_u32[(((unsigned short)(t_s32[(((unsigned short)(5) >> ((5) & 15))) & 3]) > (unsigned short)(g_u32[0]))) & 3];
    if (f4(t_s32[(((short)(t_u16[(((unsigned short)(t_s16[(((signed char)(t_u16[(((long)((*p_u32)) >> ((v1) & 31))) & 3]) <= (unsigned char)(t_s16[((~(unsigned short)(3))) & 3]))) & 3]) / ((unsigned short)(2) | 1))) & 3]))) & 3], ((unsigned long)(g_u32[2]) | (unsigned long)(t_s16[(0x80000000UL) & 3])), v0)) {
        (void)f1(((signed char)(t_u32[(g_s16[3]) & 3])), ((unsigned short)(v1) / ((unsigned short)((*p_u16)) | 1)), a0);
        g_u16[3] = (unsigned short)(((unsigned char)(f3(200, 0, ((g_u8[3]) ? (7) : (a1)))) / ((unsigned char)(((unsigned short)((*p_u32)) | (unsigned short)(v0))) | 1)));
    } else {
        t_s16[(f2(((unsigned short)(g_s8[2]) <= (short)(a0)), 300, 200)) & 3] = (short)(((unsigned short)(f3(((g_s16[1]) ? (0x12345UL) : (t_u32[(((unsigned char)(t_s16[(((g_u8[1]) ? ((*p_u16)) : (4660))) & 3]) / ((unsigned char)(t_s16[(((signed char)(g_s32[3]) <= (unsigned long)(g_u32[2]))) & 3]) | 1))) & 3])), g_u8[0], 100)) - (unsigned short)(((unsigned short)(g_u32[0]) != (unsigned char)(0x80000000UL)))));
    }
    return (unsigned short)(((long)(f0(((unsigned long)((*p_u16)) >> ((256) & 31)), ((long)(a2) >> ((t_u8[(((unsigned char)(5) * (unsigned char)(g_s16[3]))) & 3]) & 31)), ((unsigned char)(32767) * (unsigned char)(g_u8[2]))))));
}

static unsigned char f8(signed char a0, short a1, unsigned char a2)
{
    long v0 = (long)256;
    unsigned char v1 = (unsigned char)256;
    unsigned short v2 = (unsigned short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    v2 += (unsigned short)(((unsigned char)(((unsigned short)((*p_u32)) * (unsigned short)((*p_u16))))));
    t_u8[(f4(((unsigned short)(g_u32[2]) << ((0x80000000UL) & 15)), 0x8000U, 200)) & 3] -= (unsigned char)(((long)((!(unsigned long)(0xffffU))) >> ((f4(3, 32768, ((short)(a1) != (long)(g_u32[0])))) & 31)));
    for (i1 = 0; i1 < 1; i1++) {
        for (i2 = 0; i2 < 2; i2++) {
            g_u8[3] = (unsigned char)(4660);
            v2 = (unsigned short)(f3(3, ((long)(a0)), t_s8[(((short)((*p_u32)) >= (unsigned short)(a0))) & 3]));
        }
        t_s32[(((short)(t_u32[(t_s32[(t_s8[(((unsigned char)((*p_u16)) * (unsigned char)(g_s8[0]))) & 3]) & 3]) & 3]) >> ((0x80000000UL) & 15))) & 3] = (long)((unsigned long)t_s32[(((short)(t_u32[(t_s32[(t_s8[(((unsigned char)((*p_u16)) * (unsigned char)(g_s8[0]))) & 3]) & 3]) & 3]) >> ((0x80000000UL) & 15))) & 3] - (unsigned long)(f0(300, 2, ((unsigned long)((*p_u16)) - (unsigned long)(g_s16[1])))));
        (void)f4(((unsigned short)((*p_u16)) - (unsigned short)(0x8000U)), f2(2, 300, a0), (!(unsigned long)((*p_u32))));
    }
    t_s32[(0xdeadbeefUL) & 3] = (long)(f0(32768, ((unsigned char)(g_u32[0]) / ((unsigned char)(g_s8[1]) | 1)), ((unsigned char)(v0) >> ((255) & 7))));
    return (unsigned char)(((unsigned char)(((unsigned char)(t_s16[(f4(a1, t_u32[(((unsigned long)(3) | (unsigned long)(4660))) & 3], ((2) || (v2)))) & 3]) ^ (unsigned char)(t_u8[(((unsigned char)(t_s8[(g_u16[2]) & 3]) % ((unsigned char)(t_u16[(((long)(t_s32[(0xffffffffUL) & 3]) > (short)(a1))) & 3]) | 1))) & 3]))) & (unsigned char)(((unsigned long)(0xffffffffUL) - (unsigned long)(5)))));
}

static signed char f9(signed char a0, short a1, unsigned short a2)
{
    short v0 = (short)0x7fffffffUL;
    long v1 = (long)0xffffU;
    unsigned short v2 = (unsigned short)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    v0 = (short)(((unsigned char)(f0(((unsigned char)(0x10000UL) ^ (unsigned char)(a0)), ((unsigned short)(g_s16[1]) | (unsigned short)(t_s8[(((unsigned long)(g_u8[2]) & (unsigned long)(v2))) & 3])), ((long)(t_u32[(((unsigned char)(v0) - (unsigned char)(a2))) & 3]) >> ((g_s32[3]) & 31)))) ^ (unsigned char)(f5(((unsigned char)(t_s32[(a2) & 3])), 0xdeadbeefUL, 7))));
    v0 = (short)(f2(0, (!(unsigned short)(a2)), 100));
    return (signed char)(f0(g_u16[3], g_s32[3], ((unsigned long)((*p_u32)) ^ (unsigned long)(a0))));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (short)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((unsigned char)fz_in[j][3], (short)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (signed char)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((long)fz_in[j][9], (unsigned long)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((signed char)fz_in[j][12], (short)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (long)fz_in[j][16], (signed char)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((long)fz_in[j][18], (long)fz_in[j][19], (unsigned short)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((signed char)fz_in[j][21], (long)fz_in[j][22], (signed char)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((signed char)fz_in[j][24], (short)fz_in[j][25], (unsigned char)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((signed char)fz_in[j][27], (short)fz_in[j][28], (unsigned short)fz_in[j][29]);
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
