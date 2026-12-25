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
    {0xffff9077UL, 0x66bfUL, 0x111b7UL, 0x9e07UL, 0x1acUL, 0x8982UL, 0x1e3afUL, 0x7fff9b4bUL, 0xffff8dfaUL, 0x2c04UL, 0x89a0UL, 0xd15dUL, 0xc25cUL, 0x487cUL, 0x8000a396UL, 0x51c7UL, 0x7abfUL, 0x7b3UL, 0xf55dUL, 0xede1UL, 0x7410UL, 0x7866UL, 0x54a8UL, 0x17440UL, 0xffff318bUL, 0xa1e1UL, 0x6039UL, 0x72d9UL, 0x4ff8UL, 0x9d56UL},
    {0x6948UL, 0x7fff12a3UL, 0xd624UL, 0xffffceb5UL, 0x1822UL, 0xdd07UL, 0x7fffec2dUL, 0x4bbeUL, 0x71fcUL, 0x16bfcUL, 0x5073UL, 0x3255UL, 0x2b75UL, 0xaa5aUL, 0xffffc09fUL, 0x1a1aeUL, 0xa81dUL, 0xdead2118UL, 0x8000c348UL, 0xadc3UL, 0x504UL, 0xffffaa69UL, 0x1608dUL, 0x1f8e9UL, 0xb5c3UL, 0x142cUL, 0x8359UL, 0x697fUL, 0x14e9dUL, 0x18657UL},
    {0x9f88UL, 0x4273UL, 0x80006b15UL, 0xb3e6UL, 0xaf58UL, 0xe0d0UL, 0x1916eUL, 0xffffb507UL, 0x65dbUL, 0xe115UL, 0x2d18UL, 0xdeadddc5UL, 0x403fUL, 0x8670UL, 0x723cUL, 0x7c1bUL, 0xac8dUL, 0x7135UL, 0x5581UL, 0x1af3aUL, 0xcabaUL, 0x9816UL, 0xc07bUL, 0xdead2750UL, 0x4c0cUL, 0x7fff885cUL, 0x553cUL, 0xffffc8eaUL, 0xffffe490UL, 0xdead9704UL},
    {0x5184UL, 0x8d7fUL, 0xc95eUL, 0x1035bUL, 0x40e4UL, 0xc376UL, 0x1c774UL, 0xc5b9UL, 0x8e72UL, 0x48b7UL, 0x9a62UL, 0xdead7347UL, 0x9e5dUL, 0xffff2928UL, 0x7fff7c88UL, 0x3251UL, 0xdead58ffUL, 0xda88UL, 0x120bdUL, 0x9b63UL, 0x14d06UL, 0x1b255UL, 0x4964UL, 0xad9aUL, 0x80006bc7UL, 0x8995UL, 0x4bc1UL, 0x94a9UL, 0x7fff32ceUL, 0x59adUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xf4c77f38UL, 0x668f5c27UL, 0x8257ce3UL, 0x20e76abdUL, 0x9bfa511aUL, 0xef437b53UL, 0xf178a925UL, 0x65e9b5fUL, 0x6e939fa0UL, 0x79d6ea45UL, 0xcb57358aUL, 0x9bb3e651UL, 0x54bd8f6dUL, 0xc7af76cUL, 0xca2ec328UL, 0x193feff8UL, 0xcfee6c0fUL, 0x45476379UL, 0x21decaedUL, 0x2fd3dcfaUL, 0xdb9e1178UL, 0xb1daa35dUL, 0x1557791fUL, 0x5dce2237UL, 0x587edc21UL, 0xf2197a36UL, 0xd3d88b64UL, 0x57ed426dUL, 0x32b7d7f7UL, 0xbc4e3835UL, 0x1fb5c1fcUL, 0x1d79380dUL, 0x4a900b34UL, 0x92215f5bUL, 0x94e6c5f4UL, 0xfdb96637UL, 0x151d0ff6UL, 0x1efc3415UL, 0x8c9d7719UL, 0x3d69fa62UL, 0x95b88950UL, 0x257162d6UL, 0x73c19dcbUL, 0x353b2b49UL, 0x3a90b14eUL, 0xb0d779d4UL, 0x6514845eUL, 0xeb6327a0UL},
    {0x926ddd83UL, 0x8f65ec73UL, 0xeaffc678UL, 0xd4c5f016UL, 0x20f78b1UL, 0x61fe3a84UL, 0x156f909aUL, 0x91b9481eUL, 0x4a1d7bbaUL, 0x3e15c9b0UL, 0xbac9a0fdUL, 0x71c1f68fUL, 0x469374fcUL, 0x9885d5b8UL, 0x69c7e01eUL, 0xe601017aUL, 0x695da15dUL, 0xfb704b92UL, 0x26afbf13UL, 0x5cb34b80UL, 0x4a6ca641UL, 0xdd5e9b9bUL, 0x433c8982UL, 0x864b03bfUL, 0x8d3b781eUL, 0xf877f131UL, 0xd0d71f29UL, 0x2424199eUL, 0x3f8fdad9UL, 0x87382beUL, 0x77ad8bafUL, 0xd8487ce4UL, 0x2f004605UL, 0x672fa291UL, 0xa604297fUL, 0xc10363c1UL, 0xc6a33fdbUL, 0x9cdb4d42UL, 0x327c6f27UL, 0xa228d5bdUL, 0x51d5a0c1UL, 0xbc6f155eUL, 0xa76bd740UL, 0x33d78d16UL, 0x91131a4dUL, 0x905de1d7UL, 0xbb73409dUL, 0x2a0e800dUL},
    {0x8aac8cacUL, 0x7dc1d4b9UL, 0xcabd73bbUL, 0x990478a9UL, 0x19056888UL, 0x7a06cbc5UL, 0x96b8d1dbUL, 0xcb044639UL, 0xdee2d1bbUL, 0x37799ad0UL, 0x74e37020UL, 0xa834a3a5UL, 0x1daa180eUL, 0xc1c57138UL, 0x4b595268UL, 0x7245bd12UL, 0x33961bbdUL, 0x822ae28eUL, 0x4ab7f9b4UL, 0x4b1a2f5fUL, 0x9739b04cUL, 0x3aecafbdUL, 0x96d3b3d9UL, 0xc4f6cb65UL, 0x2ff1c8c0UL, 0x63c39da5UL, 0x1aa2f977UL, 0xf52d8315UL, 0x45d13d6dUL, 0xf83e06afUL, 0xc1894914UL, 0x54e1eb15UL, 0xb55fd0edUL, 0x7aae28eUL, 0x15ab55ebUL, 0xedbf064cUL, 0xfc6cde57UL, 0x6fab7538UL, 0xfdd55da2UL, 0xec3cf341UL, 0x1277e1b0UL, 0x8c774e2fUL, 0xfcf1b0b4UL, 0x221d54bdUL, 0x82d452eUL, 0x9c6e48eUL, 0xc1034cbbUL, 0xb832b39eUL},
    {0xad741b6eUL, 0xdc2cacbdUL, 0x82bf9ef9UL, 0x99f66fefUL, 0xaf6abaa2UL, 0x2e986781UL, 0xfdf12578UL, 0x512df46eUL, 0x1a90abf5UL, 0x7e99281UL, 0xa81536d1UL, 0x5bcb02b2UL, 0x2d274926UL, 0xde1f5043UL, 0xe587b31cUL, 0x547957cdUL, 0xc34cb55fUL, 0x291bbea2UL, 0x83e7a253UL, 0x4fc9ddc1UL, 0xfc730b47UL, 0xd615b7a6UL, 0xa7a3a93bUL, 0xf8c9064eUL, 0xfa49dfebUL, 0x828a294dUL, 0x7d244cefUL, 0x3e62075dUL, 0xf9ab8e05UL, 0xda5ab8eUL, 0xcda2b122UL, 0x295776b2UL, 0x7a6738c1UL, 0x996bd62dUL, 0xe7c070dfUL, 0xe8a6be7fUL, 0x52a789f7UL, 0xacdef6f2UL, 0x615cc6dcUL, 0x26114431UL, 0x8a41bfeaUL, 0x745e2389UL, 0xb71f9a50UL, 0x170b1f4dUL, 0xb7aeae55UL, 0x61e61079UL, 0xad2c4b30UL, 0xe825e662UL},
};

static short f0(unsigned char a0, long a1, unsigned long a2);
static signed char f1(long a0, short a1, signed char a2);
static unsigned short f2(unsigned long a0, short a1, short a2);
static unsigned long f3(unsigned long a0, long a1, short a2);
static unsigned long f4(unsigned short a0, unsigned short a1, unsigned short a2);
static signed char f5(signed char a0, signed char a1, unsigned long a2);
static signed char f6(unsigned long a0, long a1, long a2);
static signed char f7(short a0, signed char a1, unsigned short a2);
static long f8(unsigned long a0, long a1, signed char a2);
static long f9(short a0, unsigned char a1, signed char a2);

static short f0(unsigned char a0, long a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    t_u32[(((signed char)(a1))) & 3] = (unsigned long)(((unsigned char)(((long)(7) >> ((256) & 31))) * (unsigned char)(0x12345UL)));
    a1 = (long)(((short)(a0) >> ((((unsigned short)(g_s32[0]) + (unsigned short)(127))) & 15)));
    return (short)(32767);
}

static signed char f1(long a0, short a1, signed char a2)
{
    short v0 = (short)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    if (a1 == 0) return g_s16[0];
    g_s16[3] = (short)(((unsigned short)(((unsigned long)(0x7fffffffUL) & (unsigned long)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(255))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)((*p_u16)) % ((unsigned short)(g_s32[2]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(a0) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u32)) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_u32[1]) | (unsigned char)(0xdeadbeefUL))) >> 2) & 255)]) & 3]) >> 2) & 255)]) & 3]) > (short)(a1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_s16[(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_s8[3]) + (unsigned long)(a0))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((((*p_u8)) ? (g_s16[2]) : (t_u8[(a1) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)((*p_u32)) * (unsigned char)(a0))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)((*p_u32)) & (unsigned short)((*p_u16)))) >> 2) & 15) << 8) + (((unsigned short)(t_s32[(((unsigned short)(a0) - (unsigned short)((*p_u32)))) & 3]) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((long)(255))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(127))) >> 2) & 255)]) >> 2) & 255)]) & 3]) & 3]) << ((1) & 15))) >> 2) & 255)]) & 3]))) >> ((((g_s16[1]) ? (g_s8[0]) : (a2))) & 15)));
    return (signed char)(((short)(2) >> ((t_s32[(g_s32[3]) & 3]) & 15)));
}

static unsigned short f2(unsigned long a0, short a1, short a2)
{
    short v0 = (short)128;
    unsigned char i1, i2, i3, i4;
    if (a1 == 0) return 0x7fffffffUL;
    a1 = (short)(((((long)(t_u16[(g_u8[1]) & 3]) >> ((g_u8[2]) & 31))) ? (((unsigned char)(a2) & (unsigned char)(256))) : (((unsigned short)(a2) / ((unsigned short)(v0) | 1)))));
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u16)) >> 2) & 15) << 8) + (((unsigned short)(3) >> 2) & 255)]) {
        g_s32[0] = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(3) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_s32[(((unsigned char)(a0) >= (long)(v0))) & 3]) & (unsigned short)(g_u8[3]))) >> 2) & 255)]);
    }
    return (unsigned short)(((unsigned long)(t_s16[(((short)(t_u8[(((unsigned long)(4660) | (unsigned long)((*p_u16)))) & 3]))) & 3]) & (unsigned long)(3)));
}

static unsigned long f3(unsigned long a0, long a1, short a2)
{
    short v0 = (short)0;
    unsigned char i1, i2, i3, i4;
    a1 = (long)(((unsigned short)((~(unsigned short)(t_s16[(((unsigned char)(0) + (unsigned char)(t_s16[(((short)(0xffffU) >> ((v0) & 15))) & 3]))) & 3]))) / ((unsigned short)(((unsigned char)(v0) * (unsigned char)(t_u16[((0)) & 3]))) | 1)));
    if ((1)) {
        t_u16[(0) & 3] = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((1) && (a2))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_s16[(((unsigned short)(a2) < (unsigned short)(0))) & 3]) >> ((a2) & 15))) >> 2) & 255)]);
    }
    return (unsigned long)((*p_u8));
}

static unsigned long f4(unsigned short a0, unsigned short a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)7;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)(((signed char)(g_u16[1])));
}

static signed char f5(signed char a0, signed char a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    if (a1 == 1) return (*p_u16);
    a0 = (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(a1) + (unsigned short)(a1))) >> 2) & 15) << 8) + (((unsigned short)((*p_u16)) >> 2) & 255)]);
    return (signed char)(((signed char)((*p_u32))));
}

static signed char f6(unsigned long a0, long a1, long a2)
{
    unsigned long v0 = (unsigned long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (a0 == 1) return a0;
    return (signed char)(0xffffU);
}

static signed char f7(short a0, signed char a1, unsigned short a2)
{
    long v0 = (long)4660;
    unsigned short v1 = (unsigned short)5;
    short v2 = (short)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    v2 = (short)(((unsigned char)(f3(1, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(t_s32[(a1) & 3]) < (short)(0x7fffffffUL))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(v1))) >> 2) & 255)], ((unsigned char)((*p_u32)))))));
    g_u8[0] = (unsigned char)(127);
    g_s32[2] = (long)(f3(t_s32[(t_u8[(v2) & 3]) & 3], 100, ((unsigned char)(g_u16[2]))));
    return (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((!(unsigned short)(0xffffU))) >> 2) & 15) << 8) + (((unsigned short)(v0) >> 2) & 255)]);
}

static long f8(unsigned long a0, long a1, signed char a2)
{
    short v0 = (short)3;
    short v1 = (short)5;
    unsigned long v2 = (unsigned long)1;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 5; i1++) {
        if (((unsigned short)(f6(g_u8[0], 100, 200)) % ((unsigned short)(((unsigned short)(v1) >> ((t_s8[(0xdeadbeefUL) & 3]) & 15))) | 1))) {
            g_u8[2] = (unsigned char)(((((unsigned char)(g_u32[1]) - (unsigned char)(g_u8[3]))) || ((*p_u16))));
            t_s8[(((unsigned char)(t_s32[(f5(((long)(t_u32[(((unsigned short)(t_u8[(g_s32[1]) & 3]) & (unsigned short)(128))) & 3])), 0, 1)) & 3]))) & 3] = (signed char)(((unsigned long)(((unsigned char)(t_u16[(0x10000UL) & 3]) | (unsigned char)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0x7fffffffUL) >> 2) & 15) << 8) + (((unsigned short)(a0) >> 2) & 255)]) & 3]))) << ((((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((g_u8[3]) && (t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(t_u8[(((g_u16[3]) || (v1))) & 3]) >= (unsigned long)(t_u32[(g_s32[3]) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)((*p_u8)) | (unsigned long)(0x12345UL))) >> 2) & 255)]) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((t_u16[(((unsigned char)(0x10000UL) & (unsigned char)(g_u8[2]))) & 3]) || (t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(0x12345UL) - (unsigned char)((*p_u32)))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(256) * (unsigned short)(a1))) >> 2) & 255)]) & 3]))) >> 2) & 255)]) & 31)));
        } else {
            a2 = (signed char)(((unsigned char)(((unsigned long)(0x7fffffffUL) ^ (unsigned long)(4660))) - (unsigned char)(((unsigned char)(a2) + (unsigned char)(g_u8[1])))));
            g_s32[1] = (long)(g_u8[1]);
        }
        t_s32[(g_s8[3]) & 3] = (long)((unsigned long)t_s32[(g_s8[3]) & 3] | (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s8[(((unsigned short)(g_s32[1]) ^ (unsigned short)(t_s32[(((unsigned short)(t_s8[(((long)(t_s32[(g_s16[0]) & 3]) <= (unsigned char)(256))) & 3]) & (unsigned short)(t_s8[(((unsigned char)(256) | (unsigned char)(a1))) & 3]))) & 3]))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(g_u32[0]) >= (unsigned char)(0xffffU))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_u8[(((short)(g_u32[2]))) & 3]) + (unsigned char)(1))) >> 2) & 255)]));
    }
    if (((unsigned char)(f0(((unsigned long)(1) & (unsigned long)(256)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(v2))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(v0) >> ((v2) & 15))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(5) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_s8[(((short)(a2))) & 3]) % ((unsigned char)(v1) | 1))) >> 2) & 255)], 7)) % ((unsigned char)(((unsigned short)(0x8000U) | (unsigned short)(7))) | 1))) {
        (void)f0(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s16[(((unsigned long)(t_s16[((~(unsigned long)(5))) & 3]) | (unsigned long)(0))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_u16[3]) + (unsigned char)(0x80000000UL))) >> 2) & 255)], ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_s32[1]) * (unsigned char)(0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(a1))) >> 2) & 255)], ((unsigned short)(a0)));
        v1 = (short)(((unsigned char)(f1(0, ((short)(t_s32[(((unsigned short)(255) >= (unsigned short)(0x80000000UL))) & 3]) >> ((1) & 15)), 3)) == (short)(f0(7, 1, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(g_u16[3]) >> ((0x8000U) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_u16[2]) >= (unsigned char)(0x12345UL))) >> 2) & 255)]))));
        (*p_u8) &= (unsigned char)(f0(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)((*p_u16)) << ((v0) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(1) * (unsigned short)(g_s16[2]))) >> 2) & 255)], ((unsigned long)(g_s32[0]) >> (((*p_u8)) & 31)), (*p_u8)));
    } else {
        (*p_u8) = (unsigned char)(f4(((unsigned char)(t_u8[(f3(2, v1, t_s32[(((signed char)((*p_u32)) < (long)(a1))) & 3])) & 3]) / ((unsigned char)((*p_u16)) | 1)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(32767) * (unsigned char)(t_s16[(a1) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(t_s32[(((long)(t_u16[(0xdeadbeefUL) & 3]) > (unsigned long)(g_s32[2]))) & 3]) >> 2) & 255)], ((unsigned char)(g_s32[3]) | (unsigned char)(3))));
        a2 = (signed char)((unsigned char)a2 & (unsigned char)(f1(((unsigned long)(t_u8[(((unsigned char)((*p_u8)) ^ (unsigned char)(g_s16[1]))) & 3]) ^ (unsigned long)(g_s32[1])), ((0xffffffffUL) ? (g_u8[2]) : (t_u32[(a1) & 3])), 0)));
    }
    t_u32[(f5(g_u16[0], v0, g_s32[0])) & 3] += (unsigned long)(f4(0, 2, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v2) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(5) ^ (unsigned long)(v0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_u16[0]))) >> 2) & 255)]) >> 2) & 255)]));
    g_u8[3] = (unsigned char)(((unsigned char)(((t_u16[(((signed char)(a1))) & 3]) && (256))) * (unsigned char)((-(unsigned char)(0x8000U)))));
    if (f6(3, 100, 3)) {
        (*p_u16) = (unsigned short)(t_s16[(((unsigned short)(7) + (unsigned short)(t_s32[(((unsigned long)(g_s32[0]) >> ((0x7fffffffUL) & 31))) & 3]))) & 3]);
        if (((unsigned char)(((unsigned char)(0x80000000UL) ^ (unsigned char)((*p_u8)))) * (unsigned char)(((unsigned char)(g_s16[3]))))) {
            v1 = (short)(((unsigned short)(t_s32[(((unsigned char)(t_u8[(5) & 3]))) & 3]) | (unsigned short)(t_s8[(((unsigned short)(g_s32[3]) - (unsigned short)(0xffffffffUL))) & 3])));
        } else {
            g_u16[1] = (unsigned short)(((unsigned short)(f1(g_u16[1], 2, 3)) | (unsigned short)(f3(((long)(v0) < (unsigned short)(5)), 100, 300))));
        }
        for (i2 = 0; i2 < 3; i2++) {
            t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_u32[1]))) >> 2) & 15) << 8) + (((unsigned short)((~(unsigned short)(0xffffffffUL))) >> 2) & 255)]) & 3] = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(4660) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_u16[1]) / ((unsigned char)(t_s32[(((unsigned short)((*p_u8)))) & 3]) | 1))) >> 2) & 255)]);
            g_u16[2] = (unsigned short)(((long)(f6(((signed char)(a2)), ((signed char)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(3) + (unsigned short)(g_u8[2]))) >> 2) & 15) << 8) + (((unsigned short)(256) >> 2) & 255)]) & 3])), ((t_u16[(((unsigned short)(v0) * (unsigned short)(g_u8[1]))) & 3]) ? (t_u16[(0xffffffffUL) & 3]) : (a0))))));
        }
    } else {
        if (((unsigned short)((*p_u32)) / ((unsigned short)(((unsigned short)(t_u32[(((unsigned long)(255) + (unsigned long)(a0))) & 3]) % ((unsigned short)(2) | 1))) | 1))) {
            g_u16[1] = (unsigned short)(((((unsigned long)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(a0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v2) << ((t_u16[(a1) & 3]) & 7))) >> 2) & 255)]) & 3]) | (unsigned long)(a1))) || (((unsigned long)(v1) ^ (unsigned long)(0x10000UL)))));
            v1 = (short)(((signed char)(g_u32[2]) >> ((((unsigned char)(0xdeadbeefUL) ^ (unsigned char)(t_u8[(f5(((unsigned char)(0x80000000UL) << ((g_u32[3]) & 7)), ((signed char)(g_s32[0]) < (long)(g_u32[2])), ((unsigned char)(3) & (unsigned char)(t_u8[(((unsigned char)(g_u32[3]) * (unsigned char)(g_s16[3]))) & 3])))) & 3]))) & 7)));
            g_s32[3] = (long)(f0(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(v2) >> (((*p_u16)) & 15))) >> 2) & 15) << 8) + (((unsigned short)(0x80000000UL) >> 2) & 255)], 32768, ((long)(128))));
        } else {
            g_u8[0] = (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(g_s8[3]) >> ((a2) & 15))) >> 2) & 15) << 8) + (((unsigned short)((-(unsigned char)(v0))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((g_u8[1]) && (0x7fffffffUL))) >> 2) & 255)]);
        }
        g_u8[3] = (unsigned char)(((unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u32[3]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_u32[3]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(v2) & (unsigned short)(t_s16[(0xffffffffUL) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_s16[3]) / ((unsigned short)(v0) | 1))) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(3))) >> 2) & 255)]) >> 2) & 255)]) ^ (unsigned char)(f0(g_u32[2], 7, ((unsigned short)(0xffffffffUL) * (unsigned short)((*p_u8)))))));
    }
    return (long)(((unsigned short)(f2(300, 3, a0)) >> ((f2(2, 0, t_s16[(((unsigned char)(a1) >> ((g_s8[2]) & 7))) & 3])) & 15)));
}

static long f9(short a0, unsigned char a1, signed char a2)
{
    unsigned char v0 = (unsigned char)0;
    signed char v1 = (signed char)0x80000000UL;
    short v2 = (short)255;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = (unsigned long)(a0);
    return (long)(128);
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
        fz_res[j * 10 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (long)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((long)fz_in[j][3], (short)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (short)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (long)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned short)fz_in[j][12], (unsigned short)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (signed char)fz_in[j][16], (unsigned long)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((unsigned long)fz_in[j][18], (long)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((short)fz_in[j][21], (signed char)fz_in[j][22], (unsigned short)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned long)fz_in[j][24], (long)fz_in[j][25], (signed char)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((short)fz_in[j][27], (unsigned char)fz_in[j][28], (signed char)fz_in[j][29]);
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
