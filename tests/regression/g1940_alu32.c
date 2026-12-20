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
    {0xb510UL, 0xa954UL, 0x43ecUL, 0x43UL, 0xf4fdUL, 0x7ffff2baUL, 0x1d38dUL, 0xb5b2UL, 0x1ae07UL, 0xd5f9UL, 0xfffff138UL, 0xfea7UL, 0x1002dUL, 0x1c4eUL, 0x1a4UL, 0xc7d4UL, 0x1d5dfUL, 0x3983UL, 0xdeadf8f3UL, 0xfa12UL, 0x2ca4UL, 0xdead11f9UL, 0x122f9UL, 0x4018UL},
    {0xffff84c0UL, 0x707UL, 0x7f2UL, 0xffff6c91UL, 0x29f4UL, 0x800028b9UL, 0x32b3UL, 0x10ff8UL, 0x4504UL, 0x45ceUL, 0xca69UL, 0xfc73UL, 0x148a8UL, 0x1397UL, 0x4787UL, 0x8000a68bUL, 0x4be6UL, 0xb261UL, 0x33f3UL, 0x7ac8UL, 0x7a0bUL, 0x6f6fUL, 0xe77fUL, 0xffffc31aUL},
    {0xf63fUL, 0xddebUL, 0xff8cUL, 0xdeadf06eUL, 0x9472UL, 0xa126UL, 0x5f3dUL, 0xa95bUL, 0x48d0UL, 0xc2bfUL, 0x1db88UL, 0x6d8eUL, 0xed38UL, 0xcdc0UL, 0xbdedUL, 0x68efUL, 0x73f1UL, 0x1ca2UL, 0x39d6UL, 0xffffaa3aUL, 0xf315UL, 0x2dbaUL, 0xb9f3UL, 0x7fff1625UL},
    {0x820cUL, 0x72b9UL, 0x872cUL, 0x5cf5UL, 0x94eUL, 0x1d7c2UL, 0xffffaed0UL, 0xdf5aUL, 0xffffc0fdUL, 0xdeadce0eUL, 0x800001cbUL, 0xe2edUL, 0x11219UL, 0xf5dcUL, 0xb086UL, 0xbfa1UL, 0x1025UL, 0x5f7UL, 0x23b4UL, 0x1e3f4UL, 0x186e5UL, 0xe715UL, 0x34beUL, 0xdead4db0UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x6f21dbd0UL, 0x1ae853d0UL, 0x2e92315fUL, 0xe0be1c0fUL, 0x7e3696b2UL, 0xf4039c78UL, 0x9d5b9e44UL, 0xffce54e1UL, 0xfdc7931cUL, 0x17d0c8caUL, 0x53581e84UL, 0xa1c96163UL, 0x55235547UL, 0x1b427793UL, 0x5b05488eUL, 0x5611dc55UL, 0x7a40283aUL, 0x83f75d99UL, 0xb8dcbc45UL, 0xafe37ddbUL, 0x73934a70UL, 0xa40479f0UL, 0x3cb311abUL, 0xbbe54052UL, 0x847bd035UL, 0x2f775a35UL, 0x9325b5fcUL, 0x809c5130UL, 0xefd2571bUL, 0xc7048b8cUL, 0x5107ac9UL, 0x2b79682fUL, 0x22a93425UL, 0x5936db1cUL, 0x1350fbUL, 0xb7c3764eUL, 0xb144f1dbUL, 0x70789090UL, 0xfecb19b7UL, 0xa5ff27c1UL, 0x44f92b19UL, 0xfee0e5e5UL, 0xbbf90094UL, 0x6005db17UL, 0x2ebf33d2UL, 0xd04cfbdeUL, 0xc9888614UL, 0x9f3d888bUL},
    {0xaac642b9UL, 0xc3072cdcUL, 0x7ead9dc3UL, 0x8508d4e6UL, 0x179ed2feUL, 0xbcf71345UL, 0xec160f72UL, 0xc3c894b3UL, 0x22914eebUL, 0x7d4a25f4UL, 0x7690244aUL, 0x61f158e1UL, 0x93f38ef1UL, 0x63ee6f8UL, 0x59bf3a34UL, 0x12e723d2UL, 0x5d7a877fUL, 0xf7e991dUL, 0xc3fcf9b5UL, 0x44774619UL, 0xa85e250bUL, 0x1db81cc7UL, 0x7f4674b1UL, 0xec6d1d10UL, 0xfebac664UL, 0x9bce5413UL, 0x5a51e601UL, 0xfdef9702UL, 0x911eef2eUL, 0x5ad77466UL, 0x60335dc8UL, 0x42ec1d11UL, 0x2bae73f8UL, 0xcbd34caeUL, 0x79a7ff0UL, 0x201b4432UL, 0xa011ee4dUL, 0x9e23d4c1UL, 0xafb4dc49UL, 0xffa3843dUL, 0x604868b3UL, 0xc3cb7523UL, 0xb5b53a2cUL, 0x49edba5bUL, 0x3a6f8630UL, 0xd68c18cdUL, 0x7284b88eUL, 0xbd7e7d07UL},
    {0x27d26eb1UL, 0xa9384148UL, 0x1f1cce53UL, 0xa786d9a8UL, 0x87c72817UL, 0x13a69d4dUL, 0x670f3dc4UL, 0x74956fd8UL, 0x88712f98UL, 0x133443b6UL, 0x161a4b16UL, 0x4a6835e4UL, 0x4b9a085aUL, 0x11deee74UL, 0x38a14b13UL, 0x3bbb4bcUL, 0x665b0a9UL, 0xfd02d206UL, 0x683a5f7cUL, 0xc6dc81deUL, 0xac142e82UL, 0x6a4d3e9eUL, 0xea8042e0UL, 0x2302c196UL, 0x55f9f5a3UL, 0xf196df22UL, 0x2c9d410aUL, 0xec49310bUL, 0x28a71ca6UL, 0xd4deb628UL, 0x1c2c4f4aUL, 0x12ba1a71UL, 0xaeefe79UL, 0xad50567dUL, 0x9315069fUL, 0x471ff70dUL, 0x758b3f4UL, 0xba60ce69UL, 0xa25bddf6UL, 0x93100b49UL, 0x659e0505UL, 0xe4df5d87UL, 0xde6c9254UL, 0xb5949620UL, 0x76e0daeeUL, 0xc6cf9f3dUL, 0x81acc6beUL, 0x23fd6d0dUL},
    {0xa9e81e84UL, 0xed2a5b2UL, 0x59a693deUL, 0xe38bb7beUL, 0x93c61b82UL, 0x83235486UL, 0x3b0d29d1UL, 0x4a386995UL, 0x5d16cdb5UL, 0x2fc54de1UL, 0xb305af10UL, 0x845df408UL, 0x7c11d4d9UL, 0x7f53b463UL, 0x9b0ae9d5UL, 0xc4ad186cUL, 0x7116eeb9UL, 0xda9c22f8UL, 0xd9f7861cUL, 0x2a127be8UL, 0xfca744b0UL, 0xec2212e7UL, 0x514edbf0UL, 0xaed9edd4UL, 0x384d841eUL, 0x87c238bbUL, 0xc928f46bUL, 0x549cba10UL, 0xa23aba53UL, 0x71a2a951UL, 0x8fa1e168UL, 0xd2c192cUL, 0xd5d4ce7dUL, 0x9e923b0cUL, 0x9141a53cUL, 0x9d18dfb9UL, 0x87efbf44UL, 0x1c5ce06UL, 0xfad984d3UL, 0xa9c1a5aUL, 0x7a3a3ffdUL, 0xe390c9c4UL, 0x10433673UL, 0xff6d03d1UL, 0x964c5e70UL, 0xf55c8be1UL, 0xe1564618UL, 0xc146d4cdUL},
};

static long f0(unsigned short a0, signed char a1, unsigned char a2);
static unsigned char f1(unsigned short a0, short a1, unsigned long a2);
static long f2(unsigned long a0, unsigned long a1, unsigned char a2);
static long f3(long a0, unsigned char a1, unsigned char a2);
static signed char f4(long a0, unsigned short a1, unsigned long a2);
static short f5(signed char a0, short a1, signed char a2);
static long f6(signed char a0, unsigned char a1, signed char a2);
static short f7(short a0, unsigned long a1, short a2);

static long f0(unsigned short a0, signed char a1, unsigned char a2)
{
    short v0 = (short)0x7fffffffUL;
    short v1 = (short)5;
    unsigned char v2 = (unsigned char)1;
    unsigned char i1, i2, i3, i4;
    if (0x80000000UL) {
        (*p_u8) = (unsigned char)(0x7fffffffUL);
        if (((unsigned short)((-(unsigned short)(0xffffffffUL))) | (unsigned short)(((unsigned short)(g_u16[0]) >> ((t_s8[(((long)(v1))) & 3]) & 15))))) {
            g_u16[2] = (unsigned short)(((unsigned char)(((unsigned short)(((t_s8[(((unsigned short)(0) & (unsigned short)(0xffffU))) & 3]) && (t_u16[((!(unsigned short)(7))) & 3]))) * (unsigned short)(((unsigned short)(g_s16[1]) >= (short)(0x8000U))))) != (signed char)(g_u16[0])));
            a2 = (unsigned char)(((signed char)(g_u16[1]) >= (unsigned long)(((long)(((long)(7) > (long)(g_u16[2]))) == (short)(v1)))));
        } else {
            a0 = (unsigned short)(t_s16[(((unsigned char)(g_u8[1]) & (unsigned char)(v1))) & 3]);
            t_u16[(a2) & 3] = (unsigned short)(((unsigned short)(((((unsigned char)(7) * (unsigned char)(g_u32[1]))) ? (((unsigned char)(a0) ^ (unsigned char)(7))) : (((unsigned short)((*p_u32)))))) / ((unsigned short)(((signed char)(((unsigned short)(t_u8[(((unsigned short)(g_s16[0]) << ((a0) & 15))) & 3]))) < (unsigned short)(v2))) | 1)));
        }
    } else {
        g_u8[3] = (unsigned char)(((unsigned char)(((unsigned short)(((unsigned char)(t_u8[(((short)(g_u16[0]) >> ((v1) & 15))) & 3]) >> ((t_u16[(((unsigned long)(a2) | (unsigned long)(2))) & 3]) & 7))))) - (unsigned char)(((unsigned char)(((unsigned char)(0) >> ((v0) & 7))) / ((unsigned char)(((long)((*p_u8)))) | 1)))));
        (*p_u16) &= (unsigned short)(((long)(g_s32[2]) > (short)(((unsigned char)((*p_u8)) >= (signed char)(t_s32[(((short)(1) >> ((v1) & 15))) & 3])))));
    }
    g_s32[2] = (long)(((unsigned long)(((unsigned short)(g_u8[3]) % ((unsigned short)(((unsigned short)(g_s8[1]) >= (unsigned long)(a2))) | 1)))));
    g_u8[3] += (unsigned char)(((unsigned short)(((unsigned short)((*p_u32)) - (unsigned short)(0x12345UL)))));
    t_u32[(((unsigned short)(g_u32[3]) | (unsigned short)(v1))) & 3] = (unsigned long)(v2);
    a2 = (unsigned char)(((unsigned char)(((128) && (((unsigned long)(g_u16[2]) >> ((g_s8[2]) & 31))))) >> (((*p_u16)) & 7)));
    return (long)(t_u8[(v0) & 3]);
}

static unsigned char f1(unsigned short a0, short a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)5;
    unsigned char i1, i2, i3, i4;
    if (g_u8[2]) {
        t_s8[(((unsigned short)(t_u8[(((a0) ? ((*p_u16)) : (127))) & 3]))) & 3] = (signed char)(((unsigned char)(((long)(((unsigned char)(t_u32[(0x80000000UL) & 3]) * (unsigned char)(v0))) != (unsigned char)(4660))) ^ (unsigned char)(t_s8[(((long)(0xffffffffUL))) & 3])));
        for (i2 = 0; i2 < 1; i2++) {
            t_u8[(((unsigned long)(0xdeadbeefUL) ^ (unsigned long)(v0))) & 3] = (unsigned char)(((short)(t_u8[(((unsigned char)((*p_u8)) | (unsigned char)((*p_u16)))) & 3]) >> ((t_s16[(128) & 3]) & 15)));
            g_s32[1] = (long)(((short)(((signed char)(((unsigned short)(a0))) < (long)(t_u16[(((unsigned short)(0) | (unsigned short)(128))) & 3])))));
        }
    } else {
        if (((unsigned long)(((unsigned long)(0x80000000UL) ^ (unsigned long)(g_u32[2]))) < (unsigned char)(((unsigned char)((*p_u16)) >> ((a1) & 7))))) {
            a1 = (short)(((unsigned char)(g_s16[2]) + (unsigned char)(((((unsigned long)(t_u32[(g_u32[3]) & 3]) + (unsigned long)(0))) ? (((signed char)(a1) > (unsigned short)(g_s32[1]))) : (0xffffffffUL)))));
            t_s16[(((unsigned long)(4660) | (unsigned long)(g_u8[0]))) & 3] = (short)(t_s16[(((unsigned char)(a0) - (unsigned char)(t_s8[(((signed char)(g_s32[1]))) & 3]))) & 3]);
            a2 = (unsigned long)(((unsigned long)(((unsigned short)(((unsigned short)(0xdeadbeefUL) * (unsigned short)(g_u8[1]))) / ((unsigned short)(((g_u8[1]) || (g_s8[0]))) | 1))) | (unsigned long)(v0)));
        } else {
            (*p_u32) = (unsigned long)(((((unsigned short)(((long)(t_s16[(((unsigned long)(a0) | (unsigned long)(2))) & 3]) != (unsigned short)(t_s16[(((t_u32[(((unsigned char)(t_u32[(f0(0x12345UL, 127, t_s8[(((unsigned char)((*p_u16)) | (unsigned char)(128))) & 3])) & 3]) * (unsigned char)(5))) & 3]) && (a0))) & 3]))) >> ((f0(a2, a1, 0xffffffffUL)) & 15))) ? (7) : (127)));
        }
    }
    for (i1 = 0; i1 < 5; i1++) {
        a2 -= (unsigned long)(((unsigned char)((!(unsigned long)(g_u16[1]))) >= (unsigned short)(((unsigned short)(t_s16[(((unsigned char)(a0) / ((unsigned char)(g_s32[1]) | 1))) & 3]) < (signed char)(t_s8[(g_u16[1]) & 3])))));
    }
    if (((unsigned long)(((unsigned char)(t_u32[(((long)((*p_u8)) >> ((128) & 31))) & 3]) & (unsigned char)(t_s8[(f0(0x8000U, t_u16[(a0) & 3], 0x10000UL)) & 3]))) - (unsigned long)(((unsigned char)(0x80000000UL) << ((a1) & 7))))) {
        g_s8[2] = (signed char)((unsigned char)g_s8[2] ^ (unsigned char)(((a1) || (2))));
        g_u32[1] = (unsigned long)(((unsigned char)(((unsigned long)(((unsigned long)(a1))) >> ((((unsigned long)(0xdeadbeefUL) != (signed char)((*p_u8)))) & 31))) * (unsigned char)(((unsigned char)(((unsigned short)(5))) / ((unsigned char)(((t_u32[(((unsigned long)(g_u32[1]) << ((32767) & 31))) & 3]) ? ((*p_u16)) : ((*p_u32)))) | 1)))));
        (void)f0(g_u32[3], ((unsigned short)(v0) * (unsigned short)(g_s32[0])), ((unsigned short)((*p_u8)) - (unsigned short)((*p_u32))));
    } else {
        a0 ^= (unsigned short)(((g_s8[0]) && (((unsigned short)(v0) == (unsigned short)(g_s16[1])))));
        g_u16[3] += (unsigned short)(((unsigned char)(((unsigned char)(128) << ((0xffffffffUL) & 7))) % ((unsigned char)(((unsigned long)(t_s32[(((long)(0x80000000UL) >> ((1) & 31))) & 3]) | (unsigned long)(v0))) | 1)));
    }
    a0 = (unsigned short)(((unsigned long)(((unsigned char)(g_s8[0]) * (unsigned char)(f0(256, 0xffffU, (*p_u16))))) | (unsigned long)(f0(((unsigned short)(0x10000UL) % ((unsigned short)(0xffffffffUL) | 1)), ((unsigned long)(g_u8[3]) == (unsigned long)(t_s16[(((g_u8[3]) ? (0xffffU) : (5))) & 3])), ((unsigned char)(g_s8[0]) * (unsigned char)(g_u8[2]))))));
    p_u32 = &t_u32[(t_s8[(((signed char)(a1) != (short)(256))) & 3]) & 3];
    if (((unsigned char)(((unsigned char)(v0) << ((32767) & 7))) * (unsigned char)(t_u16[(((long)(7) >= (unsigned long)(a2))) & 3]))) {
        a2 = (unsigned long)(((unsigned short)(((((unsigned char)((*p_u32)) << ((v0) & 7))) && (((unsigned short)(a0) & (unsigned short)(a1)))))));
        (void)f0(((unsigned short)(a1) % ((unsigned short)(5) | 1)), a1, ((unsigned char)(0x10000UL) % ((unsigned char)(g_s8[1]) | 1)));
    } else {
        t_s32[(t_s32[(((unsigned char)(t_s8[(t_s8[(((unsigned char)(0x8000U) << ((g_s32[0]) & 7))) & 3]) & 3]) + (unsigned char)(a1))) & 3]) & 3] = (long)(((unsigned short)(((long)(((unsigned char)(t_u8[(((0x12345UL) ? (g_s8[0]) : ((*p_u16)))) & 3]) + (unsigned char)(a1))) >> ((((unsigned short)(g_s32[3]) << ((g_s8[1]) & 15))) & 31))) * (unsigned short)(0xffffU)));
    }
    v0 = (unsigned char)(((unsigned short)(((unsigned long)(((short)(a0))) + (unsigned long)(((unsigned short)(0xffffU) * (unsigned short)(t_u16[(f0(a0, 2, 0x12345UL)) & 3]))))) >> ((g_u16[3]) & 15)));
    return (unsigned char)(((unsigned char)(((unsigned long)((*p_u32)))) * (unsigned char)(((unsigned char)(((unsigned short)(a2) & (unsigned short)(a0))) - (unsigned char)(((unsigned char)(t_s32[(((unsigned long)(3))) & 3]) ^ (unsigned char)(a1)))))));
}

static long f2(unsigned long a0, unsigned long a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)0xffffffffUL;
    unsigned char v1 = (unsigned char)0x12345UL;
    unsigned char v2 = (unsigned char)256;
    unsigned char i1, i2, i3, i4;
    t_u16[(((unsigned long)(t_u8[(((v2) && (255))) & 3]) >> ((t_s16[(((unsigned char)(0) | (unsigned char)(g_s32[0]))) & 3]) & 31))) & 3] = (unsigned short)(g_u8[1]);
    a1 = (unsigned long)(((unsigned char)(((unsigned long)((*p_u32)) >> ((((unsigned short)(t_s32[(((unsigned long)(g_u32[2]) - (unsigned long)(v2))) & 3]) + (unsigned short)(v1))) & 31)))));
    if (3) {
        (*p_u8) = (unsigned char)(g_s16[3]);
        for (i2 = 0; i2 < 1; i2++) {
            g_u32[2] = (unsigned long)(((short)(((short)(((unsigned long)(v2) << ((g_s16[3]) & 31))))) <= (short)(f0(((unsigned long)(t_s32[(((unsigned char)(g_u16[0]) >> ((a0) & 7))) & 3]) - (unsigned long)(g_s8[3])), t_s16[(((unsigned long)(g_u32[1]) >> ((0xffffffffUL) & 31))) & 3], ((t_s8[(((g_s32[1]) || (a0))) & 3]) ? (t_s32[((((*p_u16)) ? (1) : (g_u32[2]))) & 3]) : (v0))))));
            t_s16[(((unsigned char)(t_u16[(((unsigned short)(t_u32[(t_u16[(((unsigned long)(0x7fffffffUL) + (unsigned long)(g_u16[1]))) & 3]) & 3]) ^ (unsigned short)(a0))) & 3]) >> ((t_u8[(((unsigned char)(0x7fffffffUL) < (signed char)(v1))) & 3]) & 7))) & 3] = (short)(((unsigned long)(((unsigned char)(((long)(a2))) << (((~(unsigned char)(t_u16[(t_s32[(((short)(v2) == (unsigned char)((*p_u32)))) & 3]) & 3]))) & 7))) ^ (unsigned long)(v2)));
        }
    } else {
        p_u16 = &t_u16[(t_u8[(((long)(g_s32[0]) <= (unsigned long)(g_u8[0]))) & 3]) & 3];
        v1 = (unsigned char)(((0x7fffffffUL) ? (((unsigned short)(((unsigned short)(0x80000000UL) + (unsigned short)(t_s32[(t_u8[(0xffffffffUL) & 3]) & 3]))) - (unsigned short)(a2))) : (((unsigned short)(a0) * (unsigned short)(0x12345UL)))));
    }
    v2 = (unsigned char)(((((unsigned char)(t_u8[(g_s8[2]) & 3]) % ((unsigned char)(((unsigned char)(a1) / ((unsigned char)(a0) | 1))) | 1))) ? (g_u8[1]) : (((signed char)(((t_s16[(((t_s32[(((long)(0x8000U) >> ((127) & 31))) & 3]) && ((*p_u32)))) & 3]) && (0x8000U))) >> ((((unsigned char)(v2))) & 7)))));
    if (t_u16[(0x12345UL) & 3]) {
        p_u32 = &t_u32[(((unsigned long)(v2) + (unsigned long)(g_u32[3]))) & 3];
    } else {
        g_u32[3] = (unsigned long)(((((((255) ? (a0) : (a1))) || (((short)(a1) >> ((0x80000000UL) & 15))))) && (((unsigned short)(((short)(a1))) % ((unsigned short)(f0(v2, a1, g_s16[2])) | 1)))));
        (*p_u32) = (unsigned long)((((((*p_u8)) ? (((unsigned long)(a1) ^ (unsigned long)(g_s32[2]))) : ((-(unsigned char)((*p_u32)))))) ? (((short)(((long)(5) == (signed char)(t_u32[(((unsigned short)(g_u32[3]) | (unsigned short)(g_u16[2]))) & 3]))) >> ((((unsigned short)(4660) >> ((g_s32[1]) & 15))) & 15))) : (((unsigned long)(f1(g_u32[3], t_s8[(((unsigned char)(1) ^ (unsigned char)(a0))) & 3], 0))))));
    }
    t_u16[(0) & 3] = (unsigned short)(t_s32[(f0((*p_u32), a2, a0)) & 3]);
    (void)f0(a1, ((signed char)(a2) >> ((g_s32[2]) & 7)), ((unsigned short)(t_s8[(((short)(t_s16[(((unsigned short)(127) < (long)(g_s16[0]))) & 3]))) & 3]) * (unsigned short)(a2)));
    return (long)(((unsigned long)(g_u16[1]) | (unsigned long)(((128) ? (((unsigned short)((*p_u8)) * (unsigned short)(g_u8[1]))) : (((unsigned char)(v2) >> ((g_u32[3]) & 7)))))));
}

static long f3(long a0, unsigned char a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)2;
    unsigned short v1 = (unsigned short)0x8000U;
    unsigned short v2 = (unsigned short)255;
    unsigned char i1, i2, i3, i4;
    g_s16[3] = (short)((unsigned short)g_s16[3] + (unsigned short)(((((unsigned long)(g_u8[1]))) ? (((unsigned short)(g_u16[3]) - (unsigned short)(g_u32[3]))) : (((unsigned short)(g_s8[3]) | (unsigned short)(g_s16[3]))))));
    return (long)(a1);
}

static signed char f4(long a0, unsigned short a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)2;
    unsigned long v1 = (unsigned long)32767;
    unsigned long v2 = (unsigned long)4660;
    unsigned long v3 = (unsigned long)4660;
    unsigned char i1, i2, i3, i4;
    if (t_s16[(((unsigned long)(g_u32[0]) - (unsigned long)(t_s32[(((unsigned char)(v2) >> ((4660) & 7))) & 3]))) & 3]) {
        v0 &= (unsigned char)(((unsigned short)(((unsigned short)(g_u32[1]))) | (unsigned short)(((unsigned short)(1) + (unsigned short)((*p_u16))))));
    } else {
        a0 = (long)((unsigned long)a0 + (unsigned long)(((short)(a0))));
    }
    v0 ^= (unsigned char)((~(unsigned char)(a1)));
    (*p_u8) = (unsigned char)(((signed char)(f0(((unsigned long)(v1) | (unsigned long)(7)), (*p_u32), ((unsigned char)(0x8000U) - (unsigned char)(t_s16[(v1) & 3]))))));
    return (signed char)((*p_u32));
}

static short f5(signed char a0, short a1, signed char a2)
{
    short v0 = (short)0;
    unsigned char v1 = (unsigned char)0x7fffffffUL;
    long v2 = (long)32767;
    unsigned char i1, i2, i3, i4;
    t_u16[(((signed char)(t_u32[(((unsigned short)(g_s8[2]) * (unsigned short)(v1))) & 3]) >> ((a1) & 7))) & 3] |= (unsigned short)(t_u16[(f0(g_s32[3], a2, v1)) & 3]);
    t_s8[(g_s16[2]) & 3] = (signed char)((*p_u32));
    for (i1 = 0; i1 < 5; i1++) {
        a1 = (short)(t_u8[(f2(a2, t_s8[(32767) & 3], 1)) & 3]);
        for (i2 = 0; i2 < 3; i2++) {
            t_u16[(((unsigned short)(t_s8[(((unsigned short)(a1))) & 3]) % ((unsigned short)(0xdeadbeefUL) | 1))) & 3] = (unsigned short)((*p_u32));
            g_s8[2] = (signed char)(((long)(((unsigned char)(((unsigned long)(256) == (short)(0x12345UL))) / ((unsigned char)(((short)(v1) > (short)(g_u32[3]))) | 1))) >> ((((unsigned char)(((signed char)(1) != (unsigned char)(a0))) << ((((unsigned char)(0xdeadbeefUL))) & 7))) & 31)));
            v1 = (unsigned char)(((unsigned long)(((long)(f3(32767, 0x8000U, 0x80000000UL)) >> ((((unsigned short)(t_u16[(((long)(v1) == (long)(v1))) & 3]) != (short)(v0))) & 31))) + (unsigned long)(((unsigned char)(f4(v1, 128, g_u32[3])) << ((((short)((*p_u16)) >= (unsigned short)(v2))) & 7)))));
        }
    }
    (void)f1(g_u32[2], (*p_u8), ((unsigned char)(g_u16[1]) | (unsigned char)(v0)));
    a0 = (signed char)(((unsigned short)(256)));
    p_u8 = &t_u8[(t_u8[(((long)(t_s8[(a1) & 3]) >> ((0x80000000UL) & 31))) & 3]) & 3];
    t_s32[(((unsigned char)(0x12345UL) * (unsigned char)(0x8000U))) & 3] = (long)(((unsigned char)(((signed char)(((unsigned short)(v1) / ((unsigned short)(a2) | 1))) == (unsigned long)(t_s16[(((unsigned short)(g_u8[1]) / ((unsigned short)(0xffffU) | 1))) & 3]))) | (unsigned char)(g_s16[0])));
    return (short)(((unsigned char)(((unsigned long)(32767))) * (unsigned char)(((unsigned long)(((g_u16[0]) && (g_s16[0]))) ^ (unsigned long)(((signed char)(a0) <= (unsigned char)(v0)))))));
}

static long f6(signed char a0, unsigned char a1, signed char a2)
{
    unsigned long v0 = (unsigned long)0;
    unsigned long v1 = (unsigned long)127;
    unsigned char v2 = (unsigned char)1;
    unsigned char i1, i2, i3, i4;
    a0 = (signed char)((unsigned char)a0 ^ (unsigned char)((!(unsigned char)(a0))));
    (*p_u16) -= (unsigned short)(f5(0x7fffffffUL, ((unsigned short)(v0) - (unsigned short)(g_u8[0])), ((long)(g_s32[0]))));
    g_s32[1] = (long)(f0(128, f1(((a2) ? (1) : (t_s16[(((unsigned char)(a2) ^ (unsigned char)(g_s16[3]))) & 3])), (~(unsigned char)(0xffffffffUL)), ((unsigned char)(g_s8[1]) <= (long)(v1))), ((unsigned short)(t_s8[(((unsigned long)(g_u16[0]) + (unsigned long)(128))) & 3]) & (unsigned short)(f5(g_u16[0], (*p_u8), t_u16[(f0((*p_u8), g_u16[0], a1)) & 3])))));
    return (long)(((unsigned long)((*p_u32))));
}

static short f7(short a0, unsigned long a1, short a2)
{
    signed char v0 = (signed char)32767;
    unsigned char v1 = (unsigned char)2;
    unsigned short v2 = (unsigned short)2;
    signed char v3 = (signed char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        v0 = (signed char)((unsigned char)v0 - (unsigned char)(((unsigned short)(((unsigned long)(g_s16[1]) >> ((g_u8[1]) & 31))) % ((unsigned short)(((unsigned long)((*p_u8)))) | 1))));
        for (i2 = 0; i2 < 4; i2++) {
            (*p_u8) = (unsigned char)(255);
            (*p_u32) = (unsigned long)(((unsigned short)(((unsigned char)(((unsigned short)(t_s8[(((unsigned char)(a1) | (unsigned char)(t_s8[(t_u32[(t_u32[((!(unsigned char)(v3))) & 3]) & 3]) & 3]))) & 3]) << (((*p_u8)) & 15))) / ((unsigned char)(((g_u8[0]) ? (2) : (v1))) | 1))) * (unsigned short)(((unsigned char)(((short)(g_u32[3]) > (signed char)(g_u32[2]))) * (unsigned char)(((unsigned short)(g_s32[3]) >> ((v2) & 15)))))));
            (*p_u8) = (unsigned char)(((unsigned char)(v3) / ((unsigned char)(((f6(v3, 256, 5)) ? (128) : (32767))) | 1)));
        }
        p_u32 = &t_u32[(((unsigned char)(g_s32[1]))) & 3];
    }
    return (short)(((unsigned long)(((unsigned char)(((unsigned short)(v3) * (unsigned short)(g_u8[3]))) << ((((signed char)(a2) >> ((t_u32[(((unsigned long)(v1) + (unsigned long)(7))) & 3]) & 7))) & 7))) == (short)(v3)));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (signed char)fz_in[j][1], (unsigned char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (short)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (unsigned long)fz_in[j][7], (unsigned char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((long)fz_in[j][9], (unsigned char)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((long)fz_in[j][12], (unsigned short)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (short)fz_in[j][16], (signed char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (unsigned char)fz_in[j][19], (signed char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((short)fz_in[j][21], (unsigned long)fz_in[j][22], (short)fz_in[j][23]);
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
