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
    {0x3ccdUL, 0xffff6444UL, 0xa442UL, 0x15d7eUL, 0xd2ddUL, 0x43b5UL, 0x158efUL, 0x800001daUL, 0x4d8UL, 0x6c6dUL, 0x1157cUL, 0xc730UL, 0x80000b8dUL, 0xfa45UL, 0xffff691eUL, 0xf639UL, 0xebe8UL, 0xdead6e59UL, 0xcd5eUL, 0xea96UL, 0x1318UL, 0x5ed9UL, 0x7fff5b0dUL, 0x41a0UL},
    {0x7fffeee3UL, 0x8ee6UL, 0xffff716bUL, 0x31abUL, 0xe441UL, 0x7fff5d20UL, 0x1a2a0UL, 0x3ac0UL, 0xbb83UL, 0x1c6a1UL, 0xdead4e92UL, 0x2920UL, 0x399UL, 0x83bfUL, 0xbb5bUL, 0xdead6911UL, 0x80003547UL, 0x1caf8UL, 0x7fff0f70UL, 0xa5bcUL, 0x11176UL, 0x7fffb057UL, 0xcd03UL, 0xffffdb80UL},
    {0x8000093fUL, 0xdeadcea9UL, 0xdeada852UL, 0x800014e1UL, 0xe838UL, 0x8732UL, 0xc66eUL, 0x1cc2cUL, 0x7fff7897UL, 0xb7b3UL, 0x340bUL, 0x7b6fUL, 0xceacUL, 0x7f01UL, 0xee2aUL, 0x7c39UL, 0x3c27UL, 0x7fff56c9UL, 0xaf38UL, 0x99baUL, 0x43f7UL, 0x7fff42ecUL, 0x836eUL, 0x9b6aUL},
    {0xe46UL, 0x5a3cUL, 0x478cUL, 0x6789UL, 0x98b1UL, 0x362dUL, 0x6644UL, 0xcfb4UL, 0x1e62fUL, 0xed4aUL, 0x1110dUL, 0x1a7dfUL, 0xbbe3UL, 0xfb2dUL, 0x8000d575UL, 0x19155UL, 0xafdbUL, 0x6f0UL, 0x17783UL, 0x7fff9977UL, 0xdeadce22UL, 0x7fffcfb4UL, 0x161eUL, 0x164f3UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xc4e5ed12UL, 0x647d14e9UL, 0x26d3ca0fUL, 0xbae03064UL, 0x13c8c24eUL, 0xba86a0a5UL, 0xa859434eUL, 0x2b9c5ef5UL, 0x95117cd0UL, 0x10684e2fUL, 0x5c0ba4ecUL, 0xcd81a64fUL, 0xece88d3cUL, 0x53d89008UL, 0xbc04928UL, 0x95e6af28UL, 0xa2f02886UL, 0xccd07097UL, 0xb7a54732UL, 0x2d41ba98UL, 0xfe18e43eUL, 0x10c0f6c1UL, 0x2822f319UL, 0xd4aa1b3eUL, 0xe0d4ca1bUL, 0xf5d3e298UL, 0xe317fcd6UL, 0xf28c0411UL, 0x9152d89UL, 0xbc31af47UL, 0x8d7e92b4UL, 0xc48f5257UL, 0xdfea3eceUL, 0x21f56ad9UL, 0xe9f589a1UL, 0xd5fc1b63UL, 0x72b9b375UL, 0x4d2ace97UL, 0xdaa5a2aeUL, 0x57aa36c4UL, 0xb4aa060UL, 0x39dfcda9UL, 0x1d78289bUL, 0x681c27a9UL, 0xe07fe08cUL, 0x815454f4UL, 0x39795a44UL, 0x421f22f7UL},
    {0xa9486df8UL, 0x40c3ccaaUL, 0xbd2d0d4bUL, 0xb2760d1eUL, 0x624ab718UL, 0x448ba7d8UL, 0x321f0a2cUL, 0xb4bc2ce0UL, 0x77522002UL, 0xbbfdb7daUL, 0x4afed355UL, 0xd01f54bbUL, 0xb421d9c6UL, 0x930fa31UL, 0xd8d47d35UL, 0xf45fa062UL, 0xf1eb4cd4UL, 0x26324ff1UL, 0x6276279UL, 0x8efcf394UL, 0x889f0ff5UL, 0xe8add213UL, 0xd2fad59aUL, 0x6a49f5bcUL, 0x6564c087UL, 0x5c3b9880UL, 0x56636f18UL, 0xc63b6dedUL, 0xcc34366UL, 0x5f723e5bUL, 0xc5e485bcUL, 0xec306e79UL, 0x5cd28ce0UL, 0xd5e2765fUL, 0x2ef7dc12UL, 0x16e711d8UL, 0xa6c79629UL, 0x15646610UL, 0xed86ade6UL, 0x3996fd9bUL, 0xccf77df2UL, 0xd9a2bfedUL, 0x5516d3bfUL, 0xfc9bbc8fUL, 0x7b452c38UL, 0x76f27877UL, 0xb959fa67UL, 0x63b7fa35UL},
    {0xc6ed1f61UL, 0x8bcf5c33UL, 0x9c60b14fUL, 0x4907df21UL, 0x190b1955UL, 0x1d6f5c54UL, 0x3de7c57bUL, 0x33f27c62UL, 0x6a2924b8UL, 0xf95f9758UL, 0x8ee96b35UL, 0xb9649e17UL, 0xcb551f54UL, 0x5b9f2e20UL, 0xe1579e98UL, 0xee13248aUL, 0x48e91433UL, 0x11145673UL, 0xd9501e69UL, 0xe346c950UL, 0xdd49a925UL, 0x2df4711UL, 0x7799f6c1UL, 0xf0b5a5d3UL, 0x66616bf2UL, 0xca820a6bUL, 0x8fc7bae8UL, 0x85fed3c9UL, 0x3a067ffUL, 0x83fecf09UL, 0xd77cf384UL, 0x33c64a52UL, 0x23477463UL, 0xba640f5fUL, 0x72081c3dUL, 0xd50ece0UL, 0x8514f67aUL, 0x652ddd21UL, 0x3a743cedUL, 0x38f82afeUL, 0xdaad2d56UL, 0xbe55729bUL, 0x9a989415UL, 0xf9c7a085UL, 0x597dc6f3UL, 0x73b82d6cUL, 0x9480a81aUL, 0xf2f723f5UL},
    {0x304abf48UL, 0xa7c58b25UL, 0xdc023e0fUL, 0x3440aa70UL, 0xb3e7af45UL, 0x8d2a0cb3UL, 0xcf685cc2UL, 0x1e9d0d2cUL, 0xca4bd1a8UL, 0xbace8438UL, 0xb1d781a7UL, 0xbc04cedaUL, 0x3c140bdbUL, 0xe81ff573UL, 0xa59416c0UL, 0x1db2180cUL, 0x66e75f7dUL, 0x53d5a402UL, 0x6174e5e0UL, 0x54af049fUL, 0x721213cbUL, 0xc507263dUL, 0x6f9102bfUL, 0x5013f652UL, 0xd74ebaf3UL, 0x7a4a5b7eUL, 0x15a85648UL, 0xc2a30e92UL, 0xd77cb468UL, 0xfad15357UL, 0x240a7c11UL, 0xc98fbe5fUL, 0x191b6962UL, 0x49043a53UL, 0x3225e25bUL, 0x5cd33ce9UL, 0xb221190fUL, 0x70768a91UL, 0x484c9620UL, 0xe9ad6b3bUL, 0x1bdba0deUL, 0xa455c82fUL, 0x2270a571UL, 0xde6e7b12UL, 0x9233b9d9UL, 0x45864477UL, 0x32053d0dUL, 0xb6dd16d3UL},
};

static signed char f0(unsigned char a0, signed char a1, unsigned char a2);
static unsigned char f1(unsigned short a0, long a1, signed char a2);
static unsigned long f2(signed char a0, unsigned char a1, long a2);
static signed char f3(unsigned char a0, short a1, signed char a2);
static signed char f4(short a0, unsigned char a1, long a2);
static signed char f5(unsigned short a0, unsigned short a1, long a2);
static short f6(unsigned short a0, unsigned long a1, unsigned long a2);
static unsigned long f7(short a0, unsigned char a1, unsigned long a2);

static signed char f0(unsigned char a0, signed char a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)3;
    signed char v1 = (signed char)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    g_u32[0] |= (unsigned long)(((unsigned short)(v1) >> ((((unsigned short)(256) & (unsigned short)(g_u16[1]))) & 15)));
    (*p_u8) = (unsigned char)(t_u8[(((unsigned long)(a0) << ((g_u32[3]) & 31))) & 3]);
    g_s16[2] = (short)(((unsigned char)(((((unsigned char)(a1) & (unsigned char)(g_s32[0]))) ? (((a2) && (t_u16[((~(unsigned char)(v0))) & 3]))) : ((((*p_u32)) || (t_s32[(((unsigned short)(t_u16[(((signed char)(0x8000U) >> ((a2) & 7))) & 3]) / ((unsigned short)(v1) | 1))) & 3]))))) | (unsigned char)(((signed char)(((unsigned long)(t_u8[(((unsigned long)(g_s16[1]) << ((v1) & 31))) & 3]) >> ((g_s8[0]) & 31))) >> (((*p_u8)) & 7)))));
    return (signed char)(((unsigned long)(((unsigned short)(((g_u32[1]) && (0x80000000UL))) - (unsigned short)(0x7fffffffUL))) & (unsigned long)(0xffffffffUL)));
}

static unsigned char f1(unsigned short a0, long a1, signed char a2)
{
    long v0 = (long)4660;
    long v1 = (long)255;
    long v2 = (long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    g_s16[3] = (short)(v0);
    v0 = (long)(v1);
    t_s8[(0x8000U) & 3] = (signed char)(((long)(((unsigned char)(((signed char)(t_u16[(((unsigned short)((*p_u8)) * (unsigned short)(g_u16[1]))) & 3]) >= (long)(5))) >> ((((unsigned short)(2) - (unsigned short)(g_s32[1]))) & 7)))));
    if (t_u16[(((unsigned short)((*p_u16)) ^ (unsigned short)(0))) & 3]) {
        g_u8[1] -= (unsigned char)(((unsigned char)(((unsigned short)(t_u16[(((unsigned long)(0x10000UL) & (unsigned long)(g_u16[0]))) & 3]) | (unsigned short)(a0))) - (unsigned char)(((unsigned short)(4660) + (unsigned short)(0xdeadbeefUL)))));
        p_u8 = &t_u8[(((unsigned short)(a0) / ((unsigned short)(127) | 1))) & 3];
    } else {
        a2 = (signed char)(((unsigned short)(a1) & (unsigned short)(((unsigned char)(g_s8[0]) & (unsigned char)(((unsigned short)(t_s32[(((short)(0x8000U))) & 3]) & (unsigned short)((*p_u16))))))));
        (void)f0(a1, ((short)(g_u8[0]) < (signed char)(0x80000000UL)), ((signed char)(3) < (unsigned long)(t_s32[(((unsigned char)(v2) / ((unsigned char)((*p_u32)) | 1))) & 3])));
    }
    for (i1 = 0; i1 < 4; i1++) {
        g_s32[3] = (long)(((unsigned short)((*p_u32)) ^ (unsigned short)(g_s16[2])));
    }
    return (unsigned char)(((g_u8[3]) ? (((f0((*p_u32), v0, (*p_u16))) ? (((short)((*p_u16)) < (unsigned short)(g_s8[0]))) : (((unsigned char)(0xffffU) | (unsigned char)(0x7fffffffUL))))) : (0x80000000UL)));
}

static unsigned long f2(signed char a0, unsigned char a1, long a2)
{
    signed char v0 = (signed char)7;
    short v1 = (short)0x7fffffffUL;
    unsigned short v2 = (unsigned short)0x10000UL;
    unsigned short v3 = (unsigned short)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    (void)f1(((unsigned short)(255) * (unsigned short)(v2)), ((unsigned char)(a1) - (unsigned char)(0x80000000UL)), ((signed char)(a2)));
    if ((!(unsigned long)(((unsigned char)(t_u16[(((unsigned char)(v1) <= (short)(0x8000U))) & 3]) * (unsigned char)(v3))))) {
        if (0) {
            g_s32[1] = (long)(((long)((*p_u32)) >> ((((long)(v1))) & 31)));
            t_s8[(((unsigned long)(g_s32[3]) - (unsigned long)(128))) & 3] = (signed char)(((unsigned long)(((unsigned long)((!(unsigned short)(v3))))) << ((((short)(((unsigned char)(t_s32[(((unsigned short)(t_s16[(0xffffffffUL) & 3]))) & 3]) << ((g_s8[2]) & 7))) >> ((((long)(0xdeadbeefUL) >> ((g_s8[3]) & 31))) & 15))) & 31)));
        } else {
            a1 = (unsigned char)(((signed char)(((unsigned short)(((signed char)(g_u16[0]))) ^ (unsigned short)(t_u8[(((2) || ((*p_u8)))) & 3]))) <= (long)(f1(a2, ((unsigned long)(g_u8[2])), ((unsigned char)(4660) | (unsigned char)(v3))))));
            a1 = (unsigned char)(((((unsigned long)(((signed char)(a2) >> (((*p_u16)) & 7))))) || (((f0(a0, 255, v0)) ? (f0(t_s8[(((t_u8[(((unsigned char)(v1) ^ (unsigned char)(a1))) & 3]) ? (v3) : (127))) & 3], 1, g_u16[0])) : (((unsigned long)(a1) >> ((g_s32[2]) & 31)))))));
        }
    } else {
        v0 = (signed char)(((short)(f1(((unsigned short)(t_u16[(((unsigned short)(t_u32[(f1(a1, g_u8[1], 0xffffffffUL)) & 3]) % ((unsigned short)(0x12345UL) | 1))) & 3]) / ((unsigned short)(g_u32[2]) | 1)), g_u32[2], ((g_u32[2]) ? (v0) : (v3))))));
    }
    return (unsigned long)(((signed char)(t_s16[(t_u16[(((unsigned short)(a0) + (unsigned short)(v3))) & 3]) & 3])));
}

static signed char f3(unsigned char a0, short a1, signed char a2)
{
    unsigned char v0 = (unsigned char)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        for (i2 = 0; i2 < 3; i2++) {
            g_u8[1] = (unsigned char)(((long)(f0(((unsigned char)(0x7fffffffUL) % ((unsigned char)(t_s16[(g_s8[3]) & 3]) | 1)), 255, ((unsigned char)(0xffffU) * (unsigned char)(a0)))) != (signed char)(a0)));
            g_s8[0] = (signed char)(g_u16[2]);
            g_u32[0] = (unsigned long)(((unsigned char)(((unsigned long)(((unsigned short)(g_u16[1]) | (unsigned short)(4660))) ^ (unsigned long)(((unsigned long)((*p_u8)) & (unsigned long)(g_s16[0]))))) - (unsigned char)(((unsigned short)(((unsigned char)((*p_u8)) ^ (unsigned char)(g_s8[2]))) * (unsigned short)(v0)))));
        }
    }
    if (((unsigned short)(((unsigned char)(g_s16[1]) - (unsigned char)(128))) <= (unsigned long)(f1(t_u16[(((unsigned long)(a0) & (unsigned long)(a2))) & 3], g_s16[1], t_s16[(((unsigned char)(g_s16[3]))) & 3])))) {
        (*p_u8) = (unsigned char)(((unsigned char)(((signed char)(((unsigned char)(a1))))) ^ (unsigned char)(g_s32[2])));
        t_s32[(0xdeadbeefUL) & 3] = (long)(t_s32[(t_u16[(((unsigned char)(4660) - (unsigned char)(t_u32[((*p_u8)) & 3]))) & 3]) & 3]);
    } else {
        (*p_u32) = (unsigned long)(((unsigned char)(((((short)(a2) >= (signed char)(0xffffffffUL))) ? (((unsigned char)(g_u8[1]) | (unsigned char)(g_u32[1]))) : (((unsigned long)(v0) - (unsigned long)(g_u16[3]))))) == (unsigned long)(v0)));
        if (((g_s16[2]) ? (((unsigned short)(t_s16[(((unsigned char)(a0) / ((unsigned char)(a1) | 1))) & 3]) % ((unsigned short)(a1) | 1))) : (((unsigned long)(v0) > (long)(4660))))) {
            a1 = (short)(((unsigned short)(((unsigned char)(((unsigned char)(0x12345UL) << ((t_s32[(((unsigned char)(g_s8[0]) % ((unsigned char)(7) | 1))) & 3]) & 7))) / ((unsigned char)(((unsigned char)(g_u16[1]) + (unsigned char)(2))) | 1))) % ((unsigned short)(((unsigned long)(((signed char)(a1) >= (long)(a2))) ^ (unsigned long)(((unsigned short)(a1) | (unsigned short)(127))))) | 1)));
        } else {
            (*p_u32) = (unsigned long)(((unsigned char)(a2) * (unsigned char)(g_s32[0])));
            g_s32[0] = (long)(((signed char)(((short)(((unsigned char)(0xffffU) != (long)(t_s8[(((short)(v0) == (short)(t_s32[(((unsigned char)(g_u32[0]) << ((3) & 7))) & 3]))) & 3]))))) >> ((32767) & 7)));
        }
    }
    for (i1 = 0; i1 < 2; i1++) {
        for (i2 = 0; i2 < 4; i2++) {
            g_s32[3] = (long)(((unsigned char)(((long)(((0x12345UL) ? ((*p_u16)) : (t_s16[(((unsigned short)(g_s16[0]) >> ((a1) & 15))) & 3]))))) & (unsigned char)(g_s32[3])));
        }
        p_u32 = &t_u32[(((signed char)(0x80000000UL) >> (((*p_u8)) & 7))) & 3];
        g_s32[1] = (long)((unsigned long)g_s32[1] | (unsigned long)((~(unsigned short)(((unsigned char)((*p_u16)) << ((a0) & 7))))));
    }
    if (((unsigned char)(((unsigned short)(t_u16[(((unsigned long)(v0) ^ (unsigned long)((*p_u8)))) & 3]) - (unsigned short)(v0))) ^ (unsigned char)(((unsigned short)(a1) + (unsigned short)(0x12345UL))))) {
        v0 += (unsigned char)(((unsigned char)(((g_s16[1]) ? (t_u8[(((unsigned char)(a2) + (unsigned char)(a1))) & 3]) : (g_u32[1]))) % ((unsigned char)(((unsigned short)(a1) == (unsigned short)(g_s8[0]))) | 1)));
        p_u16 = &t_u16[(127) & 3];
        p_u8 = &t_u8[(((unsigned long)(t_s16[(((unsigned char)(v0) % ((unsigned char)(t_s16[((-(unsigned long)(0x10000UL))) & 3]) | 1))) & 3]) ^ (unsigned long)(t_u8[(t_u16[(((unsigned short)(t_s16[(((a0) ? (32767) : (a2))) & 3]) | (unsigned short)(32767))) & 3]) & 3]))) & 3];
    } else {
        a1 = (short)((unsigned short)a1 | (unsigned short)(((unsigned char)(((unsigned short)((*p_u32)) & (unsigned short)(a1))) >> ((((unsigned long)(128) >> ((a1) & 31))) & 7))));
        g_u8[1] = (unsigned char)(((unsigned short)(((unsigned short)(((g_s8[0]) || (v0))) * (unsigned short)(((g_u32[0]) || (g_u32[3]))))) / ((unsigned short)(((signed char)(((unsigned short)(g_u32[3]) - (unsigned short)(v0))))) | 1)));
    }
    for (i1 = 0; i1 < 4; i1++) {
        if (((unsigned long)(g_s32[0]) >> ((((unsigned char)(a0) / ((unsigned char)(g_u8[1]) | 1))) & 31))) {
            a0 = (unsigned char)(g_u16[1]);
            v0 = (unsigned char)(((unsigned char)(((signed char)(((short)((*p_u8)))) <= (long)(((short)(0xffffU) >= (unsigned short)(g_s16[0]))))) & (unsigned char)(((unsigned long)(((unsigned char)(t_s32[(((2) ? (g_s8[0]) : (v0))) & 3]) << ((a1) & 7))) << ((((unsigned char)(t_s8[(((unsigned char)(t_u16[(((t_u16[(((unsigned short)(a2) <= (signed char)(g_s16[2]))) & 3]) ? ((*p_u8)) : (4660))) & 3]) ^ (unsigned char)(7))) & 3]) < (unsigned long)(0))) & 31)))));
            a2 = (signed char)(((short)(5)));
        } else {
            t_u8[(((short)(t_u8[(((unsigned short)(256) == (long)(0x8000U))) & 3]) >> ((3) & 15))) & 3] = (unsigned char)(((unsigned char)(((unsigned short)(((long)(3) <= (unsigned char)(5))) ^ (unsigned short)(((unsigned short)(g_u32[0]) > (unsigned short)(128))))) / ((unsigned char)(((unsigned char)(((signed char)(a0) >> ((t_u32[(((unsigned char)(g_s32[2]))) & 3]) & 7))) << ((((unsigned long)(g_s8[1]) >> ((t_u16[(((unsigned char)(t_s32[(((unsigned char)(v0) >> (((*p_u8)) & 7))) & 3]) + (unsigned char)(t_u8[(((unsigned char)(g_s8[1]) - (unsigned char)(3))) & 3]))) & 3]) & 31))) & 7))) | 1)));
            a0 = (unsigned char)(((unsigned char)(((unsigned short)(a0) > (signed char)(((unsigned char)(3) + (unsigned char)(g_u8[2]))))) % ((unsigned char)(((unsigned short)(f0(g_u8[3], t_u32[(((short)(t_s32[(((unsigned long)(t_u32[(t_u16[(((unsigned long)(0x12345UL))) & 3]) & 3]) - (unsigned long)(5))) & 3]))) & 3], a2)) >> (((*p_u16)) & 15))) | 1)));
        }
        a2 = (signed char)(v0);
        (*p_u8) = (unsigned char)(((unsigned long)(((signed char)(((unsigned char)(a0) ^ (unsigned char)((*p_u8)))) < (unsigned char)(g_s32[2]))) << ((((signed char)(((unsigned short)(v0) >> ((a1) & 15))) > (short)(((unsigned short)(t_u8[(((unsigned char)((*p_u8)) & (unsigned char)(v0))) & 3]))))) & 31)));
    }
    return (signed char)(((unsigned char)(((unsigned short)(((t_u16[(((signed char)(t_s16[(((unsigned short)(g_u16[1]) ^ (unsigned short)(1))) & 3]))) & 3]) ? (0x10000UL) : (3))) ^ (unsigned short)(((unsigned char)(g_u16[0]) * (unsigned char)(g_s8[1]))))) & (unsigned char)(((((a2) && ((*p_u16)))) ? (((unsigned char)(t_u8[(f1(v0, v0, t_s32[(g_s8[0]) & 3])) & 3]) > (long)(t_s8[(2) & 3]))) : (t_u8[(f1(a2, 256, 5)) & 3])))));
}

static signed char f4(short a0, unsigned char a1, long a2)
{
    unsigned short v0 = (unsigned short)0x80000000UL;
    unsigned char v1 = (unsigned char)127;
    unsigned char v2 = (unsigned char)256;
    unsigned char i1, i2, i3, i4;
    t_u16[(((unsigned short)((*p_u32)) >> ((t_s32[(f2(2, 0, t_u8[(((unsigned char)(1) / ((unsigned char)(t_s16[(f3(0, 128, t_s16[(((long)(t_u32[(((0xffffU) ? (t_u8[((*p_u16)) & 3]) : (g_u8[2]))) & 3]) <= (unsigned char)(g_u16[2]))) & 3])) & 3]) | 1))) & 3])) & 3]) & 15))) & 3] = (unsigned short)(((unsigned short)(0) / ((unsigned short)(((long)(f0(128, 0xdeadbeefUL, a0)) >> (((*p_u16)) & 31))) | 1)));
    v1 = (unsigned char)(((unsigned char)(((unsigned char)((-(unsigned long)(t_u8[(((unsigned char)(v2) * (unsigned char)(v1))) & 3]))) >> ((((unsigned short)(a1) * (unsigned short)(a0))) & 7))) & (unsigned char)(f2(((signed char)(a0) >> (((*p_u8)) & 7)), ((unsigned short)(0) >> ((t_s8[(((unsigned short)(t_u16[((((*p_u32)) || (t_s16[(t_u16[(a1) & 3]) & 3]))) & 3]) + (unsigned short)(2))) & 3]) & 15)), ((unsigned short)(g_s8[2]) * (unsigned short)(4660))))));
    for (i1 = 0; i1 < 1; i1++) {
        g_s16[3] = (short)((unsigned short)g_s16[3] ^ (unsigned short)(4660));
        t_u8[(((unsigned char)(1) * (unsigned char)(g_s16[0]))) & 3] = (unsigned char)(((unsigned long)(f2((!(unsigned short)(t_s32[(g_s32[3]) & 3])), a2, ((unsigned short)(g_s32[0]) + (unsigned short)(t_u8[(((signed char)(0x12345UL) >> ((0x80000000UL) & 7))) & 3])))) ^ (unsigned long)(((unsigned char)(f2(v2, v0, 0x12345UL)) / ((unsigned char)(f2(g_s32[0], t_s8[(((unsigned char)(v0) % ((unsigned char)((*p_u32)) | 1))) & 3], t_u8[(7) & 3])) | 1)))));
        g_u8[3] &= (unsigned char)(((unsigned short)(((unsigned long)((*p_u32)) + (unsigned long)(t_u8[(((g_s8[3]) ? (t_u32[(f3(t_s16[(a0) & 3], v2, t_s8[(((unsigned short)(a0) > (unsigned char)(a0))) & 3])) & 3]) : (t_s16[(((unsigned char)(v2) / ((unsigned char)(g_s8[1]) | 1))) & 3]))) & 3]))) > (long)(((signed char)(3) >> ((a2) & 7)))));
    }
    (*p_u16) = (unsigned short)(((unsigned long)(((signed char)(f2(4660, 0x12345UL, a1)))) >> ((v0) & 31)));
    if (((short)(((signed char)(t_s32[((*p_u8)) & 3]) != (unsigned long)((*p_u8)))) == (unsigned char)(((short)(v2) >> ((a2) & 15))))) {
        g_u32[0] -= (unsigned long)((!(unsigned char)(((unsigned short)(1) ^ (unsigned short)((*p_u8))))));
        a0 = (short)(((unsigned short)(((unsigned short)(((unsigned char)(g_u32[0]) + (unsigned char)(g_s8[1]))) * (unsigned short)(t_u32[(((unsigned char)(a1) / ((unsigned char)(t_s16[(a2) & 3]) | 1))) & 3]))) & (unsigned short)(((short)((!(unsigned char)(0))) >> ((((unsigned short)(2) >> ((g_u32[3]) & 15))) & 15)))));
    } else {
        if (((unsigned char)(f1(t_s32[(((unsigned char)(g_u8[1]) * (unsigned char)(0xffffffffUL))) & 3], 255, 0x7fffffffUL)) + (unsigned char)(((unsigned char)(0) * (unsigned char)(a2))))) {
            v1 = (unsigned char)(((long)(((unsigned short)(((unsigned long)(t_u32[(((signed char)(v2) > (unsigned short)(g_s32[1]))) & 3]))) * (unsigned short)(((unsigned char)(t_u8[(g_s32[3]) & 3]) ^ (unsigned char)(t_s32[(((g_u16[0]) ? (g_s8[1]) : (t_u8[(((unsigned long)(g_s32[1]) | (unsigned long)(3))) & 3]))) & 3])))))));
            (*p_u16) = (unsigned short)(t_u16[(((unsigned short)(a2) << ((g_u32[0]) & 15))) & 3]);
        } else {
            t_s16[(((unsigned short)(127) >> ((t_s8[(f1(t_u32[(((unsigned short)((*p_u32)) * (unsigned short)(g_u16[0]))) & 3], 0xffffffffUL, 2)) & 3]) & 15))) & 3] = (short)(((unsigned long)(((unsigned short)(((unsigned long)(t_s16[((*p_u8)) & 3]) + (unsigned long)(7))) & (unsigned short)(((unsigned char)(a1))))) - (unsigned long)(((signed char)(a2)))));
        }
        p_u8 = &t_u8[(((unsigned short)(v2) - (unsigned short)(255))) & 3];
    }
    g_s16[2] = (short)(((((long)(((unsigned long)(0xdeadbeefUL) - (unsigned long)(a0))) >> ((((unsigned short)((*p_u8)) | (unsigned short)(t_u32[(g_s32[3]) & 3]))) & 31))) || (t_s8[(((signed char)(0) > (unsigned char)(1))) & 3])));
    return (signed char)(((signed char)(g_s32[0])));
}

static signed char f5(unsigned short a0, unsigned short a1, long a2)
{
    signed char v0 = (signed char)127;
    unsigned char v1 = (unsigned char)32767;
    unsigned short v2 = (unsigned short)0x8000U;
    short v3 = (short)32767;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[(((unsigned short)(0x10000UL) != (long)(t_s16[(1) & 3]))) & 3];
    a0 += (unsigned short)(g_s16[0]);
    for (i1 = 0; i1 < 4; i1++) {
        if (((unsigned char)(((unsigned short)(g_u16[3]) >> ((g_s32[2]) & 15))) / ((unsigned char)(((unsigned char)(t_s16[(((unsigned short)(v3))) & 3]) - (unsigned char)(g_u32[1]))) | 1))) {
            g_s32[2] = (long)(((unsigned char)(((unsigned short)(((unsigned short)(0) & (unsigned short)(128))) ^ (unsigned short)(((unsigned short)(2) * (unsigned short)(v0))))) & (unsigned char)(v0)));
            g_s8[0] = (signed char)(((unsigned char)(((unsigned char)(((long)(0x80000000UL) > (signed char)(a2))) * (unsigned char)(((unsigned short)(255) & (unsigned short)(t_u16[(((unsigned char)(t_u16[(f2(127, g_u16[2], 0x7fffffffUL)) & 3]) / ((unsigned char)(v0) | 1))) & 3]))))) >> ((((signed char)(256))) & 7)));
            a1 = (unsigned short)(3);
        } else {
            v1 = (unsigned char)((~(unsigned long)(((unsigned short)(g_s8[3]) | (unsigned short)(0x7fffffffUL)))));
        }
        v0 = (signed char)(((unsigned long)(((unsigned long)(((signed char)(t_u32[(a1) & 3]) >= (unsigned long)(t_s16[(f4(g_s8[1], (*p_u8), (*p_u32))) & 3]))) | (unsigned long)(((unsigned short)(t_u16[(((short)(v1) >> ((7) & 15))) & 3]) << ((t_u32[(1) & 3]) & 15))))) & (unsigned long)(v0)));
        t_u16[(((unsigned short)(v3))) & 3] = (unsigned short)(g_s16[0]);
    }
    for (i1 = 0; i1 < 5; i1++) {
        t_u8[(((unsigned char)((*p_u16)) >> ((g_s16[1]) & 7))) & 3] &= (unsigned char)(((unsigned long)(((unsigned char)(0x12345UL) >> ((g_u32[2]) & 7)))));
        a0 = (unsigned short)(((unsigned long)(((short)(((unsigned short)(v1) << ((v3) & 15))))) <= (unsigned char)(((((g_s16[1]) && (3))) && ((*p_u32))))));
        for (i2 = 0; i2 < 1; i2++) {
            g_u16[0] = (unsigned short)(((unsigned char)(((((short)(v3) >> ((g_s16[3]) & 15))) || (((unsigned short)(g_u16[1]) ^ (unsigned short)(0xdeadbeefUL))))) + (unsigned char)(a0)));
        }
    }
    return (signed char)(((unsigned short)(((((long)(a1))) && (((7) && (3)))))));
}

static short f6(unsigned short a0, unsigned long a1, unsigned long a2)
{
    signed char v0 = (signed char)255;
    unsigned short v1 = (unsigned short)0x12345UL;
    unsigned long v2 = (unsigned long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)(v2) - (unsigned long)(((short)((*p_u32)) >> ((t_s32[(t_u8[(t_u32[(((unsigned char)(a1) | (unsigned char)(g_s32[1]))) & 3]) & 3]) & 3]) & 15))))) {
        g_s32[3] = (long)(((unsigned short)(((unsigned short)(((unsigned char)((*p_u8)) * (unsigned char)(v1))) << ((g_s32[1]) & 15))) << ((((((unsigned short)(t_u16[(t_u8[(f4(t_u16[(((unsigned char)(g_u32[1]) - (unsigned char)(0xdeadbeefUL))) & 3], g_u16[0], 32767)) & 3]) & 3]) | (unsigned short)(0xffffffffUL))) ? (f3(0xffffffffUL, v0, t_u16[(((short)(a2))) & 3])) : (((unsigned short)((*p_u32)) / ((unsigned short)(v1) | 1))))) & 15)));
        for (i2 = 0; i2 < 5; i2++) {
            t_s32[(((short)(g_u8[3]))) & 3] = (long)(((unsigned char)(((unsigned short)((-(unsigned long)(a0))) << ((((signed char)((*p_u32)) >> ((t_s32[(((unsigned short)(v1) - (unsigned short)(t_u8[(0x7fffffffUL) & 3]))) & 3]) & 7))) & 15))) < (unsigned char)(((unsigned long)(t_u32[(g_u32[3]) & 3]) >> ((g_u32[1]) & 31)))));
            a1 = (unsigned long)(((long)(((unsigned long)(((unsigned short)(g_u16[0]) - (unsigned short)(a0))) | (unsigned long)(((signed char)((*p_u32)))))) >> ((255) & 31)));
            g_u8[2] = (unsigned char)(t_u32[(((short)(4660) >= (unsigned short)(0x80000000UL))) & 3]);
        }
        for (i2 = 0; i2 < 5; i2++) {
            a2 = (unsigned long)(((unsigned long)(((((unsigned char)(g_u32[3]) ^ (unsigned char)(t_s16[(((unsigned char)((*p_u32)) >> ((0x80000000UL) & 7))) & 3]))) ? (v1) : (((unsigned short)(0x7fffffffUL) ^ (unsigned short)(t_u16[(((t_u16[(a0) & 3]) && (256))) & 3]))))) < (short)(((unsigned long)(((unsigned short)(v1) - (unsigned short)(t_s32[((~(unsigned char)(t_u32[(((unsigned char)(t_u8[(((unsigned char)(t_s16[(((unsigned char)(g_u32[0]) - (unsigned char)(a1))) & 3]) * (unsigned char)(t_u32[(((unsigned short)(255) + (unsigned short)(7))) & 3]))) & 3]) << ((g_u32[1]) & 7))) & 3]))) & 3]))) | (unsigned long)(((a0) ? (3) : (t_s32[(((unsigned char)(0xdeadbeefUL) * (unsigned char)(g_s32[1]))) & 3])))))));
            g_u8[1] = (unsigned char)(((unsigned long)(((((unsigned char)(32767) | (unsigned char)(t_u32[(((short)(v2) >> (((*p_u16)) & 15))) & 3]))) ? (((unsigned short)(255) / ((unsigned short)(t_u32[(((unsigned short)(t_u16[((!(unsigned long)((*p_u32)))) & 3]) / ((unsigned short)(a1) | 1))) & 3]) | 1))) : (((unsigned short)(t_s16[(((unsigned char)(g_s8[0]) * (unsigned char)(a0))) & 3]) == (unsigned short)(0))))) | (unsigned long)(((signed char)(((unsigned char)(2))) >> ((((unsigned short)((*p_u8)) - (unsigned short)((*p_u32)))) & 7)))));
        }
    } else {
        a2 = (unsigned long)(f4(((((unsigned short)(v0) | (unsigned short)(a1))) ? (((short)(a2) >> ((255) & 15))) : (((unsigned char)(32767) != (short)(0x80000000UL)))), ((long)(((unsigned short)(v2) >> ((5) & 15))) < (unsigned char)((*p_u16))), 255));
    }
    for (i1 = 0; i1 < 3; i1++) {
        (void)f4(((unsigned short)(a1) | (unsigned short)(0x10000UL)), ((short)(v2) >> (((*p_u16)) & 15)), ((unsigned char)(t_s8[(f5(127, a1, v0)) & 3]) << (((*p_u8)) & 7)));
    }
    (void)f4(((unsigned short)(g_s16[2]) / ((unsigned short)(a0) | 1)), 4660, g_s16[2]);
    t_s32[(((unsigned char)(0xdeadbeefUL))) & 3] = (long)(((t_u16[(((unsigned long)(0) & (unsigned long)(t_s32[(f4(g_u16[2], t_u32[(((long)(a1) >> ((t_u32[(((unsigned short)(256) == (unsigned short)((*p_u8)))) & 3]) & 31))) & 3], t_u32[(((unsigned char)(a2) != (short)(g_s8[2]))) & 3])) & 3]))) & 3]) || ((~(unsigned short)(((unsigned short)(g_u16[0]) + (unsigned short)(g_u8[1])))))));
    return (short)(((unsigned char)((*p_u8)) % ((unsigned char)(((unsigned char)(((short)(4660))) ^ (unsigned char)(f2(0xdeadbeefUL, v2, 5)))) | 1)));
}

static unsigned long f7(short a0, unsigned char a1, unsigned long a2)
{
    short v0 = (short)1;
    short v1 = (short)0xdeadbeefUL;
    short v2 = (short)0xffffU;
    unsigned short v3 = (unsigned short)2;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        t_u32[(((unsigned long)(v1) | (unsigned long)(a2))) & 3] = (unsigned long)(((long)(((unsigned short)(((short)(g_u8[2])))))));
        for (i2 = 0; i2 < 4; i2++) {
            a2 = (unsigned long)(((unsigned long)(((short)(((0xffffffffUL) && (v2))))) & (unsigned long)(((short)(((unsigned char)(g_s8[3]) != (unsigned short)(t_u8[(((long)(t_u8[(((unsigned short)(0x7fffffffUL) ^ (unsigned short)(0xffffU))) & 3]) < (signed char)(g_u16[3]))) & 3])))))));
        }
    }
    (*p_u16) &= (unsigned short)(((unsigned char)(g_u32[0]) & (unsigned char)(((unsigned long)(a2) ^ (unsigned long)(g_u8[3])))));
    v0 = (short)((unsigned short)v0 - (unsigned short)(((signed char)(((0x12345UL) && (0xffffffffUL))) == (long)(((unsigned char)(t_s16[((!(unsigned short)(v1))) & 3]) - (unsigned char)(t_u8[(v0) & 3]))))));
    g_s16[0] = (short)(((unsigned short)(((unsigned short)(((unsigned short)((*p_u8)) ^ (unsigned short)(2))) <= (long)(((unsigned char)(4660) & (unsigned char)(3))))) % ((unsigned short)(((unsigned short)(((3) || (v1))) << ((f6(g_s32[0], g_s32[2], g_s16[2])) & 15))) | 1)));
    return (unsigned long)(((unsigned short)(((unsigned short)(4660) | (unsigned short)(((unsigned long)(g_s8[1]) >= (unsigned char)(t_u32[(v1) & 3]))))) | (unsigned short)(v0)));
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
    for (j = 0; j < 1; j++) {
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (signed char)fz_in[j][1], (unsigned char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (long)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (unsigned char)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned char)fz_in[j][9], (short)fz_in[j][10], (signed char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((short)fz_in[j][12], (unsigned char)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte(); if (j == 0) break;
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned short)fz_in[j][15], (unsigned short)fz_in[j][16], (long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (unsigned long)fz_in[j][19], (unsigned long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((short)fz_in[j][21], (unsigned char)fz_in[j][22], (unsigned long)fz_in[j][23]);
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
