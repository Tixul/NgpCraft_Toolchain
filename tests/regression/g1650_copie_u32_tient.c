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
    {0x8ecfUL, 0x9f23UL, 0x8000875eUL, 0xe0daUL, 0xe6acUL, 0x490fUL, 0xa083UL, 0xbbfaUL, 0x36f6UL, 0x190f3UL, 0x5f80UL, 0x3f31UL, 0x7fff3cc6UL, 0x1a14UL, 0xc208UL, 0x40edUL, 0xfea8UL, 0x48efUL, 0xffff4f8fUL, 0x7fffedeeUL, 0x6840UL, 0xb2cbUL, 0x70e2UL, 0x87b7UL},
    {0x41e8UL, 0xc093UL, 0x2fe2UL, 0xfd53UL, 0xdeadfe08UL, 0x13c33UL, 0x18e2UL, 0x331dUL, 0x8000072eUL, 0xdead43aaUL, 0xdeadb7b5UL, 0x8021UL, 0x978dUL, 0x365dUL, 0x7fff028fUL, 0xb92UL, 0x3819UL, 0x902cUL, 0xe9b4UL, 0xdead00fcUL, 0xdead5f77UL, 0x11e9UL, 0xe96aUL, 0x3c5aUL},
    {0xffff830dUL, 0xbc92UL, 0x86daUL, 0x899fUL, 0xba53UL, 0xb80fUL, 0xc826UL, 0xeb18UL, 0xc656UL, 0x80000d3cUL, 0x8f0bUL, 0xa85aUL, 0x9695UL, 0x19356UL, 0xbf3eUL, 0xb7e4UL, 0x6e1aUL, 0x43daUL, 0x8f53UL, 0x770UL, 0xdeadf2baUL, 0xf65aUL, 0x231bUL, 0x80005cb8UL},
    {0xfb8dUL, 0x6f17UL, 0x484eUL, 0x19aeaUL, 0x4ec0UL, 0xc40eUL, 0xe394UL, 0xfc1bUL, 0xb080UL, 0x7fff46d9UL, 0x69a6UL, 0x7ac9UL, 0x13cd3UL, 0x1fb67UL, 0x8000470cUL, 0x91d4UL, 0xffff0433UL, 0x519cUL, 0xf019UL, 0x5d50UL, 0xfc0eUL, 0x147cUL, 0xc7b7UL, 0xa32cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xe99b88f9UL, 0x6f956f38UL, 0x106e120cUL, 0xc697b9d0UL, 0x513d3d61UL, 0x42e067c6UL, 0xb5132d40UL, 0x482fc20dUL, 0x70a1dfc2UL, 0x589042ebUL, 0x4604514cUL, 0xd68c116aUL, 0x930b8184UL, 0xab58e1d2UL, 0x71682f1bUL, 0xb67f3083UL, 0x31f02177UL, 0xae850787UL, 0x75c9a7e1UL, 0xf04d1eb2UL, 0x2d6a8459UL, 0x561f0b97UL, 0xebc124fUL, 0x1e8466b4UL, 0xef695e99UL, 0x34836ff3UL, 0x5ff1f2fUL, 0x8880856dUL, 0x333ee9abUL, 0x6131489aUL, 0x81beb2f7UL, 0x90ca6931UL, 0x97040351UL, 0x30ae7218UL, 0x3c7e9eadUL, 0xf9ec278UL, 0x48c2190dUL, 0x5751c7f7UL, 0x79a63634UL, 0xe5603532UL, 0x1c8c2658UL, 0xc9f440c9UL, 0x5ad9f3e5UL, 0xfe943ad8UL, 0xfbc65af3UL, 0xc09a9150UL, 0xf0a18812UL, 0xc3170c9fUL},
    {0xc0a636c1UL, 0x5b7941c1UL, 0xc01d9e72UL, 0x1cfc7039UL, 0x4cd956c8UL, 0xdc9d6f49UL, 0x8bab29eaUL, 0xdfa371e8UL, 0x6fc90b4dUL, 0xcbed3d8eUL, 0x9fe1bfeaUL, 0x837623edUL, 0xe53f4b04UL, 0x6ac79a88UL, 0x3bec684UL, 0x70a887e2UL, 0xc16cbe20UL, 0x4e72061eUL, 0xc3f30845UL, 0x688bb812UL, 0x99704a9cUL, 0xf512ac82UL, 0x5b01adb0UL, 0xb454f8d3UL, 0xdcf557f7UL, 0x624768b4UL, 0x524b0be2UL, 0x819667abUL, 0x30b2a209UL, 0x67aabcd2UL, 0x7a2d9c4bUL, 0xacf91054UL, 0x689f73d0UL, 0x93998deaUL, 0xa3805850UL, 0x62498ddcUL, 0xe249f75dUL, 0x3e74b95fUL, 0x6ee8422cUL, 0x8bf56337UL, 0x38524777UL, 0xcf6519c8UL, 0x68720334UL, 0x41c0e082UL, 0x2ec3731bUL, 0xd22251baUL, 0x6e281c4aUL, 0x2dfedaeUL},
    {0xdb10add4UL, 0x2a62a3a8UL, 0x6dd5a460UL, 0x9bd15e24UL, 0x891c1703UL, 0x52dfabecUL, 0xa263043aUL, 0xb1c307cUL, 0xa99118bdUL, 0x68f7d39cUL, 0x57aeea3dUL, 0xd568a5ddUL, 0x845439d7UL, 0x44949995UL, 0xbeaf04f8UL, 0xd9179a54UL, 0xa4813010UL, 0x715fc32eUL, 0xdf94c712UL, 0x3674c7f2UL, 0x61487aa1UL, 0x567c7cabUL, 0x47749c3UL, 0x4095ee13UL, 0xf0b3e7ceUL, 0x66ae7616UL, 0x445a08a2UL, 0x79d98bccUL, 0x4b88d850UL, 0x47f7ef6eUL, 0x7d3d9fc8UL, 0xd9301fdbUL, 0xc1738ccaUL, 0x68174c30UL, 0x811c8ca7UL, 0x988159e6UL, 0x57db5f26UL, 0x9e363b62UL, 0xcefddd20UL, 0x30e00ae1UL, 0xcb8993fdUL, 0x748ce8b9UL, 0x5ca057ecUL, 0xb9987d0cUL, 0xb2c66fe2UL, 0xb17d8385UL, 0x32e0f19eUL, 0x2420a087UL},
    {0x87bf8456UL, 0x76823a01UL, 0x1fa9d3bcUL, 0xf359dab2UL, 0x91eda788UL, 0xb33fbfa5UL, 0x7d57f520UL, 0x21f556f9UL, 0xcd325800UL, 0x50cd71dfUL, 0xce1c908eUL, 0x35336fdaUL, 0x8497f14aUL, 0x7a652affUL, 0x257950f7UL, 0xfef82d5UL, 0x8d903331UL, 0x422d8e27UL, 0xcc040b6eUL, 0x37d88293UL, 0x448c1b48UL, 0xffdedce1UL, 0x2ddb6468UL, 0xda950c78UL, 0x84bb4648UL, 0xde8b479eUL, 0x455c3dfaUL, 0x14793dc5UL, 0x639db4bUL, 0xb6949d18UL, 0x7e569ad8UL, 0x20e51b04UL, 0xfd512603UL, 0x3451cb97UL, 0x1f119b76UL, 0xbbf77772UL, 0x360d0e19UL, 0x6c3a3d8UL, 0x3b03e9e1UL, 0x7ebedba0UL, 0x89ff4f06UL, 0xf3c2ff97UL, 0xb3ee9875UL, 0x16be3827UL, 0xc25eb03eUL, 0xc7525fddUL, 0x8bbd1053UL, 0xd16cf569UL},
};

static short f0(unsigned char a0, unsigned short a1, short a2);
static unsigned long f1(signed char a0, unsigned char a1, short a2);
static long f2(unsigned char a0, unsigned char a1, unsigned short a2);
static unsigned char f3(unsigned long a0, unsigned long a1, unsigned char a2);
static unsigned long f4(long a0, long a1, unsigned short a2);
static unsigned short f5(unsigned char a0, unsigned short a1, unsigned long a2);
static short f6(signed char a0, signed char a1, unsigned long a2);
static unsigned short f7(unsigned char a0, unsigned char a1, long a2);

static short f0(unsigned char a0, unsigned short a1, short a2)
{
    long v0 = (long)0x7fffffffUL;
    unsigned long v1 = (unsigned long)255;
    signed char v2 = (signed char)255;
    unsigned char i1, i2, i3, i4;
    a2 = (short)(1);
    g_u32[3] = (unsigned long)(((unsigned short)(v2) >> ((((((3) && (0x80000000UL))) ? (((unsigned char)(0x10000UL) - (unsigned char)(v2))) : (v2))) & 15)));
    g_u32[0] = (unsigned long)(((unsigned char)(((short)(((unsigned short)(t_s8[(((unsigned long)(a0) == (signed char)(v2))) & 3]) << ((t_u32[(((unsigned char)(128) ^ (unsigned char)(g_s32[1]))) & 3]) & 15))) >> ((((long)((*p_u8)) >> (((*p_u32)) & 31))) & 15))) - (unsigned char)(a2)));
    return (short)(a0);
}

static unsigned long f1(signed char a0, unsigned char a1, short a2)
{
    long v0 = (long)2;
    unsigned char i1, i2, i3, i4;
    a1 ^= (unsigned char)(((unsigned char)(((unsigned long)(7) - (unsigned long)(a2))) * (unsigned char)(((unsigned char)(a2) & (unsigned char)(0xffffffffUL)))));
    return (unsigned long)(t_u8[(t_s8[(((unsigned short)(5) * (unsigned short)(0x80000000UL))) & 3]) & 3]);
}

static long f2(unsigned char a0, unsigned char a1, unsigned short a2)
{
    long v0 = (long)255;
    long v1 = (long)0x7fffffffUL;
    signed char v2 = (signed char)255;
    unsigned char i1, i2, i3, i4;
    a2 = (unsigned short)(t_s16[(((unsigned long)(a0) | (unsigned long)(0xffffU))) & 3]);
    t_u16[(((short)(v0) < (unsigned short)(v2))) & 3] = (unsigned short)(t_s32[((*p_u32)) & 3]);
    (void)f0(((t_u32[(((unsigned short)(0xffffU) & (unsigned short)(0xffffU))) & 3]) && ((*p_u8))), ((unsigned char)(g_s16[2]) + (unsigned char)(g_u32[1])), (*p_u16));
    t_s16[(((short)(g_u16[1]) == (unsigned char)(7))) & 3] = (short)((unsigned short)t_s16[(((short)(g_u16[1]) == (unsigned char)(7))) & 3] & (unsigned short)(((((long)(v2) >> ((t_s16[(127) & 3]) & 31))) || (f0(g_u32[3], 5, a1)))));
    return (long)(((unsigned short)(((unsigned short)(128) / ((unsigned short)(((unsigned char)(255) % ((unsigned char)(2) | 1))) | 1))) * (unsigned short)(5)));
}

static unsigned char f3(unsigned long a0, unsigned long a1, unsigned char a2)
{
    long v0 = (long)0x80000000UL;
    unsigned char v1 = (unsigned char)256;
    unsigned char i1, i2, i3, i4;
    v1 = (unsigned char)(((unsigned short)(0xffffU)));
    (*p_u32) = (unsigned long)(((((unsigned long)(((long)(0xffffU))) & (unsigned long)(((unsigned short)(a0) <= (signed char)(a0))))) || (((unsigned long)(v0) != (short)(((unsigned short)(v0) << ((g_u16[1]) & 15)))))));
    g_s8[2] = (signed char)((unsigned char)g_s8[2] | (unsigned char)(((((signed char)(a2) >= (signed char)(a2))) || (((unsigned long)(0xdeadbeefUL) != (unsigned char)(g_u16[1]))))));
    return (unsigned char)(((unsigned short)((!(unsigned char)(((unsigned long)(t_u16[(t_s16[(((2) || (0x12345UL))) & 3]) & 3]) - (unsigned long)(v1))))) < (signed char)(((unsigned char)(((long)(v1))) > (unsigned short)(((unsigned short)(g_u16[0])))))));
}

static unsigned long f4(long a0, long a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)0x12345UL;
    signed char v1 = (signed char)0x10000UL;
    unsigned char v2 = (unsigned char)3;
    unsigned char i1, i2, i3, i4;
    if (((unsigned short)(((unsigned long)((*p_u32)) << ((a2) & 31))) % ((unsigned short)(t_u8[(((unsigned short)((*p_u8)) << ((a1) & 15))) & 3]) | 1))) {
        v0 = (unsigned short)(((unsigned char)(3) | (unsigned char)(f1(((unsigned long)((*p_u32)) << ((g_u32[1]) & 31)), ((unsigned short)(g_s8[3]) / ((unsigned short)(a1) | 1)), (!(unsigned char)(g_s8[3]))))));
    } else {
        if ((-(unsigned char)(((unsigned char)(t_u16[(((unsigned long)(0xdeadbeefUL) + (unsigned long)(v2))) & 3]) % ((unsigned char)((*p_u16)) | 1))))) {
            (*p_u8) = (unsigned char)(((unsigned char)(g_s8[3])));
            v1 = (signed char)((-(unsigned char)(((unsigned char)(((unsigned char)(a1) < (long)((*p_u32)))) << ((((unsigned long)((*p_u32)) | (unsigned long)(g_u16[3]))) & 7)))));
            (*p_u16) = (unsigned short)(((unsigned long)(f2(((signed char)(v1) > (unsigned short)(g_u8[0])), ((unsigned short)((*p_u32)) << ((g_s16[1]) & 15)), ((unsigned short)(t_u8[(v0) & 3])))) < (unsigned long)(((unsigned char)(((unsigned long)(127) | (unsigned long)(v2))) & (unsigned char)(f2(7, v1, g_s8[1]))))));
        } else {
            a2 = (unsigned short)(((signed char)(((unsigned short)(((unsigned long)(g_u16[3]) & (unsigned long)(t_u32[(((unsigned long)(g_u32[1]) >> ((4660) & 31))) & 3]))) & (unsigned short)(((unsigned short)(t_u32[(((short)((*p_u32)) >= (signed char)(0x7fffffffUL))) & 3]) <= (unsigned long)(t_u32[(((unsigned short)(a2) + (unsigned short)(t_s32[(((g_s16[0]) && (t_s32[(((short)(a0) > (unsigned short)(g_u16[3]))) & 3]))) & 3]))) & 3])))))));
            g_s16[2] = (short)(((unsigned short)(((unsigned char)(((5) || (t_u16[(a0) & 3]))) >> ((((unsigned char)(a1) == (unsigned char)((*p_u16)))) & 7))) ^ (unsigned short)(((unsigned char)(g_u16[0]) & (unsigned char)(((short)(128) >> ((0xdeadbeefUL) & 15)))))));
        }
    }
    t_s8[(((unsigned char)(v0) / ((unsigned char)(255) | 1))) & 3] = (signed char)(((long)(((unsigned char)(((signed char)(t_u16[(t_u8[(g_u16[1]) & 3]) & 3]) > (unsigned char)(g_u8[2]))) * (unsigned char)(((unsigned long)(a1) != (signed char)(0x12345UL))))) <= (long)(((unsigned long)(f3(a2, a1, (*p_u8))) & (unsigned long)(((unsigned short)(v2) << ((0) & 15)))))));
    g_s16[1] = (short)(((short)(((unsigned char)(127) << ((((unsigned long)(0x8000U) - (unsigned long)(4660))) & 7))) >> ((((unsigned short)(((g_s16[1]) ? (0x7fffffffUL) : (t_u8[(((long)(a2) >= (short)(t_s8[(((unsigned short)(0x12345UL) + (unsigned short)(0x10000UL))) & 3]))) & 3]))) % ((unsigned short)(((unsigned char)(1))) | 1))) & 15)));
    return (unsigned long)(((unsigned short)(((signed char)(a1) <= (unsigned long)(((unsigned short)(a1) >> ((0) & 15))))) & (unsigned short)(g_u32[0])));
}

static unsigned short f5(unsigned char a0, unsigned short a1, unsigned long a2)
{
    long v0 = (long)0x12345UL;
    unsigned short v1 = (unsigned short)2;
    unsigned char i1, i2, i3, i4;
    (*p_u8) = (unsigned char)(t_u16[(f4(a1, t_s8[(((t_s32[(((unsigned char)(2) & (unsigned char)(g_s8[2]))) & 3]) ? (0x12345UL) : (g_u32[2]))) & 3], a2)) & 3]);
    a0 -= (unsigned char)(v1);
    g_u8[3] = (unsigned char)(((short)(((unsigned short)(((unsigned short)(a0) ^ (unsigned short)(a0))) | (unsigned short)(255))) >> ((((unsigned short)(((unsigned long)(t_u32[(t_s16[(((unsigned char)(g_s32[3]) << ((t_u32[(((t_u32[(5) & 3]) && ((*p_u8)))) & 3]) & 7))) & 3]) & 3]) ^ (unsigned long)(t_s16[(((unsigned long)(t_s32[(v0) & 3]) != (signed char)(t_u16[(((unsigned short)((*p_u16)) * (unsigned short)(v0))) & 3]))) & 3]))) * (unsigned short)(((unsigned long)(v1))))) & 15)));
    t_s8[(t_u8[(((t_s8[(((unsigned char)(0xdeadbeefUL) * (unsigned char)(t_u32[(((short)(0xffffffffUL))) & 3]))) & 3]) ? (7) : (t_s32[(a1) & 3]))) & 3]) & 3] = (signed char)((~(unsigned long)((*p_u32))));
    a2 = (unsigned long)(v1);
    return (unsigned short)(((unsigned char)(((unsigned short)(((unsigned char)(g_u32[3]) | (unsigned char)((*p_u32)))) <= (unsigned char)((~(unsigned long)(t_s16[(((long)(t_s32[(32767) & 3]))) & 3]))))) << ((((4660) ? ((~(unsigned short)(g_s8[1]))) : (a1))) & 7)));
}

static short f6(signed char a0, signed char a1, unsigned long a2)
{
    unsigned short v0 = (unsigned short)128;
    unsigned short v1 = (unsigned short)1;
    signed char v2 = (signed char)32767;
    unsigned char v3 = (unsigned char)256;
    unsigned char i1, i2, i3, i4;
    if (((short)((*p_u32)) != (short)(g_u16[0]))) {
        if (t_s16[(((unsigned long)(a2) ^ (unsigned long)(t_u16[(((unsigned short)((*p_u32)) / ((unsigned short)(2) | 1))) & 3]))) & 3]) {
            t_u32[(((unsigned short)(g_s8[1]) | (unsigned short)((*p_u8)))) & 3] = (unsigned long)(((5) ? (a0) : ((-(unsigned long)(v2)))));
        } else {
            v1 = (unsigned short)(((unsigned char)(((unsigned short)(((t_s32[(((a2) ? (4660) : (g_s8[0]))) & 3]) ? (t_s8[(a0) & 3]) : (g_u8[2]))) / ((unsigned short)(t_s8[(((unsigned short)(g_s16[0]) % ((unsigned short)((*p_u32)) | 1))) & 3]) | 1))) & (unsigned char)(v1)));
        }
        v0 = (unsigned short)(((unsigned short)(((unsigned long)(((unsigned char)(0xffffffffUL))) ^ (unsigned long)(((unsigned long)(4660) == (signed char)(127))))) | (unsigned short)(((unsigned char)(v1)))));
        p_u16 = &t_u16[(v1) & 3];
    } else {
        g_u8[1] = (unsigned char)((*p_u8));
    }
    if (((((short)(a0))) ? (((unsigned char)(7) << ((0x12345UL) & 7))) : (((unsigned long)(t_s16[(v1) & 3]) - (unsigned long)(v1))))) {
        (*p_u8) = (unsigned char)(((v1) ? (((signed char)(((unsigned char)(v1) | (unsigned char)((*p_u32)))) == (unsigned short)(((unsigned short)(a2) & (unsigned short)(g_u16[3]))))) : (((unsigned char)(((unsigned short)(t_s8[(g_s16[2]) & 3]) & (unsigned short)(t_u32[(v3) & 3])))))));
        if (((unsigned short)(((unsigned long)(v2) ^ (unsigned long)(128))) << ((((short)(t_s32[(((signed char)(t_u8[(((unsigned char)(a1) | (unsigned char)((*p_u32)))) & 3]) == (unsigned short)(g_s16[1]))) & 3]) >> ((255) & 15))) & 15))) {
            g_s8[2] = (signed char)(((unsigned long)(((unsigned char)(((v2) && (3))))) & (unsigned long)((*p_u16))));
            a2 = (unsigned long)(((unsigned short)((*p_u8)) >> ((0xffffffffUL) & 15)));
            (*p_u8) = (unsigned char)(0xffffffffUL);
        } else {
            t_u16[(((unsigned short)(t_u32[(((unsigned char)(0x7fffffffUL) - (unsigned char)(t_s32[(((signed char)((*p_u16)))) & 3]))) & 3]))) & 3] = (unsigned short)(((unsigned short)(((unsigned long)(((unsigned char)(5) ^ (unsigned char)(0))) << ((f3(t_s8[(((unsigned char)(v2) % ((unsigned char)(t_u8[(((unsigned short)(a0) != (short)((*p_u16)))) & 3]) | 1))) & 3], (*p_u16), (*p_u16))) & 31))) ^ (unsigned short)(f2(((long)(v0)), (-(unsigned char)(v3)), t_s16[(0x8000U) & 3]))));
            (*p_u16) = (unsigned short)(((unsigned long)(((unsigned long)(((unsigned char)((*p_u32)) | (unsigned char)(g_s8[1]))) >> ((((long)((*p_u8)))) & 31)))));
        }
    } else {
        for (i2 = 0; i2 < 3; i2++) {
            t_s32[(a2) & 3] = (long)(((unsigned char)(((unsigned char)(t_u32[(0x8000U) & 3]))) << ((((unsigned char)(((unsigned long)(a1) ^ (unsigned long)(a1))) & (unsigned char)(((t_u32[(((unsigned char)(g_u16[3]) | (unsigned char)(0x12345UL))) & 3]) ? (g_u32[0]) : (0x7fffffffUL))))) & 7)));
        }
        t_u16[(((long)(255) == (short)(4660))) & 3] = (unsigned short)(0xffffffffUL);
    }
    g_s32[1] = (long)(((unsigned char)(((unsigned long)(((long)(t_s8[((*p_u32)) & 3]) >> ((5) & 31))) == (signed char)(((unsigned char)(0x7fffffffUL) >> ((g_s16[3]) & 7))))) * (unsigned char)((*p_u8))));
    for (i1 = 0; i1 < 1; i1++) {
        g_u32[2] = (unsigned long)(((unsigned short)(0x7fffffffUL) << ((t_u8[(((unsigned long)(g_s32[1]) + (unsigned long)(255))) & 3]) & 15)));
        for (i2 = 0; i2 < 2; i2++) {
            (*p_u16) = (unsigned short)(v3);
            (*p_u8) = (unsigned char)(((unsigned short)((-(unsigned long)(((unsigned char)(t_u16[(((unsigned char)(t_u16[(((unsigned short)(127) <= (signed char)(t_s16[(((unsigned short)((*p_u16)) % ((unsigned short)(0xffffffffUL) | 1))) & 3]))) & 3]) % ((unsigned char)(v2) | 1))) & 3]) <= (unsigned char)(a2))))) - (unsigned short)(((unsigned short)(((unsigned short)((*p_u8)) == (unsigned char)(v3))) % ((unsigned short)((!(unsigned long)((*p_u16)))) | 1)))));
            t_s16[(((unsigned short)(g_u32[2]) + (unsigned short)(127))) & 3] = (short)(((unsigned short)(4660) >= (unsigned char)(((signed char)(((short)(v2) == (short)(0xffffffffUL))) < (signed char)(((unsigned short)(t_s32[(((unsigned char)((*p_u8)) % ((unsigned char)(g_u16[1]) | 1))) & 3]) << ((0) & 15)))))));
        }
    }
    p_u32 = &t_u32[(((g_u16[0]) ? (0x12345UL) : (v2))) & 3];
    if (v2) {
        a2 -= (unsigned long)(((long)(((unsigned char)(t_u16[(((unsigned char)(g_u8[3]) / ((unsigned char)(g_s8[1]) | 1))) & 3]) % ((unsigned char)(0) | 1)))));
        g_s16[0] = (short)((unsigned short)g_s16[0] & (unsigned short)(f1(((unsigned short)(g_s8[2]) | (unsigned short)(a2)), (!(unsigned short)(1)), f4(v3, g_u8[1], 0x80000000UL))));
    } else {
        if (((unsigned long)(g_u8[2]))) {
            v1 = (unsigned short)((((*p_u16)) || ((~(unsigned char)(((unsigned char)((*p_u32))))))));
            g_s8[0] = (signed char)(((long)(((((unsigned short)(v0) >> ((g_s32[2]) & 15))) ? (((unsigned char)(g_u32[2]) == (unsigned char)(g_u16[0]))) : (v0))) >> (((!(unsigned short)(((signed char)(t_s16[(t_u32[(t_u8[(0xdeadbeefUL) & 3]) & 3]) & 3]))))) & 31)));
        } else {
            (*p_u8) = (unsigned char)(t_u8[(g_s32[0]) & 3]);
            a0 = (signed char)(a2);
        }
    }
    g_u16[1] = (unsigned short)(((unsigned long)(((signed char)(((unsigned long)(0xffffffffUL) << ((v3) & 31)))))));
    return (short)(((((short)(((unsigned char)(g_s32[3]) & (unsigned char)((*p_u8)))))) && (((unsigned char)(0xdeadbeefUL) | (unsigned char)(((unsigned short)(g_u8[1]) << ((255) & 15)))))));
}

static unsigned short f7(unsigned char a0, unsigned char a1, long a2)
{
    short v0 = (short)127;
    signed char v1 = (signed char)0x7fffffffUL;
    unsigned long v2 = (unsigned long)0x7fffffffUL;
    unsigned char v3 = (unsigned char)1;
    unsigned char i1, i2, i3, i4;
    v2 |= (unsigned long)(((unsigned char)(((signed char)(t_u8[(0xdeadbeefUL) & 3]) >> ((0xdeadbeefUL) & 7))) ^ (unsigned char)(t_s32[(t_s8[(((unsigned char)(t_s8[(((unsigned char)(a1))) & 3]) % ((unsigned char)(t_s8[(((unsigned short)(t_u8[(256) & 3]))) & 3]) | 1))) & 3]) & 3])));
    t_u32[(((unsigned long)(g_s16[1]) | (unsigned long)(32767))) & 3] = (unsigned long)(((unsigned short)(((unsigned long)(((unsigned char)(v0) << ((t_u32[(((signed char)(a1))) & 3]) & 7))) | (unsigned long)(((signed char)(0x10000UL) > (unsigned long)(a0))))) >> ((((unsigned char)(f4((*p_u16), g_u32[3], g_s32[2])) | (unsigned char)(((g_s16[2]) ? (g_s8[2]) : (t_s8[(255) & 3]))))) & 15)));
    t_s8[(((long)(g_s16[3]) >> ((32767) & 31))) & 3] = (signed char)(t_s16[(a2) & 3]);
    g_s32[1] = (long)((unsigned long)g_s32[1] | (unsigned long)(((short)(((unsigned long)((*p_u16)) | (unsigned long)(g_s32[0]))) < (long)(((g_s8[0]) ? (v0) : (t_u32[((~(unsigned long)(g_s16[1]))) & 3]))))));
    return (unsigned short)(((((unsigned long)(((unsigned short)(0xffffU) * (unsigned short)(0x7fffffffUL))) & (unsigned long)(((unsigned short)(32767) - (unsigned short)(v1))))) ? (((unsigned char)(g_s16[2]) * (unsigned char)(((short)(3) >> ((127) & 15))))) : (v0)));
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
    for (j = 0; j < 3; j++) {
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (unsigned short)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (unsigned char)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (unsigned char)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (unsigned long)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((long)fz_in[j][12], (long)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (unsigned short)fz_in[j][16], (unsigned long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (signed char)fz_in[j][19], (unsigned long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (unsigned char)fz_in[j][22], (long)fz_in[j][23]);
        fz_emp[j * 8 + 7] = fz_empreinte(); if (j == 2) break;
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
