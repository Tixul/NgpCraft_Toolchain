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
    {0x48f3UL, 0x800037adUL, 0x5f1fUL, 0xac06UL, 0xdeadc28aUL, 0x9315UL, 0x46c8UL, 0x7fff1339UL, 0x1d8b4UL, 0x1dedUL, 0xdead2bf0UL, 0xe4ffUL, 0x4f2bUL, 0x9b29UL, 0xdead4336UL, 0xdead8fddUL, 0xa1UL, 0x1f05dUL, 0x17955UL, 0xffff1a6eUL, 0x8000755bUL, 0xc992UL, 0xd16cUL, 0xd5eUL},
    {0xb419UL, 0x587bUL, 0xddfbUL, 0x7ffffaf1UL, 0x6be6UL, 0x15c3UL, 0xb5a4UL, 0xa869UL, 0xb4abUL, 0x79fUL, 0x2f9dUL, 0x564aUL, 0xdceUL, 0x4eacUL, 0xe91bUL, 0xd952UL, 0xffff68cfUL, 0x44a1UL, 0x168bUL, 0x1e9c6UL, 0xd4d1UL, 0x4bc7UL, 0x17525UL, 0xde6dUL},
    {0xcfedUL, 0x7fffc380UL, 0x7ffff70aUL, 0xdeada461UL, 0x7ffff405UL, 0xb6dUL, 0x8000c4feUL, 0x8000a9ebUL, 0x4550UL, 0x9bbaUL, 0xdc67UL, 0xdead903eUL, 0x1dc80UL, 0x7fffff7eUL, 0x100f0UL, 0x129e1UL, 0xf87eUL, 0xe462UL, 0x2d50UL, 0xd0d6UL, 0x761bUL, 0x4cebUL, 0x1a9afUL, 0x4d1bUL},
    {0xf3faUL, 0xdead76cfUL, 0x80000abbUL, 0xffff9420UL, 0xae2bUL, 0x8000c7fdUL, 0xef77UL, 0x1cc9fUL, 0xffff13a0UL, 0x153c5UL, 0x1477bUL, 0xffffd792UL, 0x7ffff09cUL, 0x9dd2UL, 0x5cd5UL, 0x81a0UL, 0x17400UL, 0x1f5aeUL, 0xdead3526UL, 0x5b11UL, 0x10baUL, 0xd0a1UL, 0x165e6UL, 0x8dadUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x75158f8fUL, 0xa9bad02cUL, 0xa6fb80a1UL, 0x5318a217UL, 0x23daefdeUL, 0xbdad5637UL, 0x688d0c5UL, 0x6fb27d06UL, 0xa81855d2UL, 0xb0ea02deUL, 0x88559b32UL, 0xff61ee89UL, 0xd384be53UL, 0xf2b5c675UL, 0xe98c49aeUL, 0xe7beabd2UL, 0x4293961eUL, 0xedf7cc1cUL, 0xcbd63ffdUL, 0xc425f645UL, 0x85ee535fUL, 0xb0a78b6bUL, 0x5511e683UL, 0x28f138ccUL, 0x77d8fcc3UL, 0x6fbe994aUL, 0x9a4ad1bdUL, 0xf40f47cbUL, 0xa1eefb48UL, 0x558d5a9dUL, 0x5a425e00UL, 0x2ccc82f2UL, 0x7f4fa99UL, 0x834237c6UL, 0x8272bc8dUL, 0xc0499319UL, 0xe8d53bb3UL, 0x799567a1UL, 0x874de56UL, 0xd74bb51aUL, 0x4f77b435UL, 0xb82d1cfeUL, 0x4b4e5c82UL, 0xda5da8a2UL, 0xac78166cUL, 0xae4fa50fUL, 0x557df310UL, 0xf36f7f54UL},
    {0xb22ac439UL, 0xc662893eUL, 0x1b1ce4f7UL, 0x3f25f58aUL, 0x45b7e892UL, 0x6a7f9a5cUL, 0x6fbf00f7UL, 0x9b4318ceUL, 0x63ba782fUL, 0x36084108UL, 0x7308e730UL, 0xbbe14544UL, 0x6af98082UL, 0x5ee3abf4UL, 0x4cffd6b5UL, 0xb2f85be3UL, 0xabadfa73UL, 0xe6022051UL, 0x43ab4aeeUL, 0x936c7c0eUL, 0xfde84d40UL, 0x96447f82UL, 0x45125653UL, 0x8ba00381UL, 0xf5151bd0UL, 0xb9fe23b9UL, 0x120617ddUL, 0x1fbf31c9UL, 0xb4b25adfUL, 0x2d447222UL, 0xa0e58d85UL, 0x93d38762UL, 0x47252e01UL, 0x9f2887adUL, 0xa08d167fUL, 0xd41357feUL, 0x806f9e9aUL, 0xbc85965cUL, 0x5d4a35d1UL, 0x6a2e5c04UL, 0x61bbb6f3UL, 0x887c9fe8UL, 0xa0d567a0UL, 0x88ac33f9UL, 0xbe3072feUL, 0x74e29455UL, 0x5b80e5dbUL, 0xa91aaaaaUL},
    {0xcd9fd6f3UL, 0x1575c8f9UL, 0x58edc81UL, 0x1bfea691UL, 0x71cc6102UL, 0x1d3c1779UL, 0xcc743d7fUL, 0x8483d1c5UL, 0x8c332699UL, 0x64599064UL, 0x984efbe6UL, 0x40ee2f9aUL, 0x4c3a2c98UL, 0x9b2cdd65UL, 0x4586f023UL, 0x77008188UL, 0xcfac61c7UL, 0x99ced0cbUL, 0x89d09ca7UL, 0x9f9d8a2fUL, 0x28491170UL, 0x1d2573c8UL, 0xef282414UL, 0x837e9931UL, 0xba694f1cUL, 0x3c675dbcUL, 0x33128562UL, 0xd25c1b41UL, 0xeafd35feUL, 0x4ec4716eUL, 0x8c7286ffUL, 0xc6f4bbc3UL, 0xe99bb8abUL, 0x6adbad13UL, 0xbdc9d888UL, 0xd13ae242UL, 0xc9387f08UL, 0x80767a55UL, 0x224547e0UL, 0xd25411b7UL, 0xf4c16852UL, 0xb8ac3ea8UL, 0x416fa837UL, 0x7069f134UL, 0x115668bbUL, 0xc9b3c41dUL, 0xde4f035dUL, 0x67a4c0c3UL},
    {0x8349ff6cUL, 0x2a9cd3ccUL, 0xe316df0eUL, 0xd6b898dfUL, 0x2d8d1896UL, 0xf3647e2eUL, 0x88c87c26UL, 0xec2559f7UL, 0xdbf27e6bUL, 0x47ee9531UL, 0x8c48d856UL, 0xdffe5712UL, 0x141de821UL, 0x5a20ed5fUL, 0x39c52007UL, 0x5c9952aaUL, 0xc8ed0a26UL, 0x510e7497UL, 0x1478a18UL, 0xcbb47884UL, 0x307a9e51UL, 0x668c5b60UL, 0x47453da2UL, 0xd1214776UL, 0x21ff6846UL, 0x51247ef4UL, 0x5e88cf1aUL, 0x700a9447UL, 0x3512e13bUL, 0x85a15c2eUL, 0x7b0d633dUL, 0xc1c78231UL, 0x46139c1cUL, 0xbcda8eaaUL, 0x1fbd8e8cUL, 0x3097fedaUL, 0x99d913b8UL, 0x8d210c84UL, 0x1a041d13UL, 0xabdb230UL, 0x20a40151UL, 0xd50569f0UL, 0x6e2e3e98UL, 0x5362bc2bUL, 0x99eaa0caUL, 0x273a5452UL, 0xcd9f1b13UL, 0x293e232eUL},
};

static short f0(unsigned short a0, long a1, long a2);
static unsigned short f1(long a0, long a1, signed char a2);
static unsigned short f2(long a0, long a1, unsigned long a2);
static unsigned long f3(short a0, long a1, signed char a2);
static signed char f4(unsigned long a0, short a1, unsigned char a2);
static long f5(unsigned char a0, signed char a1, long a2);
static long f6(signed char a0, unsigned short a1, long a2);
static unsigned long f7(long a0, unsigned char a1, long a2);

static short f0(unsigned short a0, long a1, long a2)
{
    unsigned short v0 = (unsigned short)0xffffffffUL;
    signed char v1 = (signed char)7;
    unsigned char i1, i2, i3, i4;
    a1 = (long)((unsigned long)a1 ^ (unsigned long)(((((a1) ? ((*p_u32)) : (a1))) || (((short)(256))))));
    g_s8[2] = (signed char)(((unsigned short)(g_u16[3]) << ((g_s32[0]) & 15)));
    a0 += (unsigned short)(32767);
    return (short)(((unsigned short)(255) == (unsigned char)(((unsigned char)(g_s16[2]) * (unsigned char)(0x7fffffffUL)))));
}

static unsigned short f1(long a0, long a1, signed char a2)
{
    long v0 = (long)7;
    signed char v1 = (signed char)4660;
    long v2 = (long)4660;
    unsigned char i1, i2, i3, i4;
    if (g_u16[0]) {
        for (i2 = 0; i2 < 1; i2++) {
            g_s16[0] = (short)(((unsigned char)(((unsigned long)(((unsigned short)(v1) & (unsigned short)(0x12345UL))) - (unsigned long)(((unsigned long)(a2) <= (unsigned char)(g_s16[0]))))) + (unsigned char)(((((unsigned long)(t_u8[(((unsigned char)(a2) >> ((32767) & 7))) & 3]) & (unsigned long)(t_s16[(a0) & 3]))) && (((unsigned short)(g_s16[1]) | (unsigned short)(g_s32[0])))))));
            v1 = (signed char)(((unsigned long)(f0(((unsigned long)(a0) & (unsigned long)((*p_u32))), ((unsigned short)(t_s8[(((signed char)(g_u8[2]) >> ((g_u8[2]) & 7))) & 3]) ^ (unsigned short)(0xffffffffUL)), ((unsigned short)(t_u32[(t_u32[(((unsigned short)(0x8000U) | (unsigned short)(t_s8[(((t_s8[(f0(t_u32[(((unsigned char)(0x12345UL) + (unsigned char)(g_u16[1]))) & 3], a0, a1)) & 3]) && (a0))) & 3]))) & 3]) & 3]) * (unsigned short)(0)))) | (unsigned long)(((unsigned long)(0xdeadbeefUL) + (unsigned long)(((unsigned long)(g_s32[3]) & (unsigned long)(t_u16[(((unsigned short)(a1) & (unsigned short)(0xffffU))) & 3])))))));
        }
        p_u16 = &t_u16[(f0(v1, 7, (*p_u32))) & 3];
        (*p_u32) = (unsigned long)(g_u16[1]);
    } else {
        a0 = (long)(((long)(((f0(g_u8[0], v0, 32767)) ? (g_s8[3]) : (((unsigned long)((*p_u8)))))) == (short)(((unsigned long)(a2) ^ (unsigned long)(((0x8000U) || (0x80000000UL)))))));
        t_s16[(2) & 3] = (short)((unsigned short)t_s16[(2) & 3] ^ (unsigned short)(((unsigned short)(((unsigned char)(g_u16[1]))))));
    }
    g_s16[2] = (short)(f0(((((short)(a1) >> ((t_s32[(((unsigned long)(1) & (unsigned long)(0xdeadbeefUL))) & 3]) & 15))) ? (((long)(0xdeadbeefUL) < (short)(v2))) : (((unsigned short)(a2) >> ((a2) & 15)))), ((unsigned long)(((a2) && (v0))) ^ (unsigned long)(((long)(t_s32[(((unsigned short)(g_u8[0]) < (long)(a1))) & 3]) >> ((3) & 31)))), 0x80000000UL));
    return (unsigned short)(((unsigned char)(3) % ((unsigned char)(((unsigned char)(((unsigned short)((*p_u32)) * (unsigned short)(5))) - (unsigned char)(g_u8[1]))) | 1)));
}

static unsigned short f2(long a0, long a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)0x12345UL;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)(f1(((unsigned long)(((g_u16[2]) ? (2) : (a0))) >> ((((unsigned short)(t_s16[(f0(a0, g_s8[1], 0xffffU)) & 3]) >> ((t_u8[(((unsigned short)(g_u32[2]) << ((a2) & 15))) & 3]) & 15))) & 31)), g_s16[1], f0(((signed char)(a0) >> ((2) & 7)), ((long)(t_s8[(((unsigned char)(0x10000UL) - (unsigned char)(g_u16[1]))) & 3]) >> (((*p_u16)) & 31)), ((long)(0x10000UL)))));
    if (0) {
        (void)f0(((unsigned short)(a1) + (unsigned short)(a2)), ((g_s32[2]) || (a0)), ((unsigned short)(a1) * (unsigned short)(a2)));
    } else {
        (void)f1(((unsigned short)(0x7fffffffUL) | (unsigned short)(5)), ((unsigned char)(7) | (unsigned char)(0x8000U)), ((unsigned long)(3) >> ((t_s16[(a1) & 3]) & 31)));
    }
    v0 = (unsigned long)(((signed char)(((short)(((unsigned short)(t_s32[(((unsigned long)(g_u8[2]) & (unsigned long)(5))) & 3])))))));
    if (((t_u32[(0xdeadbeefUL) & 3]) ? (((unsigned char)(a2) / ((unsigned char)(a1) | 1))) : (((short)(g_s32[0]) >> ((a2) & 15))))) {
        t_u8[(((unsigned short)((*p_u16)))) & 3] = (unsigned char)(((unsigned char)(((unsigned char)(f0(t_u16[(((unsigned char)(t_u16[(a1) & 3]) < (short)(t_s16[(((long)(a2) < (signed char)(0xdeadbeefUL))) & 3]))) & 3], v0, a0)) % ((unsigned char)(((long)(2) != (short)(v0))) | 1))) % ((unsigned char)(a2) | 1)));
        for (i2 = 0; i2 < 5; i2++) {
            t_s8[(t_u32[(((unsigned long)(g_s8[2]) & (unsigned long)(0x80000000UL))) & 3]) & 3] = (signed char)(((unsigned short)(((short)((-(unsigned short)(0xffffffffUL))) < (unsigned short)(((long)(7) != (unsigned char)(g_u8[0]))))) | (unsigned short)(0x12345UL)));
            (*p_u16) = (unsigned short)(((unsigned short)(((unsigned char)((*p_u16)) * (unsigned char)(((unsigned char)(t_s32[(t_u32[(((unsigned short)(a0))) & 3]) & 3]) * (unsigned char)(7))))) + (unsigned short)(((unsigned short)(g_s8[1]) * (unsigned short)(((short)(a1)))))));
            g_s16[2] = (short)(((unsigned char)(((unsigned char)(((unsigned short)(t_s32[(((long)(g_u16[1]) >> ((a0) & 31))) & 3]) <= (unsigned long)(g_s32[3]))) * (unsigned char)(g_s8[3]))) + (unsigned char)(f1(((short)(0xffffffffUL)), ((short)((*p_u32)) >> ((v0) & 15)), ((unsigned short)(1) + (unsigned short)(g_u32[3]))))));
        }
    } else {
        a1 = (long)((unsigned long)a1 | (unsigned long)(2));
        a1 = (long)(((unsigned short)((~(unsigned char)(((5) && ((*p_u16)))))) / ((unsigned short)(f1(g_u8[2], ((a1) ? (g_s16[1]) : (t_s16[(((unsigned long)(0x8000U) | (unsigned long)(g_s16[2]))) & 3])), ((unsigned short)(t_s32[(((a0) ? (127) : (0xffffffffUL))) & 3]) != (unsigned char)(v0)))) | 1)));
    }
    g_s16[2] = (short)(((unsigned short)(((long)(((unsigned char)(a2) | (unsigned char)(t_s32[(((unsigned long)(0x80000000UL) | (unsigned long)(g_u32[1]))) & 3]))))) + (unsigned short)(((unsigned short)(a2) + (unsigned short)(g_s16[0])))));
    a0 = (long)((unsigned long)a0 | (unsigned long)(((unsigned char)(((signed char)(a0) > (long)(a2))) * (unsigned char)(((long)(v0) >> ((5) & 31))))));
    (*p_u8) = (unsigned char)(t_s32[(g_u8[1]) & 3]);
    return (unsigned short)(((unsigned long)(((unsigned long)(((long)(t_s16[(((short)(4660) > (signed char)(0xdeadbeefUL))) & 3]) < (signed char)((*p_u16)))) & (unsigned long)(((signed char)(t_u16[(((unsigned short)(v0) % ((unsigned short)(0x7fffffffUL) | 1))) & 3]))))) - (unsigned long)(((unsigned short)(((unsigned long)(g_u32[0]))) % ((unsigned short)(((0) && (7))) | 1)))));
}

static unsigned long f3(short a0, long a1, signed char a2)
{
    unsigned long v0 = (unsigned long)0xdeadbeefUL;
    unsigned short v1 = (unsigned short)0;
    unsigned long v2 = (unsigned long)128;
    signed char v3 = (signed char)1;
    unsigned char i1, i2, i3, i4;
    g_s16[0] = (short)(((unsigned long)(((((unsigned long)(0x8000U))) && (((unsigned char)(g_u32[0]) << ((a1) & 7))))) >> ((((short)(((unsigned char)(0x80000000UL) | (unsigned char)(t_s16[(((unsigned char)(5) - (unsigned char)(g_u16[0]))) & 3]))) < (unsigned long)((*p_u32)))) & 31)));
    v2 = (unsigned long)(((unsigned char)((((((*p_u16)) ? (t_s16[(((g_u16[1]) ? (t_s16[(((unsigned char)(v3) << ((g_u16[2]) & 7))) & 3]) : (7))) & 3]) : (t_s32[(256) & 3]))) || (((unsigned long)(v0) != (short)(1))))) + (unsigned char)(((short)(0xffffU)))));
    (void)f2(((long)(t_s16[(((unsigned char)(g_s16[1]) & (unsigned char)(g_u8[1]))) & 3]) >= (unsigned char)(g_s16[3])), ((unsigned char)(g_u16[3]) ^ (unsigned char)(a0)), ((unsigned short)(0xffffffffUL) % ((unsigned short)(g_u8[1]) | 1)));
    v3 = (signed char)((unsigned char)v3 + (unsigned char)(((unsigned long)(((short)(a0) != (short)(0xffffffffUL))) - (unsigned long)(((signed char)(t_u32[(((unsigned long)(g_u8[3]) | (unsigned long)(g_s16[2]))) & 3]))))));
    p_u8 = &t_u8[(((unsigned short)(128) % ((unsigned short)(1) | 1))) & 3];
    if (((unsigned long)(((unsigned char)(v3) | (unsigned char)(a2))) >> ((((unsigned char)((*p_u16)) <= (long)(4660))) & 31))) {
        t_u8[(((unsigned long)(t_s16[(((unsigned long)(v0) & (unsigned long)(v2))) & 3]) | (unsigned long)(g_s32[3]))) & 3] = (unsigned char)(((unsigned short)(((unsigned char)((*p_u16)) % ((unsigned char)(4660) | 1))) * (unsigned short)(f0(((short)(v2)), ((short)(g_u32[0])), ((unsigned long)(g_u32[3]) < (short)((*p_u16)))))));
        a1 = (long)(((unsigned short)((!(unsigned char)(((unsigned long)(3) >> ((a2) & 31))))) | (unsigned short)(((long)(((unsigned short)(t_s16[(((t_s8[(((short)(127) > (short)(t_u16[(g_s16[0]) & 3]))) & 3]) ? (g_s8[2]) : (g_s16[1]))) & 3]))) >> ((((signed char)(v0) >> ((g_s8[0]) & 7))) & 31)))));
        t_s16[(t_u8[(((unsigned char)(g_u8[1]))) & 3]) & 3] = (short)(t_s32[(t_u8[(((unsigned long)(v0) & (unsigned long)(g_s16[0]))) & 3]) & 3]);
    } else {
        v2 ^= (unsigned long)(f2(f0(a1, t_u16[(((unsigned char)(g_s8[1]) >> ((1) & 7))) & 3], (*p_u8)), t_u16[(((unsigned short)(0x12345UL) / ((unsigned short)(v2) | 1))) & 3], t_s8[(((unsigned short)(a1) * (unsigned short)(v0))) & 3]));
        if (((short)(((long)(0x12345UL))) > (short)(a1))) {
            v1 = (unsigned short)(((unsigned short)(((long)(((short)(v3) >= (unsigned long)(t_s8[(((unsigned short)(g_s8[1]) * (unsigned short)(g_u8[1]))) & 3]))) >> ((((unsigned char)(256) - (unsigned char)(g_u32[0]))) & 31))) | (unsigned short)(g_u8[3])));
        } else {
            t_u16[(((unsigned long)(0x80000000UL) > (unsigned long)(a2))) & 3] = (unsigned short)(f0(((unsigned char)(v3) / ((unsigned char)((*p_u16)) | 1)), ((unsigned char)(((long)(0x8000U) <= (unsigned short)(g_s16[3]))) * (unsigned char)(((unsigned short)(0x8000U) & (unsigned short)(t_u8[(1) & 3])))), ((unsigned long)(((unsigned short)(a1) % ((unsigned short)(t_s32[(f0(a1, v0, t_s16[(f1(256, a0, v1)) & 3])) & 3]) | 1))) >> ((((unsigned char)(t_s32[(3) & 3]) >> ((a0) & 7))) & 31))));
            g_s16[0] = (short)(((unsigned long)((((*p_u16)) && (((unsigned long)(t_u32[(((unsigned char)((*p_u8)) <= (signed char)(v2))) & 3]) == (unsigned char)(t_u16[(t_s32[(((signed char)(255) >> ((g_u16[1]) & 7))) & 3]) & 3]))))) & (unsigned long)(((unsigned long)(((signed char)(v3) != (unsigned short)(g_s16[1]))) << (((*p_u8)) & 31)))));
        }
    }
    v3 = (signed char)(0x12345UL);
    return (unsigned long)(((unsigned long)(((long)(((unsigned short)((*p_u16)) * (unsigned short)(g_u32[0]))))) << ((((unsigned long)(f2(v1, v0, a0)) << ((g_s16[1]) & 31))) & 31)));
}

static signed char f4(unsigned long a0, short a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    a1 = (short)(((((unsigned long)(((unsigned long)(2) << ((t_u16[(((unsigned char)(a1) == (long)(a0))) & 3]) & 31))) << ((((unsigned short)(0xdeadbeefUL) - (unsigned short)(a1))) & 31))) ? (((unsigned char)(256) & (unsigned char)(((unsigned long)(v0) | (unsigned long)(g_s8[0]))))) : (((unsigned long)(0x8000U) | (unsigned long)(((short)(a0) >> ((g_s32[3]) & 15)))))));
    for (i1 = 0; i1 < 4; i1++) {
        for (i2 = 0; i2 < 5; i2++) {
            g_u32[1] = (unsigned long)(((unsigned short)(((unsigned short)(((unsigned short)(127) >= (short)(g_s32[0]))) * (unsigned short)(((long)(v0) != (unsigned long)((*p_u8)))))) << ((((((a2) || (256))) || (((g_s32[2]) ? (g_s16[2]) : (0xdeadbeefUL))))) & 15)));
        }
    }
    if (((unsigned long)(g_s32[1]) >> ((((short)(255) >> ((v0) & 15))) & 31))) {
        p_u32 = &t_u32[(((4660) ? ((*p_u8)) : (t_s8[(a2) & 3]))) & 3];
        g_s8[2] = (signed char)(((unsigned char)(((unsigned long)(((unsigned long)(t_u32[(((unsigned char)(g_u16[1]) ^ (unsigned char)(5))) & 3]) <= (short)(g_u8[2]))) + (unsigned long)(((unsigned char)((*p_u8)) >> ((0x80000000UL) & 7))))) * (unsigned char)(((((unsigned char)(0x8000U) * (unsigned char)(t_s32[(g_s16[1]) & 3]))) || ((!(unsigned char)((*p_u16))))))));
        (*p_u8) += (unsigned char)(f0(g_s16[2], ((unsigned long)(g_u16[3]) << (((*p_u16)) & 31)), ((signed char)(t_u8[(((unsigned char)(t_u16[(((long)(t_s32[(((unsigned long)(127) & (unsigned long)(a0))) & 3]))) & 3]) / ((unsigned char)(v0) | 1))) & 3]))));
    } else {
        a0 = (unsigned long)(((unsigned long)(f0(((unsigned char)(v0) >> ((g_u8[2]) & 7)), ((unsigned char)(0xdeadbeefUL)), ((unsigned char)(t_s8[(((unsigned char)(a1) * (unsigned char)(a1))) & 3]) << ((a2) & 7)))) | (unsigned long)(((((unsigned short)(g_s16[0]) + (unsigned short)(t_s32[(g_u8[0]) & 3]))) || (((short)(t_u16[(a0) & 3]) >> ((a2) & 15)))))));
    }
    return (signed char)(((((short)(((unsigned short)(0x12345UL) * (unsigned short)(0x10000UL))) == (unsigned long)(((unsigned char)(0xffffU) & (unsigned char)(0x10000UL))))) || (((unsigned long)(f2(255, 0xdeadbeefUL, a0)) & (unsigned long)(((unsigned char)((*p_u16)) >> ((g_u8[0]) & 7)))))));
}

static long f5(unsigned char a0, signed char a1, long a2)
{
    unsigned char v0 = (unsigned char)128;
    unsigned long v1 = (unsigned long)0x12345UL;
    long v2 = (long)0xffffU;
    unsigned long v3 = (unsigned long)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if (g_s32[3]) {
        t_u32[((!(unsigned char)(t_s32[(((signed char)(t_u16[(((unsigned char)(t_s8[(((unsigned long)(t_s16[(a2) & 3]) >> ((t_s32[(((unsigned char)((*p_u32)))) & 3]) & 31))) & 3]) * (unsigned char)(a1))) & 3]) > (signed char)(0x12345UL))) & 3]))) & 3] -= (unsigned long)(((signed char)(((long)(t_u32[(((unsigned short)(7))) & 3]))) >> ((g_s32[3]) & 7)));
    } else {
        t_s8[(t_u8[(((unsigned char)((*p_u8)) - (unsigned char)(a1))) & 3]) & 3] = (signed char)(((unsigned short)(((((unsigned short)((*p_u16)))) ? (((unsigned short)(a1) & (unsigned short)(v0))) : (((unsigned char)(a2) - (unsigned char)(t_u32[(((unsigned char)(g_u16[0]) + (unsigned char)(0xffffU))) & 3]))))) * (unsigned short)(((unsigned char)(0x8000U) * (unsigned char)((((*p_u8)) || (t_u8[(((unsigned char)(g_s8[2]) << ((a2) & 7))) & 3])))))));
    }
    for (i1 = 0; i1 < 5; i1++) {
        for (i2 = 0; i2 < 1; i2++) {
            t_u32[(((short)(0x12345UL) >> ((0xffffU) & 15))) & 3] = (unsigned long)(((unsigned long)(((unsigned char)(((unsigned short)(t_s32[((*p_u32)) & 3]) / ((unsigned short)(t_s32[(t_s8[((-(unsigned char)((*p_u32)))) & 3]) & 3]) | 1))) - (unsigned char)(g_s8[0]))) - (unsigned long)(a1)));
            a0 = (unsigned char)(((unsigned char)(((unsigned short)(((signed char)(g_u32[1]))) << ((((unsigned long)(5) >> (((*p_u32)) & 31))) & 15))) | (unsigned char)((*p_u32))));
            (*p_u16) = (unsigned short)(((short)(((short)(v2) >> ((f2(t_u32[(((unsigned long)(0x8000U) << ((t_u16[(((short)((*p_u16)) <= (unsigned long)((*p_u32)))) & 3]) & 31))) & 3], (*p_u16), t_s8[(((short)(t_u16[(g_u8[2]) & 3]) >> ((128) & 15))) & 3])) & 15))) < (long)(((unsigned short)(((unsigned short)(v2) ^ (unsigned short)(a2))) / ((unsigned short)(a0) | 1)))));
        }
    }
    (*p_u16) = (unsigned short)(((unsigned short)(g_s16[2]) % ((unsigned short)((*p_u16)) | 1)));
    for (i1 = 0; i1 < 5; i1++) {
        a1 = (signed char)((unsigned char)a1 ^ (unsigned char)(((unsigned char)(((unsigned char)(t_s8[(((unsigned char)(a0) & (unsigned char)(0xdeadbeefUL))) & 3]) | (unsigned char)(v1))) + (unsigned char)((!(unsigned long)(0x10000UL))))));
    }
    return (long)(f4(((unsigned char)(g_u8[3]) & (unsigned char)((*p_u8))), 0x8000U, 7));
}

static long f6(signed char a0, unsigned short a1, long a2)
{
    unsigned char v0 = (unsigned char)0x12345UL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 5; i1++) {
        (*p_u32) = (unsigned long)(g_s8[1]);
    }
    t_u16[(((unsigned char)(7) - (unsigned char)(t_s32[(a1) & 3]))) & 3] = (unsigned short)(((long)(((signed char)(0xffffU) >> ((a0) & 7))) < (unsigned short)(((unsigned char)(((unsigned char)(t_s8[((*p_u32)) & 3]))) | (unsigned char)(g_u16[3])))));
    g_u8[2] = (unsigned char)(((unsigned char)(((unsigned long)((!(unsigned short)(t_s32[(((unsigned char)(0x7fffffffUL) / ((unsigned char)(g_s16[3]) | 1))) & 3]))) & (unsigned long)(((unsigned char)(a2) + (unsigned char)(t_u8[(((unsigned long)(g_u8[3]) - (unsigned long)(t_s8[(((unsigned long)((*p_u32)) + (unsigned long)(g_u16[3]))) & 3]))) & 3]))))) + (unsigned char)(((unsigned char)(0xffffffffUL) + (unsigned char)(((unsigned long)((*p_u32)) ^ (unsigned long)(g_s32[1])))))));
    g_u16[3] = (unsigned short)(((unsigned short)(g_s16[0]) + (unsigned short)(f0(a2, ((unsigned short)(a1) >> ((1) & 15)), ((unsigned short)(t_s16[(((short)(255) >> ((g_s8[0]) & 15))) & 3]) | (unsigned short)(a0))))));
    return (long)(((unsigned char)(a1) / ((unsigned char)(((unsigned short)(a2) & (unsigned short)(((unsigned long)((*p_u32)) >> ((g_u16[0]) & 31))))) | 1)));
}

static unsigned long f7(long a0, unsigned char a1, long a2)
{
    long v0 = (long)0x8000U;
    unsigned long v1 = (unsigned long)2;
    unsigned short v2 = (unsigned short)128;
    unsigned char i1, i2, i3, i4;
    (void)f5(((short)(t_u32[(((unsigned char)(g_u8[2]) >> ((a1) & 7))) & 3])), ((signed char)(a2) >> ((a0) & 7)), ((unsigned short)(255) == (unsigned long)(t_u8[(a1) & 3])));
    g_s8[2] = (signed char)(((unsigned short)(t_u8[(f0(g_u8[1], v0, t_u16[(2) & 3])) & 3])));
    a0 = (long)((unsigned long)a0 - (unsigned long)(((signed char)(((g_u16[0]) || (t_u8[(((short)((*p_u32)))) & 3]))))));
    t_s16[(a1) & 3] = (short)((unsigned short)t_s16[(a1) & 3] - (unsigned short)(g_s32[2]));
    return (unsigned long)(((unsigned long)((*p_u8)) + (unsigned long)(((unsigned char)(f5(127, g_s16[0], 5)) % ((unsigned char)(((v2) ? (g_u8[0]) : (t_u32[(((unsigned char)(t_s8[(((unsigned short)((*p_u32)) / ((unsigned short)(0x12345UL) | 1))) & 3]) ^ (unsigned char)(g_u32[2]))) & 3]))) | 1)))));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (long)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((long)fz_in[j][3], (long)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (long)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (long)fz_in[j][10], (signed char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (short)fz_in[j][13], (unsigned char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (signed char)fz_in[j][16], (long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (unsigned short)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((long)fz_in[j][21], (unsigned char)fz_in[j][22], (long)fz_in[j][23]);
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
