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
    {0x5d4aUL, 0x7dbfUL, 0xbd13UL, 0xdead6790UL, 0x18573UL, 0x1cae7UL, 0x4da8UL, 0xcda6UL, 0x6d07UL, 0x1c0cUL, 0x66b7UL, 0x1d526UL, 0x1d8eUL, 0xc447UL, 0xaafcUL, 0x728aUL, 0x4699UL, 0xeaf3UL, 0x71cfUL, 0x471dUL, 0xffffe708UL, 0x8e40UL, 0x8000c442UL, 0xeaa7UL},
    {0xffff6b86UL, 0xffff5cd2UL, 0xd412UL, 0x366eUL, 0x4712UL, 0x2ce7UL, 0x86adUL, 0x5a3aUL, 0xc72fUL, 0x4d17UL, 0xcdcfUL, 0x50a7UL, 0x6e8dUL, 0x58b9UL, 0xf362UL, 0x7db4UL, 0xf356UL, 0x8000784cUL, 0x2d80UL, 0x7fff1e99UL, 0xb2daUL, 0xc818UL, 0x7287UL, 0xffff1caeUL},
    {0x7fff7dd3UL, 0x9898UL, 0xf30fUL, 0xc590UL, 0x72ccUL, 0x7c62UL, 0xa81fUL, 0x8888UL, 0x80004b60UL, 0xd75aUL, 0x1e376UL, 0x5ba8UL, 0xe3deUL, 0x44cdUL, 0xfc21UL, 0x11ae5UL, 0x3b0UL, 0xf8a7UL, 0x1dce2UL, 0x7c06UL, 0x50c7UL, 0xdeadb516UL, 0xdead8577UL, 0x6a15UL},
    {0x777eUL, 0x1a832UL, 0x199d0UL, 0x9c4cUL, 0x322cUL, 0xad96UL, 0x95dUL, 0xa67fUL, 0x7fff6a7eUL, 0x9fa5UL, 0x3b3dUL, 0xa0b2UL, 0x12eaUL, 0xf05dUL, 0x1055UL, 0x8d74UL, 0xcd2bUL, 0xd5a3UL, 0x4c92UL, 0xf6b8UL, 0x4445UL, 0xdeada609UL, 0xd5adUL, 0xcb53UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x6d33e77aUL, 0xaa7cb1a3UL, 0x92b03444UL, 0xa1f087bbUL, 0x9e90613dUL, 0xb54ef6ebUL, 0x92d4a0b8UL, 0xc0f3ac8cUL, 0xb780a66eUL, 0x12ad41aaUL, 0x39118fc0UL, 0xb5a9f530UL, 0x18074d2eUL, 0xb10ccbf1UL, 0xfc38dec4UL, 0x78a9f27fUL, 0x69d722acUL, 0xdeb9f7dcUL, 0xb14510a8UL, 0x512cff85UL, 0x79889341UL, 0x5c759af8UL, 0xdb68bf07UL, 0x5856a5aeUL, 0x14fb5de0UL, 0x2cd7e9d8UL, 0x39294ff0UL, 0xcb6cd57dUL, 0x3d3a1e61UL, 0x9b54e0edUL, 0x34074e33UL, 0xe5c69cc0UL, 0xfae6afa2UL, 0x665447b7UL, 0xd198d171UL, 0x575bf326UL, 0x88aed79eUL, 0xfe452953UL, 0x9223f538UL, 0x26dcf1aaUL, 0xe556d67cUL, 0x3dd5127dUL, 0xacbc839bUL, 0xac1210daUL, 0xbf8e63a7UL, 0x406f0dacUL, 0x98a4caacUL, 0x8085e591UL},
    {0x28b59e4cUL, 0xb99dd458UL, 0xab1bc130UL, 0x3234eeddUL, 0xc28bb480UL, 0x81a81a15UL, 0xecf8cbc2UL, 0x49a77286UL, 0x5ce35774UL, 0x84511298UL, 0xe8b0ed37UL, 0x68097e47UL, 0x8c2bf21UL, 0xb26bb92cUL, 0x326aa4aeUL, 0xc5eda081UL, 0xab27bdbaUL, 0x689f2c50UL, 0xfa7e6bc2UL, 0xd75015feUL, 0x171de65aUL, 0xc18fdcUL, 0x14c46d38UL, 0xe84dc68bUL, 0x607a5c4eUL, 0xdceec35dUL, 0x94b1dc14UL, 0x3afb8f71UL, 0x4045977bUL, 0xcdf8f0fcUL, 0xee83c109UL, 0x9fa09ee6UL, 0x6ea4d914UL, 0x6e885facUL, 0x422ce85cUL, 0x944adb35UL, 0x9e8082aeUL, 0xc6130a96UL, 0x9afc4f87UL, 0x7788102eUL, 0x65386f0cUL, 0x21ced887UL, 0xdb2ff448UL, 0xb98846dbUL, 0x5366855dUL, 0x4e4a4a0bUL, 0x6657a67dUL, 0xcc6d4d50UL},
    {0x48f72cdfUL, 0xfeeda81fUL, 0xfeaa0e36UL, 0xd0ca5edbUL, 0xf04ff69aUL, 0xe535a17dUL, 0xa984d74dUL, 0x9e4da32fUL, 0xd1572c9eUL, 0x3f86c808UL, 0x5b62038UL, 0xdd22bcfdUL, 0x1e884d29UL, 0xa30e5c12UL, 0x7689b8f6UL, 0xbeccb54UL, 0x576a94c8UL, 0x2340791dUL, 0x2ec08adfUL, 0x646655e1UL, 0x48e5c36dUL, 0xd33f328bUL, 0x788c0c48UL, 0xf6ffe85fUL, 0x98f0d219UL, 0xc61b7a9bUL, 0x7263b991UL, 0xebce710fUL, 0x5987a85eUL, 0xa4d9f234UL, 0x1e68d02aUL, 0x7b0e15ddUL, 0x358e8d53UL, 0xe08a9708UL, 0x41ae61c7UL, 0xdb85a914UL, 0x604bed56UL, 0x4d11afedUL, 0x8be95dacUL, 0xae3601a9UL, 0x36bcd4e5UL, 0x4693f6feUL, 0xf3b907faUL, 0xb535ce0dUL, 0x4395f257UL, 0x94ab88c1UL, 0x8e983f92UL, 0xdb8cbd7eUL},
    {0xaa4acd95UL, 0x12e950b7UL, 0xcce54856UL, 0xfec20488UL, 0xdc280789UL, 0x5bbbc5daUL, 0xd584b292UL, 0xd5abd5ffUL, 0x7d8d1617UL, 0xecf74db0UL, 0xe30e4170UL, 0x26af429fUL, 0x3b20d397UL, 0x3ded7ab8UL, 0x674d19ecUL, 0x71ebd76aUL, 0x8c0234edUL, 0x1bd1a731UL, 0xb033de9eUL, 0xc92f1bd6UL, 0xce742ffdUL, 0x23b0a5e7UL, 0x20151c06UL, 0xedc4fbeaUL, 0xb3bb927UL, 0x77b757f6UL, 0x2013d055UL, 0x45500222UL, 0x5c505609UL, 0x76f2d412UL, 0xa0e22638UL, 0x2071aa2bUL, 0x4180f86cUL, 0x2760a97cUL, 0xd9fdb2eUL, 0x7e9eecccUL, 0xee134a17UL, 0x6899b2cfUL, 0x4d2f9169UL, 0x342cccbfUL, 0xb70cf393UL, 0x5e301785UL, 0x8f82fd68UL, 0xcb58fd56UL, 0xcbef3c6aUL, 0xe06e891UL, 0x72444d35UL, 0xe2659073UL},
};

static short f0(long a0, unsigned short a1, unsigned short a2);
static unsigned char f1(signed char a0, long a1, short a2);
static signed char f2(unsigned long a0, long a1, long a2);
static short f3(unsigned long a0, unsigned char a1, long a2);
static long f4(long a0, unsigned short a1, long a2);
static unsigned short f5(signed char a0, unsigned char a1, signed char a2);
static unsigned short f6(unsigned short a0, unsigned char a1, unsigned long a2);
static unsigned long f7(unsigned char a0, unsigned long a1, unsigned char a2);

static short f0(long a0, unsigned short a1, unsigned short a2)
{
    signed char v0 = (signed char)0xffffffffUL;
    signed char v1 = (signed char)0;
    signed char v2 = (signed char)1;
    unsigned char i1, i2, i3, i4;
    if (((unsigned char)(((unsigned char)((*p_u16)) - (unsigned char)(5))) % ((unsigned char)((((*p_u8)) && ((*p_u32)))) | 1))) {
        if (((unsigned short)(t_s32[(((long)((*p_u8)) != (unsigned long)(g_s32[2]))) & 3]) & (unsigned short)(255))) {
            a2 = (unsigned short)(t_s8[((-(unsigned long)(3))) & 3]);
            g_u16[0] = (unsigned short)(0xffffU);
            a2 = (unsigned short)(((unsigned char)((-(unsigned long)((!(unsigned char)((*p_u16)))))) / ((unsigned char)(((long)(((unsigned short)(a2))) <= (long)(((255) || (g_u8[0]))))) | 1)));
        } else {
            g_u32[0] = (unsigned long)(((unsigned char)(((unsigned char)(255) == (signed char)(((a0) ? (0x8000U) : (3))))) >> ((((unsigned char)(((unsigned short)(g_u32[2]) * (unsigned short)(t_s32[(0xffffffffUL) & 3]))) == (unsigned short)(t_u32[(((unsigned long)(2) - (unsigned long)(v2))) & 3]))) & 7)));
        }
    } else {
        p_u8 = &t_u8[(((unsigned char)((*p_u32)) - (unsigned char)(4660))) & 3];
        (*p_u32) |= (unsigned long)((*p_u16));
    }
    g_s16[2] = (short)(a0);
    g_u8[1] = (unsigned char)(((unsigned char)(g_s8[2]) - (unsigned char)(((signed char)(((signed char)((*p_u32)))) != (long)(256)))));
    t_s32[(((long)(0x12345UL))) & 3] = (long)(((unsigned long)(((unsigned short)(((long)(0xdeadbeefUL) < (unsigned long)(g_u16[0]))) >> ((256) & 15))) | (unsigned long)(((unsigned char)(((unsigned long)(32767) ^ (unsigned long)(t_u32[(((unsigned char)((*p_u16)) << ((a1) & 7))) & 3]))) % ((unsigned char)(v1) | 1)))));
    v0 = (signed char)(((unsigned short)(((unsigned char)(((unsigned char)(t_u32[((~(unsigned char)(v0))) & 3]) >> ((3) & 7))) >> ((((g_u16[3]) ? (t_u16[(((long)(g_s32[1]) >= (signed char)(1))) & 3]) : (v2))) & 7))) ^ (unsigned short)(((unsigned long)(((unsigned char)(0xffffU) ^ (unsigned char)(t_s16[(((unsigned char)((*p_u32)) == (short)(0x8000U))) & 3]))) | (unsigned long)(a0)))));
    p_u16 = &t_u16[(v2) & 3];
    return (short)(a2);
}

static unsigned char f1(signed char a0, long a1, short a2)
{
    unsigned short v0 = (unsigned short)256;
    signed char v1 = (signed char)0x12345UL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        (void)f0(((unsigned short)((*p_u32)) >= (unsigned long)(g_s16[3])), g_s8[1], ((a1) && (g_u8[1])));
        t_s32[(((unsigned char)(0x10000UL) / ((unsigned char)(0x8000U) | 1))) & 3] = (long)(((unsigned long)(((unsigned char)(((long)(t_s16[(((short)(a1) >> ((0xffffffffUL) & 15))) & 3]))) % ((unsigned char)(g_u16[1]) | 1))) << ((((unsigned long)(((short)(g_s16[1]) >> (((*p_u32)) & 15))) >> ((t_u32[(((255) ? (g_s8[2]) : (1))) & 3]) & 31))) & 31)));
    }
    if (((unsigned short)(((unsigned short)(1) + (unsigned short)(a0))) | (unsigned short)(((short)(v0) >> ((g_u8[3]) & 15))))) {
        if (f0(f0((*p_u32), g_s16[3], t_s16[(t_s16[(((unsigned short)((*p_u16)) & (unsigned short)(t_u8[(((unsigned short)(t_u32[(((unsigned short)(t_s16[(((unsigned long)(a0) >> (((*p_u32)) & 31))) & 3]) - (unsigned short)(7))) & 3]) > (unsigned long)((*p_u16)))) & 3]))) & 3]) & 3]), t_u32[(t_s16[(((unsigned char)(0x8000U) * (unsigned char)(g_u8[2]))) & 3]) & 3], ((unsigned long)(t_u32[(((signed char)(128) >> ((t_s8[(((unsigned short)(g_u32[2]) + (unsigned short)(a1))) & 3]) & 7))) & 3]) | (unsigned long)(t_s32[(((unsigned char)(128) ^ (unsigned char)(4660))) & 3])))) {
            a0 = (signed char)(((unsigned long)(((unsigned short)(a1))) | (unsigned long)(((unsigned long)(f0(t_s32[(((unsigned short)(g_s32[2]) >> ((7) & 15))) & 3], g_s16[1], 127)) - (unsigned long)(((unsigned long)(a2) | (unsigned long)(v0)))))));
        } else {
            g_u16[3] = (unsigned short)(((((t_s8[(((unsigned char)(g_s32[2]) - (unsigned char)(a2))) & 3]) || (((unsigned short)(t_s16[(((unsigned short)(g_s16[1]) / ((unsigned short)(0x12345UL) | 1))) & 3]))))) ? (((unsigned long)(t_u32[(((unsigned short)(t_u16[(32767) & 3]) % ((unsigned short)(5) | 1))) & 3]) + (unsigned long)(f0(a2, v0, (*p_u32))))) : ((-(unsigned char)(((signed char)(t_s32[(((unsigned char)(g_u16[3]) / ((unsigned char)(g_s32[2]) | 1))) & 3]) >> ((4660) & 7)))))));
        }
    } else {
        t_u16[(((signed char)(g_s32[2]) <= (unsigned char)(0x8000U))) & 3] = (unsigned short)(((signed char)(((unsigned short)(((short)(v1) >> ((v1) & 15))) * (unsigned short)(((unsigned short)(v0)))))));
    }
    if (g_u8[2]) {
        a2 = (short)(((unsigned char)(f0(a1, ((t_s32[(t_u16[(((unsigned long)(g_s16[1]) > (short)(t_s32[(f0(g_s16[0], a1, 2)) & 3]))) & 3]) & 3]) || (t_s16[(g_s32[2]) & 3])), (-(unsigned long)(g_u8[3])))) >= (short)((~(unsigned char)(((unsigned char)(v0) * (unsigned char)(t_s16[(((unsigned short)(v0) * (unsigned short)(t_s8[(((g_s16[1]) ? (g_s16[1]) : ((*p_u32)))) & 3]))) & 3])))))));
        (*p_u8) = (unsigned char)(((unsigned char)(((unsigned char)(((unsigned short)(g_s8[3]) * (unsigned short)(v0))) << (((((*p_u8)) || (t_s8[(g_s16[3]) & 3]))) & 7)))));
        t_s8[(a0) & 3] = (signed char)(((unsigned short)(((((unsigned short)(g_s32[3]) << ((g_u8[1]) & 15))) && (a2))) + (unsigned short)(((unsigned short)(((unsigned short)((*p_u32)) - (unsigned short)(t_u8[(g_u8[1]) & 3]))) + (unsigned short)(((unsigned char)(a1) >= (unsigned short)(g_u16[2])))))));
    } else {
        (void)f0((!(unsigned char)(t_u32[(((unsigned char)(g_u8[0]) | (unsigned char)(v1))) & 3])), 255, 1);
        if (f0(((short)(t_s32[(f0(t_u8[(((unsigned short)(g_u16[3]) / ((unsigned short)(g_u8[1]) | 1))) & 3], t_s8[(((unsigned long)(a0) + (unsigned long)(g_s8[3]))) & 3], v1)) & 3]) >> ((g_s32[2]) & 15)), (*p_u32), ((g_u32[2]) ? (v1) : (0xffffU)))) {
            g_s8[2] = (signed char)(((short)(g_s16[3])));
            a2 = (short)(((unsigned long)(((unsigned short)(f0(t_s16[(((unsigned char)(0x12345UL) % ((unsigned char)(0x8000U) | 1))) & 3], 256, g_s16[3])) & (unsigned short)(((unsigned long)(3) == (signed char)(g_s32[1]))))) & (unsigned long)(a1)));
        } else {
            a2 = (short)((*p_u8));
            g_u32[0] = (unsigned long)(f0(7, t_u16[(((a1) ? ((*p_u8)) : ((*p_u8)))) & 3], ((unsigned short)(((v0) ? (0xffffU) : (g_u16[2]))) != (short)(((unsigned short)((*p_u16)) ^ (unsigned short)(0x12345UL))))));
        }
    }
    t_u32[(((signed char)(0x7fffffffUL) <= (signed char)(v1))) & 3] = (unsigned long)((~(unsigned char)(g_s8[3])));
    (*p_u8) ^= (unsigned char)(((t_u32[(((a2) && (a1))) & 3]) ? (t_s8[(a0) & 3]) : (((long)(v0) >= (signed char)((*p_u32))))));
    g_u16[1] = (unsigned short)((!(unsigned char)(t_s16[(0x8000U) & 3])));
    (void)f0(((short)(g_u32[0]) < (unsigned short)(g_s16[0])), a0, ((unsigned char)(g_u32[2]) % ((unsigned char)(t_s16[(((a1) && (0x8000U))) & 3]) | 1)));
    return (unsigned char)((-(unsigned short)(((unsigned short)(t_s16[(((unsigned char)((*p_u8)) * (unsigned char)(0x12345UL))) & 3])))));
}

static signed char f2(unsigned long a0, long a1, long a2)
{
    unsigned short v0 = (unsigned short)0x80000000UL;
    short v1 = (short)2;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned short)(a1);
    if (((unsigned long)(((unsigned char)(g_s8[2]) * (unsigned char)(t_s16[(g_s32[0]) & 3]))) & (unsigned long)(((unsigned long)(0xffffU) & (unsigned long)(v0))))) {
        t_u16[(((unsigned long)(0xdeadbeefUL) << ((256) & 31))) & 3] = (unsigned short)(((unsigned short)(((((short)(a1) >= (short)(0xffffffffUL))) ? (3) : ((~(unsigned long)(5))))) >= (unsigned short)(((unsigned char)(t_u16[(v0) & 3]) * (unsigned char)(((short)(t_s16[(((unsigned char)(g_u16[2]))) & 3]) >= (long)(t_u16[(((unsigned long)(t_u8[(((unsigned short)(t_u8[((~(unsigned char)(5))) & 3]) / ((unsigned short)(t_u32[(((unsigned char)(t_u8[(a1) & 3]))) & 3]) | 1))) & 3]) ^ (unsigned long)(255))) & 3])))))));
    } else {
        g_u32[2] &= (unsigned long)(((unsigned char)(t_u8[(0x7fffffffUL) & 3]) * (unsigned char)(((unsigned char)((*p_u16)) > (short)(g_s16[0])))));
    }
    (void)f1(((short)(a1) >> ((t_u8[(((unsigned short)(a1) * (unsigned short)(v1))) & 3]) & 15)), ((unsigned short)(2) >> (((*p_u32)) & 15)), ((long)(t_u32[(t_u16[(((unsigned short)((*p_u32)) - (unsigned short)(0x80000000UL))) & 3]) & 3]) >> ((0x7fffffffUL) & 31)));
    (*p_u8) = (unsigned char)(((unsigned short)(((unsigned char)(((unsigned char)(g_u16[0]) * (unsigned char)(v0))))) * (unsigned short)(((unsigned char)(g_s32[0]) ^ (unsigned char)(((unsigned char)(3) ^ (unsigned char)(v0)))))));
    t_s16[((~(unsigned short)(g_u8[2]))) & 3] = (short)(((short)(((unsigned short)(((unsigned short)(0x7fffffffUL) / ((unsigned short)(a0) | 1))) ^ (unsigned short)((!(unsigned short)((*p_u16)))))) >> ((f1(t_s16[(((unsigned long)(a1) + (unsigned long)(g_u16[0]))) & 3], ((short)(a1) == (unsigned char)(a1)), ((long)(2) >> (((*p_u16)) & 31)))) & 15)));
    return (signed char)(f0(g_s8[3], a2, 0x10000UL));
}

static short f3(unsigned long a0, unsigned char a1, long a2)
{
    unsigned long v0 = (unsigned long)0x7fffffffUL;
    unsigned long v1 = (unsigned long)0xffffffffUL;
    short v2 = (short)0x7fffffffUL;
    unsigned char v3 = (unsigned char)256;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned char)(((long)(t_u32[(((unsigned short)(g_s32[3]) & (unsigned short)(t_s16[(((unsigned char)(t_u8[(((unsigned char)(g_s8[3]) >> ((t_u8[(t_u16[(((v3) ? (a1) : (t_s32[(((unsigned long)(g_s8[0]) ^ (unsigned long)(3))) & 3]))) & 3]) & 3]) & 7))) & 3]) << ((a0) & 7))) & 3]))) & 3])));
    p_u32 = &t_u32[(((0x8000U) ? (g_u16[3]) : (t_u16[(f2(v2, a0, (*p_u32))) & 3]))) & 3];
    g_s32[1] = (long)(f1(((unsigned char)(((unsigned long)(g_u16[3]))) << (((((*p_u8)) ? (g_u32[0]) : (v1))) & 7)), f0(((long)(v2) <= (unsigned long)(g_u32[3])), ((unsigned short)(a0) * (unsigned short)(5)), ((unsigned short)(t_s16[(((unsigned char)(1) | (unsigned char)(v3))) & 3]) < (unsigned short)(t_s16[(((unsigned char)(t_u16[(((signed char)(g_u32[0]) > (signed char)(v1))) & 3]))) & 3]))), g_u8[1]));
    return (short)(a2);
}

static long f4(long a0, unsigned short a1, long a2)
{
    unsigned char v0 = (unsigned char)1;
    short v1 = (short)127;
    unsigned char v2 = (unsigned char)0xffffU;
    signed char v3 = (signed char)3;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)(((unsigned short)(f0(((unsigned short)((*p_u32)) << (((*p_u8)) & 15)), ((unsigned long)(a1) > (unsigned long)((*p_u32))), (~(unsigned short)(t_u16[(f1((*p_u8), 4660, a1)) & 3])))) + (unsigned short)(((unsigned short)((*p_u16)) ^ (unsigned short)(g_u16[2])))));
    if (((unsigned char)(t_s8[(256) & 3]) * (unsigned char)(((g_s16[0]) ? (0) : (v0))))) {
        g_s32[0] = (long)(((unsigned long)(((long)(((unsigned long)(g_u8[0]) ^ (unsigned long)(0xffffffffUL))) >> ((((signed char)(g_u16[0]) < (unsigned long)(0x12345UL))) & 31))) ^ (unsigned long)(((unsigned short)(((signed char)(t_s8[(a1) & 3]) != (unsigned short)(g_u8[3]))) & (unsigned short)(((unsigned char)(0x12345UL) + (unsigned char)(t_u32[(7) & 3])))))));
        for (i2 = 0; i2 < 1; i2++) {
            v0 = (unsigned char)(((unsigned char)(((unsigned short)(((unsigned short)(t_u16[(((long)(a0))) & 3]) ^ (unsigned short)(a0))) << ((((unsigned short)(256) ^ (unsigned short)(g_s8[1]))) & 15))) << ((g_u8[0]) & 7)));
        }
        for (i2 = 0; i2 < 4; i2++) {
            g_s32[3] = (long)(2);
        }
    } else {
        g_s8[0] = (signed char)(((signed char)(((unsigned char)(((signed char)(a0))) * (unsigned char)(((unsigned short)((*p_u8)) + (unsigned short)(0xffffU))))) >> (((~(unsigned char)(128))) & 7)));
        p_u16 = &t_u16[(((unsigned char)(a1) % ((unsigned char)(g_u8[3]) | 1))) & 3];
    }
    a1 &= (unsigned short)(((unsigned char)(((unsigned char)(4660) ^ (unsigned char)(v0))) % ((unsigned char)(((signed char)(v2))) | 1)));
    t_u32[(((unsigned short)(g_s8[2]) << ((g_s16[3]) & 15))) & 3] = (unsigned long)(((unsigned short)(g_u8[2]) % ((unsigned short)(a2) | 1)));
    for (i1 = 0; i1 < 5; i1++) {
        t_u32[(v0) & 3] = (unsigned long)(((((long)(((unsigned char)(v3) / ((unsigned char)(0xffffU) | 1))) >> ((((unsigned short)(g_s16[1]) - (unsigned short)(g_u16[2]))) & 31))) ? (((signed char)(t_s16[(((unsigned long)(g_s8[0]) + (unsigned long)(t_s32[(((long)(1) >> (((*p_u16)) & 31))) & 3]))) & 3]) == (unsigned char)(((unsigned short)(g_u16[2]) >> (((*p_u16)) & 15))))) : (((long)(t_u32[((~(unsigned long)(0x80000000UL))) & 3])))));
        (void)f1(((unsigned char)(t_u32[(((unsigned char)(g_u16[2]) == (signed char)(t_s16[(((unsigned char)((*p_u16)) >> ((g_u32[0]) & 7))) & 3]))) & 3]) % ((unsigned char)(4660) | 1)), (!(unsigned char)((*p_u32))), f3(1, g_s32[1], g_s16[2]));
    }
    a2 = (long)(f2(5, 0xdeadbeefUL, ((((g_s16[0]) || (0x7fffffffUL))) && (((short)(g_s16[2]))))));
    if ((-(unsigned long)(((unsigned char)(256) * (unsigned char)(0x7fffffffUL))))) {
        t_s16[(f2(g_s32[0], (*p_u8), g_u32[3])) & 3] = (short)((unsigned short)t_s16[(f2(g_s32[0], (*p_u8), g_u32[3])) & 3] | (unsigned short)(((long)(t_s8[(((unsigned long)(v0) == (unsigned short)(256))) & 3]) != (unsigned short)(((unsigned char)(t_s32[(((short)(a1) <= (long)((*p_u16)))) & 3]) >> ((t_s16[(t_u8[(((unsigned char)(0xdeadbeefUL) + (unsigned char)((*p_u8)))) & 3]) & 3]) & 7))))));
        p_u32 = &t_u32[(t_u32[(((unsigned char)(t_s32[(((unsigned char)((*p_u8)) << ((g_u16[3]) & 7))) & 3]) % ((unsigned char)(g_u16[0]) | 1))) & 3]) & 3];
    } else {
        v1 = (short)(((long)(((unsigned long)(t_u32[(((unsigned short)(0x80000000UL) / ((unsigned short)(127) | 1))) & 3]) != (unsigned char)(((unsigned char)((*p_u8)) & (unsigned char)(g_s8[1]))))) >> ((((unsigned short)(((unsigned short)(v2))) * (unsigned short)(((long)(v0) < (short)(g_s8[2]))))) & 31)));
        if (((unsigned short)(f3(a1, 0x7fffffffUL, g_u8[3])) + (unsigned short)(((unsigned short)(7) > (signed char)(g_u32[0]))))) {
            a0 = (long)(127);
        } else {
            v0 = (unsigned char)(t_u32[(((t_u8[(((unsigned char)(t_u32[(((signed char)((*p_u8)) == (short)(g_u16[1]))) & 3]) / ((unsigned char)(127) | 1))) & 3]) && (g_u16[2]))) & 3]);
            t_s8[(((unsigned short)(a2) > (signed char)(v3))) & 3] = (signed char)(((unsigned short)(((unsigned short)(t_s8[(((signed char)(t_s8[(((unsigned short)(v3))) & 3]) >> ((v2) & 7))) & 3]) << ((((t_s32[(t_s32[(((unsigned short)(g_s16[3]) > (long)(a2))) & 3]) & 3]) || (1))) & 15))) >> ((7) & 15)));
        }
    }
    return (long)(((short)(((unsigned long)(t_s16[(g_s8[2]) & 3]))) >> ((t_s16[(((g_u32[0]) ? (a2) : (v2))) & 3]) & 15)));
}

static unsigned short f5(signed char a0, unsigned char a1, signed char a2)
{
    signed char v0 = (signed char)0x80000000UL;
    unsigned char v1 = (unsigned char)256;
    unsigned char i1, i2, i3, i4;
    (void)f1(((unsigned short)(g_s8[3]) * (unsigned short)(t_u32[(((unsigned long)(a2) | (unsigned long)(g_u8[1]))) & 3])), ((unsigned short)((*p_u8)) << ((a2) & 15)), ((unsigned char)(t_u8[(g_s8[3]) & 3]) * (unsigned char)(g_u16[0])));
    g_u16[2] = (unsigned short)((-(unsigned char)(((0xffffU) ? (0xffffU) : (((unsigned short)(0xffffffffUL) - (unsigned short)(32767)))))));
    for (i1 = 0; i1 < 1; i1++) {
        t_u32[(((unsigned char)((*p_u8)) * (unsigned char)(2))) & 3] = (unsigned long)(((unsigned short)(((unsigned long)((*p_u8)) | (unsigned long)(((signed char)(v1))))) == (signed char)(t_s32[(((unsigned short)(t_u16[(((unsigned short)(t_u16[(((unsigned char)(a2) | (unsigned char)(g_u8[3]))) & 3]))) & 3]) >> ((g_s16[0]) & 15))) & 3])));
        g_u32[3] |= (unsigned long)(((unsigned char)(((unsigned char)(t_s32[(((unsigned long)(0x10000UL))) & 3]) % ((unsigned char)(1) | 1)))));
        a2 = (signed char)((*p_u16));
    }
    g_s16[3] = (short)(((((unsigned char)(t_s32[(((unsigned short)(32767) - (unsigned short)(g_u32[0]))) & 3]) ^ (unsigned char)(t_s8[(((unsigned long)(a1) ^ (unsigned long)(0x8000U))) & 3]))) ? (((unsigned char)(((unsigned long)((*p_u8)) - (unsigned long)(t_u16[(((unsigned short)(t_s8[(f0((*p_u8), t_u32[(((unsigned short)(g_s8[3]) / ((unsigned short)(127) | 1))) & 3], a2)) & 3]) == (unsigned char)(t_u32[(((unsigned short)(t_u32[(f3(a0, t_s32[(t_s32[(((short)(127) >> ((g_u8[0]) & 15))) & 3]) & 3], v1)) & 3]) & (unsigned short)(v0))) & 3]))) & 3]))) | (unsigned char)(((unsigned char)(a2) / ((unsigned char)(t_s8[(g_s32[0]) & 3]) | 1))))) : (((unsigned long)(((unsigned short)((*p_u8)) * (unsigned short)(a1))) != (unsigned char)(((unsigned short)(g_s16[1])))))));
    return (unsigned short)(((unsigned char)(((unsigned long)(((unsigned char)(t_s32[(((2) && (a0))) & 3]) | (unsigned char)(t_s16[(f1(g_u32[2], t_u16[(((signed char)(2) >> ((t_s32[(t_u16[((*p_u16)) & 3]) & 3]) & 7))) & 3], 4660)) & 3]))) + (unsigned long)(((unsigned long)(2) + (unsigned long)(a0))))) * (unsigned char)(((unsigned char)(((unsigned long)(g_u8[3]) << ((t_u16[(((unsigned char)(0xffffU) & (unsigned char)(t_u32[((*p_u16)) & 3]))) & 3]) & 31))) & (unsigned char)(((unsigned short)(0x10000UL) % ((unsigned short)(a2) | 1)))))));
}

static unsigned short f6(unsigned short a0, unsigned char a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)0x10000UL;
    unsigned char v1 = (unsigned char)0x12345UL;
    unsigned short v2 = (unsigned short)0x12345UL;
    unsigned char v3 = (unsigned char)256;
    unsigned char i1, i2, i3, i4;
    g_s16[1] = (short)(t_s32[(((unsigned long)(v3) & (unsigned long)(g_u16[2]))) & 3]);
    g_u16[1] = (unsigned short)(v2);
    for (i1 = 0; i1 < 1; i1++) {
        g_u8[0] = (unsigned char)(t_s8[(((unsigned long)(v1) >> (((*p_u8)) & 31))) & 3]);
        g_u16[1] = (unsigned short)(((unsigned long)(((unsigned char)(((unsigned char)(v3))) >> ((((unsigned short)(v2) * (unsigned short)(0xffffU))) & 7))) << ((((unsigned short)(((unsigned long)(a1) + (unsigned long)((*p_u8)))) / ((unsigned short)(((unsigned long)(t_s8[(g_s32[3]) & 3]) > (unsigned short)(4660))) | 1))) & 31)));
    }
    for (i1 = 0; i1 < 4; i1++) {
        v1 ^= (unsigned char)(((short)(((short)(0xffffffffUL) >> ((g_u32[3]) & 15))) >> ((v1) & 15)));
        g_u32[1] &= (unsigned long)(((unsigned short)(t_s32[(((signed char)(a1) <= (long)(256))) & 3]) % ((unsigned short)(a2) | 1)));
    }
    return (unsigned short)(((unsigned char)(((signed char)(((unsigned short)(g_s8[2]) << ((t_s16[(2) & 3]) & 15))) >> ((255) & 7))) >> ((((unsigned short)(((unsigned short)(t_s16[((~(unsigned char)(g_s32[1]))) & 3]) & (unsigned short)(t_s16[(((signed char)(7) >> ((4660) & 7))) & 3]))) + (unsigned short)(t_u16[(((signed char)(t_u8[(((unsigned short)(0x8000U) >> ((a2) & 15))) & 3]) == (unsigned long)(g_s32[0]))) & 3]))) & 7)));
}

static unsigned long f7(unsigned char a0, unsigned long a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)0xdeadbeefUL;
    short v1 = (short)256;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)(((unsigned char)(g_s16[3]) - (unsigned char)(v0))) & (unsigned long)(((unsigned short)(g_s32[0]) + (unsigned short)(t_s32[(((short)(32767))) & 3]))))) {
        a2 -= (unsigned char)(g_u32[2]);
    } else {
        v1 = (short)(t_s32[(((unsigned char)(a1) + (unsigned char)(g_s32[2]))) & 3]);
    }
    (*p_u16) -= (unsigned short)(((unsigned char)(((short)(a1) >> ((a1) & 15))) & (unsigned char)(((short)(0x7fffffffUL) > (short)((*p_u16))))));
    g_s16[1] = (short)((*p_u32));
    return (unsigned long)(((signed char)(a1)));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (unsigned short)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (long)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (long)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (unsigned char)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((long)fz_in[j][12], (unsigned short)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (unsigned char)fz_in[j][16], (signed char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (unsigned char)fz_in[j][19], (unsigned long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (unsigned long)fz_in[j][22], (unsigned char)fz_in[j][23]);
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
