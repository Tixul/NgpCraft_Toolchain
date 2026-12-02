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
    {0xce8aUL, 0x198UL, 0xfa37UL, 0x9d57UL, 0x1299UL, 0x7fff9efdUL, 0xa91fUL, 0x18cb6UL, 0x1fcUL, 0x4031UL, 0x8a1cUL, 0xf302UL, 0x42e7UL, 0x8a93UL, 0xce7dUL, 0x827fUL, 0x81f6UL, 0xffff273cUL, 0x18b01UL, 0x1389eUL, 0xcd5fUL, 0xa7aUL, 0x21e5UL, 0x6128UL},
    {0x2f6UL, 0x1facUL, 0x132cUL, 0x9979UL, 0xdead5cbeUL, 0xffffd081UL, 0x4835UL, 0x7fff843dUL, 0x19491UL, 0xfd0UL, 0x8000b486UL, 0x2ca4UL, 0xc25cUL, 0xb122UL, 0x2f83UL, 0x27fdUL, 0x5110UL, 0xb185UL, 0x1c0a8UL, 0xdbc3UL, 0xfbb0UL, 0x832fUL, 0x9c0UL, 0x4b6aUL},
    {0x9b08UL, 0x7048UL, 0x16e8bUL, 0xcc4bUL, 0x5c80UL, 0x1beb8UL, 0x3443UL, 0xe432UL, 0xb066UL, 0x8000dbf8UL, 0xf773UL, 0xd0bbUL, 0x49a0UL, 0xbbe9UL, 0xf1dcUL, 0xb31aUL, 0xc3baUL, 0xdeade006UL, 0xb163UL, 0x25bcUL, 0xaffUL, 0xeea6UL, 0x17bdUL, 0xe773UL},
    {0x3957UL, 0xf345UL, 0xffff27b8UL, 0xac9UL, 0x8f86UL, 0xdd12UL, 0x6d98UL, 0x31c8UL, 0x3d97UL, 0x80000407UL, 0x7fff6120UL, 0x4a20UL, 0xdc43UL, 0x5c62UL, 0x6f33UL, 0xffff3aadUL, 0xa7dcUL, 0xa8dfUL, 0xde57UL, 0x7bf3UL, 0xdead6a0eUL, 0x7fff51c3UL, 0x72baUL, 0xce51UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x8ebad5d3UL, 0x6857f81cUL, 0xf6aacbbdUL, 0x2484d62dUL, 0x90df1819UL, 0x97ff241eUL, 0x5a5f6ec3UL, 0x6e710574UL, 0xcaf416e8UL, 0xf3f04231UL, 0x5cbd8664UL, 0xbf012e54UL, 0x5d99bb60UL, 0x64643844UL, 0xdaa1d238UL, 0xa8de5391UL, 0x5c317099UL, 0x2feb5035UL, 0xedb37b1aUL, 0x14ec5f6eUL, 0x33a74606UL, 0x43544da2UL, 0x2210594bUL, 0xe2c30152UL, 0xb3c509cUL, 0xe9a1d107UL, 0xa232426eUL, 0x2f8edf36UL, 0xfbde8f36UL, 0x21b9d077UL, 0x8337168fUL, 0x6763c1aUL, 0xeaaab35fUL, 0x54c8f6aUL, 0xf5b15946UL, 0x5a4d4c91UL, 0x1d88165dUL, 0xbf616076UL, 0xb946510fUL, 0xc91d8352UL, 0x8bbf1fb5UL, 0xf5493defUL, 0x9dda23dbUL, 0xda8247bUL, 0x434ae9acUL, 0x5bfec361UL, 0xd901916cUL, 0x77f7a365UL},
    {0xce80aaf3UL, 0x71d4c00aUL, 0xe62d159bUL, 0x9a4791afUL, 0xa0891a94UL, 0xcd48f640UL, 0x36afa89cUL, 0x9e758650UL, 0x1f58348cUL, 0xb1b5788cUL, 0x79e01177UL, 0x9be24a4bUL, 0x65cac18cUL, 0x61441319UL, 0x2231eea1UL, 0x8d4a5751UL, 0x1c42c91aUL, 0xbfc3ba52UL, 0x31e388c2UL, 0x474e909fUL, 0x8c0e72ddUL, 0xbee1c0d6UL, 0x78f1a6e3UL, 0xc883644aUL, 0x47822210UL, 0xa3b6d90cUL, 0x49cc638cUL, 0xfc9fc764UL, 0x2f9707e0UL, 0x34f85044UL, 0xbdbf104fUL, 0x790687a8UL, 0x54c21b83UL, 0x3072ffaaUL, 0x40344605UL, 0x92b6e184UL, 0xdc9fbee3UL, 0x3608ed63UL, 0xe017e3dcUL, 0xd6c9990aUL, 0x157f4654UL, 0xe57b085cUL, 0x56d7327cUL, 0x6ffdd951UL, 0x2e261692UL, 0x4025fb38UL, 0x3128320fUL, 0xac9d161cUL},
    {0x35f5dd57UL, 0xb4ecbf9bUL, 0x42effbc8UL, 0x65eb5d6bUL, 0xdef1e86fUL, 0x27083b5aUL, 0x15369451UL, 0xfbeaf0baUL, 0x518de2c1UL, 0x74f1c072UL, 0x4bc43ec6UL, 0x811c6fc8UL, 0xc666f009UL, 0xca3c470bUL, 0x22795c27UL, 0x3e647b2dUL, 0x20368506UL, 0x982e2c7UL, 0x52f08cd2UL, 0x742ad7bcUL, 0xa0debde1UL, 0x838a6873UL, 0x69f5d9b0UL, 0x23835e1bUL, 0x7a33a5fdUL, 0xe2eb175cUL, 0xd2c3ab41UL, 0x7352ea5UL, 0xe637061eUL, 0xef1c6ba2UL, 0x6b40672dUL, 0xf0250d98UL, 0x798aa4c5UL, 0x5bb4b76aUL, 0xebcf9e99UL, 0xef3e5f15UL, 0x7d7a7d0cUL, 0x3b21d600UL, 0x82ba536eUL, 0x428401a0UL, 0xd039bf12UL, 0x3ef90a26UL, 0x6eed9dffUL, 0x920d0017UL, 0x6f820e36UL, 0x7fbd845dUL, 0x6b70a604UL, 0x764a78dfUL},
    {0x24e7d477UL, 0x7dace94eUL, 0x336fe68bUL, 0x880c265dUL, 0xb8e0cc5eUL, 0x3db89373UL, 0xeb826825UL, 0x49fe7389UL, 0xf5621e5fUL, 0xb87e6783UL, 0x22ae31c5UL, 0xc9e648eeUL, 0x44fab479UL, 0xda99b78fUL, 0x3454fa1dUL, 0x85f76fcaUL, 0xd91a95ecUL, 0x2a9e05c9UL, 0x80981596UL, 0xad25ae50UL, 0x52d40aefUL, 0xd053359aUL, 0x1c4a5911UL, 0x6319eed7UL, 0xec62beb1UL, 0x4730478eUL, 0x67dadbfbUL, 0x92088718UL, 0xd081afb5UL, 0xfaba85d4UL, 0x9055cefcUL, 0x12ee8692UL, 0xe344b3a7UL, 0x1450fd7aUL, 0x755eb1d0UL, 0x83a741a6UL, 0x37066626UL, 0x71196c85UL, 0x85309eb2UL, 0x92034de0UL, 0x6060a22dUL, 0x34c5ac72UL, 0xfc27e624UL, 0xf974469UL, 0x6af43df1UL, 0x565b05e4UL, 0x36d53123UL, 0x1e90cdbdUL},
};

static short f0(unsigned char a0, short a1, long a2);
static unsigned char f1(long a0, signed char a1, unsigned short a2);
static long f2(unsigned char a0, unsigned char a1, unsigned short a2);
static short f3(short a0, unsigned long a1, unsigned short a2);
static signed char f4(unsigned char a0, short a1, short a2);
static short f5(long a0, unsigned short a1, unsigned short a2);
static long f6(signed char a0, signed char a1, long a2);
static long f7(unsigned long a0, long a1, long a2);

static short f0(unsigned char a0, short a1, long a2)
{
    unsigned char v0 = (unsigned char)5;
    unsigned long v1 = (unsigned long)0x8000U;
    unsigned char i1, i2, i3, i4;
    (*p_u32) |= (unsigned long)(t_u8[(((unsigned long)(7) == (unsigned char)(a2))) & 3]);
    t_u8[(t_s8[(((unsigned short)(g_s32[2]) >= (short)(g_s8[3]))) & 3]) & 3] = (unsigned char)(((unsigned char)(((unsigned char)(255) * (unsigned char)(((unsigned short)(0xdeadbeefUL))))) >= (unsigned long)(((unsigned long)(((unsigned long)(0x10000UL))) + (unsigned long)(g_s16[3])))));
    t_u16[((((*p_u16)) && ((*p_u8)))) & 3] = (unsigned short)(t_u32[(((unsigned short)(v1) ^ (unsigned short)(256))) & 3]);
    p_u8 = &t_u8[(((unsigned char)(0x12345UL) >= (short)(g_s8[0]))) & 3];
    v0 = (unsigned char)(((unsigned char)(g_u32[2]) * (unsigned char)(((unsigned char)(((unsigned long)(g_s16[0]) < (unsigned long)(a2))) - (unsigned char)(((unsigned long)(g_s32[1]) << ((g_s8[1]) & 31)))))));
    return (short)(t_u16[(((unsigned char)(a1) * (unsigned char)(g_s8[1]))) & 3]);
}

static unsigned char f1(long a0, signed char a1, unsigned short a2)
{
    long v0 = (long)0x8000U;
    signed char v1 = (signed char)2;
    unsigned char v2 = (unsigned char)5;
    unsigned char v3 = (unsigned char)127;
    unsigned char i1, i2, i3, i4;
    v0 = (long)(t_s8[(((unsigned short)(t_u16[(((unsigned long)(g_u8[0]) ^ (unsigned long)(v3))) & 3]) / ((unsigned short)(g_u8[0]) | 1))) & 3]);
    v1 = (signed char)(((unsigned long)(f0(f0(g_u32[1], a1, g_u8[2]), t_s32[(((0xdeadbeefUL) && (t_u32[(((unsigned char)(g_u8[0]))) & 3]))) & 3], 127)) - (unsigned long)((~(unsigned short)(((unsigned short)(g_u8[1]) ^ (unsigned short)(128)))))));
    a2 = (unsigned short)(((unsigned short)(((unsigned long)(((4660) && (256))))) >> ((((unsigned long)(((short)(t_u32[(t_u16[(((g_u8[1]) ? (t_s16[(((long)(0xdeadbeefUL) >> ((v0) & 31))) & 3]) : (g_s32[3]))) & 3]) & 3]))) != (unsigned char)(((unsigned long)(a0) == (unsigned short)(t_u8[(f0(g_s8[2], g_u32[2], a0)) & 3]))))) & 15)));
    v0 = (long)((unsigned long)v0 - (unsigned long)(((short)(((unsigned char)(g_s16[1]) % ((unsigned char)(g_u32[0]) | 1))) < (signed char)(((long)(v1) >> ((v1) & 31))))));
    v1 = (signed char)(v2);
    g_s16[3] = (short)(((unsigned long)(f0(t_u32[(((unsigned short)(t_u32[(t_u16[(a1) & 3]) & 3]) | (unsigned short)(v0))) & 3], g_s32[0], f0(256, 0xdeadbeefUL, g_u32[3])))));
    (*p_u32) = (unsigned long)(((short)(((unsigned long)(((unsigned short)(0x12345UL) & (unsigned short)(t_u32[(g_s32[1]) & 3]))) ^ (unsigned long)(((unsigned char)(t_u16[(v0) & 3]) - (unsigned char)(256))))) >> ((((unsigned char)(((unsigned short)(t_s8[(((unsigned char)(v0) * (unsigned char)(g_u8[3]))) & 3]) & (unsigned short)(g_u16[3]))) < (long)(((a0) ? (v1) : (t_s16[((-(unsigned char)(a2))) & 3]))))) & 15)));
    return (unsigned char)(f0((*p_u8), ((unsigned short)(((unsigned char)(v1) | (unsigned char)(g_u16[2]))) & (unsigned short)(((unsigned long)(32767) == (signed char)((*p_u32))))), ((((signed char)(t_s32[(((unsigned long)(v1) >> ((g_s8[0]) & 31))) & 3]) >> ((t_s8[(g_u8[2]) & 3]) & 7))) ? (((unsigned char)(t_s8[(((unsigned short)(4660) / ((unsigned short)(g_s8[3]) | 1))) & 3]) - (unsigned char)(g_s8[0]))) : (((unsigned long)(g_u8[3]) + (unsigned long)(v1))))));
}

static long f2(unsigned char a0, unsigned char a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)0;
    short v1 = (short)1;
    short v2 = (short)0x8000U;
    unsigned char i1, i2, i3, i4;
    g_s16[2] = (short)(((long)(128) >> ((t_u32[(((short)(4660))) & 3]) & 31)));
    for (i1 = 0; i1 < 4; i1++) {
        g_s32[0] = (long)(((unsigned char)(((long)((((*p_u32)) ? (255) : (g_u32[2]))))) * (unsigned char)(((unsigned long)(((unsigned short)(a0) % ((unsigned short)(0x80000000UL) | 1))) | (unsigned long)(f1(g_u32[2], (*p_u8), a0))))));
        (void)f1(((g_u32[2]) ? (4660) : (t_s32[(((unsigned char)(v2) & (unsigned char)(7))) & 3])), f0(g_s32[3], t_u32[(((unsigned short)((*p_u16)) * (unsigned short)(32767))) & 3], (*p_u8)), (*p_u32));
        t_s8[(((unsigned short)((*p_u32)) << ((t_u32[(127) & 3]) & 15))) & 3] = (signed char)(((short)(g_u16[3]) >> ((((signed char)(g_u8[0]))) & 15)));
    }
    g_u32[2] = (unsigned long)(((short)(t_s16[(g_u8[1]) & 3]) == (long)(v2)));
    a1 = (unsigned char)((~(unsigned short)(((short)(((unsigned short)(5) >> ((0x7fffffffUL) & 15)))))));
    (void)f0(((unsigned short)(0xffffffffUL) << ((g_u32[3]) & 15)), ((long)(0xdeadbeefUL) >> ((t_s8[(((signed char)(g_s16[2]))) & 3]) & 31)), f0(0xffffffffUL, v0, g_s8[3]));
    return (long)((*p_u16));
}

static short f3(short a0, unsigned long a1, unsigned short a2)
{
    long v0 = (long)127;
    unsigned char i1, i2, i3, i4;
    (void)f0(((signed char)(g_s32[3]) > (short)(t_u8[(((unsigned char)(0xffffU))) & 3])), ((unsigned char)((*p_u8)) / ((unsigned char)(0x7fffffffUL) | 1)), (!(unsigned char)(a2)));
    return (short)(((unsigned char)(a2) | (unsigned char)(((unsigned long)(((unsigned char)(t_u16[((!(unsigned char)(0xffffffffUL))) & 3]) % ((unsigned char)(t_u32[(((unsigned char)(g_s8[0]) % ((unsigned char)(0x80000000UL) | 1))) & 3]) | 1))) + (unsigned long)(((a1) ? (g_s32[2]) : (g_s8[1])))))));
}

static signed char f4(unsigned char a0, short a1, short a2)
{
    signed char v0 = (signed char)0x8000U;
    unsigned long v1 = (unsigned long)1;
    long v2 = (long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    a0 = (unsigned char)(((unsigned short)(g_u16[3]) | (unsigned short)(((unsigned short)(((unsigned long)(g_s32[3]) ^ (unsigned long)(g_u32[3]))) % ((unsigned short)(((long)((*p_u32)))) | 1)))));
    g_u16[0] |= (unsigned short)(((unsigned char)(((g_u32[1]) ? (v0) : (v2))) - (unsigned char)(((unsigned short)(g_s32[2]) ^ (unsigned short)(g_s32[3])))));
    return (signed char)(((unsigned short)(((unsigned short)(v1) & (unsigned short)(((unsigned char)(4660) ^ (unsigned char)(v0))))) | (unsigned short)(((t_s32[(((short)(0xffffffffUL) >= (unsigned long)(127))) & 3]) ? (((short)(a2) == (unsigned long)(g_u16[0]))) : (((short)(0xdeadbeefUL)))))));
}

static short f5(long a0, unsigned short a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)5;
    unsigned short v1 = (unsigned short)3;
    unsigned char i1, i2, i3, i4;
    a0 = (long)(((unsigned char)(((signed char)(0x7fffffffUL) >= (short)(((unsigned char)(v0) * (unsigned char)(v1))))) * (unsigned char)(((unsigned short)(((short)(v0))) << ((((unsigned long)(t_s32[(((signed char)(a2) <= (short)(g_s8[3]))) & 3]) | (unsigned long)(0x7fffffffUL))) & 15)))));
    a0 = (long)(((signed char)(((unsigned short)(g_s8[2]) > (short)((!(unsigned short)(g_u16[2])))))));
    g_s8[0] = (signed char)(((unsigned char)(((unsigned long)(((unsigned short)(t_u32[(((unsigned short)(v1) >> ((0xffffU) & 15))) & 3]) % ((unsigned short)(0x80000000UL) | 1))) + (unsigned long)(((unsigned char)(v0) % ((unsigned char)(g_s8[0]) | 1))))) << ((255) & 7)));
    return (short)(((unsigned short)(((v1) || (((v1) ? (3) : (v1))))) * (unsigned short)(t_s8[(((long)(t_s16[(((unsigned short)(a2) * (unsigned short)(4660))) & 3]) >> ((t_u8[(((unsigned short)(g_u16[0]) << ((a1) & 15))) & 3]) & 31))) & 3])));
}

static long f6(signed char a0, signed char a1, long a2)
{
    signed char v0 = (signed char)0x10000UL;
    unsigned char i1, i2, i3, i4;
    g_s16[2] = (short)(f4(((short)(((unsigned long)(t_s16[(t_u32[(((unsigned short)(a2) * (unsigned short)(v0))) & 3]) & 3]) & (unsigned long)((*p_u32))))), ((unsigned short)(((unsigned short)(g_s32[1]) / ((unsigned short)(a1) | 1))) > (short)(((unsigned short)(t_s8[(1) & 3]) << (((*p_u32)) & 15)))), ((unsigned char)(4660) >> ((((signed char)(g_u16[2]) >> ((t_u32[(((unsigned short)(v0) | (unsigned short)(t_s32[(((unsigned char)(t_u16[(t_s32[(((v0) ? (t_u32[(((a2) || ((*p_u16)))) & 3]) : (128))) & 3]) & 3]) << ((32767) & 7))) & 3]))) & 3]) & 7))) & 7))));
    g_u8[0] = (unsigned char)(((short)(((unsigned long)(((unsigned short)(0xffffU) % ((unsigned short)(2) | 1))) & (unsigned long)((((*p_u8)) ? (t_u32[(g_s32[1]) & 3]) : (v0)))))));
    a2 = (long)((-(unsigned long)(((unsigned long)(((t_u32[(((unsigned long)(t_s16[(f0(a0, (*p_u32), g_s16[1])) & 3]) >> ((t_u8[(((unsigned short)(0xdeadbeefUL) ^ (unsigned short)(t_s16[(((unsigned char)(g_s8[0]) % ((unsigned char)(v0) | 1))) & 3]))) & 3]) & 31))) & 3]) || (g_s16[3])))))));
    t_s32[(((unsigned char)(g_u16[3]) + (unsigned char)(0xffffffffUL))) & 3] = (long)(((signed char)(((unsigned long)(((unsigned short)(g_s16[3]) ^ (unsigned short)(g_s8[1]))) & (unsigned long)(((unsigned short)((*p_u32)) / ((unsigned short)(t_s8[(((unsigned short)(t_u32[(g_u8[0]) & 3]) % ((unsigned short)(a1) | 1))) & 3]) | 1))))) >> ((((long)(((unsigned char)(g_u8[3]) & (unsigned char)(5))) > (long)(((1) ? (a0) : (0xdeadbeefUL))))) & 7)));
    if (((short)(f3(a0, 1, g_s32[0])))) {
        (*p_u16) &= (unsigned short)(((unsigned long)(((unsigned short)(a0) * (unsigned short)(0x80000000UL))) ^ (unsigned long)(f0(g_s32[0], 127, g_s16[2]))));
    } else {
        a0 = (signed char)(((unsigned char)(((signed char)(((unsigned short)(t_s16[(((unsigned char)(a0) - (unsigned char)(a2))) & 3]) <= (unsigned short)(g_u32[2]))) <= (short)(a0))) - (unsigned char)(((unsigned char)(t_u16[(((long)(a0))) & 3])))));
    }
    a2 = (long)(((unsigned short)(((unsigned short)(((unsigned char)(0xffffffffUL) << ((g_s16[2]) & 7))) >> ((((unsigned char)(g_u32[0]) * (unsigned char)(t_s8[(((unsigned short)(256) + (unsigned short)(0x7fffffffUL))) & 3]))) & 15))) | (unsigned short)(((unsigned long)(0x7fffffffUL) + (unsigned long)(f3(t_s16[(((signed char)(0x80000000UL) != (unsigned char)(t_u32[(((unsigned long)(g_s16[3]) ^ (unsigned long)(0x12345UL))) & 3]))) & 3], v0, g_s32[2]))))));
    return (long)(255);
}

static long f7(unsigned long a0, long a1, long a2)
{
    long v0 = (long)128;
    signed char v1 = (signed char)7;
    unsigned char v2 = (unsigned char)0x10000UL;
    unsigned long v3 = (unsigned long)0xffffU;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[(((unsigned short)(g_s8[3]) & (unsigned short)(5))) & 3];
    if (f6(((unsigned short)(256) - (unsigned short)(v2)), ((unsigned long)(g_u8[3])), ((unsigned long)(g_u16[0]) & (unsigned long)(t_u8[(t_u8[(0x12345UL) & 3]) & 3])))) {
        g_s8[3] = (signed char)((unsigned char)g_s8[3] + (unsigned char)(((unsigned short)(v1) >> ((((unsigned char)(g_s8[3]) >> ((t_s16[(((unsigned long)(v3) - (unsigned long)(0x8000U))) & 3]) & 7))) & 15))));
        (*p_u8) = (unsigned char)(((unsigned char)(((unsigned char)(a2) & (unsigned char)(((unsigned short)(g_u16[2]) | (unsigned short)(g_s32[3]))))) << (((*p_u32)) & 7)));
    } else {
        g_u32[2] = (unsigned long)(((unsigned char)(((unsigned short)(((unsigned char)(a1) & (unsigned char)(0x12345UL))) << ((((unsigned char)(0x12345UL) ^ (unsigned char)(1))) & 15)))));
        p_u32 = &t_u32[(((short)(0) != (short)(g_s16[0]))) & 3];
    }
    return (long)(((unsigned char)(((long)((~(unsigned long)(0xffffU))) >> ((((unsigned long)(0xffffffffUL))) & 31))) == (long)(f2(f4((*p_u32), a1, 2), ((unsigned short)(t_u32[(((unsigned short)(7) ^ (unsigned short)(g_u8[2]))) & 3]) > (long)(128)), (*p_u16)))));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (short)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((long)fz_in[j][3], (signed char)fz_in[j][4], (unsigned short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (unsigned char)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (unsigned long)fz_in[j][10], (unsigned short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (short)fz_in[j][13], (short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((long)fz_in[j][15], (unsigned short)fz_in[j][16], (unsigned short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (signed char)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned long)fz_in[j][21], (long)fz_in[j][22], (long)fz_in[j][23]);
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
