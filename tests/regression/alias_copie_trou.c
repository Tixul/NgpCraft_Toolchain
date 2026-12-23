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
    {0xffffd19eUL, 0x8f78UL, 0x77b5UL, 0x5cc2UL, 0x3303UL, 0x3a38UL, 0xdea4UL, 0x6359UL, 0xfe21UL, 0xc373UL, 0x2d5UL, 0x904dUL, 0x96f7UL, 0x100dUL, 0x833dUL, 0xa33aUL, 0x63dUL, 0x6a78UL, 0xadafUL, 0x7fff6832UL, 0xd25aUL, 0x15449UL, 0x1e0fcUL, 0x144e9UL},
    {0xd05dUL, 0x8000745eUL, 0x190c3UL, 0xd20bUL, 0x6179UL, 0xbbbdUL, 0x127bUL, 0xdf44UL, 0x2457UL, 0xecd5UL, 0xf7d2UL, 0x9340UL, 0x97baUL, 0x8c90UL, 0x86d0UL, 0xdead9c70UL, 0x1fbb5UL, 0xbe3aUL, 0xe9d5UL, 0x8394UL, 0xf959UL, 0xffff9b99UL, 0x9300UL, 0xdead74cfUL},
    {0xb8bUL, 0x3cc8UL, 0x800094b3UL, 0x80004b41UL, 0xdeada491UL, 0x42f7UL, 0xffffad28UL, 0xeaf9UL, 0x1f38UL, 0x1affdUL, 0xffff1d91UL, 0xd0d8UL, 0xfe3fUL, 0xf78eUL, 0x71bcUL, 0x8efaUL, 0xffff397fUL, 0xcf8bUL, 0x1862fUL, 0xdead90a9UL, 0xffff8d10UL, 0x153f4UL, 0x3b4bUL, 0xdead8e48UL},
    {0xd6e7UL, 0x653aUL, 0xb472UL, 0x80006ecfUL, 0xe18cUL, 0xdead1782UL, 0x9ef0UL, 0x900cUL, 0xdeadc2a4UL, 0x2024UL, 0x7fff8863UL, 0x566fUL, 0xcdb6UL, 0xffffbe9aUL, 0xa4UL, 0x5127UL, 0x8646UL, 0x340dUL, 0x71b8UL, 0xcdbfUL, 0xdead56f3UL, 0xeba6UL, 0x50a1UL, 0xf580UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xd20dc0c9UL, 0xef48aad2UL, 0x8724bcdeUL, 0x9131e663UL, 0xaaee7d23UL, 0x9e9c552fUL, 0x28ec1e3dUL, 0x3e9325d3UL, 0x99bb3999UL, 0x321f0bccUL, 0xcbce9087UL, 0x3c347a98UL, 0xc205519cUL, 0xc6d071b6UL, 0x24c95811UL, 0xced34b3UL, 0x9086330bUL, 0xa37a9d81UL, 0xf4250da9UL, 0x5c1b9d5eUL, 0x2037296eUL, 0x6bc0aa5cUL, 0xcce528e2UL, 0x4fd98200UL, 0xa2ce928fUL, 0x545bb062UL, 0x43d0713aUL, 0xf8d3a95dUL, 0xa8cda799UL, 0x51b48bc9UL, 0xc4c2cd89UL, 0xe36ff79bUL, 0xe541b6d8UL, 0xa50c820dUL, 0xe4a2fc76UL, 0xd9ab47edUL, 0xf143c39dUL, 0xe3b46997UL, 0x4ffde186UL, 0x3a098ec0UL, 0xcacacb87UL, 0x837db690UL, 0x749caac2UL, 0xfbcbea39UL, 0x32354ae9UL, 0xa5fdbb39UL, 0x92aa5132UL, 0xe1a231a8UL},
    {0x2188ccceUL, 0x6082767eUL, 0xdf08807UL, 0x3b6a0049UL, 0x7c0d4f36UL, 0x1d699d08UL, 0x759590efUL, 0xd643fef5UL, 0xa8a96UL, 0x3ee3e9dfUL, 0x8a6c636aUL, 0xb99483edUL, 0x9b057016UL, 0xa3b4031UL, 0xd92f3d58UL, 0x34e79363UL, 0x53304f61UL, 0xf693b874UL, 0xda799ad2UL, 0x18003359UL, 0x4a7b7481UL, 0x8a418356UL, 0x7f060323UL, 0x417e5a27UL, 0xa4c97266UL, 0xf8a6b6c3UL, 0x9fe3e227UL, 0x4355d329UL, 0xfb6b2667UL, 0xbc09e21dUL, 0xf5454661UL, 0xb98aba68UL, 0x7453a00dUL, 0x70a36399UL, 0x7a25a06dUL, 0xc398e5b2UL, 0xf2395172UL, 0x9dd404c3UL, 0x5304e3UL, 0x5ec99e48UL, 0x6971445dUL, 0xfa73368fUL, 0x97364442UL, 0x77981425UL, 0x2a3e55a2UL, 0x5e3ed45eUL, 0xe9b0a3c5UL, 0xb5f61970UL},
    {0x9f48248cUL, 0x8979cd26UL, 0x10c07a1bUL, 0x5ebbde8cUL, 0x57e2412bUL, 0xa77f5a82UL, 0xdd336612UL, 0x1670ee8cUL, 0x60cc71c1UL, 0x3e9b108eUL, 0x136f7dd9UL, 0xc8d6a5ddUL, 0x1c942c13UL, 0x9a4d0501UL, 0xa539e385UL, 0xee097553UL, 0x5aaeba9eUL, 0xc966df1UL, 0xe797ce25UL, 0x7f8b5edfUL, 0x3fc2265eUL, 0x2f0e05c8UL, 0xb6c98a5fUL, 0x83f2108cUL, 0xc82f99deUL, 0x1969fc8cUL, 0xa591b52bUL, 0xef325103UL, 0x16404043UL, 0x787d5c3fUL, 0xe8d43ac1UL, 0x948a4a9bUL, 0x1a36cb93UL, 0x23dca7edUL, 0x9ecc8252UL, 0x6476ef65UL, 0x93fd9d00UL, 0x1b09b09aUL, 0xdd50f2a8UL, 0xeb51398aUL, 0x6d4908adUL, 0x3e53a5d3UL, 0x9b7b69a4UL, 0xd3d7206fUL, 0x6f3f2cbdUL, 0x945192d5UL, 0xa32fea65UL, 0xd9eaa358UL},
    {0x73cf74b3UL, 0x74be555fUL, 0x23f9dea4UL, 0x57379014UL, 0x28e562b4UL, 0x9ec6f710UL, 0xfca36c9fUL, 0xf0185934UL, 0x42a775afUL, 0x33e14885UL, 0x81b4844cUL, 0x3b52e03fUL, 0x4c42f1fUL, 0xa5fd9cb9UL, 0x9576c7d8UL, 0xdce942a7UL, 0x891936baUL, 0x67e2c11bUL, 0x64a265b7UL, 0x9549f3eaUL, 0xb4988a4fUL, 0x22c9cb25UL, 0x60bb4aa9UL, 0x8bc23c13UL, 0x654ca882UL, 0xaeb70129UL, 0x2eccaa13UL, 0x59c37313UL, 0xcbf8e04dUL, 0x5f538fbcUL, 0x35b3548bUL, 0x6ee64d60UL, 0x89171f31UL, 0x22e4f970UL, 0x5c37ab25UL, 0xcb230f5fUL, 0xf378c8c5UL, 0xd27cb968UL, 0x54f53380UL, 0xd31410e1UL, 0xef5406a5UL, 0x827572ddUL, 0xd441404eUL, 0xb39e38e6UL, 0xb09b5386UL, 0xc47fce89UL, 0x2c52c898UL, 0xaf67819aUL},
};

static unsigned char f0(unsigned short a0, short a1, unsigned char a2);
static signed char f1(signed char a0, long a1, long a2);
static unsigned char f2(signed char a0, unsigned char a1, short a2);
static signed char f3(unsigned short a0, unsigned short a1, short a2);
static unsigned short f4(unsigned short a0, unsigned short a1, long a2);
static signed char f5(long a0, signed char a1, unsigned char a2);
static long f6(long a0, long a1, long a2);
static unsigned long f7(unsigned char a0, unsigned short a1, short a2);

static unsigned char f0(unsigned short a0, short a1, unsigned char a2)
{
    long v0 = (long)2;
    unsigned char i1, i2, i3, i4;
    g_u32[1] = (unsigned long)(((signed char)(((unsigned char)(v0) + (unsigned char)(g_u16[3]))) < (unsigned char)(((unsigned long)(((signed char)((*p_u16)) >> ((a1) & 7))) & (unsigned long)(g_s16[3])))));
    t_s32[(((unsigned long)(0) + (unsigned long)(7))) & 3] = (long)(((unsigned short)(((unsigned short)(a1) < (long)(((short)(0x12345UL) >> ((t_u16[(((unsigned short)(0xdeadbeefUL) % ((unsigned short)(t_u16[(((unsigned short)(0xffffffffUL) ^ (unsigned short)(a1))) & 3]) | 1))) & 3]) & 15))))) / ((unsigned short)(a0) | 1)));
    return (unsigned char)(a0);
}

static signed char f1(signed char a0, long a1, long a2)
{
    unsigned char v0 = (unsigned char)1;
    unsigned long v1 = (unsigned long)1;
    unsigned long v2 = (unsigned long)1;
    short v3 = (short)0xffffU;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned char)(g_u8[3]);
    v2 += (unsigned long)(((unsigned long)(((unsigned char)(g_s16[0]) >> ((g_u32[1]) & 7))) & (unsigned long)(v3)));
    g_u16[1] += (unsigned short)(((unsigned short)(((unsigned char)(t_s8[(((signed char)(2))) & 3]) << ((v0) & 7))) ^ (unsigned short)(((unsigned char)(g_s8[0]) >> ((a2) & 7)))));
    g_u32[1] = (unsigned long)(((unsigned long)(((unsigned char)(((long)(a0) != (signed char)(t_s16[(((unsigned short)(0x8000U) <= (unsigned char)(g_s32[3]))) & 3]))) > (unsigned long)(((unsigned char)(g_u16[3]) | (unsigned char)(4660))))) ^ (unsigned long)(((unsigned char)(((t_s8[((*p_u16)) & 3]) ? (a1) : ((*p_u16))))))));
    if (a2) {
        if (0x80000000UL) {
            v0 = (unsigned char)((!(unsigned long)(((short)(((unsigned char)(0x8000U) ^ (unsigned char)(0x12345UL))) >> ((((unsigned char)(a1))) & 15)))));
        } else {
            g_s8[2] = (signed char)(((unsigned char)(((unsigned short)(((unsigned char)(t_s16[(7) & 3]) ^ (unsigned char)(32767))) / ((unsigned short)(g_u32[2]) | 1))) >> ((((unsigned char)((~(unsigned long)(255))))) & 7)));
        }
        a0 = (signed char)(((unsigned char)(((unsigned char)(((unsigned char)(0x80000000UL) ^ (unsigned char)(255))))) > (unsigned long)(((unsigned char)(((unsigned char)(0) << ((v1) & 7))) - (unsigned char)(((unsigned char)((*p_u16)) | (unsigned char)(v2)))))));
    } else {
        p_u32 = &t_u32[(((unsigned char)(0x12345UL) / ((unsigned char)(t_s16[(((unsigned short)((*p_u32)) * (unsigned short)(t_s32[(0xdeadbeefUL) & 3]))) & 3]) | 1))) & 3];
        t_s32[(((unsigned char)((*p_u8)) % ((unsigned char)(128) | 1))) & 3] = (long)((unsigned long)t_s32[(((unsigned char)((*p_u8)) % ((unsigned char)(128) | 1))) & 3] | (unsigned long)(((short)(f0(1, v3, (*p_u32))))));
    }
    p_u32 = &t_u32[(((long)((*p_u32)) >> ((t_u8[(((short)(g_u8[1]) >> ((0x10000UL) & 15))) & 3]) & 31))) & 3];
    (*p_u32) ^= (unsigned long)(((unsigned char)(((unsigned char)(a1))) >> ((a1) & 7)));
    return (signed char)(128);
}

static unsigned char f2(signed char a0, unsigned char a1, short a2)
{
    short v0 = (short)255;
    signed char v1 = (signed char)256;
    signed char v2 = (signed char)4660;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        (void)f1(f0(g_s32[3], a0, t_u16[(((unsigned short)((*p_u32)))) & 3]), ((unsigned long)(a2) >> ((t_u16[(a0) & 3]) & 31)), g_s32[2]);
    }
    if (((((short)(a1) >> ((0x12345UL) & 15))) && (((unsigned char)(g_u32[0]) * (unsigned char)(0x7fffffffUL))))) {
        if (0x8000U) {
            a0 = (signed char)(((unsigned char)(((long)(((a2) || (v1))) >> ((((unsigned char)(v0) * (unsigned char)(v0))) & 31))) == (unsigned long)(v1)));
            a2 = (short)(((unsigned char)(((signed char)(0x12345UL) >> ((((unsigned short)(0xdeadbeefUL))) & 7))) != (signed char)(t_s8[(((unsigned long)(127) << ((v1) & 31))) & 3])));
            a0 = (signed char)((*p_u32));
        } else {
            g_u8[1] = (unsigned char)(((unsigned short)(((signed char)(((unsigned short)(v0)))))));
        }
        (void)f1(t_s16[(((unsigned long)(2) >= (signed char)(t_u8[(f1(a0, 0x7fffffffUL, v0)) & 3]))) & 3], ((unsigned long)(g_s16[0])), ((unsigned short)(g_s16[1]) / ((unsigned short)(t_s32[(((short)(g_s32[2]) > (unsigned char)(0x10000UL))) & 3]) | 1)));
    } else {
        v2 = (signed char)(g_s32[2]);
    }
    if (t_u8[(((unsigned short)(t_s16[(((signed char)(t_s32[(((unsigned char)(0) / ((unsigned char)(a1) | 1))) & 3]) >> ((0x7fffffffUL) & 7))) & 3]) * (unsigned short)(g_s32[1]))) & 3]) {
        for (i2 = 0; i2 < 4; i2++) {
            a1 = (unsigned char)(((unsigned char)(((unsigned short)(((unsigned short)(g_u16[2]) & (unsigned short)(t_s8[(((unsigned short)(a2) * (unsigned short)(5))) & 3]))) * (unsigned short)(((unsigned long)(t_u16[(((unsigned char)(t_u16[(((256) && ((*p_u32)))) & 3]) << (((*p_u8)) & 7))) & 3]) >> ((g_s8[2]) & 31)))))));
        }
        if (((((unsigned short)(0x10000UL) - (unsigned short)((*p_u8)))) ? (((long)(v2) < (unsigned short)(a2))) : (((unsigned long)(0xffffffffUL) & (unsigned long)((*p_u32)))))) {
            t_u8[(((unsigned char)(v1) * (unsigned char)((*p_u8)))) & 3] = (unsigned char)(((unsigned char)(((short)(((unsigned long)(g_u16[0]) - (unsigned long)(0x7fffffffUL))) >> ((((unsigned short)((*p_u8)) | (unsigned short)(g_s32[2]))) & 15))) + (unsigned char)((~(unsigned char)(((unsigned char)(t_u8[(f0(a1, v2, t_u32[(v1) & 3])) & 3]) | (unsigned char)(7)))))));
        } else {
            g_s8[1] = (signed char)(((t_u16[((!(unsigned short)(a0))) & 3]) ? (((unsigned short)(4660) >= (short)(a1))) : ((!(unsigned char)(((unsigned long)(g_u8[0]) >> ((v1) & 31)))))));
        }
    } else {
        for (i2 = 0; i2 < 3; i2++) {
            g_s16[1] = (short)(f0(f0((!(unsigned short)(t_s32[(((unsigned short)(t_u8[(((unsigned long)(7) & (unsigned long)((*p_u32)))) & 3]) ^ (unsigned short)(a1))) & 3])), ((long)(t_u8[(((unsigned short)(g_s32[2]) | (unsigned short)(t_u32[(((unsigned char)(g_u32[3]) | (unsigned char)(a0))) & 3]))) & 3]) >> ((255) & 31)), ((unsigned char)(g_u16[2]) % ((unsigned char)(g_u8[1]) | 1))), ((unsigned short)(((unsigned char)((*p_u32)) / ((unsigned char)((*p_u8)) | 1))) - (unsigned short)(g_u32[0])), t_s16[(((unsigned char)(v0) | (unsigned char)(a0))) & 3]));
            t_u8[(((unsigned short)(128) & (unsigned short)(v1))) & 3] = (unsigned char)((~(unsigned long)(((unsigned char)(((unsigned short)(4660) ^ (unsigned short)(t_s8[((!(unsigned char)(v0))) & 3]))) | (unsigned char)(((3) && (7)))))));
        }
        a2 = (short)((-(unsigned long)((*p_u16))));
    }
    (*p_u32) = (unsigned long)(((short)(((unsigned short)(t_s8[(((unsigned char)(a2))) & 3]) + (unsigned short)(((unsigned long)(t_u8[(((signed char)(g_u16[2]) == (long)(a0))) & 3]) + (unsigned long)(t_u16[(a1) & 3]))))) >> ((((unsigned short)(((unsigned char)(t_s32[((*p_u8)) & 3]) ^ (unsigned char)(t_s8[(7) & 3]))) * (unsigned short)(((unsigned char)(0x7fffffffUL) | (unsigned char)(t_s16[(a1) & 3]))))) & 15)));
    t_s8[(t_s16[(((signed char)(v1))) & 3]) & 3] = (signed char)((unsigned char)t_s8[(t_s16[(((signed char)(v1))) & 3]) & 3] + (unsigned char)(((unsigned char)(((signed char)(g_s16[0]) == (unsigned char)(t_u16[(((unsigned short)(v1) | (unsigned short)(v2))) & 3]))) << ((((unsigned short)((*p_u8)) + (unsigned short)((*p_u8)))) & 7))));
    t_s8[(((unsigned char)(0x12345UL) | (unsigned char)(t_s32[(t_s8[(((unsigned long)(t_u8[((-(unsigned char)(g_s16[2]))) & 3]) >> ((g_u16[2]) & 31))) & 3]) & 3]))) & 3] = (signed char)(a0);
    return (unsigned char)(((((long)(((unsigned long)(g_u32[3]) & (unsigned long)(g_u8[1]))) >> ((((g_s8[2]) || (g_s32[3]))) & 31))) || (a2)));
}

static signed char f3(unsigned short a0, unsigned short a1, short a2)
{
    unsigned char v0 = (unsigned char)256;
    short v1 = (short)5;
    unsigned char i1, i2, i3, i4;
    (void)f0((!(unsigned long)(a0)), ((unsigned char)(4660)), ((unsigned char)(a1) - (unsigned char)(t_u32[(((t_u32[(((unsigned long)((*p_u32)) ^ (unsigned long)(0x12345UL))) & 3]) ? (a2) : ((*p_u16)))) & 3])));
    for (i1 = 0; i1 < 3; i1++) {
        t_u8[(0) & 3] += (unsigned char)(((unsigned char)(((unsigned char)((*p_u32)) / ((unsigned char)((*p_u32)) | 1))) << ((((unsigned short)(a2))) & 7)));
    }
    (*p_u32) = (unsigned long)(((unsigned char)(((unsigned short)(((unsigned short)(t_u16[(((unsigned char)(t_u32[(v0) & 3]) ^ (unsigned char)(t_u32[(((unsigned short)(5) > (short)(g_s8[3]))) & 3]))) & 3]) / ((unsigned short)(127) | 1))) - (unsigned short)(((unsigned char)(255) <= (unsigned char)(t_s32[(((unsigned short)(g_s16[3]) & (unsigned short)(v1))) & 3]))))) <= (signed char)(((((short)(t_s16[(((unsigned short)(t_u32[(((unsigned long)(a2))) & 3]) >= (short)((*p_u32)))) & 3]) > (short)(g_s8[0]))) ? (((unsigned short)((*p_u32)) | (unsigned short)(a2))) : (((unsigned long)(v1)))))));
    if (((unsigned long)(((signed char)(t_u16[(((long)(255) >> ((t_u16[(((unsigned long)(a0) + (unsigned long)(0))) & 3]) & 31))) & 3]) > (unsigned short)(t_u8[(((long)(t_u8[(((signed char)((*p_u16)) <= (long)(t_s8[((((*p_u8)) && (v0))) & 3]))) & 3]))) & 3]))))) {
        t_u32[(v0) & 3] = (unsigned long)(((unsigned short)(((unsigned short)(((unsigned char)(7))) > (unsigned short)(((unsigned char)(1))))) * (unsigned short)(f0(t_s16[(((unsigned short)(g_s16[2]) % ((unsigned short)((*p_u32)) | 1))) & 3], ((unsigned short)(g_s8[1]) & (unsigned short)(a2)), ((unsigned char)(127) / ((unsigned char)(v0) | 1))))));
        t_u32[((~(unsigned long)(256))) & 3] = (unsigned long)(((unsigned long)(((unsigned long)(v0) << ((((unsigned short)(a1) | (unsigned short)(3))) & 31))) >> ((f1(f1(g_u8[2], t_s16[(4660) & 3], v1), ((unsigned long)(t_u16[(((unsigned char)(7) / ((unsigned char)(0xdeadbeefUL) | 1))) & 3])), ((unsigned long)(256) & (unsigned long)(0x8000U)))) & 31)));
        g_u8[0] = (unsigned char)(((unsigned long)(v1) > (unsigned long)(((unsigned short)(((short)(a1) == (unsigned short)(t_s16[(((unsigned long)(g_u8[1]) | (unsigned long)(a1))) & 3]))) - (unsigned short)(t_u32[(t_u16[(((unsigned short)(t_s32[(((unsigned char)(g_s16[0]) ^ (unsigned char)(v0))) & 3]) | (unsigned short)(a2))) & 3]) & 3])))));
    } else {
        a0 = (unsigned short)(((unsigned short)((((*p_u32)) || (((short)(v1) > (unsigned char)(g_u8[1]))))) * (unsigned short)(g_s8[0])));
    }
    (*p_u8) = (unsigned char)(t_s16[(((unsigned char)(g_s16[1]) - (unsigned char)(a0))) & 3]);
    (void)f1(((unsigned char)(a0) & (unsigned char)(t_s32[(((unsigned short)(5) / ((unsigned short)(g_u8[0]) | 1))) & 3])), ((unsigned char)(127) % ((unsigned char)(a0) | 1)), ((signed char)(t_u16[(((long)(g_u8[2]) <= (long)(2))) & 3]) >> ((t_s16[(((unsigned long)(t_s32[(v0) & 3]) - (unsigned long)(g_u16[2]))) & 3]) & 7)));
    if (g_s8[2]) {
        (void)f2(((long)(g_s32[0]) >= (long)(g_s32[0])), ((short)(g_s32[1]) > (short)(g_u8[0])), ((unsigned char)(a2) ^ (unsigned char)(t_u16[(((unsigned char)(g_s16[0]) >> ((0xffffffffUL) & 7))) & 3])));
    } else {
        if (((unsigned short)(((unsigned char)(t_s16[(((unsigned short)(a0) % ((unsigned short)(0x8000U) | 1))) & 3]) * (unsigned char)(g_s8[2]))) << (((-(unsigned short)(t_s16[(((unsigned char)(0xdeadbeefUL) & (unsigned char)(g_u8[0]))) & 3]))) & 15))) {
            v0 = (unsigned char)(((((unsigned short)(((unsigned long)(g_u16[1]) ^ (unsigned long)(0xffffffffUL))) * (unsigned short)(((unsigned short)(g_s8[0]))))) ? (((unsigned char)(((unsigned short)(t_s32[(((unsigned long)(t_s16[(((unsigned short)(t_s32[(t_u8[(((t_u32[(((unsigned long)(t_s32[(((long)(t_s8[(f0(t_s32[(((unsigned char)(t_s16[(((t_u8[(((unsigned char)(0x80000000UL) ^ (unsigned char)((*p_u16)))) & 3]) ? (t_u32[(((signed char)(t_u32[(((unsigned char)(t_s16[((((*p_u32)) ? (t_u16[(t_s16[(((signed char)(v0))) & 3]) & 3]) : (a0))) & 3]) / ((unsigned char)((*p_u32)) | 1))) & 3]) >> ((a0) & 7))) & 3]) : ((*p_u8)))) & 3]) - (unsigned char)(4660))) & 3], g_s32[0], g_s32[1])) & 3]) > (long)(g_u16[1]))) & 3]) < (signed char)(t_s32[(((short)(0x12345UL) >> ((256) & 15))) & 3]))) & 3]) || (g_s16[0]))) & 3]) & 3]) ^ (unsigned short)(0x10000UL))) & 3]))) & 3]) * (unsigned short)(256))))) : ((!(unsigned short)(t_s32[(((unsigned char)(a0) * (unsigned char)(32767))) & 3])))));
            t_u16[((~(unsigned long)(0x7fffffffUL))) & 3] = (unsigned short)(g_u8[3]);
            v1 = (short)((~(unsigned char)(t_u32[(((signed char)(0x80000000UL) >> ((g_s8[2]) & 7))) & 3])));
        } else {
            a1 = (unsigned short)(((unsigned short)(((unsigned short)((!(unsigned char)(g_s8[0]))) >> ((((unsigned short)((*p_u16)) * (unsigned short)(a2))) & 15))) + (unsigned short)(((signed char)((!(unsigned char)(0xffffU)))))));
        }
    }
    return (signed char)(((unsigned long)(((unsigned long)(5) << ((((v0) ? (a2) : (a1))) & 31))) <= (unsigned short)(((((unsigned long)(t_u32[(((unsigned char)(a1))) & 3]) + (unsigned long)(t_u8[(((unsigned char)(a0) * (unsigned char)(g_u32[3]))) & 3]))) ? ((-(unsigned short)(a0))) : (((signed char)(v1) >> ((1) & 7)))))));
}

static unsigned short f4(unsigned short a0, unsigned short a1, long a2)
{
    unsigned char v0 = (unsigned char)0x12345UL;
    unsigned long v1 = (unsigned long)2;
    signed char v2 = (signed char)0xffffU;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned char)(t_s8[(((unsigned long)((*p_u8)))) & 3]);
    for (i1 = 0; i1 < 5; i1++) {
        v0 = (unsigned char)(((unsigned long)(((short)(((unsigned long)(t_s8[(((unsigned short)(v2) << ((t_u32[(((unsigned short)(1) - (unsigned short)(128))) & 3]) & 15))) & 3]) - (unsigned long)(v2))))) + (unsigned long)(((unsigned short)(((unsigned long)(a2) & (unsigned long)(g_s8[1]))) ^ (unsigned short)(((unsigned char)(v1) ^ (unsigned char)(v2)))))));
        if (v1) {
            g_s32[1] = (long)(v0);
            v2 = (signed char)(((unsigned short)(((((long)((*p_u8)) < (unsigned short)(g_u32[1]))) ? (((unsigned char)((*p_u8)) | (unsigned char)(g_u16[1]))) : (((short)(t_u8[(((unsigned long)((*p_u16)))) & 3]) >> ((a0) & 15))))) * (unsigned short)(3)));
            v2 = (signed char)(t_u32[(((short)(0x10000UL) <= (long)(v2))) & 3]);
        } else {
            (*p_u8) = (unsigned char)(((unsigned long)(((((unsigned char)((*p_u32)) << ((a2) & 7))) && (((3) ? (g_s16[3]) : (v1))))) & (unsigned long)(v2)));
        }
    }
    v1 -= (unsigned long)(f3(f1(a2, g_u16[1], t_s8[(t_s8[(((short)(t_u32[(((short)(4660) == (unsigned char)(a1))) & 3]) != (unsigned char)(g_s16[3]))) & 3]) & 3]), ((unsigned long)(t_u16[(t_u16[((*p_u16)) & 3]) & 3])), ((unsigned short)(128) * (unsigned short)(5))));
    v0 = (unsigned char)(((unsigned short)(g_s8[0]) * (unsigned short)(((t_s32[(f2(5, a1, (*p_u32))) & 3]) ? (f2(4660, g_u32[2], g_u32[0])) : (((t_u32[(g_s32[2]) & 3]) ? (t_u8[(((v1) && (g_u32[1]))) & 3]) : (a2)))))));
    (*p_u8) -= (unsigned char)(((short)(((t_u32[(a0) & 3]) ? (127) : (0x80000000UL))) >> ((((unsigned short)(a1) ^ (unsigned short)(t_s16[(128) & 3]))) & 15)));
    return (unsigned short)(f2(v0, f3(128, f2(t_u32[(((unsigned short)(a0) / ((unsigned short)(g_u32[2]) | 1))) & 3], a2, v2), ((long)(a2) >> ((t_u32[(((unsigned short)(v2) / ((unsigned short)((*p_u32)) | 1))) & 3]) & 31))), ((unsigned char)(((unsigned char)(a2) | (unsigned char)(0x7fffffffUL))) % ((unsigned char)(((unsigned char)(g_s32[0]) * (unsigned char)(g_u16[3]))) | 1))));
}

static signed char f5(long a0, signed char a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)5;
    unsigned char i1, i2, i3, i4;
    g_u16[3] = (unsigned short)(0x80000000UL);
    a1 = (signed char)(256);
    a2 = (unsigned char)(((signed char)(f2(t_s8[(t_s16[(t_u8[(((unsigned char)((*p_u8)) * (unsigned char)(1))) & 3]) & 3]) & 3], t_u32[(f2(a1, a2, g_s32[1])) & 3], ((unsigned char)((*p_u16)) + (unsigned char)((*p_u32))))) <= (unsigned char)(((unsigned long)(a0) + (unsigned long)(((unsigned short)(a1) + (unsigned short)(a0)))))));
    t_u32[(t_s16[((*p_u16)) & 3]) & 3] = (unsigned long)((*p_u8));
    return (signed char)(a1);
}

static long f6(long a0, long a1, long a2)
{
    unsigned char v0 = (unsigned char)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    g_u32[0] = (unsigned long)(((unsigned long)(((unsigned char)(((g_s32[1]) ? (1) : (255))) + (unsigned char)(((unsigned char)(0xdeadbeefUL) >> ((256) & 7))))) == (unsigned char)(a2)));
    (*p_u16) |= (unsigned short)(((long)(((long)(a1) <= (signed char)(g_u16[3])))));
    return (long)(7);
}

static unsigned long f7(unsigned char a0, unsigned short a1, short a2)
{
    short v0 = (short)255;
    unsigned long v1 = (unsigned long)0;
    unsigned char v2 = (unsigned char)3;
    unsigned char i1, i2, i3, i4;
    if (t_s8[(((unsigned long)((*p_u32)) << (((*p_u16)) & 31))) & 3]) {
        (*p_u8) = (unsigned char)(((unsigned short)(((unsigned long)(((signed char)(3))))) ^ (unsigned short)(((signed char)(0xffffffffUL) <= (unsigned long)(((unsigned long)(0x80000000UL) << ((g_u32[2]) & 31)))))));
    } else {
        if (((signed char)(((unsigned long)(4660) + (unsigned long)(t_s32[(((unsigned short)(g_s32[0]) * (unsigned short)(g_u32[1]))) & 3]))))) {
            g_u8[1] = (unsigned char)(((unsigned long)(((unsigned char)(g_u8[1]) | (unsigned char)(((unsigned char)(3) + (unsigned char)(a0))))) | (unsigned long)(((signed char)(((short)(a0) >> ((g_u8[2]) & 15))) >= (long)(((unsigned long)((*p_u8)) - (unsigned long)(t_u16[(((signed char)(a2))) & 3])))))));
            g_s16[1] = (short)(((unsigned short)(f1(((unsigned long)(t_s16[(v2) & 3]) < (long)(g_u16[2])), f3(7, a2, t_s8[(((unsigned long)(t_s32[(g_s32[2]) & 3]) + (unsigned long)(a2))) & 3]), ((unsigned char)(3)))) / ((unsigned short)(((unsigned short)(((unsigned short)(t_u16[(((v2) ? (g_s8[3]) : (v0))) & 3]) > (long)(v2))) << ((g_s16[2]) & 15))) | 1)));
            g_u16[0] = (unsigned short)((-(unsigned short)(((short)(((unsigned long)(5))) >> (((*p_u32)) & 15)))));
        } else {
            t_u8[(((short)(0) == (unsigned short)(t_u16[(((long)(t_s16[(((unsigned long)(255) ^ (unsigned long)(a1))) & 3]))) & 3]))) & 3] = (unsigned char)(((unsigned char)(((signed char)(((unsigned long)(v1) ^ (unsigned long)(0x8000U))) > (signed char)(((long)(g_s32[1]))))) >> ((v0) & 7)));
        }
    }
    for (i1 = 0; i1 < 4; i1++) {
        for (i2 = 0; i2 < 1; i2++) {
            g_s16[3] = (short)(((unsigned char)(((unsigned short)(((long)(t_u8[(t_s8[(((a1) ? (0) : (v1))) & 3]) & 3]))) % ((unsigned short)(g_s8[1]) | 1))) << ((v2) & 7)));
            (*p_u16) = (unsigned short)(128);
        }
        for (i2 = 0; i2 < 2; i2++) {
            g_s16[1] = (short)(g_u8[2]);
        }
    }
    t_s16[(((unsigned long)(g_s16[2]) >> ((0x12345UL) & 31))) & 3] = (short)(((((unsigned char)((((*p_u32)) || (0x10000UL))) % ((unsigned char)(((unsigned char)((*p_u8)) / ((unsigned char)(0x12345UL) | 1))) | 1))) ? (((t_u16[(((long)((*p_u32)) > (unsigned long)(2))) & 3]) || (((long)(32767) >> ((0x12345UL) & 31))))) : (((signed char)(t_u8[(v0) & 3]) >> ((v2) & 7)))));
    g_u16[2] += (unsigned short)(((unsigned short)(((long)(t_s32[(((short)(a0))) & 3]) >> ((3) & 31))) | (unsigned short)(((unsigned char)(t_s32[(((unsigned short)(3) << ((t_s8[(a2) & 3]) & 15))) & 3]) << ((t_u8[(((unsigned char)(t_u8[(((long)(32767) >> (((*p_u8)) & 31))) & 3]) / ((unsigned char)(a1) | 1))) & 3]) & 7)))));
    t_u32[(((unsigned char)(g_u32[2]) & (unsigned char)(g_s8[0]))) & 3] |= (unsigned long)(3);
    if (a1) {
        (*p_u8) -= (unsigned char)(((unsigned short)(a0) ^ (unsigned short)(((unsigned long)(0x12345UL) == (long)(a2)))));
    } else {
        if (((unsigned short)(((v0) ? (t_u8[(((unsigned char)(g_u8[1]) * (unsigned char)(0xffffU))) & 3]) : (g_s32[0]))) * (unsigned short)(((unsigned long)((*p_u16)) & (unsigned long)(t_u16[(((unsigned char)(t_s8[(((unsigned char)(v2) % ((unsigned char)(a0) | 1))) & 3]) * (unsigned char)(t_s32[(((long)(0x80000000UL) == (long)((*p_u32)))) & 3]))) & 3]))))) {
            g_s32[0] = (long)(((unsigned long)((((((*p_u32)) ? (t_s16[(a0) & 3]) : (t_u16[(((a0) && (a1))) & 3]))) ? (t_s8[(((unsigned short)((*p_u32)) * (unsigned short)((*p_u8)))) & 3]) : (((unsigned char)(g_u8[2]) ^ (unsigned char)((*p_u32)))))) ^ (unsigned long)(((unsigned char)(((unsigned short)(v2) >> ((t_u8[(g_u8[1]) & 3]) & 15))) + (unsigned char)(((unsigned short)(v0) - (unsigned short)(128)))))));
            g_u8[0] = (unsigned char)(f5(7, ((unsigned long)(((unsigned char)(t_u32[(t_u16[(((unsigned long)(t_u8[(((unsigned char)((*p_u32)) | (unsigned char)(t_s8[(((long)((*p_u8)) >> ((g_u32[1]) & 31))) & 3]))) & 3]) ^ (unsigned long)((*p_u8)))) & 3]) & 3]) % ((unsigned char)(g_s32[2]) | 1))) - (unsigned long)(g_u8[0])), ((unsigned short)(((unsigned short)(v1))) >> ((((signed char)(g_u8[2]))) & 15))));
            g_s8[0] = (signed char)((-(unsigned long)(((unsigned long)(((unsigned short)(5) | (unsigned short)(v0))) ^ (unsigned long)(((unsigned long)(g_u8[0]) != (long)((*p_u32))))))));
        } else {
            a1 = (unsigned short)(a2);
            v1 = (unsigned long)(f4(((unsigned long)(((unsigned char)(v0) >= (unsigned long)(7))) + (unsigned long)(((unsigned char)(4660) >> ((0x7fffffffUL) & 7)))), ((unsigned long)(256) & (unsigned long)(f1(a1, (*p_u8), g_s8[3]))), ((unsigned short)(((unsigned short)(t_s8[(((unsigned char)(a2) % ((unsigned char)(0x8000U) | 1))) & 3]) % ((unsigned short)((*p_u8)) | 1))) << ((((unsigned char)(v2) / ((unsigned char)(t_u16[(((unsigned short)(v1) % ((unsigned short)(a1) | 1))) & 3]) | 1))) & 15))));
        }
        t_s16[(v0) & 3] = (short)(((unsigned char)(((unsigned char)(128) << ((((unsigned char)((*p_u16)) / ((unsigned char)(v0) | 1))) & 7))) | (unsigned char)(a0)));
    }
    return (unsigned long)(((((short)(((long)(g_u8[2]) <= (unsigned short)((*p_u32)))) >> ((((a1) || ((*p_u8)))) & 15))) && (t_s32[(5) & 3])));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (short)fz_in[j][1], (unsigned char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (long)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (unsigned char)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned short)fz_in[j][9], (unsigned short)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned short)fz_in[j][12], (unsigned short)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((long)fz_in[j][15], (signed char)fz_in[j][16], (unsigned char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((long)fz_in[j][18], (long)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (unsigned short)fz_in[j][22], (short)fz_in[j][23]);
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
