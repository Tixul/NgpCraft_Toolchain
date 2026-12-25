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
    {0x1fad8UL, 0xee00UL, 0x1a81bUL, 0x780UL, 0xeb96UL, 0xe988UL, 0xaea8UL, 0x56c5UL, 0xba44UL, 0x309UL, 0xe451UL, 0x16bf4UL, 0xdeadc77fUL, 0xd8bUL, 0x10c7UL, 0xa39bUL, 0xfe1eUL, 0xff3dUL, 0xe1bcUL, 0x1aabUL, 0x7b33UL, 0xc386UL, 0x1ebaUL, 0x1b83cUL, 0x800008b4UL, 0x6602UL, 0x4ea8UL, 0x65d5UL, 0x459UL, 0x30c6UL},
    {0xa39cUL, 0x8000a2b9UL, 0x9838UL, 0x7fff92bcUL, 0x16d86UL, 0xffff0e9bUL, 0x46b7UL, 0x7ffff441UL, 0xfd97UL, 0xb87fUL, 0x1dd5fUL, 0x1c0d8UL, 0xae5cUL, 0x8000c286UL, 0xdeada55fUL, 0x1eaeUL, 0x1c5a9UL, 0xca71UL, 0xdead6935UL, 0x7d61UL, 0x800054f7UL, 0x8a5UL, 0xd19fUL, 0xc61eUL, 0x92d5UL, 0x274UL, 0x403cUL, 0xd0f9UL, 0xf633UL, 0x417fUL},
    {0xf4c3UL, 0xed68UL, 0xd365UL, 0x3a3dUL, 0xe770UL, 0x6e66UL, 0x5306UL, 0xaacbUL, 0x6dc0UL, 0xd5d3UL, 0x64dUL, 0xe133UL, 0x164acUL, 0xffffcc9cUL, 0x10991UL, 0xecc5UL, 0x8d58UL, 0x7fffa5ebUL, 0x5e47UL, 0xdead61d5UL, 0x1a8c5UL, 0x367aUL, 0xa99cUL, 0x9ddbUL, 0xa117UL, 0x11db9UL, 0xc1f2UL, 0x7fff26d7UL, 0x2e15UL, 0x7fff003dUL},
    {0xffff95d7UL, 0x6baaUL, 0xfc83UL, 0xc883UL, 0x716dUL, 0x45d8UL, 0xadfbUL, 0xffffebf7UL, 0x8000971aUL, 0xa4a7UL, 0x99eeUL, 0xf713UL, 0x11190UL, 0xd7fcUL, 0xd27dUL, 0x74cdUL, 0x2146UL, 0x3237UL, 0x7a2dUL, 0x5695UL, 0xbabUL, 0x800060c0UL, 0x9bfbUL, 0x98cUL, 0x66feUL, 0xfbbcUL, 0x1ee94UL, 0x145cUL, 0x11aUL, 0xc85UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x71637a40UL, 0x2cc331c9UL, 0x6fdc706eUL, 0xfc27b145UL, 0x10a2c426UL, 0xeb3a73deUL, 0x60c34b83UL, 0x34852135UL, 0x1fdda786UL, 0xd6eaa7d2UL, 0xe0f7ef44UL, 0x912c5944UL, 0x1de125dcUL, 0x4e372c24UL, 0xf246c992UL, 0x3d8069e8UL, 0xa1edcedcUL, 0x4dfc644bUL, 0x6e1924cbUL, 0x5e16b072UL, 0x64dda708UL, 0x1ce4b3ebUL, 0x97852b49UL, 0xf39919aaUL, 0x50d6b6dUL, 0x700b0c67UL, 0xcb480bcfUL, 0x7d79ba86UL, 0xcbe1e7acUL, 0xbfd641ceUL, 0x4898e515UL, 0xe2a9a940UL, 0xb4bef7bdUL, 0xd805dbccUL, 0x707fdcf7UL, 0x6361de69UL, 0x403fe7faUL, 0xadb14b9aUL, 0x2778634aUL, 0x2d8c000aUL, 0x9cac7a43UL, 0xc2d64bb6UL, 0xf91fa063UL, 0x8a362ca5UL, 0xeb100786UL, 0xfb9d8198UL, 0x69e7f3d0UL, 0x29007c89UL},
    {0x31e5c6e0UL, 0x86ad303bUL, 0xbfc2781aUL, 0x5000896bUL, 0xec84e673UL, 0x1d9f64eaUL, 0x8cd70532UL, 0xea6e6007UL, 0x625903f9UL, 0x931cd47UL, 0xbe0c74d0UL, 0x8fe0d46dUL, 0x8ef1fe88UL, 0xdab46e4bUL, 0x1c5d0054UL, 0xde49e2ccUL, 0xbff496bfUL, 0x6649cbb5UL, 0x3cd0fa67UL, 0x58dbceaaUL, 0x1b785ee7UL, 0x5e531665UL, 0x36217720UL, 0xe8ed7813UL, 0x54317245UL, 0xa0a22e2cUL, 0x570f6fb4UL, 0x3d3a9838UL, 0xb447a32dUL, 0xf2cfafc9UL, 0xf61fae9eUL, 0x4b123ac2UL, 0xb8662959UL, 0x1b7283d6UL, 0xc6cdd535UL, 0xfe992127UL, 0xc48e657cUL, 0x54574fbcUL, 0x29a9d3deUL, 0x92395bbaUL, 0xfde453c4UL, 0xb86735dbUL, 0xb5aa3f94UL, 0x37f06ca2UL, 0xf3ae8c57UL, 0x57f106e8UL, 0x4055eb37UL, 0x930c1d44UL},
    {0x349f2aebUL, 0x615b807UL, 0xa97385c8UL, 0x4ca3f272UL, 0xc7f7e66cUL, 0xf7cebcfdUL, 0x878f4b44UL, 0xca234252UL, 0xa17f90fdUL, 0xa519f98fUL, 0xb69a3323UL, 0x464a5005UL, 0xe5fdb33bUL, 0x6a88e0f7UL, 0x84c0c8a2UL, 0xf260fc45UL, 0x3174f812UL, 0x7340904aUL, 0xa9f710d6UL, 0x3a9eb47bUL, 0x488a6140UL, 0xbb982939UL, 0xb98c0968UL, 0x72f4e936UL, 0x423454ddUL, 0x1a29875fUL, 0x6d38ffb2UL, 0xaa190a2fUL, 0x9850b721UL, 0xd0636401UL, 0xfcb322e7UL, 0x34beb3bfUL, 0x284b1d19UL, 0x8e7a230aUL, 0x81268ecfUL, 0x5e4a2abUL, 0x71b45d98UL, 0x4a0c0e82UL, 0xd83f4a1UL, 0x1843d2ffUL, 0x31721d35UL, 0x60f08156UL, 0xfb67c25eUL, 0xb0d4134eUL, 0xb926b003UL, 0xd97626eeUL, 0x8e23e0c7UL, 0xa974a8a0UL},
    {0x9b33bf07UL, 0x165b4975UL, 0x42255599UL, 0x4a341f68UL, 0x80c2fb58UL, 0xbfc02c61UL, 0x26b788b0UL, 0x46b64cbUL, 0xc39153bUL, 0x3352d522UL, 0xd23cba82UL, 0xf8b924cbUL, 0xfca86656UL, 0x53b5ad52UL, 0xc2f22b9aUL, 0xc89631e3UL, 0xe24edcf2UL, 0x748267c9UL, 0xbeefcdf0UL, 0x6ce820b2UL, 0xa73735cUL, 0xf3df1585UL, 0x663a3b2UL, 0x7ec0db20UL, 0x5362ebafUL, 0x3de346d7UL, 0x9e1b27aUL, 0x81e99ce0UL, 0xf74a3f9eUL, 0x2804c0e3UL, 0x6779108cUL, 0xcbfc6330UL, 0xc81e5299UL, 0xdbdfebceUL, 0xa8b7f657UL, 0xdabbb4acUL, 0xa22dabc1UL, 0x6dbd66f5UL, 0x11fc9352UL, 0xdd573ae2UL, 0x5b04038UL, 0xd3519aa3UL, 0xde5f8da5UL, 0x50111dd7UL, 0xaea38d68UL, 0xc22ef97aUL, 0xd13a7f60UL, 0xe471fUL},
};

static signed char f0(signed char a0, unsigned long a1, long a2);
static unsigned char f1(unsigned long a0, long a1, signed char a2);
static unsigned short f2(short a0, long a1, long a2);
static unsigned long f3(unsigned long a0, short a1, short a2);
static short f4(unsigned long a0, unsigned char a1, unsigned long a2);
static unsigned short f5(unsigned short a0, unsigned short a1, long a2);
static signed char f6(unsigned short a0, unsigned short a1, unsigned long a2);
static signed char f7(unsigned char a0, signed char a1, unsigned short a2);
static unsigned char f8(unsigned long a0, unsigned char a1, short a2);
static short f9(signed char a0, signed char a1, unsigned long a2);

static signed char f0(signed char a0, unsigned long a1, long a2)
{
    long v0 = (long)0;
    unsigned char i1, i2, i3, i4;
    if (a2 == 1) return 0xffffU;
    (*p_u8) = (unsigned char)(g_u32[2]);
    return (signed char)(((long)(7) >> ((0xffffffffUL) & 31)));
}

static unsigned char f1(unsigned long a0, long a1, signed char a2)
{
    unsigned short v0 = (unsigned short)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    if (((unsigned char)(g_s32[1]) * (unsigned char)(4660))) {
        (*p_u32) = (unsigned long)(((unsigned long)(((unsigned char)(g_s16[3]) - (unsigned char)(a0))) & (unsigned long)(((unsigned short)(3)))));
    }
    return (unsigned char)(((unsigned short)(a1) - (unsigned short)(v0)));
}

static unsigned short f2(short a0, long a1, long a2)
{
    unsigned short v0 = (unsigned short)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    t_s16[(((short)(0xffffffffUL) >> ((a0) & 15))) & 3] = (short)(((((unsigned long)(4660) - (unsigned long)(t_u8[(t_s32[((-(unsigned short)(g_u8[3]))) & 3]) & 3]))) ? ((*p_u32)) : (a1)));
    a0 = (short)(((unsigned char)(((unsigned char)(g_u8[2]) << ((g_s32[3]) & 7))) - (unsigned char)(v0)));
    return (unsigned short)(a2);
}

static unsigned long f3(unsigned long a0, short a1, short a2)
{
    long v0 = (long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (a2 == 1) return (*p_u32);
    return (unsigned long)(((a2) ? (0x12345UL) : (a0)));
}

static short f4(unsigned long a0, unsigned char a1, unsigned long a2)
{
    signed char v0 = (signed char)7;
    unsigned char i1, i2, i3, i4;
    if (t_s32[(g_s32[2]) & 3]) {
        (*p_u8) = (unsigned char)(((unsigned char)(t_u32[(((unsigned short)(0xffffffffUL) >> ((0xffffffffUL) & 15))) & 3]) & (unsigned char)(7)));
    } else {
        a1 = (unsigned char)(((unsigned long)(((signed char)((*p_u16)) <= (signed char)(7))) >> ((t_u32[(((signed char)(a2) >> ((g_u16[0]) & 7))) & 3]) & 31)));
    }
    return (short)(((unsigned short)(7) * (unsigned short)(0x12345UL)));
}

static unsigned short f5(unsigned short a0, unsigned short a1, long a2)
{
    short v0 = (short)1;
    unsigned char i1, i2, i3, i4;
    if (g_s16[1]) {
        t_u8[(((unsigned short)(a2) << ((3) & 15))) & 3] = (unsigned char)(((unsigned long)(((unsigned short)(t_u16[((!(unsigned char)(t_u16[(((signed char)(g_u32[2]) < (unsigned long)(a2))) & 3]))) & 3]))) | (unsigned long)(((unsigned short)(a0) * (unsigned short)(t_s8[(((signed char)(t_s16[(((unsigned short)((*p_u8)) / ((unsigned short)(g_u8[3]) | 1))) & 3]))) & 3])))));
    } else {
        t_u32[(((unsigned char)(a0) - (unsigned char)(0x10000UL))) & 3] = (unsigned long)(((unsigned char)(((unsigned long)(127) | (unsigned long)(t_s16[(127) & 3])))));
    }
    return (unsigned short)(((signed char)(t_s8[(((unsigned short)(t_u32[(((v0) ? (t_u32[(((unsigned char)(0xffffU) / ((unsigned char)(5) | 1))) & 3]) : (g_s32[3]))) & 3]) + (unsigned short)(a0))) & 3])));
}

static signed char f6(unsigned short a0, unsigned short a1, unsigned long a2)
{
    short v0 = (short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (a1 == 0) return a1;
    if (0xdeadbeefUL) {
        a1 = (unsigned short)(((unsigned char)(256)));
    } else {
        g_s8[1] = (signed char)(t_u16[(0xffffffffUL) & 3]);
    }
    return (signed char)(((unsigned short)(t_u16[(((long)((*p_u32)) != (unsigned long)(v0))) & 3]) + (unsigned short)((*p_u16))));
}

static signed char f7(unsigned char a0, signed char a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)4660;
    unsigned short v1 = (unsigned short)0;
    long v2 = (long)2;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned long)(((unsigned short)(v2) << ((((long)(t_s8[(((long)(0))) & 3]) >= (short)(a0))) & 15)));
    if (((unsigned char)(f0(200, 1, ((unsigned short)(0x12345UL) + (unsigned short)(5)))) ^ (unsigned char)(f3(t_s8[(2) & 3], 3, ((unsigned short)((*p_u32)) >> ((0x10000UL) & 15)))))) {
        (void)f0(((unsigned char)(a0) + (unsigned char)(t_u16[(f5(g_u16[2], ((unsigned char)(a2) | (unsigned char)(3)), 1)) & 3])), v0, ((unsigned short)(t_s32[(f5(300, ((unsigned short)(v1) | (unsigned short)(3)), (~(unsigned char)(g_s16[1])))) & 3]) - (unsigned short)(g_u8[2])));
        g_s8[0] = (signed char)((unsigned char)g_s8[0] + (unsigned char)(((long)(f4(3, 32768, 1)))));
    } else {
        (*p_u16) -= (unsigned short)(((signed char)(((long)(t_u16[(f2(((unsigned long)(v2)), ((unsigned short)(g_s8[2]) != (unsigned short)(1)), 300)) & 3]) <= (unsigned short)(0x7fffffffUL))) != (unsigned char)((*p_u32))));
    }
    t_s8[(((unsigned char)(a2))) & 3] = (signed char)(0x8000U);
    (void)f2(7, f1(3, 200, 7), (!(unsigned long)(a2)));
    return (signed char)(f3(((unsigned long)(a2) & (unsigned long)(t_u16[(f4(((unsigned short)(32767) << ((a0) & 15)), ((unsigned char)(g_u8[1]) ^ (unsigned char)(t_u32[(2) & 3])), 3)) & 3])), f4(((unsigned char)(t_u8[(((unsigned long)(32767) > (unsigned long)(g_u8[2]))) & 3]) / ((unsigned char)(g_u16[0]) | 1)), 32768, ((long)(t_u8[(((long)(t_s16[(((unsigned short)(a0) << ((g_s32[3]) & 15))) & 3]) > (unsigned char)(t_s16[(((unsigned long)((*p_u32)) << ((v2) & 31))) & 3]))) & 3]))), f2(100, ((unsigned char)(a1) * (unsigned char)(t_s16[(256) & 3])), (*p_u32))));
}

static unsigned char f8(unsigned long a0, unsigned char a1, short a2)
{
    signed char v0 = (signed char)32767;
    unsigned short v1 = (unsigned short)32767;
    unsigned long v2 = (unsigned long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 5; i1++) {
        (void)f0(f2(a2, g_s8[0], 127), 0x80000000UL, ((unsigned char)(t_u16[(f5(2, 2, 1)) & 3]) << ((g_u32[1]) & 7)));
    }
    v1 = (unsigned short)(f3(0xdeadbeefUL, ((unsigned short)(t_u8[(128) & 3]) | (unsigned short)(a1)), 7));
    (void)f4(f6(((long)(g_u32[3])), 32768, t_s16[(((long)(t_s16[(((unsigned long)(g_s32[2]) | (unsigned long)(t_s16[(((unsigned char)(g_u8[2]))) & 3]))) & 3]))) & 3]), f0(2, a0, 32768), ((unsigned short)(t_u16[(((unsigned char)(v1) / ((unsigned char)(5) | 1))) & 3]) < (short)(g_u32[2])));
    return (unsigned char)(((unsigned long)(f1(((long)(v0) >> ((v2) & 31)), (*p_u16), 2)) + (unsigned long)(((unsigned long)(t_s8[(f0(3, 1, 0)) & 3]) - (unsigned long)(t_s8[(g_u32[2]) & 3])))));
}

static short f9(signed char a0, signed char a1, unsigned long a2)
{
    long v0 = (long)7;
    unsigned short v1 = (unsigned short)0xdeadbeefUL;
    unsigned char v2 = (unsigned char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (((0xdeadbeefUL) && (f6((-(unsigned short)(0)), 300, ((v1) || (7)))))) {
        g_u32[2] = (unsigned long)(f3(g_s32[0], ((a2) ? (g_u16[0]) : (a0)), f4(200, 32768, 7)));
        g_u8[2] = (unsigned char)(v1);
    } else {
        g_s8[0] = (signed char)((unsigned char)g_s8[0] | (unsigned char)(f2(200, ((unsigned short)(t_s16[((*p_u32)) & 3]) & (unsigned short)(a0)), ((unsigned long)(t_u16[(((unsigned char)(3) % ((unsigned char)(0x7fffffffUL) | 1))) & 3]) << ((v2) & 31)))));
    }
    p_u8 = &t_u8[(((t_u32[(((signed char)(g_u8[2]) >= (long)(a0))) & 3]) ? (g_s8[2]) : (g_s16[2]))) & 3];
    a1 = (signed char)(((long)(((unsigned long)(7) << ((t_u16[(a2) & 3]) & 31))) == (long)(f1(g_s32[2], 2, 300))));
    return (short)(((signed char)(((5) && (0x8000U)))));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((signed char)fz_in[j][0], (unsigned long)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (long)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((short)fz_in[j][6], (long)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (short)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (unsigned char)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((unsigned short)fz_in[j][15], (unsigned short)fz_in[j][16], (long)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (unsigned short)fz_in[j][19], (unsigned long)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (signed char)fz_in[j][22], (unsigned short)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned long)fz_in[j][24], (unsigned char)fz_in[j][25], (short)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((signed char)fz_in[j][27], (signed char)fz_in[j][28], (unsigned long)fz_in[j][29]);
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
