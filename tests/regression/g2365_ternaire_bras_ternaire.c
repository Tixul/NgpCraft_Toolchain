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
    {0x687bUL, 0x1680UL, 0x883eUL, 0xdd01UL, 0xdead03b6UL, 0x8aacUL, 0x9a5aUL, 0x7fffb209UL, 0x8eb9UL, 0xc18aUL, 0xa435UL, 0x31cbUL, 0xdf5dUL, 0x8947UL, 0x80003655UL, 0x7fff96baUL, 0xa7c6UL, 0x8e3dUL, 0x7852UL, 0x31edUL, 0x7b95UL, 0x5bb8UL, 0x11fUL, 0x2cf0UL},
    {0xffff1be9UL, 0x7b06UL, 0x1bd2aUL, 0xa873UL, 0x41f0UL, 0xeacaUL, 0xffff99aeUL, 0x8000ffb9UL, 0x9905UL, 0xffffe4d3UL, 0xa1c2UL, 0xdc33UL, 0x1ce1UL, 0xdaddUL, 0xffffa411UL, 0x8000ed4cUL, 0xad96UL, 0x78acUL, 0x2cb0UL, 0x8cf2UL, 0xe85fUL, 0x5293UL, 0xd942UL, 0x3786UL},
    {0x2b13UL, 0x238bUL, 0x14bd0UL, 0xdead933bUL, 0xba05UL, 0xb77bUL, 0x8a4eUL, 0x80000355UL, 0x688fUL, 0xafe0UL, 0xfc12UL, 0x1396eUL, 0xaea7UL, 0x1977UL, 0xc009UL, 0x68fdUL, 0x3dccUL, 0xccb2UL, 0x52faUL, 0x7087UL, 0x179dUL, 0xe4e7UL, 0xd14dUL, 0x4b76UL},
    {0x7fff94e2UL, 0xe35aUL, 0xdeadbd81UL, 0x481fUL, 0x1e9e9UL, 0x16a74UL, 0xb42fUL, 0x1555aUL, 0x8000172eUL, 0x7289UL, 0x137f7UL, 0x19717UL, 0x49aaUL, 0x80005ae4UL, 0x5fd5UL, 0x6c73UL, 0x64d7UL, 0x6df1UL, 0x7406UL, 0xab0cUL, 0x4133UL, 0x4ce1UL, 0xd347UL, 0xe479UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xb1c92173UL, 0x624b2c34UL, 0x82df1bccUL, 0x2ae22300UL, 0x72b84c85UL, 0x7ce50239UL, 0xaa3fa56dUL, 0x3b3b5686UL, 0x171ca2bfUL, 0xe5745059UL, 0xb586d432UL, 0xd67feb85UL, 0x5ebf69d7UL, 0x209d995bUL, 0x423e66dfUL, 0x73fe2aaeUL, 0x6a563050UL, 0x1f3fd3d8UL, 0x2ca74eefUL, 0x8714ee7aUL, 0x54e87eafUL, 0xf8e7a67fUL, 0x197d3426UL, 0x642a613fUL, 0xab98c305UL, 0x11c7594eUL, 0x6e3d8c17UL, 0xab98fa18UL, 0x71fd68b2UL, 0xa58580a5UL, 0x37da0284UL, 0x1517a21aUL, 0x209ab53cUL, 0xc2ccea97UL, 0x5bf30db5UL, 0x542fc967UL, 0x2eeab9a9UL, 0x27be95beUL, 0x1d45f59UL, 0xd0fb2e95UL, 0x90274c84UL, 0x4c951f5UL, 0x2bfcd2eeUL, 0x47d7c811UL, 0x818f1155UL, 0xcdbffcf2UL, 0xbea6d943UL, 0x8ae8165bUL},
    {0x74f9e75UL, 0xfecee4b8UL, 0x872f232bUL, 0xff8d1035UL, 0x5e25c837UL, 0x7bcf00c3UL, 0x42371c0bUL, 0xbab2a8e2UL, 0x56d0920cUL, 0xc5f4ddf0UL, 0x9b7df21dUL, 0xe20a5dc5UL, 0xf577653dUL, 0x994f30b1UL, 0xfa78a420UL, 0x3f857682UL, 0x2b7efbf4UL, 0x2fba5c7dUL, 0x1f8012e4UL, 0xf1026362UL, 0x543dd5aUL, 0xb5946f6cUL, 0x4646f20dUL, 0x787d8aa6UL, 0x10fa4677UL, 0xd2642ba5UL, 0x20c86ff5UL, 0x53d86e6bUL, 0x77d2f204UL, 0x1319fefUL, 0x41c8c78UL, 0xc5d88845UL, 0xf8daf138UL, 0x697a7dc7UL, 0x97639309UL, 0xf9e282b9UL, 0xcdf89e0cUL, 0x9b02c3a7UL, 0x1badfa60UL, 0x7285973fUL, 0x63908218UL, 0xe0db5c36UL, 0x55317061UL, 0x88544956UL, 0x8ad73775UL, 0x26513450UL, 0xe4430329UL, 0xa8d8a8e1UL},
    {0x569d48eUL, 0x7b461931UL, 0xe0211b70UL, 0x8b6db6b7UL, 0xba0dac64UL, 0x8d08589dUL, 0x90335c1fUL, 0xe9f88cbbUL, 0xee2f79aaUL, 0x97c49aafUL, 0xb0dda3e7UL, 0x9e29e312UL, 0x3471dcb8UL, 0xe3e07aeeUL, 0x3c335d8fUL, 0x9305ab70UL, 0x66c94ec4UL, 0x56847bfbUL, 0x9e226d91UL, 0xd44b728fUL, 0x893c6f4fUL, 0x209340f2UL, 0x344fa407UL, 0xf78455d4UL, 0xb0d2f3e3UL, 0x8ea8b762UL, 0xece98aecUL, 0xfb0740e1UL, 0x94229d16UL, 0xf1ae72dfUL, 0xa6c17464UL, 0xc2ffbcf1UL, 0x26f50fbfUL, 0xaaa74865UL, 0xd0553113UL, 0x835baaf9UL, 0xf344fcb2UL, 0xa5188d09UL, 0x638b82fcUL, 0x83d145e4UL, 0x31190deaUL, 0x22eaf6abUL, 0x70e258edUL, 0x7ddc4305UL, 0x9012bc8dUL, 0x18e2faafUL, 0xa8f160c3UL, 0x9e703aa7UL},
    {0xa45d0548UL, 0x9339c6e0UL, 0x3fecd635UL, 0xa004c259UL, 0xa8ed20f7UL, 0x386e1a8dUL, 0x73a0dec5UL, 0x374c6294UL, 0x445f898cUL, 0xc75656d1UL, 0x7144bbd5UL, 0xf4574e38UL, 0x37f35a6dUL, 0xe945d78UL, 0xf0919058UL, 0xfb467eb9UL, 0x61395bdcUL, 0xe0315c62UL, 0x6fad2e2cUL, 0xbc407d9aUL, 0x6998b9e6UL, 0xc136ec8eUL, 0x23af9ce0UL, 0x61f63893UL, 0xa1ac66f3UL, 0x3b30325aUL, 0xe9d636c7UL, 0xa273b522UL, 0x5e28cfdcUL, 0x201c3747UL, 0x9426e2dcUL, 0x8bcecfa2UL, 0xe0c1996dUL, 0x3a0d4319UL, 0x67e3a06eUL, 0xe608fd3eUL, 0xc91d421eUL, 0xc68530b1UL, 0xa5d14ce0UL, 0xa218daebUL, 0x10734e3bUL, 0xf0d4fe23UL, 0xeacfcaa5UL, 0xe5168a86UL, 0x90020c67UL, 0x9523df63UL, 0x32e370f8UL, 0xcf4197afUL},
};

static unsigned long f0(long a0, unsigned char a1, unsigned char a2);
static long f1(long a0, signed char a1, unsigned short a2);
static signed char f2(short a0, unsigned short a1, unsigned long a2);
static unsigned char f3(unsigned long a0, unsigned short a1, unsigned long a2);
static signed char f4(signed char a0, unsigned short a1, long a2);
static short f5(unsigned char a0, long a1, long a2);
static signed char f6(signed char a0, unsigned short a1, unsigned long a2);
static short f7(signed char a0, unsigned short a1, short a2);

static unsigned long f0(long a0, unsigned char a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)1;
    signed char v1 = (signed char)1;
    unsigned short v2 = (unsigned short)0xffffffffUL;
    short v3 = (short)32767;
    unsigned char i1, i2, i3, i4;
    if (((g_s8[1]) && (((unsigned long)(4660) - (unsigned long)((*p_u32)))))) {
        t_s8[(0) & 3] = (signed char)((unsigned char)t_s8[(0) & 3] + (unsigned char)(((unsigned short)(((signed char)(v0) >> ((0x8000U) & 7))) + (unsigned short)(((short)(0xffffffffUL) <= (long)(v0))))));
        v2 = (unsigned short)(0xffffffffUL);
        if (v0) {
            t_u16[(v2) & 3] = (unsigned short)(((unsigned char)(g_u8[3]) % ((unsigned char)(((unsigned short)(v1) % ((unsigned short)(t_u8[(t_s32[(((signed char)(128) >> ((7) & 7))) & 3]) & 3]) | 1))) | 1)));
            v1 = (signed char)(0x10000UL);
        } else {
            a0 = (long)(t_s16[(((long)(t_s32[(((unsigned char)(a2))) & 3]) >> ((v1) & 31))) & 3]);
        }
    } else {
        t_s32[(g_s8[1]) & 3] = (long)(((unsigned long)(((unsigned short)(256) + (unsigned short)(((unsigned short)(t_u16[(((32767) && (5))) & 3]) << ((g_u32[3]) & 15))))) ^ (unsigned long)(((((t_s32[(((unsigned char)(t_u16[(((unsigned char)(a1) << ((0xffffU) & 7))) & 3]) | (unsigned char)((*p_u16)))) & 3]) ? (g_u32[0]) : (7))) && (1)))));
    }
    v0 = (unsigned short)(((unsigned char)(((unsigned char)(g_u16[3]) + (unsigned char)(((long)(0x7fffffffUL) >> (((*p_u8)) & 31))))) != (unsigned char)(((short)(((long)(t_u8[(((short)(0x10000UL) >> ((t_s16[(((unsigned short)((*p_u32)) ^ (unsigned short)(0x80000000UL))) & 3]) & 15))) & 3]) >> (((*p_u32)) & 31)))))));
    g_u16[2] = (unsigned short)(t_s16[(((signed char)(t_u8[(t_u16[(a1) & 3]) & 3]) >> ((t_s32[(((unsigned char)(v3) & (unsigned char)(g_u8[2]))) & 3]) & 7))) & 3]);
    if (v2) {
        for (i2 = 0; i2 < 5; i2++) {
            g_s32[0] = (long)(((((unsigned short)(((unsigned long)(v1))) % ((unsigned short)(((signed char)(0xdeadbeefUL) <= (signed char)(v3))) | 1))) ? (((((unsigned short)(v2) >> ((t_u32[((*p_u8)) & 3]) & 15))) ? (v2) : (((short)(256))))) : (t_s16[(((signed char)((*p_u8)) >> ((v1) & 7))) & 3])));
            (*p_u8) = (unsigned char)(((unsigned short)(((short)(((unsigned short)(255) | (unsigned short)(t_s32[(t_u32[(((unsigned char)((*p_u32)) == (unsigned char)(g_s32[0]))) & 3]) & 3]))) < (signed char)(t_s8[((((*p_u32)) && ((*p_u8)))) & 3]))) ^ (unsigned short)(((unsigned char)(((unsigned char)(t_s16[((((*p_u16)) ? (g_u32[1]) : (0xdeadbeefUL))) & 3]) | (unsigned char)(t_s8[(((unsigned char)(5))) & 3]))) / ((unsigned char)(v3) | 1)))));
        }
    } else {
        if (0x80000000UL) {
            a2 = (unsigned char)(((unsigned char)(((((short)((*p_u8)))) ? (7) : (((unsigned long)(g_u8[1]) - (unsigned long)(a0))))) % ((unsigned char)(((0x12345UL) && ((*p_u16)))) | 1)));
        } else {
            (*p_u16) = (unsigned short)(((((unsigned char)(((unsigned short)(0x7fffffffUL) & (unsigned short)(v1))) - (unsigned char)(((0x12345UL) && (t_u32[(((short)(v1))) & 3]))))) || (((unsigned char)(((unsigned short)(t_u16[(((unsigned short)(0xffffffffUL) & (unsigned short)(0))) & 3]) - (unsigned short)(g_u16[2]))) * (unsigned char)(g_s8[3])))));
            t_u32[(v2) & 3] = (unsigned long)((-(unsigned short)(((unsigned char)(t_s32[(((signed char)(0x10000UL) > (long)(2))) & 3]) / ((unsigned char)(((unsigned short)(g_u16[2]) | (unsigned short)(t_u8[((*p_u16)) & 3]))) | 1)))));
        }
    }
    return (unsigned long)(((unsigned char)((~(unsigned long)(((a1) ? ((*p_u32)) : (t_u32[(((unsigned char)(a0) << ((v3) & 7))) & 3]))))) * (unsigned char)(0x80000000UL)));
}

static long f1(long a0, signed char a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)4660;
    unsigned char v1 = (unsigned char)0x10000UL;
    unsigned char i1, i2, i3, i4;
    (*p_u32) &= (unsigned long)(((unsigned long)(0x7fffffffUL) - (unsigned long)(t_u16[((~(unsigned long)(v0))) & 3])));
    return (long)(((signed char)(((signed char)(f0(v1, 2, g_s32[1])) >> ((0xffffffffUL) & 7))) >> ((((unsigned short)(((unsigned short)(a1) + (unsigned short)(g_u32[1]))) ^ (unsigned short)(((unsigned short)((*p_u32)))))) & 7)));
}

static signed char f2(short a0, unsigned short a1, unsigned long a2)
{
    short v0 = (short)0;
    unsigned short v1 = (unsigned short)0x8000U;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)(((short)(g_u8[1]))) - (unsigned long)(((unsigned short)((*p_u32)) / ((unsigned short)((*p_u16)) | 1))))) {
        if (f0(((unsigned char)(t_u8[(((g_s32[1]) ? ((*p_u32)) : (g_u16[1]))) & 3]) * (unsigned char)(a1)), (*p_u16), ((unsigned char)(t_s8[(t_s32[(256) & 3]) & 3]) * (unsigned char)(5)))) {
            t_u32[(3) & 3] = (unsigned long)(a2);
            v1 = (unsigned short)(t_u32[((*p_u16)) & 3]);
        } else {
            (*p_u8) = (unsigned char)(((long)(((signed char)(((unsigned long)(127) - (unsigned long)(g_s16[2]))) > (unsigned long)(t_u32[(((unsigned short)(t_s32[(((unsigned long)(t_s32[(g_u8[1]) & 3]) | (unsigned long)(a1))) & 3]) >> ((t_s8[(32767) & 3]) & 15))) & 3]))) >> ((((0x80000000UL) ? (((unsigned short)(0x10000UL) % ((unsigned short)(a0) | 1))) : (((g_u16[1]) && (a2))))) & 31)));
            g_s8[3] = (signed char)(g_u8[1]);
        }
        g_u16[0] = (unsigned short)(((unsigned char)(t_u16[(g_u16[2]) & 3]) * (unsigned char)(((g_u16[2]) ? (((unsigned short)(a2) * (unsigned short)(128))) : (((unsigned char)(g_u8[1]) % ((unsigned char)(t_u16[(((unsigned long)(g_u16[2]) + (unsigned long)(v1))) & 3]) | 1)))))));
        g_s16[2] = (short)((unsigned short)g_s16[2] | (unsigned short)(((unsigned long)(((unsigned short)(v1) * (unsigned short)(5))) | (unsigned long)(((unsigned short)(a2) % ((unsigned short)((*p_u16)) | 1))))));
    } else {
        v0 = (short)(((unsigned short)((-(unsigned char)(((unsigned long)(t_s8[(((unsigned long)(7) >> ((t_s16[(((short)(g_u8[0]))) & 3]) & 31))) & 3]) >> ((t_s32[((-(unsigned long)(g_s16[0]))) & 3]) & 31))))) + (unsigned short)(((unsigned short)(((unsigned short)(v0) * (unsigned short)(t_u16[(v1) & 3])))))));
    }
    p_u32 = &t_u32[(((g_u32[3]) && (0x80000000UL))) & 3];
    p_u8 = &t_u8[(((unsigned char)(t_s16[(((unsigned char)(t_u8[(((unsigned long)(0x8000U) << ((0x7fffffffUL) & 31))) & 3]) % ((unsigned char)(t_s8[(((unsigned char)(t_u16[(((unsigned long)((*p_u8)))) & 3]) >> ((v1) & 7))) & 3]) | 1))) & 3]) * (unsigned char)(v1))) & 3];
    t_s32[(((t_s32[(g_s8[2]) & 3]) || (t_s8[((-(unsigned long)(1))) & 3]))) & 3] = (long)(v0);
    return (signed char)((-(unsigned char)(((unsigned char)(((unsigned short)(g_s32[0]) >> ((g_s16[1]) & 15))) << ((a2) & 7)))));
}

static unsigned char f3(unsigned long a0, unsigned short a1, unsigned long a2)
{
    signed char v0 = (signed char)128;
    long v1 = (long)0xffffU;
    long v2 = (long)0xdeadbeefUL;
    unsigned char v3 = (unsigned char)255;
    unsigned char i1, i2, i3, i4;
    g_u32[3] = (unsigned long)(((unsigned char)(((unsigned long)((!(unsigned char)(g_s8[0]))) ^ (unsigned long)(((unsigned short)((*p_u8)) * (unsigned short)(t_u32[((~(unsigned char)(g_u16[0]))) & 3]))))) + (unsigned char)(((f2(128, t_s32[(f0(0, t_u32[(((unsigned char)(t_s32[(g_u32[0]) & 3]) + (unsigned char)(a0))) & 3], (*p_u16))) & 3], (*p_u8))) || ((~(unsigned short)(32767)))))));
    if (((long)(f1(t_u8[(((long)(t_u32[(f2(g_s8[2], a0, t_u32[(((unsigned short)((*p_u32)) | (unsigned short)(t_s32[(((0x8000U) && (t_u16[((((*p_u32)) || (a1))) & 3]))) & 3]))) & 3])) & 3]) >> ((0xffffU) & 31))) & 3], t_s32[((!(unsigned short)((*p_u8)))) & 3], t_s8[(((unsigned long)(t_u8[(((unsigned char)(v1) & (unsigned char)(g_u16[2]))) & 3]) & (unsigned long)(g_u8[2]))) & 3])))) {
        (void)f0(((unsigned long)(t_u8[(((unsigned long)(t_s16[(((unsigned short)(v0) & (unsigned short)(g_s32[1]))) & 3]))) & 3])), g_s16[0], ((v3) ? (0xffffffffUL) : (t_u16[(((unsigned short)((*p_u16)) * (unsigned short)(127))) & 3])));
        v1 = (long)(((unsigned long)(((unsigned long)(f2(7, v2, 1)) - (unsigned long)(((unsigned long)(t_s8[(f2((*p_u16), v0, 0xdeadbeefUL)) & 3]) >> ((t_s32[(((unsigned short)(255) << ((g_s16[3]) & 15))) & 3]) & 31))))) <= (unsigned short)(((unsigned long)(((127) ? (v0) : (g_s8[0]))) ^ (unsigned long)(((256) && (v0)))))));
    } else {
        if (((unsigned long)(t_u8[(((unsigned short)(255) - (unsigned short)(3))) & 3]))) {
            g_s16[2] = (short)(((unsigned long)(((unsigned long)(f0(0xdeadbeefUL, 0xdeadbeefUL, v0)) >> ((v2) & 31))) ^ (unsigned long)(((long)((*p_u32))))));
            v0 = (signed char)(((((((signed char)(7))) ? (t_u8[(((short)(t_s32[(g_s32[0]) & 3]))) & 3]) : ((((*p_u16)) && ((*p_u32)))))) || (((((unsigned char)(g_s16[2]) >> ((v3) & 7))) ? (((g_s32[2]) || (g_s32[0]))) : (((unsigned char)(0) % ((unsigned char)(g_s16[0]) | 1)))))));
            (*p_u16) = (unsigned short)(f0((*p_u16), 128, ((unsigned short)(((short)(v0) < (unsigned short)(128))) | (unsigned short)((((*p_u32)) && (v1))))));
        } else {
            g_u16[2] = (unsigned short)(f2(v0, v0, ((unsigned char)(((unsigned long)(t_s32[(((long)(g_s16[0]))) & 3]) >> ((a0) & 31))) + (unsigned char)(((unsigned short)(t_u8[(a1) & 3]) % ((unsigned short)(t_s8[(g_s8[3]) & 3]) | 1))))));
        }
        for (i2 = 0; i2 < 3; i2++) {
            v3 = (unsigned char)(((unsigned short)(v2)));
        }
    }
    v2 = (long)((*p_u8));
    v0 = (signed char)(((short)(((unsigned char)(((unsigned short)(g_u16[2]) % ((unsigned short)(t_u32[(((unsigned long)((*p_u8)) < (unsigned short)(3))) & 3]) | 1))) >> ((((unsigned long)(g_s32[1]) + (unsigned long)(g_s8[0]))) & 7))) > (unsigned short)(0)));
    return (unsigned char)(((unsigned short)(g_s8[1]) * (unsigned short)(((((short)(v3))) ? (((unsigned long)(0xdeadbeefUL) <= (unsigned short)(a1))) : (g_u32[1])))));
}

static signed char f4(signed char a0, unsigned short a1, long a2)
{
    unsigned long v0 = (unsigned long)256;
    unsigned char v1 = (unsigned char)0x8000U;
    unsigned short v2 = (unsigned short)0;
    long v3 = (long)1;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[(t_s32[(0x8000U) & 3]) & 3];
    if (((unsigned char)(g_u8[3]) <= (long)(((unsigned short)(128) * (unsigned short)(a1))))) {
        for (i2 = 0; i2 < 2; i2++) {
            v3 = (long)(a1);
            (*p_u16) = (unsigned short)(1);
        }
        a2 = (long)((unsigned long)a2 & (unsigned long)(((unsigned short)(g_u32[2]) / ((unsigned short)(((a0) ? (g_u32[2]) : (t_u8[(f1(g_u16[1], t_s8[(((signed char)(t_u32[(((signed char)(v3) > (short)(1))) & 3]))) & 3], t_s32[(128) & 3])) & 3]))) | 1))));
    } else {
        if (((f1((*p_u32), v1, g_u32[1])) && (v3))) {
            t_s8[(((unsigned long)(a1) - (unsigned long)(v0))) & 3] = (signed char)(g_u16[0]);
            g_u32[3] = (unsigned long)(t_u8[(((unsigned long)(g_s16[1]) & (unsigned long)(t_s32[(((t_s8[(g_s32[0]) & 3]) || (t_s32[(((unsigned short)(g_u16[0]) << ((0x10000UL) & 15))) & 3]))) & 3]))) & 3]);
            g_u16[0] = (unsigned short)(t_s8[(((signed char)(7) < (unsigned short)(0x7fffffffUL))) & 3]);
        } else {
            t_s16[((!(unsigned short)(t_u8[(a0) & 3]))) & 3] = (short)(f3(((short)(((unsigned long)(g_s32[2]) | (unsigned long)(127)))), ((unsigned char)(((unsigned char)(v0) <= (signed char)(t_u8[(((unsigned long)(a0) & (unsigned long)(v0))) & 3]))) ^ (unsigned char)(((unsigned long)(t_s16[(((unsigned short)(a1))) & 3]) - (unsigned long)(g_s8[2])))), g_u32[1]));
        }
        v1 = (unsigned char)(((unsigned short)(((unsigned short)(2) * (unsigned short)(((unsigned long)((*p_u16)) << ((a1) & 31))))) - (unsigned short)(((long)(f1(0xffffffffUL, t_u8[(t_s32[(((short)(g_u16[3]) == (short)(0xffffU))) & 3]) & 3], t_u16[((((*p_u8)) || (v2))) & 3])) == (signed char)(((long)(v3) > (short)(0xdeadbeefUL)))))));
    }
    (void)f1((-(unsigned long)(v2)), ((unsigned char)(g_u32[1]) & (unsigned char)((*p_u32))), ((unsigned char)(256) & (unsigned char)(t_u8[(((unsigned char)(g_u32[0]) >> ((5) & 7))) & 3])));
    return (signed char)((*p_u32));
}

static short f5(unsigned char a0, long a1, long a2)
{
    signed char v0 = (signed char)0x8000U;
    unsigned short v1 = (unsigned short)127;
    unsigned char i1, i2, i3, i4;
    t_u8[(((unsigned short)(g_s16[0]) % ((unsigned short)((*p_u8)) | 1))) & 3] = (unsigned char)(((unsigned long)(a1) | (unsigned long)(((unsigned long)(((unsigned long)(v1) + (unsigned long)(v1))) == (unsigned long)(((unsigned short)(g_u32[2]) << ((a1) & 15)))))));
    v1 = (unsigned short)(((unsigned short)(((unsigned long)(0xdeadbeefUL))) % ((unsigned short)(((long)(((unsigned short)((*p_u16)) & (unsigned short)(t_u16[(f2((*p_u16), 256, g_u32[0])) & 3]))) >> ((((unsigned short)(256) | (unsigned short)(128))) & 31))) | 1)));
    a1 = (long)((unsigned long)a1 + (unsigned long)(((long)(t_s16[(((0x8000U) ? (128) : (0xffffU))) & 3]))));
    return (short)(((signed char)((-(unsigned char)((*p_u32))))));
}

static signed char f6(signed char a0, unsigned short a1, unsigned long a2)
{
    long v0 = (long)128;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)(((a0) ? (f3(((long)(g_s8[3])), f5(g_u8[0], 128, a1), ((unsigned short)((*p_u8)) << ((a1) & 15)))) : (((unsigned char)(((signed char)(a1) >> ((g_u32[1]) & 7))) ^ (unsigned char)(a1)))));
    g_s32[2] = (long)((unsigned long)g_s32[2] | (unsigned long)(((unsigned short)(32767))));
    g_s16[3] = (short)(((short)(f3(((a2) ? (g_u32[3]) : (0x8000U)), ((signed char)((*p_u8))), f5(5, 0x12345UL, 7))) >= (short)(((unsigned char)(((v0) ? (a2) : (a1))) / ((unsigned char)(((unsigned char)(v0) - (unsigned char)((*p_u8)))) | 1)))));
    return (signed char)(((((unsigned short)(((long)(g_u16[1]) >> ((g_s16[2]) & 31))) << ((((unsigned char)(a0) % ((unsigned char)(0x7fffffffUL) | 1))) & 15))) ? (((unsigned short)(((unsigned short)(t_s16[(((unsigned short)(t_u32[(((t_u16[(((unsigned long)(g_s8[2]) - (unsigned long)((*p_u32)))) & 3]) ? (a1) : (t_u32[((!(unsigned char)((*p_u8)))) & 3]))) & 3]) >> ((g_u8[2]) & 15))) & 3]) - (unsigned short)(a1))) & (unsigned short)(((unsigned short)(t_u32[(((unsigned short)(0x10000UL) | (unsigned short)(g_u32[3]))) & 3]) * (unsigned short)(t_u16[(((unsigned long)(g_s32[2]) >> ((v0) & 31))) & 3]))))) : (((unsigned short)(((unsigned char)(0x12345UL) | (unsigned char)(t_s8[(((short)(v0) >= (signed char)(a1))) & 3]))) != (long)(7)))));
}

static short f7(signed char a0, unsigned short a1, short a2)
{
    signed char v0 = (signed char)0xdeadbeefUL;
    short v1 = (short)0x7fffffffUL;
    unsigned long v2 = (unsigned long)2;
    unsigned char i1, i2, i3, i4;
    g_s8[1] = (signed char)(((long)(127) >> ((((unsigned long)(((256) ? (a2) : (v2))))) & 31)));
    p_u16 = &t_u16[(((long)(g_u8[0]) > (unsigned long)(0x10000UL))) & 3];
    (void)f3(t_s16[(((short)(0xffffffffUL) < (short)(32767))) & 3], ((short)(t_s8[(a0) & 3])), ((short)(a0)));
    a1 = (unsigned short)(((long)(((unsigned short)(((unsigned long)(a1) << (((*p_u32)) & 31))) - (unsigned short)(((short)(0xdeadbeefUL) >> ((0x8000U) & 15))))) != (unsigned char)((~(unsigned char)(((v2) ? (a2) : (a0)))))));
    p_u16 = &t_u16[(((long)(g_s16[0]) <= (unsigned long)(7))) & 3];
    if (a1) {
        if (f0(((128) || ((*p_u32))), t_u32[(((unsigned short)(g_s32[0]) % ((unsigned short)((*p_u8)) | 1))) & 3], f0(g_s8[0], (*p_u16), t_u32[(((long)(t_u8[(t_u16[(((signed char)(0x8000U))) & 3]) & 3]) >> (((*p_u16)) & 31))) & 3]))) {
            v0 = (signed char)(0x7fffffffUL);
            v1 = (short)((~(unsigned short)(((unsigned short)(((t_u16[(((unsigned short)(t_s16[(a2) & 3]) % ((unsigned short)((*p_u16)) | 1))) & 3]) ? ((*p_u32)) : ((*p_u8)))) / ((unsigned short)(((signed char)(a1) <= (short)(1))) | 1)))));
            a0 = (signed char)(g_u8[1]);
        } else {
            t_s16[(((unsigned long)(t_s32[(((unsigned long)((*p_u32)) ^ (unsigned long)(g_s32[3]))) & 3]) + (unsigned long)(v1))) & 3] = (short)(v0);
            a0 = (signed char)(t_u8[(((unsigned char)((*p_u32)) & (unsigned char)(4660))) & 3]);
        }
        t_u32[(((short)(g_s32[3]) >> (((*p_u32)) & 15))) & 3] = (unsigned long)(((unsigned long)((((*p_u16)) || (((unsigned char)(g_s16[0]) ^ (unsigned char)(0x10000UL))))) ^ (unsigned long)(((unsigned char)(((unsigned short)(v2) | (unsigned short)(v1))) << ((((unsigned short)((*p_u16)) << ((a1) & 15))) & 7)))));
        a0 = (signed char)(5);
    } else {
        (*p_u32) = (unsigned long)(0x12345UL);
    }
    return (short)(((short)(((unsigned long)(((short)(g_s16[0]) >> ((g_u8[0]) & 15))) << (((-(unsigned char)(v0))) & 31))) == (signed char)(((unsigned char)(((g_u32[0]) ? (v0) : (t_u16[(v1) & 3]))) * (unsigned char)(((unsigned char)(a0) + (unsigned char)(v2)))))));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (unsigned char)fz_in[j][1], (unsigned char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((long)fz_in[j][3], (signed char)fz_in[j][4], (unsigned short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((short)fz_in[j][6], (unsigned short)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (unsigned short)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((signed char)fz_in[j][12], (unsigned short)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (long)fz_in[j][16], (long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (unsigned short)fz_in[j][19], (unsigned long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((signed char)fz_in[j][21], (unsigned short)fz_in[j][22], (short)fz_in[j][23]);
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
