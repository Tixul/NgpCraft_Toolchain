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
    {0xdeadc187UL, 0x4448UL, 0x5607UL, 0x9070UL, 0x23cUL, 0xdead52eaUL, 0xace2UL, 0x19104UL, 0xffffd301UL, 0x985eUL, 0x8000348cUL, 0xd48cUL, 0x2044UL, 0x1ce47UL, 0xdead7e62UL, 0xd386UL, 0x61d1UL, 0x7176UL, 0x90bfUL, 0x92deUL, 0x4903UL, 0x800054c1UL, 0x3323UL, 0xa546UL},
    {0x77f7UL, 0x7b51UL, 0xdead6f6bUL, 0xc0feUL, 0x4894UL, 0x5364UL, 0xdead668aUL, 0x91b5UL, 0x80002552UL, 0x10d59UL, 0xf54dUL, 0x9ac5UL, 0x9eebUL, 0x7fff7a52UL, 0xfe15UL, 0xffffdf4dUL, 0x8000ea71UL, 0x7fffbb1fUL, 0x83c7UL, 0xbf61UL, 0x8b3fUL, 0x477dUL, 0xb891UL, 0xffffc901UL},
    {0x3f1bUL, 0xfd90UL, 0xe5caUL, 0xffff1910UL, 0x1a13UL, 0x8000b7e2UL, 0xca2fUL, 0xccf1UL, 0x7f8fUL, 0xc3e7UL, 0x1ad5UL, 0x80006a2cUL, 0x10b94UL, 0x96a1UL, 0xbf12UL, 0x3fdUL, 0x95dcUL, 0xc9c0UL, 0xffffa3baUL, 0xa563UL, 0x33d1UL, 0x1a329UL, 0x8000767dUL, 0x9b5UL},
    {0x7fff9372UL, 0xd9fdUL, 0xcf28UL, 0x15ca7UL, 0x13e4UL, 0x74faUL, 0xffff4ea1UL, 0x6515UL, 0x11a8UL, 0xdead120aUL, 0xba5bUL, 0x8000ac82UL, 0x4ef7UL, 0x8f7dUL, 0xc4a2UL, 0x1e630UL, 0xd391UL, 0xbe4dUL, 0x644fUL, 0x174fUL, 0x244fUL, 0x6f39UL, 0xe604UL, 0x6ffUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x536e1136UL, 0x4ca2d750UL, 0x4e0828c5UL, 0xf373994bUL, 0x41b61f42UL, 0x76438f7aUL, 0xcae9161UL, 0x7f023f5bUL, 0x932050a2UL, 0xe7b9aba7UL, 0x5591233eUL, 0x7ef06978UL, 0xf168e1a0UL, 0xbc12776fUL, 0xb55170a7UL, 0xc772bb5UL, 0x78b09737UL, 0xda46bdb4UL, 0xd16be524UL, 0x6056a30aUL, 0xb39d1cb3UL, 0x8cd62e52UL, 0xbc424f55UL, 0x50f915f8UL, 0x14f492beUL, 0x5e2873e4UL, 0xab5afed7UL, 0x1714f291UL, 0xfb82e884UL, 0xa10fbed5UL, 0xb73eccd9UL, 0xf1a77e2dUL, 0xf0ba08efUL, 0x527748a6UL, 0xeaf6ccd3UL, 0x481157c5UL, 0x7b27930cUL, 0xd1ed5c2bUL, 0xb51b18e2UL, 0x8a6657e2UL, 0x65c08029UL, 0x6ded432UL, 0x76787be6UL, 0x850a6558UL, 0xb78a71f5UL, 0x6f4c2110UL, 0xba38e37cUL, 0x79ea4fc1UL},
    {0xdd8b8b22UL, 0xfbe2b894UL, 0x6fb59deaUL, 0xa0c634a2UL, 0x9529a8e6UL, 0x5c6a06b1UL, 0xc4c0c4f7UL, 0x9078cef4UL, 0xef14236bUL, 0xb3ebc6bUL, 0x49b36ab6UL, 0x21ddd463UL, 0x20d38ea3UL, 0x7d1445a7UL, 0x4047e4daUL, 0x986f0ebdUL, 0x9fff511cUL, 0xc71b0a62UL, 0x122f25d4UL, 0xcd551c9cUL, 0x3672685cUL, 0x8b2cd47dUL, 0xe9ddfa8dUL, 0x138801f0UL, 0xf16b4305UL, 0x4fdb36fcUL, 0xdf66c272UL, 0xdd8cd0b3UL, 0x13f24bc8UL, 0x33607a73UL, 0x91591684UL, 0x4dc6c5e5UL, 0xb2349939UL, 0x89e2b41cUL, 0xb1867dd3UL, 0xf1964188UL, 0xb9854863UL, 0x44f82719UL, 0xa5093468UL, 0x96979338UL, 0xc11189beUL, 0xf7c82c55UL, 0x8d59722bUL, 0x387a4c77UL, 0x2b4080adUL, 0x3c0bf9a4UL, 0xb14d5499UL, 0xdd93eb79UL},
    {0xab9fba8UL, 0x12d22803UL, 0x9007b168UL, 0x3ceaea73UL, 0x48830e16UL, 0xebf17c09UL, 0xdb789f29UL, 0xbc3485fbUL, 0x6e47ff6dUL, 0x17f7c299UL, 0x468dc08dUL, 0xd0521522UL, 0x87726658UL, 0xc57fd926UL, 0x511c03dcUL, 0xbe8ecd23UL, 0xb1bbfbb3UL, 0x424db8e5UL, 0x3139e1b7UL, 0x9e0d27acUL, 0xdb6dfe49UL, 0x4c174441UL, 0xad99468dUL, 0x81b5fe10UL, 0xc9ba1a55UL, 0x773f5a0fUL, 0x2b21ce86UL, 0xa5a495c8UL, 0xc3ee8bf3UL, 0xc264b017UL, 0x1949962bUL, 0x9431653dUL, 0xae105b12UL, 0xe98b7aaaUL, 0x9e69b327UL, 0xcde12b56UL, 0xea1ccf35UL, 0x20827ca7UL, 0xe6fb5eefUL, 0xa1545fe3UL, 0x5afbdf84UL, 0x25db4081UL, 0xf01fc5b9UL, 0xfedef86fUL, 0xeffefe8eUL, 0x43a6958UL, 0xf8e87f9UL, 0x8fe49258UL},
    {0x1b1a133cUL, 0x6acb8f3aUL, 0xaccb557eUL, 0xc63fc54bUL, 0xd0abec08UL, 0x6718d565UL, 0xe3db60aeUL, 0xae3645d6UL, 0x600d5600UL, 0xf0bd736cUL, 0xc56884aaUL, 0x83e97366UL, 0xea20f89aUL, 0x9ed9734cUL, 0x505de51bUL, 0xb7dff049UL, 0xaa3b0aa1UL, 0x1bc2b18eUL, 0x12b02ff6UL, 0x5b67dd9UL, 0xb94e5782UL, 0x384d1239UL, 0xf5bb3be8UL, 0xbffddb25UL, 0x40ce084bUL, 0x6ed7699dUL, 0x6b3ce14dUL, 0x5bba69f8UL, 0x9cc45963UL, 0x615c83a3UL, 0x454ac163UL, 0x288c7ee5UL, 0xed97ff5dUL, 0xf5550091UL, 0xa40e8b82UL, 0x62c23fa7UL, 0x82d9bc1aUL, 0x99a3a978UL, 0x2252f6cfUL, 0x6780f8cbUL, 0xd90d624aUL, 0x10869274UL, 0x654554cdUL, 0xeb069620UL, 0xdb9756afUL, 0xcb1303c8UL, 0xe71f8a0dUL, 0x9314c897UL},
};

static short f0(unsigned long a0, long a1, short a2);
static long f1(unsigned short a0, unsigned short a1, unsigned long a2);
static short f2(long a0, signed char a1, unsigned short a2);
static signed char f3(unsigned long a0, signed char a1, unsigned short a2);
static long f4(long a0, long a1, unsigned long a2);
static unsigned short f5(signed char a0, unsigned char a1, unsigned long a2);
static long f6(unsigned char a0, unsigned long a1, signed char a2);
static unsigned long f7(unsigned short a0, signed char a1, unsigned short a2);

static short f0(unsigned long a0, long a1, short a2)
{
    long v0 = (long)128;
    unsigned long v1 = (unsigned long)127;
    unsigned long v2 = (unsigned long)0x80000000UL;
    unsigned short v3 = (unsigned short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    (*p_u8) |= (unsigned char)(((unsigned long)(((a1) ? ((*p_u32)) : ((*p_u8)))) < (unsigned short)(((unsigned short)(a1) + (unsigned short)(2)))));
    (*p_u8) ^= (unsigned char)(t_s32[(((unsigned long)(t_u8[(((unsigned char)(2) ^ (unsigned char)(t_s8[(((unsigned char)((*p_u16)) % ((unsigned char)(t_u32[(((4660) ? (g_u16[3]) : (g_s16[1]))) & 3]) | 1))) & 3]))) & 3]) ^ (unsigned long)(g_u8[0]))) & 3]);
    g_s32[3] = (long)(7);
    g_u16[0] = (unsigned short)(((unsigned char)(7) * (unsigned char)(((((unsigned long)(g_s16[2]) - (unsigned long)(a2))) ? (((unsigned long)((*p_u8)))) : (((short)(t_u8[(((g_u8[0]) || (g_s8[3]))) & 3])))))));
    p_u32 = &t_u32[(((unsigned char)(v3) / ((unsigned char)(0x10000UL) | 1))) & 3];
    g_u16[1] += (unsigned short)(((((unsigned char)(t_u8[(((long)(a1) <= (unsigned short)(g_u8[1]))) & 3]) * (unsigned char)(32767))) ? (((long)(t_s16[(((unsigned char)(g_u8[0]) + (unsigned char)(0xffffU))) & 3]) >> ((g_u32[0]) & 31))) : (((128) ? (4660) : (t_u16[(v2) & 3])))));
    return (short)(((long)(((unsigned short)(((long)(256))) << ((((unsigned long)(v2) - (unsigned long)(2))) & 15))) >> ((((unsigned short)((*p_u16)) << ((((0xffffffffUL) ? (0x10000UL) : (32767))) & 15))) & 31)));
}

static long f1(unsigned short a0, unsigned short a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    t_u8[(((unsigned char)(g_u8[1]) / ((unsigned char)(a1) | 1))) & 3] = (unsigned char)(((unsigned char)((~(unsigned long)(((short)(0x7fffffffUL) >= (unsigned short)(v0))))) - (unsigned char)(((unsigned char)(((signed char)(a1) >= (unsigned short)(a1))) + (unsigned char)(((unsigned long)(t_s32[(((unsigned long)(a1))) & 3]) >= (unsigned short)(a0)))))));
    return (long)(((unsigned short)(((unsigned char)(((t_u8[(g_s8[3]) & 3]) ? (0x80000000UL) : (g_u16[2]))) & (unsigned char)(((unsigned short)(a2) + (unsigned short)(v0)))))));
}

static short f2(long a0, signed char a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)7;
    unsigned short v1 = (unsigned short)2;
    short v2 = (short)4660;
    unsigned char i1, i2, i3, i4;
    if (((short)(((signed char)(v2) >> ((a2) & 7))) >> ((((unsigned long)(g_u16[0]) < (long)(32767))) & 15))) {
        if (((unsigned short)((!(unsigned long)((*p_u8)))) % ((unsigned short)((*p_u8)) | 1))) {
            (*p_u32) = (unsigned long)(((unsigned char)(((short)(((unsigned short)(g_s32[2]) & (unsigned short)(2))) >> (((*p_u16)) & 15))) | (unsigned char)(v2)));
            t_s32[(g_u16[1]) & 3] = (long)(((unsigned short)(((long)(a0))) + (unsigned short)(((signed char)(((unsigned long)((*p_u32)) << ((0xffffU) & 31)))))));
        } else {
            g_u16[1] = (unsigned short)((~(unsigned short)(t_s32[(((unsigned char)(t_u32[(((unsigned char)(g_u8[0]) * (unsigned char)(a2))) & 3]) % ((unsigned char)(a1) | 1))) & 3])));
        }
        (void)f1((*p_u16), ((short)(t_u8[(g_u16[0]) & 3])), t_s16[(((signed char)(a0) >= (long)(2))) & 3]);
    } else {
        (*p_u32) ^= (unsigned long)(((unsigned char)((~(unsigned long)(g_s32[2]))) >> ((g_s32[2]) & 7)));
    }
    g_s8[3] = (signed char)((unsigned char)g_s8[3] & (unsigned char)(((long)(((unsigned short)(v0) % ((unsigned short)(t_s16[(((unsigned char)(t_s8[(0xffffU) & 3]))) & 3]) | 1))))));
    if (((unsigned short)(((unsigned char)(t_u32[(((unsigned char)(v0) - (unsigned char)(t_s16[(((unsigned long)(a2) >> ((v1) & 31))) & 3]))) & 3]) + (unsigned char)(v1))))) {
        v0 = (unsigned char)(((unsigned long)(32767)));
        if ((!(unsigned short)(f1(t_s32[(((unsigned long)(3) + (unsigned long)(t_u16[(((unsigned short)(v2) * (unsigned short)(t_u16[((!(unsigned char)(g_s8[0]))) & 3]))) & 3]))) & 3], t_s16[(0xffffffffUL) & 3], v0)))) {
            t_s8[(((0x10000UL) ? (0xdeadbeefUL) : (t_u16[(((unsigned short)(g_u16[2]) ^ (unsigned short)(a2))) & 3]))) & 3] = (signed char)(((unsigned char)(v0) + (unsigned char)(((f1(a0, g_u32[0], g_s8[1])) ? (((unsigned char)(7) >= (long)(t_s16[(v2) & 3]))) : (((unsigned long)(4660) ^ (unsigned long)(t_s16[(((unsigned short)(g_s16[1]) + (unsigned short)(v0))) & 3])))))));
            v1 = (unsigned short)(((unsigned long)(g_s8[0]) - (unsigned long)(((unsigned long)(((unsigned long)(g_s32[3]) + (unsigned long)(1))) & (unsigned long)(((unsigned long)(g_s32[3]) - (unsigned long)(3)))))));
            (*p_u8) = (unsigned char)(a2);
        } else {
            v1 = (unsigned short)((*p_u16));
        }
        g_u32[1] &= (unsigned long)(((unsigned char)((*p_u32))));
    } else {
        g_u8[0] = (unsigned char)(((unsigned char)(((signed char)(f0(g_u32[3], 0xffffffffUL, g_u32[0])) > (signed char)(f1(g_s32[3], v1, g_u8[0])))) % ((unsigned char)(1) | 1)));
        g_s16[2] = (short)((unsigned short)g_s16[2] ^ (unsigned short)(((unsigned long)(a2) > (long)(((unsigned char)(5) ^ (unsigned char)(a2))))));
    }
    v0 = (unsigned char)(((unsigned long)((*p_u8)) < (long)(((unsigned char)(((unsigned long)(t_u8[(((short)(0x12345UL) >> ((v1) & 15))) & 3]) & (unsigned long)(a0))) / ((unsigned char)(f0(g_s8[3], 2, t_s16[(((long)(a0) >> ((0xdeadbeefUL) & 31))) & 3])) | 1)))));
    for (i1 = 0; i1 < 4; i1++) {
        a0 = (long)((unsigned long)a0 ^ (unsigned long)(2));
        t_s32[(((unsigned short)(g_u16[3]) * (unsigned short)(g_u8[0]))) & 3] = (long)(((short)(((unsigned short)(((unsigned short)(g_u8[3]) << ((t_s32[(((t_s8[(((long)(g_u8[3]) <= (short)(g_s8[0]))) & 3]) || (t_s16[(f1(t_s32[(((t_s32[(((short)((*p_u16)) >> ((g_s16[1]) & 15))) & 3]) && (t_s16[((*p_u8)) & 3]))) & 3], 0xffffffffUL, 128)) & 3]))) & 3]) & 15))) * (unsigned short)(((unsigned char)(g_u8[2]) - (unsigned char)(t_u32[(((long)(0) <= (long)(t_u8[(((unsigned short)(a0) * (unsigned short)(t_s16[(((unsigned long)(t_s8[(((unsigned char)(0) & (unsigned char)(4660))) & 3]) | (unsigned long)((*p_u32)))) & 3]))) & 3]))) & 3]))))) >= (short)(g_s32[3])));
        (*p_u32) |= (unsigned long)(((unsigned short)(((unsigned long)((*p_u16)) - (unsigned long)(3))) << ((((unsigned short)(a1) * (unsigned short)(0x12345UL))) & 15)));
    }
    v0 |= (unsigned char)(((unsigned char)(0) & (unsigned char)((~(unsigned long)(2)))));
    a1 = (signed char)(f1(0x8000U, ((((unsigned char)(a2) * (unsigned char)(a2))) ? ((*p_u8)) : (((unsigned short)(g_s32[0]) != (long)(g_s32[0])))), (*p_u32)));
    return (short)(((unsigned char)(a2) & (unsigned char)(((unsigned char)(((short)(g_s8[1]) >> ((a1) & 15))) - (unsigned char)(a0)))));
}

static signed char f3(unsigned long a0, signed char a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)0x8000U;
    unsigned char v1 = (unsigned char)5;
    unsigned long v2 = (unsigned long)0xffffU;
    unsigned char i1, i2, i3, i4;
    t_u16[((*p_u16)) & 3] ^= (unsigned short)(((unsigned long)(f2(g_s16[0], 0xffffU, t_s8[(5) & 3])) | (unsigned long)(((g_u32[1]) && (0x10000UL)))));
    (*p_u16) = (unsigned short)(0x80000000UL);
    a1 = (signed char)(((unsigned char)(((((unsigned short)(g_s32[2]) / ((unsigned short)(g_u32[3]) | 1))) || (0x80000000UL))) >> (((-(unsigned short)(((unsigned short)(a1) ^ (unsigned short)(a0))))) & 7)));
    p_u16 = &t_u16[(f1((*p_u8), a0, v1)) & 3];
    return (signed char)(((short)(((short)(((signed char)(t_u16[(((t_u32[(((unsigned char)(g_u16[2]) * (unsigned char)(a1))) & 3]) || (v1))) & 3]) >= (signed char)(0xffffffffUL))) == (unsigned short)(((long)(3) == (unsigned short)(t_u32[(((unsigned long)((*p_u32)) >> ((0xffffffffUL) & 31))) & 3]))))) >> ((((t_s8[(0x8000U) & 3]) ? (((unsigned char)(t_u32[(f2(256, g_s8[1], g_s16[2])) & 3]) << ((v1) & 7))) : (a2))) & 15)));
}

static long f4(long a0, long a1, unsigned long a2)
{
    signed char v0 = (signed char)7;
    signed char v1 = (signed char)255;
    unsigned char v2 = (unsigned char)7;
    unsigned char i1, i2, i3, i4;
    g_s16[3] = (short)((unsigned short)g_s16[3] & (unsigned short)((*p_u8)));
    g_u32[0] ^= (unsigned long)(((unsigned short)((!(unsigned char)(t_s32[(((unsigned char)(g_u8[0]) >> ((a1) & 7))) & 3]))) * (unsigned short)((((*p_u8)) && (t_u16[(((unsigned char)(0xffffU) / ((unsigned char)(t_s16[(((unsigned short)(g_s16[2]) >> ((g_u16[0]) & 15))) & 3]) | 1))) & 3])))));
    return (long)(((unsigned long)(((unsigned char)(v0) >> ((((unsigned short)(v1) - (unsigned short)(g_u16[2]))) & 7)))));
}

static unsigned short f5(signed char a0, unsigned char a1, unsigned long a2)
{
    short v0 = (short)255;
    unsigned char v1 = (unsigned char)0xffffU;
    unsigned short v2 = (unsigned short)255;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        if (((unsigned short)(((long)((*p_u8)))) | (unsigned short)(((g_s8[3]) ? (a2) : (1))))) {
            g_s16[2] = (short)(g_u8[3]);
            t_u16[(((unsigned char)((*p_u32)) | (unsigned char)(g_s32[1]))) & 3] = (unsigned short)(((unsigned short)(v1) | (unsigned short)(((short)(((v0) ? (v0) : (g_s8[1]))) >> ((((short)(a2) >> ((0x7fffffffUL) & 15))) & 15)))));
            v2 = (unsigned short)(v0);
        } else {
            v1 = (unsigned char)(((unsigned short)((~(unsigned short)(t_s8[(g_u16[0]) & 3]))) - (unsigned short)(((unsigned long)(((unsigned long)(g_u8[3]) ^ (unsigned long)(t_u8[(((unsigned char)(a1) + (unsigned char)(a1))) & 3]))) & (unsigned long)(((unsigned long)(v1) < (unsigned char)(g_u16[0])))))));
        }
        g_u16[1] = (unsigned short)(((unsigned short)(((unsigned char)(((unsigned char)(32767))) * (unsigned char)(g_u8[2]))) >> ((((((unsigned char)(127))) ? (((unsigned short)(g_u16[0]) / ((unsigned short)(g_u16[3]) | 1))) : (((long)(t_u8[(t_s8[(((unsigned short)(v0) / ((unsigned short)((*p_u16)) | 1))) & 3]) & 3]) <= (unsigned short)(v1))))) & 15)));
    }
    if (((unsigned char)(((unsigned short)(1) >> ((a1) & 15))) * (unsigned char)(((short)(4660))))) {
        (void)f1(((v1) || (t_u16[(a0) & 3])), ((unsigned short)(a0) << ((1) & 15)), ((short)(t_u32[(((unsigned char)(0x10000UL) + (unsigned char)(4660))) & 3]) >> ((g_s8[1]) & 15)));
    } else {
        v0 = (short)((*p_u8));
    }
    v0 = (short)((unsigned short)v0 & (unsigned short)(g_u8[0]));
    if (((unsigned short)(((unsigned short)(a1))) - (unsigned short)(((0x80000000UL) && (t_s8[(7) & 3]))))) {
        for (i2 = 0; i2 < 3; i2++) {
            (*p_u8) = (unsigned char)(f0(((unsigned short)((-(unsigned long)((*p_u8)))) % ((unsigned short)(f3(t_u16[(256) & 3], (*p_u8), 5)) | 1)), ((long)(((unsigned short)(1) * (unsigned short)(g_u16[1])))), ((unsigned short)(f3(v1, t_s32[(((t_s8[(((long)(t_s16[(g_u8[2]) & 3]))) & 3]) ? ((*p_u32)) : (t_s8[(t_u32[(((unsigned short)((*p_u16)) / ((unsigned short)((*p_u16)) | 1))) & 3]) & 3]))) & 3], 255)) % ((unsigned short)(t_u32[(((unsigned long)(g_s16[1]) & (unsigned long)(a1))) & 3]) | 1))));
            t_u16[(((unsigned short)(a0) - (unsigned short)((*p_u32)))) & 3] = (unsigned short)(((g_s32[2]) || (((unsigned short)(((short)(g_s32[3]) == (unsigned long)(32767))) / ((unsigned short)(((unsigned char)(t_s8[(((t_s8[(((g_s32[0]) ? (v1) : (g_u8[2]))) & 3]) || ((*p_u8)))) & 3]) * (unsigned char)(g_s16[0]))) | 1)))));
            v1 = (unsigned char)(f3(((unsigned long)(((unsigned char)(a0) - (unsigned char)(a2))) | (unsigned long)(t_u16[((*p_u32)) & 3])), v0, ((unsigned char)(a0) << ((((unsigned short)(g_s16[0]) - (unsigned short)(t_s32[(g_s16[2]) & 3]))) & 7))));
        }
        t_s32[(((unsigned char)(a2) << ((g_u16[0]) & 7))) & 3] = (long)(((short)(((((a1) ? ((*p_u8)) : ((*p_u16)))) ? ((*p_u8)) : (((unsigned long)(v1) < (unsigned long)(v1))))) != (unsigned short)(((unsigned short)(((unsigned short)(g_u8[2]) << ((0) & 15))) * (unsigned short)(((unsigned long)(a1) >> (((*p_u8)) & 31)))))));
        (*p_u8) = (unsigned char)(g_s16[1]);
    } else {
        v1 = (unsigned char)(v2);
    }
    return (unsigned short)((~(unsigned long)(a0)));
}

static long f6(unsigned char a0, unsigned long a1, signed char a2)
{
    unsigned long v0 = (unsigned long)127;
    unsigned long v1 = (unsigned long)5;
    short v2 = (short)7;
    short v3 = (short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    g_u8[3] = (unsigned char)(((unsigned short)(32767) % ((unsigned short)((!(unsigned char)(g_u8[1]))) | 1)));
    if (((long)(t_s16[(((unsigned long)(t_u32[(((unsigned short)(v2) == (short)(g_s32[2]))) & 3]) - (unsigned long)(a2))) & 3]) > (unsigned char)(((short)(0) >> ((a1) & 15))))) {
        for (i2 = 0; i2 < 3; i2++) {
            g_u16[0] = (unsigned short)(((unsigned long)(((unsigned long)(7) ^ (unsigned long)((*p_u16))))));
            a1 = (unsigned long)(((unsigned short)((!(unsigned short)((-(unsigned char)((*p_u8))))))));
            g_s8[3] = (signed char)(t_u8[(((short)(t_s16[(((unsigned short)(t_u16[(((255) ? (g_s32[3]) : (g_u16[0]))) & 3]) - (unsigned short)(g_s32[0]))) & 3]) > (signed char)(g_s32[1]))) & 3]);
        }
        t_u16[(((unsigned char)(256) | (unsigned char)(v2))) & 3] = (unsigned short)(((unsigned long)(((unsigned char)(((unsigned char)(g_s32[2]) / ((unsigned char)(g_s32[2]) | 1))) % ((unsigned char)(((unsigned short)(g_u16[3]) << ((g_s8[1]) & 15))) | 1)))));
        v2 = (short)(((unsigned short)(32767) ^ (unsigned short)((!(unsigned char)((!(unsigned char)(g_u16[0])))))));
    } else {
        p_u32 = &t_u32[(((unsigned long)(0xffffffffUL))) & 3];
        v0 = (unsigned long)(g_u8[0]);
    }
    a2 = (signed char)(((long)(g_s8[0]) >> ((((unsigned char)((*p_u8)) + (unsigned char)(((unsigned char)(5) - (unsigned char)(v0))))) & 31)));
    t_u8[(t_u32[(t_u8[(f4(t_u8[(g_u16[1]) & 3], a2, a0)) & 3]) & 3]) & 3] ^= (unsigned char)(((((short)(7) >> ((t_s8[(f0(0x8000U, t_u8[(((unsigned long)(0x12345UL) ^ (unsigned long)(v3))) & 3], g_u16[0])) & 3]) & 15))) ? (((unsigned short)(g_u8[1]) * (unsigned short)(v1))) : (((unsigned char)(v3) << ((127) & 7)))));
    v2 = (short)(((signed char)((*p_u32)) >> ((((unsigned char)(((short)(a1) != (signed char)(v2))) / ((unsigned char)(((unsigned char)(g_s16[2]))) | 1))) & 7)));
    v0 = (unsigned long)(t_u32[(((unsigned short)(v0) + (unsigned short)(t_s16[(g_s8[2]) & 3]))) & 3]);
    p_u8 = &t_u8[(g_s32[1]) & 3];
    return (long)(((unsigned char)(((unsigned long)(t_u8[(((unsigned char)(0x12345UL) % ((unsigned char)(t_u32[(((unsigned long)(g_s16[2]) ^ (unsigned long)(t_u8[(((unsigned char)(g_s8[1]) - (unsigned char)(32767))) & 3]))) & 3]) | 1))) & 3]) >> ((t_s8[(((unsigned char)(v1) >> (((*p_u32)) & 7))) & 3]) & 31))) + (unsigned char)(a2)));
}

static unsigned long f7(unsigned short a0, signed char a1, unsigned short a2)
{
    short v0 = (short)32767;
    signed char v1 = (signed char)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        v0 = (short)(t_s16[(((unsigned long)(t_u32[(g_s32[0]) & 3]) > (signed char)((*p_u8)))) & 3]);
        t_s8[(5) & 3] = (signed char)(((unsigned char)((-(unsigned char)(((long)(g_u16[1]))))) >> ((((short)(0xdeadbeefUL))) & 7)));
    }
    return (unsigned long)(((unsigned char)((*p_u16)) ^ (unsigned char)(((signed char)(f3(v0, 4660, (*p_u16))) <= (short)((!(unsigned char)(g_u8[1])))))));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (long)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (unsigned short)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (signed char)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (signed char)fz_in[j][10], (unsigned short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((long)fz_in[j][12], (long)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (unsigned char)fz_in[j][16], (unsigned long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (unsigned long)fz_in[j][19], (signed char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned short)fz_in[j][21], (signed char)fz_in[j][22], (unsigned short)fz_in[j][23]);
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
