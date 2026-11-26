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
    {0x150cdUL, 0x3f78UL, 0x800035fbUL, 0x1ea02UL, 0x6d1aUL, 0x9179UL, 0x7fff731aUL, 0xef1UL, 0xdcfdUL, 0x20a4UL, 0xfffffd22UL, 0x8000971bUL, 0x8000b0e2UL, 0x4a25UL, 0xb5b0UL, 0xe110UL, 0x5aeUL, 0xfc85UL, 0x80c6UL, 0x74UL, 0x2f6aUL, 0x30c4UL, 0x8000b0d6UL, 0x25e6UL},
    {0xdeadb396UL, 0xe3f5UL, 0xce33UL, 0x10bbfUL, 0x3ec8UL, 0x418fUL, 0x2776UL, 0x2637UL, 0x7094UL, 0x804eUL, 0x3dfdUL, 0xbc5dUL, 0xed43UL, 0x7ffffd1eUL, 0x80006084UL, 0x1e8a5UL, 0x169UL, 0x1663UL, 0x2217UL, 0xa492UL, 0x29dfUL, 0x356bUL, 0x9647UL, 0x427fUL},
    {0x11b76UL, 0x5092UL, 0x46d9UL, 0x471bUL, 0x4f67UL, 0x1080bUL, 0x4b3fUL, 0xea5cUL, 0x4415UL, 0x8000ab14UL, 0x800029b7UL, 0xfd17UL, 0x110dUL, 0x7fff5b08UL, 0xa6a1UL, 0x79f0UL, 0x1783fUL, 0xffff5805UL, 0x1d2beUL, 0x19955UL, 0xb99dUL, 0xdc83UL, 0xe915UL, 0x88c9UL},
    {0x80002c0cUL, 0x7ffff2b8UL, 0x216eUL, 0xdeadb0faUL, 0xdead0607UL, 0x1809UL, 0x10c7UL, 0x1277eUL, 0x653aUL, 0x8f11UL, 0xa72bUL, 0xb862UL, 0x3e9fUL, 0x9207UL, 0xcfacUL, 0x800043d7UL, 0xb4e2UL, 0x1dd7UL, 0xffff392bUL, 0x7fff6032UL, 0xb672UL, 0x5378UL, 0x1abeaUL, 0x80006be8UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xa0723820UL, 0x7f8055c1UL, 0x37fed65UL, 0xd758e586UL, 0x14f1a8c2UL, 0x38ec0b8fUL, 0xf617cfUL, 0xe08080dcUL, 0x351bc4ddUL, 0x2fb85bafUL, 0x3b6ce69UL, 0xcc34d565UL, 0x8bbdc486UL, 0x439f8eb0UL, 0x3b436ebaUL, 0xa168de38UL, 0x901fcb7cUL, 0x4bdc5b21UL, 0x91b8e225UL, 0x6d8ba9caUL, 0xcfacee72UL, 0x2ebfd36cUL, 0x633f84dcUL, 0xdfa3908eUL, 0xd757b905UL, 0x1070cebeUL, 0x906a7df9UL, 0x9f921537UL, 0x67263beaUL, 0xb1fc7ae8UL, 0x6f664b36UL, 0xd346952bUL, 0xd2686efbUL, 0x4eb5c534UL, 0xf5219407UL, 0x5492ad2eUL, 0xbefb6a9aUL, 0xb8200950UL, 0xf90ca8eeUL, 0x6e50c93dUL, 0xae7e9e12UL, 0x7f709954UL, 0x89ca4f99UL, 0x8d627c0UL, 0x2f37e726UL, 0x886ca5b1UL, 0x455ced2bUL, 0xfbc8d30UL},
    {0x85b62e8fUL, 0x1f5a23d8UL, 0xa6d40babUL, 0x63a12fUL, 0xd0c07b9dUL, 0x7144b2f1UL, 0x7eca0f4eUL, 0x44d93c17UL, 0xb819e414UL, 0x8277bb9bUL, 0xa05d5510UL, 0x653e97e1UL, 0x4d5be151UL, 0x1413d951UL, 0xedd2387aUL, 0xa0a0c409UL, 0xa3be2920UL, 0x1f4ad9a2UL, 0xa1f65402UL, 0x55ba3720UL, 0x5982f9cdUL, 0x49aa3731UL, 0x9c084394UL, 0xc5a524f6UL, 0xf0725d3dUL, 0x4639e694UL, 0x2aa02f3dUL, 0x4cb4e52bUL, 0x89c182b8UL, 0x517ae544UL, 0x74ac8dc9UL, 0x20e0ac47UL, 0x4c76cd47UL, 0x29c266f0UL, 0xdbb51aa9UL, 0xcb65894UL, 0x4919495bUL, 0xa590c614UL, 0xbd17576aUL, 0x9de7e9f3UL, 0x2bd6ad0dUL, 0xbf9b3964UL, 0x84c1c4f7UL, 0x81cd3047UL, 0xb95331abUL, 0x68be2377UL, 0x47563cb4UL, 0x295a2f16UL},
    {0x229934a6UL, 0xd960bcbcUL, 0x9734f51fUL, 0xc71826ffUL, 0xfac0bf9aUL, 0xc7bbd865UL, 0xa6e42cc3UL, 0x889c239fUL, 0xd5207079UL, 0xd39c5ca5UL, 0x2be4849cUL, 0xdf55959bUL, 0xafed4252UL, 0x75cb74faUL, 0xccb648ccUL, 0x1631cd21UL, 0xdab589eaUL, 0xc73b2e5bUL, 0x3eb24310UL, 0xcb563270UL, 0x2023d30UL, 0xaf8a31d8UL, 0x31e6a23bUL, 0xf7efae5eUL, 0xe73446f3UL, 0x2c7bd7c3UL, 0xd0270954UL, 0x9a332d8dUL, 0xa3259dd9UL, 0xaaabab74UL, 0xd4c4a540UL, 0x63a3bda3UL, 0x50b0f159UL, 0x2efc1734UL, 0xa3ab9e1fUL, 0xb606ef0UL, 0x7f854a1cUL, 0x846f7b86UL, 0x3af13846UL, 0x6e25543dUL, 0x68e2e207UL, 0xda7b4eceUL, 0x8225f803UL, 0x1703458bUL, 0x9811fd50UL, 0xc945cf20UL, 0xba98cf91UL, 0x3a01afe6UL},
    {0xa7e305d2UL, 0x23cc08f8UL, 0xccb66d89UL, 0xcc9b607eUL, 0x2f07f616UL, 0xc2379830UL, 0x66bb5bd2UL, 0x1547827fUL, 0x94f04cf2UL, 0x2789a366UL, 0x6a7dbeffUL, 0x61c266a9UL, 0x7a6aa89fUL, 0x3c47d66cUL, 0xa669f0b8UL, 0x3e9aae7eUL, 0xa1ae8a41UL, 0xc472a557UL, 0x98cd5f64UL, 0x3d5358a6UL, 0xcdc9887aUL, 0xcf0ecc14UL, 0xb5d6e723UL, 0x62d82685UL, 0x27a2a5ecUL, 0xe863fcc7UL, 0xd06abad1UL, 0x28ddff36UL, 0xd5c8a67UL, 0x159d28UL, 0x56a400dcUL, 0x468d3cd1UL, 0x21fef7b7UL, 0x801dd491UL, 0x5b0a589aUL, 0x2caa7226UL, 0x77b042bcUL, 0xa73b17aaUL, 0xcede5f61UL, 0x775f182eUL, 0xd5ff4439UL, 0xa5091e9aUL, 0xbb81618UL, 0x5d6d9262UL, 0x495385afUL, 0x80f450c7UL, 0xf7cf82feUL, 0x8c6a794bUL},
};

static long f0(signed char a0, unsigned long a1, unsigned short a2);
static short f1(unsigned char a0, short a1, signed char a2);
static unsigned long f2(signed char a0, unsigned short a1, unsigned short a2);
static signed char f3(short a0, signed char a1, short a2);
static long f4(unsigned short a0, unsigned short a1, unsigned long a2);
static long f5(unsigned long a0, signed char a1, unsigned char a2);
static signed char f6(long a0, unsigned char a1, unsigned long a2);
static short f7(unsigned short a0, short a1, unsigned short a2);

static long f0(signed char a0, unsigned long a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)32767;
    short v1 = (short)0;
    unsigned char i1, i2, i3, i4;
    p_u16 = &t_u16[(((unsigned char)(g_u8[1]) / ((unsigned char)(v1) | 1))) & 3];
    (*p_u32) = (unsigned long)(((unsigned short)(((unsigned short)(7) ^ (unsigned short)(((unsigned long)(256))))) & (unsigned short)(((short)(((unsigned char)(v1) * (unsigned char)(g_u32[2]))) <= (unsigned char)(((unsigned short)(a0) % ((unsigned short)(g_s8[3]) | 1)))))));
    a0 = (signed char)((unsigned char)a0 & (unsigned char)(128));
    if ((~(unsigned long)(t_s16[(((unsigned char)(g_s8[2]) ^ (unsigned char)((*p_u16)))) & 3]))) {
        if (((unsigned char)(((unsigned char)(128))) << ((((unsigned short)(a0) ^ (unsigned short)(g_u8[3]))) & 7))) {
            t_u8[(((a0) && (5))) & 3] = (unsigned char)(((unsigned long)(g_s16[1]) + (unsigned long)(((unsigned char)(0x12345UL) + (unsigned char)((*p_u16))))));
            g_s16[0] = (short)(v1);
            v0 = (unsigned char)(((((unsigned long)(v0))) ? (((unsigned char)(1) % ((unsigned char)(0x80000000UL) | 1))) : (((unsigned long)(((signed char)(a1) <= (unsigned long)(0x10000UL)))))));
        } else {
            t_s8[(((unsigned short)(t_u32[(((unsigned char)(255) >> ((g_s16[1]) & 7))) & 3]) | (unsigned short)(g_u16[2]))) & 3] = (signed char)(((t_u8[(a2) & 3]) ? (t_s32[(((unsigned char)(t_u32[(((unsigned char)(0xffffffffUL) | (unsigned char)(t_u16[(((unsigned char)(a1) - (unsigned char)(256))) & 3]))) & 3]) % ((unsigned char)(0x8000U) | 1))) & 3]) : (t_u8[(((unsigned long)((*p_u8)) ^ (unsigned long)(g_s16[3]))) & 3])));
        }
        if (((unsigned long)(((unsigned char)(g_u8[2]) < (unsigned long)(g_s32[0]))) + (unsigned long)(((long)(t_s32[(((signed char)(g_s8[1]))) & 3]) >> ((t_u16[(((unsigned long)(a1))) & 3]) & 31))))) {
            g_s16[0] = (short)(((0x7fffffffUL) || (((unsigned long)(((unsigned short)(a0) * (unsigned short)(g_u32[3]))) << ((a2) & 31)))));
        } else {
            g_s16[3] = (short)(((unsigned short)(((unsigned char)(((unsigned long)(a0) & (unsigned long)(v1))) & (unsigned char)(0x12345UL)))));
        }
    } else {
        t_u32[(t_u32[(((long)(a0) == (short)(a0))) & 3]) & 3] += (unsigned long)(((unsigned short)(((unsigned char)(v1))) / ((unsigned short)(v0) | 1)));
        for (i2 = 0; i2 < 3; i2++) {
            g_u16[2] = (unsigned short)(((unsigned long)(((signed char)(((unsigned short)(g_s8[1]) / ((unsigned short)(v0) | 1))))) + (unsigned long)(t_s8[(((unsigned long)(g_u16[0]) << ((t_u8[(0xdeadbeefUL) & 3]) & 31))) & 3])));
            g_s32[0] = (long)(t_s8[(((unsigned char)(t_u32[(t_s16[((*p_u8)) & 3]) & 3]) == (unsigned long)(g_s8[1]))) & 3]);
        }
    }
    a0 = (signed char)((*p_u8));
    (*p_u16) = (unsigned short)(((signed char)(t_u16[(((unsigned char)(0x12345UL) >> ((5) & 7))) & 3]) >> ((v1) & 7)));
    return (long)(((unsigned char)(((long)(((a1) || ((*p_u8)))))) << ((((unsigned char)(((short)(0x80000000UL) < (long)(t_u16[(((unsigned short)(t_u16[(((signed char)((*p_u16)) >> ((v1) & 7))) & 3]) + (unsigned short)(0x7fffffffUL))) & 3]))) * (unsigned char)((-(unsigned long)(t_u32[(((unsigned short)(v0) ^ (unsigned short)(t_s8[(((long)(g_s16[1]))) & 3]))) & 3]))))) & 7)));
}

static short f1(unsigned char a0, short a1, signed char a2)
{
    long v0 = (long)128;
    unsigned char i1, i2, i3, i4;
    a0 &= (unsigned char)(((unsigned char)(((a1) && (t_s32[(((a1) ? (a0) : (g_s8[2]))) & 3])))));
    (*p_u32) -= (unsigned long)(((((unsigned char)(32767) << ((a1) & 7))) ? (a2) : (((0xffffU) ? (g_s32[0]) : (g_u16[0])))));
    if (t_u16[(((unsigned char)(256) >> ((a0) & 7))) & 3]) {
        p_u32 = &t_u32[(t_s32[(g_s32[0]) & 3]) & 3];
    } else {
        g_u16[3] = (unsigned short)(((long)(t_u32[(0xffffU) & 3]) > (short)(((long)(((unsigned long)(v0) << ((v0) & 31))) >> ((g_s16[3]) & 31)))));
    }
    p_u8 = &t_u8[(f0(g_s16[3], v0, t_s32[(((unsigned short)(a2) / ((unsigned short)(t_u32[(((short)(t_u32[(((t_u16[(((unsigned char)(v0) >> ((0x10000UL) & 7))) & 3]) && (4660))) & 3]))) & 3]) | 1))) & 3])) & 3];
    a0 = (unsigned char)(g_u32[2]);
    for (i1 = 0; i1 < 2; i1++) {
        if (((unsigned char)(((short)(0xdeadbeefUL))))) {
            a2 = (signed char)(0);
            a0 = (unsigned char)(((short)(0x12345UL) >> ((((long)(((unsigned char)(g_u8[3]) ^ (unsigned char)((*p_u32)))) <= (unsigned char)(((7) || ((*p_u8)))))) & 15)));
            (*p_u32) = (unsigned long)(((unsigned short)(((signed char)(t_s8[(4660) & 3]))) % ((unsigned short)(((unsigned long)(g_s8[3]) + (unsigned long)(f0(a0, 7, g_u8[3])))) | 1)));
        } else {
            (*p_u32) = (unsigned long)(((unsigned char)(((unsigned short)(g_s8[3]) % ((unsigned short)(((unsigned char)(v0) - (unsigned char)((*p_u8)))) | 1))) ^ (unsigned char)(((((unsigned long)(v0) >> ((g_s32[0]) & 31))) ? (g_u8[0]) : (a2)))));
            t_s32[(v0) & 3] = (long)((~(unsigned short)(0xffffffffUL)));
        }
    }
    return (short)(f0(((unsigned short)(((unsigned short)(7) / ((unsigned short)(v0) | 1))) + (unsigned short)(((unsigned char)(a1) << ((a1) & 7)))), t_s16[(((unsigned long)(g_s8[1]) >> ((a0) & 31))) & 3], ((unsigned char)(((unsigned char)(t_u16[(((signed char)(t_s8[(((unsigned short)(a1) == (short)(a1))) & 3]))) & 3]) / ((unsigned char)(0xffffU) | 1))) == (short)(((unsigned char)(4660) | (unsigned char)(t_u8[(((0x7fffffffUL) && (2))) & 3]))))));
}

static unsigned long f2(signed char a0, unsigned short a1, unsigned short a2)
{
    short v0 = (short)0;
    unsigned char i1, i2, i3, i4;
    if (((unsigned short)(((unsigned long)((*p_u32)) ^ (unsigned long)(a2))))) {
        for (i2 = 0; i2 < 2; i2++) {
            v0 = (short)(((unsigned short)(((unsigned long)(((unsigned short)(a1) - (unsigned short)(a2))))) << ((((unsigned short)(a0) - (unsigned short)(((unsigned short)((*p_u32)) - (unsigned short)(v0))))) & 15)));
            a0 = (signed char)(((unsigned char)((!(unsigned long)(((unsigned short)(0x10000UL) >> ((2) & 15))))) << ((((unsigned short)(((unsigned short)((*p_u32)) - (unsigned short)(t_s32[(f1(t_u16[(((unsigned long)(g_s16[2]))) & 3], t_u8[(((short)(a0) == (unsigned char)(a2))) & 3], t_s8[(((long)(t_s8[(((unsigned short)((*p_u8)) > (short)(a1))) & 3]) == (short)(a1))) & 3])) & 3]))) << ((((unsigned char)(t_u16[(((short)(g_u8[0]) <= (unsigned long)(g_s16[1]))) & 3]) * (unsigned char)((*p_u32)))) & 15))) & 7)));
        }
        if (((unsigned long)(((unsigned long)(g_s8[0]) << ((v0) & 31))) <= (unsigned char)(f0(g_s32[1], t_s32[(((a2) ? (0x12345UL) : (0x80000000UL))) & 3], a0)))) {
            (*p_u16) = (unsigned short)(((unsigned short)(g_u16[2]) / ((unsigned short)(((unsigned char)(((signed char)(127))) - (unsigned char)(((unsigned char)(1) < (unsigned long)(g_u32[1]))))) | 1)));
            t_u32[(a1) & 3] = (unsigned long)(((unsigned char)(0x12345UL) | (unsigned char)(g_s32[0])));
            a2 = (unsigned short)(((signed char)(f1(0xdeadbeefUL, ((unsigned char)(g_s32[1]) >> ((v0) & 7)), ((short)((*p_u16))))) > (unsigned char)(((unsigned short)(t_u32[(((unsigned short)(t_u8[(a2) & 3]))) & 3]) ^ (unsigned short)((((*p_u16)) && (t_u32[(((signed char)(256))) & 3])))))));
        } else {
            g_s32[2] = (long)(((short)(t_u8[(a2) & 3]) < (long)(0x8000U)));
            v0 = (short)(((short)(f0(((unsigned char)(g_s16[3]) & (unsigned char)(v0)), 0xffffU, f1(t_u32[(f0(g_s16[0], g_s8[0], a0)) & 3], a1, 5)))));
        }
    } else {
        for (i2 = 0; i2 < 3; i2++) {
            t_u16[(((unsigned char)(0xdeadbeefUL) >> ((0x8000U) & 7))) & 3] = (unsigned short)(((unsigned char)(((unsigned char)(((short)(0))) % ((unsigned char)(((unsigned char)(255) & (unsigned char)(t_u16[(((unsigned short)(g_s16[3]) | (unsigned short)(v0))) & 3]))) | 1))) & (unsigned char)(((unsigned short)(((unsigned long)(g_u32[0]) > (unsigned short)(255))) ^ (unsigned short)(((unsigned long)(t_u32[(((unsigned long)(t_s32[(((unsigned short)(g_s32[2]) * (unsigned short)(g_u8[2]))) & 3]) + (unsigned long)(a0))) & 3]) - (unsigned long)(0x10000UL)))))));
        }
    }
    g_u8[2] = (unsigned char)(((((unsigned long)(((unsigned short)(2) % ((unsigned short)(v0) | 1))) != (unsigned short)(((short)(v0) >> (((*p_u32)) & 15))))) ? (f0(t_s16[(((unsigned short)(a2))) & 3], ((unsigned char)(g_s32[1])), ((t_s32[(a1) & 3]) ? (2) : (0x7fffffffUL)))) : (((unsigned short)(0x10000UL) >> ((((256) ? (255) : (t_u32[(a2) & 3]))) & 15)))));
    g_u16[2] ^= (unsigned short)(((unsigned long)(((unsigned char)(0x10000UL) * (unsigned char)(g_s32[1])))));
    g_s16[0] = (short)(((unsigned long)(((unsigned long)(((unsigned short)(a2) * (unsigned short)((*p_u8)))))) + (unsigned long)(g_s8[0])));
    if (((unsigned char)(t_s8[(((unsigned short)(t_u32[(((t_u8[(t_s32[(((unsigned short)(0) * (unsigned short)(t_s32[(((unsigned char)(g_s8[0]) ^ (unsigned char)(0x8000U))) & 3]))) & 3]) & 3]) ? (0xffffU) : (t_u16[(((signed char)(0x10000UL) >> ((a2) & 7))) & 3]))) & 3]) << (((*p_u16)) & 15))) & 3]) / ((unsigned char)((*p_u16)) | 1))) {
        if (7) {
            g_s16[1] = (short)((-(unsigned char)(0x10000UL)));
            g_u8[0] = (unsigned char)(((unsigned short)(((short)(((unsigned long)(0x10000UL) | (unsigned long)(t_u32[(((long)(0xdeadbeefUL) >> ((g_u32[1]) & 31))) & 3]))) >> ((0x7fffffffUL) & 15))) >= (short)(((unsigned short)(((256) ? (g_s8[3]) : (3))) >> ((((unsigned long)(32767) | (unsigned long)(a1))) & 15)))));
        } else {
            t_u32[(((signed char)(g_s8[2]) > (unsigned char)(128))) & 3] = (unsigned long)(((unsigned char)(((signed char)(((a1) ? (t_u8[(0xdeadbeefUL) & 3]) : (a1))) < (short)(((t_u16[(255) & 3]) ? (0x8000U) : (t_u32[(((unsigned short)(a2) >> ((0x7fffffffUL) & 15))) & 3]))))) * (unsigned char)(((5) || (((unsigned short)((*p_u16)) * (unsigned short)(a0)))))));
        }
        a2 = (unsigned short)(((short)(((unsigned long)(2) >= (signed char)(((unsigned short)(g_s32[2]) + (unsigned short)(v0)))))));
        for (i2 = 0; i2 < 5; i2++) {
            a0 = (signed char)(((short)(((signed char)(7) <= (short)(((unsigned short)(g_s32[0]) | (unsigned short)(0x12345UL)))))));
            a1 = (unsigned short)((!(unsigned long)(f0(((long)(g_s16[1])), 0xffffffffUL, a2))));
        }
    } else {
        a2 = (unsigned short)(((unsigned short)(a2) + (unsigned short)(((unsigned short)(((unsigned short)(a2) | (unsigned short)(a1))) | (unsigned short)(t_s16[((~(unsigned char)(g_s16[2]))) & 3])))));
    }
    for (i1 = 0; i1 < 2; i1++) {
        (void)f1(f0(t_s8[(((unsigned char)(0) * (unsigned char)(a0))) & 3], a1, g_u8[3]), (*p_u8), (!(unsigned char)(2)));
        p_u32 = &t_u32[(0) & 3];
        t_u32[((!(unsigned char)((*p_u8)))) & 3] = (unsigned long)(((unsigned long)(g_s16[0]) ^ (unsigned long)(v0)));
    }
    for (i1 = 0; i1 < 3; i1++) {
        t_s16[(((short)(0x8000U))) & 3] = (short)(t_u32[(((unsigned char)(g_u16[1]) / ((unsigned char)(127) | 1))) & 3]);
    }
    return (unsigned long)(((g_s32[1]) || (((((unsigned short)(5) >> ((0x80000000UL) & 15))) ? ((*p_u32)) : (((unsigned char)(t_u16[(((a0) ? (t_u16[(((unsigned short)(a2) + (unsigned short)(v0))) & 3]) : (t_s8[(((g_s32[3]) ? (t_s16[(((unsigned long)(t_u16[(((255) ? (a0) : (256))) & 3]) | (unsigned long)((*p_u32)))) & 3]) : (t_u8[(((short)(0))) & 3]))) & 3]))) & 3])))))));
}

static signed char f3(short a0, signed char a1, short a2)
{
    unsigned short v0 = (unsigned short)4660;
    unsigned char v1 = (unsigned char)127;
    short v2 = (short)128;
    long v3 = (long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)(((unsigned short)(v0) >> ((t_u8[(((unsigned long)(0xffffffffUL) + (unsigned long)(t_s8[((~(unsigned short)(a1))) & 3]))) & 3]) & 15)));
    t_u16[(g_s32[0]) & 3] = (unsigned short)(((unsigned short)(t_u16[(((unsigned short)(1) >> (((*p_u8)) & 15))) & 3]) >> ((((unsigned long)(t_s16[(((unsigned short)(t_u16[(((signed char)(g_u8[2]) != (unsigned long)(v0))) & 3]) * (unsigned short)((*p_u8)))) & 3]) << ((((unsigned short)((*p_u32)) | (unsigned short)(t_s32[(((short)(g_u8[0]) == (unsigned short)(256))) & 3]))) & 31))) & 15)));
    (*p_u16) = (unsigned short)((!(unsigned short)(((((signed char)(v2) != (short)(v0))) || (((unsigned long)(0xffffU) + (unsigned long)(v1)))))));
    t_u16[(((unsigned char)(t_s8[(((unsigned char)(v3))) & 3]) & (unsigned char)(v2))) & 3] -= (unsigned short)(((unsigned short)(((unsigned short)(t_u16[(v2) & 3]) * (unsigned short)(g_u32[3]))) == (unsigned char)(t_u32[(((unsigned long)(t_u32[(g_u16[0]) & 3]) << ((t_s16[(((g_u8[0]) ? (32767) : (a1))) & 3]) & 31))) & 3])));
    return (signed char)(((unsigned short)(((unsigned char)(((unsigned char)(1) == (unsigned long)(t_s16[(((7) ? (32767) : (t_s16[(a0) & 3]))) & 3]))) % ((unsigned char)(((long)(t_s32[(((short)(a0) >> ((v0) & 15))) & 3]) >> ((v0) & 31))) | 1))) & (unsigned short)(((unsigned short)(0x7fffffffUL) | (unsigned short)(t_s8[(((signed char)(t_u32[(t_s32[(((unsigned char)(v3) % ((unsigned char)(g_s16[3]) | 1))) & 3]) & 3]) != (long)(v0))) & 3])))));
}

static long f4(unsigned short a0, unsigned short a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)4660;
    long v1 = (long)0xffffU;
    long v2 = (long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    g_u16[3] = (unsigned short)(1);
    if ((~(unsigned long)(((unsigned long)(a1) == (long)(0x7fffffffUL))))) {
        t_u8[(((unsigned short)(0) < (long)(4660))) & 3] = (unsigned char)(((unsigned short)(t_s16[(((unsigned char)(t_s8[(((g_s8[2]) ? (t_u8[(((unsigned long)(v2) & (unsigned long)(g_u16[2]))) & 3]) : (a1))) & 3]) + (unsigned char)(g_u16[1]))) & 3]) - (unsigned short)(((unsigned short)(g_u32[3]) * (unsigned short)(((long)((*p_u16)) >> ((32767) & 31)))))));
        for (i2 = 0; i2 < 4; i2++) {
            g_u16[2] = (unsigned short)(g_s32[3]);
            t_u32[((!(unsigned short)(0x8000U))) & 3] = (unsigned long)(a1);
        }
    } else {
        a1 = (unsigned short)(((unsigned char)(((unsigned char)((-(unsigned long)(t_s16[(((unsigned long)(v0) << ((v0) & 31))) & 3]))) << ((((unsigned short)(a1) + (unsigned short)(g_s8[1]))) & 7))) / ((unsigned char)(7) | 1)));
    }
    g_u16[0] = (unsigned short)(((unsigned short)(((short)(((unsigned long)(32767) >> ((a1) & 31))) <= (unsigned char)(((unsigned char)(4660) % ((unsigned char)(a1) | 1))))) < (long)(f2(((g_s16[2]) ? (t_u8[(((unsigned long)(v1) + (unsigned long)(t_u32[(((unsigned char)(v0) != (signed char)(7))) & 3]))) & 3]) : (v1)), ((unsigned short)(v1)), ((unsigned short)((*p_u32)) << ((g_u16[3]) & 15))))));
    for (i1 = 0; i1 < 3; i1++) {
        t_u8[(0x10000UL) & 3] = (unsigned char)(((unsigned short)(((unsigned short)(((unsigned short)(5) << ((0) & 15))) >> ((t_u32[(f1(0x7fffffffUL, g_u8[0], g_u32[2])) & 3]) & 15))) - (unsigned short)(((long)(((unsigned long)(t_u32[(((0) || (v0))) & 3]) ^ (unsigned long)(2))) >> ((0xdeadbeefUL) & 31)))));
        (*p_u32) = (unsigned long)(0xffffU);
    }
    p_u16 = &t_u16[(((unsigned long)(2) + (unsigned long)((*p_u16)))) & 3];
    (*p_u32) = (unsigned long)(((unsigned long)(((unsigned short)(((unsigned long)((*p_u16)) + (unsigned long)(1))) >> ((((unsigned long)((*p_u8)))) & 15))) & (unsigned long)(((unsigned short)(((5) ? (g_s32[1]) : (a2))) + (unsigned short)(((0x8000U) && (g_u8[1])))))));
    return (long)(t_u8[(f2(v1, 0x12345UL, (*p_u8))) & 3]);
}

static long f5(unsigned long a0, signed char a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)2;
    short v1 = (short)256;
    unsigned char i1, i2, i3, i4;
    if (((((unsigned long)(a0) == (unsigned char)(0x80000000UL))) ? (((unsigned short)(3) * (unsigned short)((*p_u8)))) : (((unsigned long)(a0) + (unsigned long)((*p_u16)))))) {
        a2 = (unsigned char)(((short)(f1(((unsigned long)(0xdeadbeefUL)), g_u32[3], ((unsigned char)(127) >> ((t_s32[(g_u16[3]) & 3]) & 7)))) >> ((((signed char)(0x10000UL) >> ((2) & 7))) & 15)));
    } else {
        t_u16[(((t_u16[(((unsigned long)(a2) << ((a1) & 31))) & 3]) ? (v1) : (g_s16[2]))) & 3] = (unsigned short)(((unsigned char)(((unsigned char)(((a2) ? (t_s16[(((unsigned char)(t_s32[(((unsigned long)(g_s8[1]) ^ (unsigned long)(g_u32[1]))) & 3]) / ((unsigned char)(127) | 1))) & 3]) : (g_u8[2]))) * (unsigned char)(g_u32[3]))) * (unsigned char)(((long)(f0(g_s32[0], t_u8[(((unsigned short)(a0) | (unsigned short)(128))) & 3], g_u32[3])) >= (short)(((signed char)(2) >> ((a2) & 7)))))));
        g_s8[0] = (signed char)((unsigned char)g_s8[0] & (unsigned char)(((unsigned char)(v1) << ((((t_s16[(((unsigned short)(a2) / ((unsigned short)(a1) | 1))) & 3]) ? (t_s8[((-(unsigned char)((*p_u32)))) & 3]) : (5))) & 7))));
    }
    (*p_u32) = (unsigned long)(((((unsigned long)(((g_u32[0]) && (t_s16[(((unsigned char)(a2) & (unsigned char)(a0))) & 3]))) & (unsigned long)(((signed char)(v0) >> ((g_s32[2]) & 7))))) && (((unsigned short)(((signed char)(t_s32[(v0) & 3]))) * (unsigned short)(((unsigned char)((*p_u16)) >> ((g_s32[1]) & 7)))))));
    a2 ^= (unsigned char)(((short)(((t_u32[(((unsigned char)(v1) | (unsigned char)(g_u8[3]))) & 3]) || (a2)))));
    return (long)(((unsigned char)(((unsigned char)(((unsigned long)(a0))) * (unsigned char)(((unsigned char)(g_u8[2]) * (unsigned char)((*p_u16)))))) / ((unsigned char)(((unsigned short)(((unsigned char)(g_u8[0]) * (unsigned char)((*p_u16)))) + (unsigned short)(((unsigned char)(g_u32[0]) | (unsigned char)(a0))))) | 1)));
}

static signed char f6(long a0, unsigned char a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)0xffffU;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned long)(((long)(((((unsigned char)(a2) + (unsigned char)(a0))) || (((unsigned short)(g_u32[3]) < (unsigned long)(a2))))) >> ((f0(g_s32[2], ((unsigned char)(t_u16[(((short)(g_u16[2]) == (unsigned short)(0x80000000UL))) & 3]) * (unsigned char)((*p_u16))), ((unsigned char)(a1) << ((g_u32[2]) & 7)))) & 31)));
    return (signed char)(((signed char)((*p_u16)) >> ((((long)(((unsigned long)(a1) ^ (unsigned long)(t_s32[(t_s8[(t_u8[(g_s8[1]) & 3]) & 3]) & 3]))) < (unsigned long)(((unsigned char)(a0) % ((unsigned char)(g_u8[1]) | 1))))) & 7)));
}

static short f7(unsigned short a0, short a1, unsigned short a2)
{
    signed char v0 = (signed char)127;
    unsigned char i1, i2, i3, i4;
    t_s32[(f5(g_s16[3], 255, 3)) & 3] = (long)(((unsigned short)(((((unsigned short)(v0))) && (((unsigned char)((*p_u8)) >> (((*p_u8)) & 7))))) >> ((((((a0) ? (a2) : (1))) ? (((short)(t_u8[(0x10000UL) & 3]) > (short)(128))) : ((-(unsigned long)((*p_u32)))))) & 15)));
    return (short)(t_s32[(((unsigned char)(g_u32[3]) | (unsigned char)(0x12345UL))) & 3]);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((signed char)fz_in[j][0], (unsigned long)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned char)fz_in[j][3], (short)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (unsigned short)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (signed char)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned short)fz_in[j][12], (unsigned short)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (signed char)fz_in[j][16], (unsigned char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((long)fz_in[j][18], (unsigned char)fz_in[j][19], (unsigned long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned short)fz_in[j][21], (short)fz_in[j][22], (unsigned short)fz_in[j][23]);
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
