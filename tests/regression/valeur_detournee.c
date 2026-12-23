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
    {0x80007926UL, 0x699fUL, 0xd71fUL, 0x7fff5961UL, 0x7fff3579UL, 0x436dUL, 0x1ff3cUL, 0x1d4a6UL, 0xec55UL, 0x29c0UL, 0x31f4UL, 0xb9bfUL, 0x4e2bUL, 0xde75UL, 0x1e0c8UL, 0x45beUL, 0xbe12UL, 0x6b56UL, 0x4c75UL, 0xc747UL, 0x4786UL, 0xa2daUL, 0xdead3e12UL, 0xdcdcUL},
    {0xa0abUL, 0x675eUL, 0x1427dUL, 0x3b1UL, 0x1470cUL, 0xf277UL, 0x8acaUL, 0x4183UL, 0x5183UL, 0xffffe48dUL, 0x1d5e0UL, 0xaf11UL, 0x5f7dUL, 0xe03dUL, 0x1f747UL, 0x9ea5UL, 0xe7efUL, 0x17b8aUL, 0xb31fUL, 0x6a1aUL, 0x9ca6UL, 0x7a5dUL, 0xf8c4UL, 0x34f3UL},
    {0x203cUL, 0x851eUL, 0xc80UL, 0xadd9UL, 0x44d8UL, 0x7153UL, 0x518dUL, 0x795fUL, 0x9345UL, 0x296UL, 0x9fd1UL, 0xe28eUL, 0x97b9UL, 0x74eUL, 0x3cb3UL, 0xffffa12eUL, 0x8361UL, 0x1123UL, 0xffff080eUL, 0x1842UL, 0xebefUL, 0x160bUL, 0x1f7fdUL, 0xc002UL},
    {0x45aaUL, 0x80000b09UL, 0xa0d8UL, 0x8ad4UL, 0x80000907UL, 0x19383UL, 0xb171UL, 0x219dUL, 0x283cUL, 0x17d5dUL, 0x6533UL, 0x80002383UL, 0x5f2bUL, 0x1d94eUL, 0xbdd6UL, 0xdf34UL, 0x1720UL, 0x340fUL, 0xc31bUL, 0x80007477UL, 0x4592UL, 0x2a30UL, 0xfd78UL, 0xb1bdUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x226ca98cUL, 0x30e9300dUL, 0x4b6ee21bUL, 0xad4f4ecaUL, 0xe22912f4UL, 0xf4ac1fe6UL, 0x1011f066UL, 0x7d905347UL, 0x5f576274UL, 0xdcd5611aUL, 0x4a2c5c8aUL, 0xf7ec4fd3UL, 0x273168ecUL, 0x8aadc1eaUL, 0x516864ccUL, 0x3e75e772UL, 0x45382ca7UL, 0x1d570772UL, 0xbc703c97UL, 0xb8bb098aUL, 0x6c2e5bc7UL, 0xcc10f5dcUL, 0x9d1f3ff3UL, 0xf9ab56a8UL, 0xe7012e22UL, 0x65394978UL, 0x36619e2bUL, 0x7be24430UL, 0x30f509baUL, 0x34c660a8UL, 0x7bfb75daUL, 0x8ea7da9fUL, 0xdabecfd5UL, 0xdbcd5803UL, 0xa862038aUL, 0xcf617c9cUL, 0x897cfd30UL, 0x30dfdeaaUL, 0xed352716UL, 0xfcfe09b5UL, 0x9935af5bUL, 0x231bfefeUL, 0x68867d75UL, 0xcbfc9dedUL, 0xba990392UL, 0x82631492UL, 0xfba4941fUL, 0xa83cfc72UL},
    {0x2b96a6e7UL, 0x5f63722dUL, 0x2e0bea6UL, 0x915b9ecaUL, 0xee6378ddUL, 0x3d1341f9UL, 0x2c676374UL, 0x4647a778UL, 0x96070010UL, 0x10c60a23UL, 0x7ea3574cUL, 0x1aaa9924UL, 0xe229a4baUL, 0x74c9c0acUL, 0x8afc095aUL, 0x11f3ab2UL, 0x75598820UL, 0x1481ba80UL, 0x53602c6eUL, 0xbf162680UL, 0x44728604UL, 0x9c380051UL, 0xb630a260UL, 0x4d712b91UL, 0x5f77f66aUL, 0xe671f698UL, 0x78ceab12UL, 0x48400e4UL, 0xfe0b8c80UL, 0xd5ccf01UL, 0x37b4d1b9UL, 0x8b944f8dUL, 0xf851ae4cUL, 0x53a8dfa5UL, 0x7efcfca0UL, 0xf6d9e9c7UL, 0xe24f4544UL, 0x99c35f1dUL, 0x15c484d7UL, 0xe9523d6cUL, 0x692355fdUL, 0xb838ac6dUL, 0x49db4af0UL, 0xb6797aeUL, 0x4232c312UL, 0xbb1242ffUL, 0x5b9a4b5bUL, 0xd0567813UL},
    {0x442d06b2UL, 0x7aef420cUL, 0x22dacbc5UL, 0x43b62787UL, 0x72b922e0UL, 0xe016fbadUL, 0x6aa527b9UL, 0x54fab2baUL, 0xa46dc9a0UL, 0xf10319b0UL, 0xf4a07d30UL, 0x427aacd1UL, 0xac438aafUL, 0xb0beb5edUL, 0x5c252dacUL, 0x40589e99UL, 0x74a098edUL, 0x61507308UL, 0x5facbd3fUL, 0x614f2d89UL, 0x6a1c36b2UL, 0x75be4853UL, 0x846a0739UL, 0x34a55deaUL, 0xd4634b59UL, 0x23fb72e0UL, 0x933542b3UL, 0xec9ef8b6UL, 0x772a26c6UL, 0x41a3eeUL, 0xc06a85c4UL, 0x6995eb04UL, 0xc2f6b3bbUL, 0xd2bd97aUL, 0x8f291a61UL, 0xbb6e16bUL, 0xf4b3f55bUL, 0xcf71782UL, 0xbe432595UL, 0x49de2afbUL, 0xa71d9d32UL, 0xc70d1cfUL, 0x76c532bbUL, 0x2a0f63fbUL, 0xe4cbecfeUL, 0xb7f8b841UL, 0x1667cb83UL, 0x17f08710UL},
    {0x6d9c6a00UL, 0xab316b8cUL, 0x83bb419dUL, 0xfb88fa3eUL, 0x44421f7bUL, 0xaf308427UL, 0xd7ed51a8UL, 0x3972549UL, 0x4e0c169cUL, 0xed04d5UL, 0x35150116UL, 0x41b250c1UL, 0x54995ca6UL, 0xebcbca92UL, 0xe597afc3UL, 0x125f1ae3UL, 0xa18bbad3UL, 0x9e5c71edUL, 0xd4459dcbUL, 0x224f1917UL, 0x780f1de5UL, 0x55c787d2UL, 0xa1381629UL, 0x85852e40UL, 0xd309f308UL, 0xd5dfd320UL, 0xdf3f8a27UL, 0xe1ff170aUL, 0xf5f8384aUL, 0x902910daUL, 0xd9fc90ceUL, 0x17a39ce5UL, 0xa0ed7aafUL, 0x3679ffbbUL, 0x4cbee70dUL, 0x9cd9d2e2UL, 0x43e8b29aUL, 0xf575d440UL, 0x3b25d90aUL, 0xe172bc35UL, 0xa108f90fUL, 0xd4a9b97dUL, 0xb8c13a3bUL, 0xaea20fccUL, 0x7734f0efUL, 0x3f610f7eUL, 0xdad6bcbeUL, 0x786b4b08UL},
};

static unsigned short f0(short a0, short a1, signed char a2);
static unsigned char f1(signed char a0, short a1, short a2);
static long f2(unsigned short a0, unsigned char a1, unsigned short a2);
static short f3(unsigned short a0, unsigned char a1, unsigned char a2);
static unsigned long f4(unsigned long a0, unsigned char a1, unsigned short a2);
static unsigned char f5(signed char a0, short a1, unsigned long a2);
static unsigned short f6(unsigned char a0, long a1, unsigned char a2);
static long f7(unsigned short a0, signed char a1, short a2);

static unsigned short f0(short a0, short a1, signed char a2)
{
    long v0 = (long)32767;
    short v1 = (short)255;
    short v2 = (short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    g_u8[2] |= (unsigned char)(((unsigned char)(((signed char)((*p_u32)) == (signed char)(0x10000UL))) * (unsigned char)(((signed char)(a0) >> (((*p_u16)) & 7)))));
    t_u16[(((unsigned long)((*p_u32)) & (unsigned long)(t_s16[(((t_u16[(t_s8[(((signed char)(0xffffffffUL))) & 3]) & 3]) && (v0))) & 3]))) & 3] = (unsigned short)(((((unsigned long)(((unsigned short)(0xffffffffUL) ^ (unsigned short)(g_s8[2]))) ^ (unsigned long)(((unsigned long)(g_s16[3]) >> ((v1) & 31))))) || (g_s8[2])));
    v0 = (long)(g_s16[2]);
    (*p_u8) = (unsigned char)(((a0) || (g_u32[2])));
    p_u32 = &t_u32[(((long)(v0))) & 3];
    return (unsigned short)(((long)(((7) || (((unsigned short)(t_u8[((*p_u32)) & 3]) & (unsigned short)(g_s32[3])))))));
}

static unsigned char f1(signed char a0, short a1, short a2)
{
    long v0 = (long)32767;
    unsigned long v1 = (unsigned long)1;
    unsigned short v2 = (unsigned short)0;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)(g_u8[0]) + (unsigned long)(a1))) {
        if (((short)(((unsigned char)(g_u16[3]) * (unsigned char)(a1))) <= (short)(((unsigned long)(t_s16[(((unsigned char)(g_u32[1]) ^ (unsigned char)(t_s32[(((unsigned short)(a1) ^ (unsigned short)(0x10000UL))) & 3]))) & 3]) - (unsigned long)(t_u8[(f0(g_s16[0], g_s32[0], 1)) & 3]))))) {
            a2 = (short)(4660);
            a1 = (short)(((unsigned long)(((unsigned char)(v2) & (unsigned char)(v1))) ^ (unsigned long)(((unsigned char)(((unsigned short)(a0) | (unsigned short)(a1)))))));
        } else {
            t_u16[(((unsigned long)(t_u16[(((unsigned short)(t_u16[(((unsigned char)((*p_u32)) % ((unsigned char)(a1) | 1))) & 3]) >> ((v0) & 15))) & 3]) << ((v2) & 31))) & 3] = (unsigned short)(((unsigned short)(((unsigned short)(((unsigned char)(t_s16[(32767) & 3]) != (unsigned long)(g_u16[2]))) ^ (unsigned short)(((unsigned long)(5) > (long)(a0))))) <= (signed char)(((signed char)(f0(g_u8[3], t_u8[(((unsigned short)(a1) * (unsigned short)(0))) & 3], t_u16[(((unsigned short)(t_s32[(((unsigned short)(t_u8[(1) & 3]) <= (long)(v0))) & 3]) + (unsigned short)((*p_u8)))) & 3])) >> ((((unsigned short)(a2))) & 7)))));
        }
        for (i2 = 0; i2 < 3; i2++) {
            t_s8[(g_s16[3]) & 3] = (signed char)(((unsigned short)(((unsigned long)(((unsigned long)(g_u32[2]) - (unsigned long)(t_s16[(g_s8[0]) & 3]))) | (unsigned long)(g_s8[1]))) * (unsigned short)(((unsigned short)(((signed char)(5))) * (unsigned short)(((unsigned char)(v0) >= (unsigned char)(v2)))))));
        }
    } else {
        v2 = (unsigned short)((!(unsigned short)(((((signed char)(g_s32[0]) >> ((0x80000000UL) & 7))) ? (((unsigned short)(t_u16[(((unsigned short)(2) * (unsigned short)((*p_u32)))) & 3]) * (unsigned short)(g_s16[0]))) : (f0(t_u32[(256) & 3], a2, a2))))));
        g_u32[2] = (unsigned long)(f0(0x80000000UL, ((unsigned short)(((unsigned char)(0xdeadbeefUL) << ((v0) & 7))) & (unsigned short)(((unsigned char)(t_s16[(((long)(127) >> ((0x8000U) & 31))) & 3]) % ((unsigned char)(0x10000UL) | 1)))), ((unsigned short)(((unsigned char)(0x12345UL) <= (long)(a1))) ^ (unsigned short)(((unsigned short)(128) / ((unsigned short)(7) | 1))))));
    }
    if (a2) {
        v0 = (long)((unsigned long)v0 + (unsigned long)(((unsigned short)(((unsigned char)(g_s8[3]) / ((unsigned char)(g_s16[0]) | 1))) * (unsigned short)(((long)(255))))));
        a0 = (signed char)(((signed char)(f0(((unsigned char)(g_u8[3]) > (unsigned long)((*p_u32))), ((unsigned long)(256) >> ((v0) & 31)), ((unsigned short)(g_s8[1])))) >> ((((unsigned long)(((signed char)(v0))) + (unsigned long)(t_s8[((!(unsigned short)(a0))) & 3]))) & 7)));
    } else {
        p_u16 = &t_u16[(v0) & 3];
        (void)f0(((unsigned char)(0x80000000UL) << ((t_s8[((((*p_u8)) ? ((*p_u8)) : (a0))) & 3]) & 7)), ((unsigned short)(a2)), ((g_s32[3]) || (v1)));
    }
    g_u8[3] ^= (unsigned char)(((unsigned long)(3) & (unsigned long)((*p_u16))));
    g_u16[2] = (unsigned short)(f0(((unsigned char)(5) & (unsigned char)(((signed char)((*p_u32))))), ((unsigned short)(((short)(v2) != (unsigned long)(g_u32[1]))) - (unsigned short)(((unsigned short)(t_u32[(((unsigned long)(0xdeadbeefUL) >> (((*p_u16)) & 31))) & 3]) * (unsigned short)(t_s16[(((unsigned long)(4660) - (unsigned long)(a0))) & 3])))), ((unsigned char)(((unsigned short)(v1) - (unsigned short)(g_u32[3]))) + (unsigned char)(((unsigned long)(g_s8[0]) - (unsigned long)((*p_u16)))))));
    (void)f0(g_u32[3], ((unsigned char)((*p_u32)) * (unsigned char)(t_u8[(((unsigned char)(t_u8[(((signed char)((*p_u8)))) & 3]) & (unsigned char)(a0))) & 3])), v1);
    return (unsigned char)(((unsigned char)(v1) ^ (unsigned char)(((long)(((unsigned short)(a1) << ((g_s16[2]) & 15)))))));
}

static long f2(unsigned short a0, unsigned char a1, unsigned short a2)
{
    long v0 = (long)0x12345UL;
    unsigned long v1 = (unsigned long)5;
    unsigned char v2 = (unsigned char)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)(t_u8[(((unsigned short)(0x10000UL) + (unsigned short)((*p_u16)))) & 3]) >> ((((signed char)(a1) >= (short)(g_s16[2]))) & 31))) {
        t_s8[(t_s16[((!(unsigned char)(a2))) & 3]) & 3] = (signed char)(((unsigned char)(((unsigned char)(g_u16[0]) & (unsigned char)(t_u8[(((signed char)(7) >> (((*p_u32)) & 7))) & 3]))) >> (((~(unsigned char)(((signed char)((*p_u16)) >> ((t_u8[(a0) & 3]) & 7))))) & 7)));
        if ((*p_u8)) {
            a2 = (unsigned short)(((unsigned short)(t_u32[(((unsigned short)(v1) | (unsigned short)(t_s16[(((unsigned long)(3) > (long)(t_s16[(7) & 3]))) & 3]))) & 3]) << ((((short)(((0xdeadbeefUL) ? (5) : (g_s32[0]))) == (unsigned long)(g_s32[2]))) & 15)));
        } else {
            t_s16[(((unsigned short)((*p_u16)) / ((unsigned short)(v1) | 1))) & 3] = (short)(t_u32[(((unsigned char)(g_u8[0]) > (unsigned short)(g_u8[0]))) & 3]);
        }
        for (i2 = 0; i2 < 2; i2++) {
            g_u16[2] = (unsigned short)(((unsigned long)(((unsigned char)(((signed char)(g_s8[1]))) >> ((t_s16[(((unsigned short)(0) >> ((0xffffU) & 15))) & 3]) & 7))) | (unsigned long)(g_u16[0])));
            g_s16[1] = (short)(a0);
            v2 = (unsigned char)(((unsigned short)(((a1) && (((unsigned long)(t_s8[(v1) & 3]) + (unsigned long)(g_s8[0]))))) * (unsigned short)(((unsigned char)(((unsigned char)(g_s8[2]) > (short)(g_s32[0]))) >> ((((unsigned short)((*p_u16)) == (unsigned long)(g_u8[1]))) & 7)))));
        }
    } else {
        a1 = (unsigned char)(4660);
        g_u16[2] = (unsigned short)(((unsigned short)(((unsigned char)(a2) * (unsigned char)(32767)))));
    }
    a2 = (unsigned short)(((unsigned short)(((unsigned short)(f0(a2, v2, t_u32[(((unsigned long)(t_s16[(((unsigned long)((*p_u16)) | (unsigned long)(a2))) & 3]) < (long)(t_s16[(((unsigned long)(g_u16[1]) & (unsigned long)(g_u32[1]))) & 3]))) & 3])) * (unsigned short)(3))) | (unsigned short)(((unsigned short)(((unsigned short)(v1) * (unsigned short)(127))) >> ((((unsigned char)(g_s8[1]) * (unsigned char)((*p_u16)))) & 15)))));
    return (long)(((unsigned char)(((unsigned short)(((unsigned char)(g_u8[3]) << ((g_s16[3]) & 7))) & (unsigned short)(((signed char)(4660))))) >> ((((short)(((unsigned short)(32767) >> ((g_u16[3]) & 15))) >> ((t_s16[(((unsigned long)(g_u8[0]))) & 3]) & 15))) & 7)));
}

static short f3(unsigned short a0, unsigned char a1, unsigned char a2)
{
    long v0 = (long)4660;
    unsigned short v1 = (unsigned short)127;
    unsigned char i1, i2, i3, i4;
    g_u8[2] = (unsigned char)(g_u32[3]);
    p_u32 = &t_u32[(t_s8[(((32767) && (g_s16[1]))) & 3]) & 3];
    (void)f0(1, a1, ((unsigned short)(a0) << ((g_s16[2]) & 15)));
    (void)f0(g_s32[0], f0(g_u8[1], g_u32[1], 127), a0);
    g_s8[2] = (signed char)(((t_u32[((~(unsigned short)(v0))) & 3]) || (((unsigned short)(32767) + (unsigned short)(((unsigned long)(0) >= (long)(g_u8[3])))))));
    a1 = (unsigned char)(((unsigned short)(((unsigned short)(((unsigned short)(5) | (unsigned short)(v1))) | (unsigned short)(((signed char)(g_u16[3]))))) ^ (unsigned short)(((unsigned char)(((unsigned char)(0xdeadbeefUL) - (unsigned char)(a2))) - (unsigned char)(((unsigned char)(v0) & (unsigned char)((*p_u32))))))));
    return (short)(((((unsigned short)(g_s8[1]) / ((unsigned short)((!(unsigned long)(0))) | 1))) ? (((((signed char)(g_u8[0]) >> ((v0) & 7))) ? (g_s32[0]) : (((unsigned short)(t_u8[((!(unsigned char)(t_s8[(((unsigned long)(0xffffU) >> ((255) & 31))) & 3]))) & 3]) & (unsigned short)((*p_u16)))))) : (255)));
}

static unsigned long f4(unsigned long a0, unsigned char a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)256;
    unsigned short v1 = (unsigned short)0xffffffffUL;
    unsigned long v2 = (unsigned long)4660;
    unsigned long v3 = (unsigned long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    g_u16[3] = (unsigned short)(t_s32[(((unsigned long)(255) << ((t_s8[(((signed char)(v2) < (signed char)(t_s16[((~(unsigned long)(a1))) & 3]))) & 3]) & 31))) & 3]);
    v1 = (unsigned short)(((unsigned short)(((unsigned long)(f3(0x12345UL, (*p_u8), g_s8[1])) ^ (unsigned long)(((unsigned long)(v3))))) == (unsigned short)(v3)));
    if (((unsigned short)(g_u16[0]) & (unsigned short)(f3(0x12345UL, 0xffffffffUL, t_u16[(((unsigned char)(32767) - (unsigned char)(a2))) & 3])))) {
        g_u16[1] = (unsigned short)(((unsigned short)(((unsigned long)(t_s16[(((unsigned char)(a2) < (signed char)(g_u16[3]))) & 3]))) / ((unsigned short)(((short)(((unsigned short)(32767))) <= (unsigned short)(((long)(g_u32[0]))))) | 1)));
        for (i2 = 0; i2 < 4; i2++) {
            t_s32[(((short)(t_s8[(f0(v0, t_s32[((((*p_u16)) || ((*p_u16)))) & 3], v2)) & 3]))) & 3] = (long)(t_s16[((~(unsigned long)(g_u8[0]))) & 3]);
            v2 = (unsigned long)(((unsigned short)(((unsigned char)(((unsigned short)(g_u8[0]) % ((unsigned short)(g_u16[2]) | 1))) >> ((((unsigned short)(1) - (unsigned short)(0xdeadbeefUL))) & 7))) >> ((((short)(t_u8[(((a0) || (g_u16[0]))) & 3]) >> ((((unsigned short)(1) ^ (unsigned short)(t_u16[(((short)(v3) < (unsigned long)(g_u32[3]))) & 3]))) & 15))) & 15)));
        }
        t_s8[(((unsigned short)((*p_u16)))) & 3] = (signed char)(((unsigned long)(t_s16[(((unsigned char)(a2) * (unsigned char)(a2))) & 3]) | (unsigned long)(((unsigned long)(g_u32[2]) <= (unsigned short)(((unsigned char)(0x80000000UL) & (unsigned char)(g_s8[2])))))));
    } else {
        a1 = (unsigned char)(((unsigned long)(((unsigned long)(((signed char)(t_s8[(f3(a2, g_u32[1], g_u8[2])) & 3]) != (signed char)(g_s8[3]))) + (unsigned long)(((unsigned short)(2) | (unsigned short)(t_u16[(((long)(0xffffU) >> ((g_s8[1]) & 31))) & 3]))))) | (unsigned long)(((0xffffffffUL) ? (((unsigned short)(g_s16[2]) << ((0xffffU) & 15))) : (((long)(2) <= (signed char)(g_s8[0])))))));
        for (i2 = 0; i2 < 4; i2++) {
            t_u32[(255) & 3] = (unsigned long)(((unsigned char)((!(unsigned short)(((unsigned short)(t_s32[(((unsigned short)((*p_u16)) % ((unsigned short)(1) | 1))) & 3]) ^ (unsigned short)(t_s8[(((unsigned long)(g_s8[0]) >> ((v3) & 31))) & 3]))))) % ((unsigned char)(256) | 1)));
            g_s8[2] = (signed char)((~(unsigned short)(((unsigned short)(((unsigned char)(t_u16[(((unsigned short)(t_s16[(((unsigned char)(t_u32[(((unsigned char)(a1) >> ((t_s16[(((unsigned char)(a0) | (unsigned char)(v1))) & 3]) & 7))) & 3]) + (unsigned char)(v2))) & 3]) + (unsigned short)(a1))) & 3]) - (unsigned char)(v1))) * (unsigned short)(((unsigned long)(0x80000000UL) | (unsigned long)(a1)))))));
            a1 = (unsigned char)(((signed char)(((unsigned short)(((0x10000UL) ? (0x10000UL) : (g_s16[1]))) ^ (unsigned short)(((signed char)(t_u32[(((unsigned long)(g_u8[2]) & (unsigned long)(g_u32[1]))) & 3]))))) <= (unsigned char)(0x8000U)));
        }
    }
    v0 = (unsigned char)(((unsigned char)(((signed char)(((unsigned long)(5) + (unsigned long)(t_u16[(((unsigned short)(g_u32[3]) & (unsigned short)(v3))) & 3]))))) * (unsigned char)(((long)(a1) >> ((((unsigned char)((*p_u32)) >> ((t_u8[(((unsigned long)(32767) ^ (unsigned long)(t_s8[(3) & 3]))) & 3]) & 7))) & 31)))));
    t_u16[(((unsigned short)(t_s8[(((unsigned char)(256))) & 3]) >> ((g_s8[3]) & 15))) & 3] = (unsigned short)(g_u32[0]);
    if (t_u32[(((short)(a2))) & 3]) {
        g_u8[3] = (unsigned char)((*p_u32));
        for (i2 = 0; i2 < 5; i2++) {
            t_u8[(a1) & 3] = (unsigned char)(a2);
            g_s16[3] = (short)(((unsigned short)(((((unsigned short)(v3) + (unsigned short)(t_u16[(t_s32[(((unsigned char)((*p_u16)) ^ (unsigned char)(7))) & 3]) & 3]))) && (((unsigned char)(t_s32[(((unsigned short)(a0) * (unsigned short)(g_s16[1]))) & 3]) | (unsigned char)(g_u8[3]))))) >> ((((unsigned char)(((unsigned long)(t_u8[(((unsigned short)(g_s16[0]) - (unsigned short)(0))) & 3]) + (unsigned long)(1))) / ((unsigned char)(((unsigned short)(255) % ((unsigned short)(7) | 1))) | 1))) & 15)));
            g_s16[0] = (short)(((((g_u16[1]) && (f3((*p_u16), 0x12345UL, g_s16[2])))) ? (32767) : (((long)(((unsigned short)((*p_u32)) * (unsigned short)(v2))) <= (short)(g_u16[2])))));
        }
        t_s16[(((long)(t_u16[(a1) & 3]) >= (signed char)(256))) & 3] = (short)((unsigned short)t_s16[(((long)(t_u16[(a1) & 3]) >= (signed char)(256))) & 3] & (unsigned short)(g_s32[3]));
    } else {
        v3 = (unsigned long)(((unsigned short)(((((unsigned char)(2) >> ((a0) & 7))) ? (f3(255, a2, 4660)) : (g_u8[2]))) >= (short)(((signed char)(((3) && (32767))) >= (long)(v3)))));
        if (((unsigned short)(((unsigned char)(g_s32[2]) & (unsigned char)((*p_u32)))) | (unsigned short)(((unsigned short)(0xffffffffUL) * (unsigned short)((*p_u8)))))) {
            t_s16[(((unsigned short)(g_s16[1]) / ((unsigned short)(t_u16[(((unsigned short)(g_u32[3]) | (unsigned short)(0x10000UL))) & 3]) | 1))) & 3] = (short)(((unsigned char)(0x8000U) - (unsigned char)(((short)(((unsigned long)(t_u16[(t_s32[(v3) & 3]) & 3]) + (unsigned long)(v2))) >> ((((unsigned char)(g_u8[3]) % ((unsigned char)(v3) | 1))) & 15)))));
        } else {
            g_s16[2] = (short)(g_s32[0]);
        }
    }
    (void)f0(((long)((*p_u8)) >> ((t_s16[(((unsigned long)(t_s16[(g_u16[0]) & 3]) - (unsigned long)((*p_u16)))) & 3]) & 31)), ((unsigned long)(t_s32[(((unsigned char)(3) - (unsigned char)(a0))) & 3]) != (short)(g_u32[1])), ((4660) ? (g_u16[0]) : (t_s32[(((long)(v3))) & 3])));
    return (unsigned long)(((unsigned short)(0xffffffffUL) - (unsigned short)(f2(((v1) && (t_s16[(((v0) || (g_u8[2]))) & 3])), g_s16[0], ((signed char)(v0) >> ((v2) & 7))))));
}

static unsigned char f5(signed char a0, short a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)127;
    unsigned char i1, i2, i3, i4;
    t_u16[(((unsigned short)(g_s8[0]) * (unsigned short)(v0))) & 3] = (unsigned short)(0x12345UL);
    (void)f4(g_u32[1], ((unsigned long)(g_s8[0])), (((*p_u8)) && (g_s32[3])));
    v0 = (unsigned char)(((signed char)(((unsigned char)(((unsigned long)(t_s32[((!(unsigned long)(g_s8[0]))) & 3]) == (unsigned char)(t_s32[(((unsigned long)(t_u32[(((short)(a1) >> ((255) & 15))) & 3]) - (unsigned long)(a2))) & 3]))) > (unsigned char)(((a2) && (g_u32[3]))))) >> ((((unsigned char)(((unsigned long)(a2) == (long)(0xffffU))) & (unsigned char)(((unsigned long)(a1) << ((g_u8[3]) & 31))))) & 7)));
    a0 = (signed char)(((unsigned char)(0x7fffffffUL) & (unsigned char)(((unsigned short)(((unsigned char)(a1))) + (unsigned short)(((long)(a1) >> ((g_u16[0]) & 31)))))));
    return (unsigned char)(((unsigned char)(((unsigned short)(((7) || (a2))))) % ((unsigned char)(((unsigned char)(((unsigned long)(t_s16[(((long)(32767))) & 3]) >> (((*p_u8)) & 31))) - (unsigned char)((~(unsigned char)(a1))))) | 1)));
}

static unsigned short f6(unsigned char a0, long a1, unsigned char a2)
{
    signed char v0 = (signed char)255;
    unsigned char i1, i2, i3, i4;
    (*p_u32) |= (unsigned long)(f4(3, ((unsigned short)((*p_u16)) | (unsigned short)(g_u16[0])), ((unsigned char)(g_s32[1]) ^ (unsigned char)(g_u16[1]))));
    if (a1) {
        v0 = (signed char)(((unsigned long)(((long)(((unsigned short)(a1) > (unsigned char)(0x80000000UL))))) << ((((long)(5) >> ((a2) & 31))) & 31)));
        t_u32[(v0) & 3] &= (unsigned long)(f3(2, a1, ((v0) && (32767))));
        if (7) {
            g_u32[1] = (unsigned long)(127);
            g_u32[3] = (unsigned long)(((unsigned char)(t_u8[(((0xdeadbeefUL) && (g_s32[0]))) & 3]) << ((((unsigned short)(((unsigned short)((*p_u16)) * (unsigned short)(a2))) * (unsigned short)(((v0) && (t_u32[((*p_u32)) & 3]))))) & 7)));
        } else {
            t_u32[(((unsigned char)((*p_u32)) / ((unsigned char)(v0) | 1))) & 3] = (unsigned long)(7);
        }
    } else {
        (*p_u16) = (unsigned short)(g_s32[3]);
        v0 = (signed char)(((unsigned char)(((((unsigned short)(255) << ((a2) & 15))) ? (((unsigned char)(t_s16[(t_u16[(((unsigned long)(a0) | (unsigned long)(128))) & 3]) & 3]) & (unsigned char)(t_u16[(((unsigned long)(t_u16[(((unsigned long)(a2) & (unsigned long)(v0))) & 3]) - (unsigned long)(7))) & 3]))) : (t_s16[(((signed char)(g_u16[2]) > (unsigned char)((*p_u32)))) & 3]))) % ((unsigned char)((!(unsigned char)(((unsigned long)(a0) << ((v0) & 31))))) | 1)));
    }
    a1 = (long)((unsigned long)a1 - (unsigned long)(((unsigned short)((*p_u32)) | (unsigned short)(((unsigned long)(t_s32[(g_u16[2]) & 3]) == (unsigned short)(a2))))));
    p_u32 = &t_u32[(t_u8[(((unsigned long)(t_s32[(((unsigned short)(a2) << (((*p_u32)) & 15))) & 3]) == (long)(g_s32[1]))) & 3]) & 3];
    g_s16[1] = (short)((unsigned short)g_s16[1] + (unsigned short)(((unsigned long)(5) << ((((short)(v0))) & 31))));
    p_u16 = &t_u16[(((unsigned short)(a2) | (unsigned short)(t_u32[(f1(a0, 0xffffU, t_u32[(((unsigned long)(t_s8[(((unsigned char)(255) <= (signed char)((*p_u32)))) & 3]) << ((4660) & 31))) & 3])) & 3]))) & 3];
    if (((unsigned short)(((unsigned char)(g_s16[3]) >> ((0xffffU) & 7))) + (unsigned short)(((unsigned short)((*p_u16)))))) {
        for (i2 = 0; i2 < 4; i2++) {
            (*p_u8) = (unsigned char)(((unsigned short)(((((v0) ? (a1) : ((*p_u32)))) ? (((unsigned long)(t_u8[(((unsigned long)(32767) << ((g_u8[2]) & 31))) & 3]) >= (unsigned short)(g_u8[2]))) : (((unsigned char)(g_u16[2]) << ((a1) & 7))))) == (long)(((unsigned long)(t_s16[(((unsigned long)(t_u8[(((unsigned short)(a0) * (unsigned short)(t_s16[(((unsigned short)(0x8000U))) & 3]))) & 3]) | (unsigned long)(t_s32[(((unsigned char)(a0) + (unsigned char)(g_u16[0]))) & 3]))) & 3]) & (unsigned long)(((signed char)(a1) >> ((a2) & 7)))))));
            a0 = (unsigned char)(((unsigned long)(((unsigned char)(g_s16[0]) / ((unsigned char)(((unsigned short)(t_s8[(((unsigned long)(t_u32[(((unsigned char)(a1))) & 3]) >> ((g_u8[0]) & 31))) & 3]) ^ (unsigned short)((*p_u32)))) | 1))) | (unsigned long)(((unsigned long)(t_s16[((*p_u8)) & 3]) & (unsigned long)(((unsigned long)(g_s32[0]) + (unsigned long)(g_s8[1])))))));
        }
    } else {
        a0 -= (unsigned char)(((unsigned short)(t_s16[(((unsigned short)(127) % ((unsigned short)(t_u8[(((unsigned short)(g_u16[2]) | (unsigned short)(t_s32[(((a2) ? (g_s32[2]) : (g_s16[0]))) & 3]))) & 3]) | 1))) & 3]) <= (unsigned short)(((unsigned char)(3) - (unsigned char)(g_u32[2])))));
    }
    return (unsigned short)((*p_u32));
}

static long f7(unsigned short a0, signed char a1, short a2)
{
    short v0 = (short)2;
    long v1 = (long)32767;
    unsigned char i1, i2, i3, i4;
    p_u8 = &t_u8[(((long)(0xffffU))) & 3];
    (*p_u8) = (unsigned char)(((unsigned char)(((unsigned short)((*p_u32)) * (unsigned short)(((unsigned char)(g_s16[2]) & (unsigned char)(0xffffU))))) + (unsigned char)(((unsigned short)(((unsigned short)(5) & (unsigned short)((*p_u16)))) / ((unsigned short)(((unsigned short)(t_u8[(((unsigned short)(v0) >> ((32767) & 15))) & 3]) / ((unsigned short)(t_s32[(((signed char)(4660))) & 3]) | 1))) | 1)))));
    v1 = (long)(((unsigned long)(((((unsigned long)(255) >> ((g_u8[1]) & 31))) ? (((unsigned char)(a2) | (unsigned char)(v0))) : (((long)(128) <= (signed char)(0x8000U))))) << ((g_s32[2]) & 31)));
    g_s8[2] = (signed char)((!(unsigned long)(((unsigned short)(((unsigned short)(0x7fffffffUL) / ((unsigned short)(0x80000000UL) | 1))) / ((unsigned short)(((unsigned char)(128) / ((unsigned char)(2) | 1))) | 1)))));
    t_s32[(((signed char)((*p_u32)) >> ((v0) & 7))) & 3] = (long)((unsigned long)t_s32[(((signed char)((*p_u32)) >> ((v0) & 7))) & 3] - (unsigned long)(((((unsigned short)(t_s32[(a1) & 3]) % ((unsigned short)(3) | 1))) ? (((unsigned short)(g_s16[0]))) : ((*p_u32)))));
    a1 = (signed char)((unsigned char)a1 | (unsigned char)(((unsigned short)(((unsigned short)(255))) | (unsigned short)(1))));
    g_u8[3] = (unsigned char)(((short)(((unsigned char)(g_u32[3]) % ((unsigned char)(((unsigned char)(1) / ((unsigned char)(0x12345UL) | 1))) | 1))) >> ((g_s8[2]) & 15)));
    return (long)(((unsigned long)(g_u32[1]) << ((((unsigned long)(((signed char)(255))) - (unsigned long)(0xdeadbeefUL))) & 31)));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (short)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (short)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (unsigned char)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned short)fz_in[j][9], (unsigned char)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (unsigned char)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (short)fz_in[j][16], (unsigned long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (long)fz_in[j][19], (unsigned char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned short)fz_in[j][21], (signed char)fz_in[j][22], (short)fz_in[j][23]);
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
