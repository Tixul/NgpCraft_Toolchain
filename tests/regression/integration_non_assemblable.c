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
    {0xd7d2UL, 0x7fffdeabUL, 0x17181UL, 0xfca3UL, 0xffff6c00UL, 0xed44UL, 0x15a71UL, 0xd1bUL, 0x771fUL, 0x6c9bUL, 0x9560UL, 0x745cUL, 0xff4fUL, 0xffff9b69UL, 0x5b1eUL, 0x1d54UL, 0x9b8cUL, 0x4ae3UL, 0xec2eUL, 0x3043UL, 0x724dUL, 0xf41eUL, 0x1fd9dUL, 0x7c5eUL, 0xd39cUL, 0x8a5fUL, 0x2530UL, 0xdead4ddeUL, 0xe928UL, 0xd4f6UL},
    {0xdead8cc3UL, 0x13b63UL, 0x1f361UL, 0xde2UL, 0x9443UL, 0x3894UL, 0x595eUL, 0xbcd9UL, 0x72faUL, 0x1ab6UL, 0xaeeUL, 0x4732UL, 0x9e21UL, 0x1fab3UL, 0xc8a9UL, 0xd69bUL, 0x5868UL, 0xe256UL, 0x4f20UL, 0xde2cUL, 0xa4c3UL, 0x4673UL, 0x733aUL, 0x202dUL, 0x4e47UL, 0x981aUL, 0x1a671UL, 0x24f8UL, 0x7fff5b11UL, 0x2bd7UL},
    {0x3b3cUL, 0x4c5cUL, 0x6c42UL, 0xdead5dfdUL, 0x11401UL, 0xa72cUL, 0x267aUL, 0xae68UL, 0x800042d5UL, 0x62d3UL, 0x7a65UL, 0xefbeUL, 0xb1f0UL, 0x96cdUL, 0x6935UL, 0xea05UL, 0xc922UL, 0x80e7UL, 0xd357UL, 0x53e1UL, 0x41d5UL, 0x41c6UL, 0xffffe3d8UL, 0x8dbdUL, 0xdeadc7fdUL, 0x99d4UL, 0x53dUL, 0x2483UL, 0xbe63UL, 0x834UL},
    {0x8000d348UL, 0x51cdUL, 0x5e53UL, 0x429bUL, 0xe06fUL, 0x17f60UL, 0xca59UL, 0x4591UL, 0xc778UL, 0x74a5UL, 0xdd4fUL, 0x80002444UL, 0x7fffa8deUL, 0x17552UL, 0x4c93UL, 0x8cc7UL, 0xc72aUL, 0xd105UL, 0xc78fUL, 0x57c5UL, 0x247aUL, 0xd11bUL, 0xdead43eaUL, 0xa01bUL, 0xffffa0e2UL, 0x1b311UL, 0x7fff9de1UL, 0xdc1eUL, 0x22b4UL, 0x814cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x961f3438UL, 0x480b93faUL, 0xb3f738ecUL, 0x6d322d87UL, 0x1587aa78UL, 0xaaa5dfc8UL, 0x587f47a6UL, 0xcfc13d5UL, 0xc8dd876UL, 0x126a8aadUL, 0xbf8f56feUL, 0xa83152d8UL, 0x1f53802eUL, 0xcb8907aeUL, 0xc1ef8bc6UL, 0xd1dd4b19UL, 0x8051cb61UL, 0xe030a124UL, 0x26df523eUL, 0x87d933d1UL, 0x4538a1aaUL, 0x6d15a60aUL, 0x7e22e57aUL, 0xf9d2142UL, 0xde66c098UL, 0xdd602c1fUL, 0x7bf7b592UL, 0x1742e12cUL, 0x44ce4943UL, 0x6757444eUL, 0x416e4c5cUL, 0xe6b6bcdUL, 0xa543dec2UL, 0xb2b83d99UL, 0x7b99214UL, 0xd7f058c8UL, 0xb979952aUL, 0xe43a1ec1UL, 0xeb7a8452UL, 0x433b086dUL, 0xb463f2f6UL, 0x4a1cca85UL, 0xbf20b66UL, 0xdc6368a1UL, 0x3c510151UL, 0xe0ae4376UL, 0x418d6af8UL, 0xa7be9218UL},
    {0x3f8d91c3UL, 0xa64975f3UL, 0x9ede52bUL, 0xbf24f980UL, 0x4fd8a38aUL, 0xec4b15d6UL, 0x71b6d7b1UL, 0x4816505fUL, 0xb24fbd68UL, 0x69a0ad97UL, 0x1e3c3feaUL, 0x3bda8e52UL, 0x52c0c887UL, 0xceed9c02UL, 0x780beb25UL, 0x51b9688cUL, 0x793dbbafUL, 0xc120a92aUL, 0x4959393fUL, 0x31f1230fUL, 0xa192b78aUL, 0x7796bc16UL, 0x4f185715UL, 0xce21318bUL, 0xbd0138fcUL, 0x66f8ca5aUL, 0xca7ee1fUL, 0x5d193bb1UL, 0x827ebc21UL, 0x65d9aa99UL, 0xd11a3f44UL, 0xd48334d0UL, 0xc81f55c2UL, 0x28573c65UL, 0x3eb3fe89UL, 0x5d04f799UL, 0x53b84b23UL, 0x4e70dde0UL, 0x26bde2e9UL, 0x6e808b76UL, 0xd74ad4f3UL, 0x8855cdbeUL, 0x52e1d20cUL, 0xa27f3aaUL, 0x7963fb47UL, 0x9361fdb8UL, 0xeef856a6UL, 0x93c7f980UL},
    {0x8d2bef0bUL, 0xd6af427eUL, 0x2e87b5d1UL, 0xbd59925bUL, 0x35cd72b1UL, 0xa236522bUL, 0xfa2fa2b6UL, 0xdb5f8e83UL, 0x1dc955fcUL, 0xad67ae8UL, 0x3868c61aUL, 0xfafbdcb0UL, 0x9f98bef0UL, 0xb05a0280UL, 0x7f7d16ddUL, 0x6f6102dfUL, 0x15f46833UL, 0xdcd1e06bUL, 0x70998130UL, 0x80a7decUL, 0x57613ff6UL, 0x66f828f0UL, 0x9c01fb71UL, 0xc1a3eee4UL, 0x259abfe7UL, 0x2fa4e844UL, 0xc980ea7eUL, 0x9628d4ecUL, 0xce918f3cUL, 0xe67f6b6bUL, 0xc6f4d787UL, 0xb9b87eb6UL, 0x37f88a06UL, 0x460b84f1UL, 0xa2602422UL, 0x5b96249eUL, 0xc9843439UL, 0x1b5f24f7UL, 0x6960a6a9UL, 0x24bb5a2UL, 0x4076ad25UL, 0xaddeda7eUL, 0xbee6a079UL, 0x17736cf1UL, 0x9a2cbe1cUL, 0xb383c281UL, 0x8ecb2205UL, 0x2781fb1eUL},
    {0xaaf6e0edUL, 0x67ccfaf7UL, 0x8f5b45beUL, 0x6661a7aaUL, 0xa33a7c3fUL, 0x673c63f6UL, 0x210bcfaaUL, 0x841e34d1UL, 0x21edececUL, 0x84a29b2bUL, 0xa69f7f46UL, 0x6b9f1b5UL, 0x8c98235fUL, 0xa00c7369UL, 0x4f14b4b6UL, 0xf245b290UL, 0x8d3a36f8UL, 0xfdd30a07UL, 0xc6e83db4UL, 0x14e4226eUL, 0xb2d67693UL, 0xf928ba9eUL, 0x191d0c0aUL, 0x1bef619UL, 0x33fdbe3dUL, 0x4d069712UL, 0xeb794653UL, 0xd8a79c50UL, 0xe5fa29ecUL, 0xeb3103d0UL, 0x6ed0968UL, 0xc0ac8220UL, 0x8682113fUL, 0x8977ad57UL, 0xa97cc4b8UL, 0x5eecef57UL, 0x50c012c1UL, 0xeeb61721UL, 0xf2860358UL, 0x68456d37UL, 0x25c746c3UL, 0x713d3f9UL, 0x51533964UL, 0xca3012c2UL, 0x80fe5ee4UL, 0xb6d3c7d5UL, 0x8edd4e88UL, 0xc0db3d0aUL},
};

static long f0(long a0, long a1, short a2);
static unsigned char f1(unsigned long a0, unsigned char a1, long a2);
static signed char f2(unsigned short a0, unsigned char a1, signed char a2);
static unsigned char f3(short a0, unsigned short a1, unsigned long a2);
static long f4(unsigned short a0, signed char a1, unsigned long a2);
static short f5(short a0, long a1, unsigned char a2);
static long f6(short a0, unsigned char a1, unsigned char a2);
static unsigned short f7(long a0, unsigned short a1, short a2);
static unsigned long f8(short a0, short a1, unsigned long a2);
static unsigned long f9(long a0, unsigned short a1, signed char a2);

static long f0(long a0, long a1, short a2)
{
    long v0 = (long)0;
    unsigned char i1, i2, i3, i4;
    return (long)(g_s32[1]);
}

static unsigned char f1(unsigned long a0, unsigned char a1, long a2)
{
    unsigned long v0 = (unsigned long)256;
    unsigned char i1, i2, i3, i4;
    a2 = (long)(((unsigned char)(((unsigned long)(v0) > (unsigned long)(t_s32[(((short)(g_u32[1]))) & 3]))) * (unsigned char)(((unsigned short)(a1) << ((t_u8[(((unsigned short)(g_u32[2]))) & 3]) & 15)))));
    return (unsigned char)(((unsigned short)(a1) * (unsigned short)(g_u32[1])));
}

static signed char f2(unsigned short a0, unsigned char a1, signed char a2)
{
    unsigned long v0 = (unsigned long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    return (signed char)(((unsigned short)(a2) << ((a0) & 15)));
}

static unsigned char f3(short a0, unsigned short a1, unsigned long a2)
{
    unsigned short v0 = (unsigned short)7;
    unsigned char i1, i2, i3, i4;
    if (a2 == 1) return g_u8[1];
    t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a1) * (unsigned char)(g_u8[1]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_s32[1]) > (signed char)(g_u32[1]))) >> 2) & 15) << 8) + (((unsigned short)(0xffffU) >> 2) & 255)]) >> 2) & 255)]) & 3] = (signed char)(((unsigned short)(((long)(255) != (short)(g_s32[0]))) * (unsigned short)(((unsigned short)(127) - (unsigned short)(t_s32[(0xffffffffUL) & 3])))));
    a2 = (unsigned long)(t_s16[(((unsigned long)(0xdeadbeefUL) + (unsigned long)(t_u16[(((signed char)(0xffffU))) & 3]))) & 3]);
    return (unsigned char)(a1);
}

static long f4(unsigned short a0, signed char a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)5;
    unsigned char i1, i2, i3, i4;
    if (a0 == 2) return 0x7fffffffUL;
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(3))) >> 2) & 15) << 8) + (((unsigned short)(t_u32[(((unsigned short)(t_u16[(127) & 3]) >> (((*p_u32)) & 15))) & 3]) >> 2) & 255)]) {
        a0 = (unsigned short)(((signed char)(((unsigned short)(v0))) >> ((((t_s8[(((unsigned short)(255) + (unsigned short)(g_s16[3]))) & 3]) || (g_s16[1]))) & 7)));
    }
    return (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(127) >> ((t_u16[(((unsigned short)(v0) <= (long)(0x7fffffffUL))) & 3]) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(127) <= (short)(255))) >> 2) & 255)]);
}

static short f5(short a0, long a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    a0 = (short)(((unsigned long)(((g_u32[2]) ? (g_s16[1]) : ((*p_u16)))) | (unsigned long)(((unsigned char)(g_s16[0]) >> ((t_s16[(g_s32[2]) & 3]) & 7)))));
    g_s8[0] = (signed char)(((signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(t_s16[(((32767) ? (g_u32[0]) : (a1))) & 3]) < (unsigned long)(0x10000UL))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a0) + (unsigned char)(a1))) >> 2) & 255)])));
    if (v0) {
        g_s16[3] = (short)(((unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_u16[(((t_u8[((~(unsigned char)((*p_u8)))) & 3]) ? (a2) : (a0))) & 3]) << ((v0) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((short)(0x12345UL))) >> 2) & 255)]) >> ((a2) & 7)));
    } else {
        g_s32[2] = (long)(a2);
    }
    return (short)(((unsigned short)(g_u32[3]) ^ (unsigned short)(v0)));
}

static long f6(short a0, unsigned char a1, unsigned char a2)
{
    long v0 = (long)255;
    unsigned char i1, i2, i3, i4;
    if (a2 == 2) return g_u32[0];
    (*p_u8) = (unsigned char)(v0);
    g_s8[0] = (signed char)(((unsigned char)((!(unsigned short)(a0)))));
    if (t_s8[(((unsigned char)(g_s8[1]) * (unsigned char)(t_u8[((~(unsigned short)(t_u32[(((unsigned char)((*p_u16)) ^ (unsigned char)(0xdeadbeefUL))) & 3]))) & 3]))) & 3]) {
        a0 = (short)(((((signed char)(t_s32[(((long)((*p_u32)) >= (unsigned long)((*p_u32)))) & 3]) >= (unsigned char)(t_u32[(((unsigned short)(256) ^ (unsigned short)(g_u32[0]))) & 3]))) || (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a0) ^ (unsigned char)(g_u32[3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_u16[((((*p_u8)) ? (5) : ((*p_u8)))) & 3]) >> ((g_s16[3]) & 7))) >> 2) & 255)])));
    }
    return (long)(((unsigned short)(a1) * (unsigned short)(g_s32[1])));
}

static unsigned short f7(long a0, unsigned short a1, short a2)
{
    unsigned char v0 = (unsigned char)256;
    signed char v1 = (signed char)127;
    short v2 = (short)0xffffU;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
        p_u16 = &t_u16[(((long)(v1) != (short)(a1))) & 3];
        if ((~(unsigned long)(g_u16[0]))) {
            a2 = (short)(t_u16[(((unsigned short)(a0) * (unsigned short)(g_u16[1]))) & 3]);
        } else {
            a0 = (long)(f6(((unsigned long)(t_s16[(((short)(t_s16[(((unsigned short)(255) & (unsigned short)((*p_u32)))) & 3]))) & 3]) - (unsigned long)(g_s8[0])), g_u16[1], (((*p_u16)) && (t_s32[(((unsigned char)(g_s8[3]) << ((g_u32[0]) & 7))) & 3]))));
        }
    }
    if (((short)(((long)(v0) > (unsigned short)(v1))) >> ((4660) & 15))) {
        for (i2 = 0; i2 < 3; i2++) {
            t_u16[(((unsigned char)(a1) <= (short)(0x10000UL))) & 3] = (unsigned short)(f1(300, 200, ((unsigned short)(1) * (unsigned short)(g_u16[3]))));
        }
        g_u16[3] = (unsigned short)(f5(t_s32[(g_u8[3]) & 3], 300, ((unsigned long)(0xdeadbeefUL))));
        t_u8[(((unsigned short)(a0) * (unsigned short)(g_s16[0]))) & 3] = (unsigned char)(a2);
    } else {
        if (((signed char)(((unsigned long)(0xffffU) != (unsigned char)(t_s16[(((unsigned short)(a1) * (unsigned short)(0x7fffffffUL))) & 3]))) >> ((f6(v1, a2, g_u8[1])) & 7))) {
            t_u32[(((unsigned char)(t_u16[(((unsigned short)(32767) - (unsigned short)(0xdeadbeefUL))) & 3]) % ((unsigned char)(t_s16[(f6((*p_u32), a1, 256)) & 3]) | 1))) & 3] = (unsigned long)(((unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a1) + (unsigned char)((*p_u16)))) >> 2) & 15) << 8) + (((unsigned short)(((long)(t_u8[(((a1) || (a0))) & 3]))) >> 2) & 255)]) >> ((f6(2, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u8[0]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(3) << ((0x10000UL) & 31))) >> 2) & 255)], 100)) & 31)));
        } else {
            g_u16[2] = (unsigned short)(f1(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_s8[(t_s16[(((unsigned long)((*p_u8)) != (unsigned long)(a2))) & 3]) & 3]) * (unsigned short)(v2))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_s16[3]) == (short)(t_u32[(((unsigned short)(7) + (unsigned short)(v2))) & 3]))) >> 2) & 255)], ((unsigned char)(g_u8[1]) - (unsigned char)(g_u32[1])), ((unsigned long)(t_s32[((*p_u16)) & 3]) < (signed char)(1))));
        }
        for (i2 = 0; i2 < 2; i2++) {
            (*p_u16) = (unsigned short)(f1(((signed char)(t_u32[(f4(((unsigned char)(t_s16[(0xdeadbeefUL) & 3]) + (unsigned char)(g_u32[1])), 100, 127)) & 3])), f3(0xffffU, ((short)(v2)), ((unsigned short)(g_s8[0]) ^ (unsigned short)(t_u32[(((unsigned short)((*p_u32)) ^ (unsigned short)((*p_u16)))) & 3]))), ((unsigned long)(a2) | (unsigned long)(0xffffU))));
            v1 = (signed char)(((unsigned short)(((long)(256) >> ((g_s8[0]) & 31))) & (unsigned short)(((unsigned short)(g_s32[2]) * (unsigned short)(t_s8[(((unsigned short)(2))) & 3])))));
            v0 = (unsigned char)(((unsigned char)(((unsigned short)(a2) * (unsigned short)(v2)))));
        }
    }
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(0xffffffffUL) & (unsigned char)(t_u32[((!(unsigned long)(t_u32[((-(unsigned short)(g_u8[3]))) & 3]))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a1) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(127) | (unsigned char)(v0))) >> 2) & 255)]) >> 2) & 255)]) {
        (*p_u32) -= (unsigned long)(((unsigned short)(f6(32768, ((unsigned char)(g_u8[1]) >= (unsigned long)((*p_u16))), (*p_u32))) - (unsigned short)(f6(3, 0xffffU, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u32[(((unsigned short)(v2) * (unsigned short)(a2))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((short)(t_s16[(((unsigned short)(a1) << ((0) & 15))) & 3]) >= (signed char)(32767))) >> 2) & 255)]))));
        if (((short)(32767) >> ((v0) & 15))) {
            v1 = (signed char)(((unsigned char)(f2(((unsigned short)(g_u32[0]) <= (unsigned short)(5)), ((unsigned short)(t_s8[(v0) & 3]) - (unsigned short)(t_s32[(((signed char)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(a0))) >> 2) & 15) << 8) + (((unsigned short)(g_u32[3]) >> 2) & 255)]) & 3]) == (unsigned short)(a1))) & 3])), g_s16[3])) * (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(t_u16[(((unsigned long)(g_s16[3]) << (((*p_u32)) & 31))) & 3]) >> ((7) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((a1) ? (t_u32[(((unsigned short)(t_u8[(((unsigned char)(a1) + (unsigned char)(a1))) & 3]) << (((*p_u8)) & 15))) & 3]) : ((*p_u16)))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(256))) >> 2) & 255)])));
            t_u16[(((short)(a2) >> ((t_u16[(((long)(v1) >> ((127) & 31))) & 3]) & 15))) & 3] = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u16)) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_u32[((!(unsigned long)(t_u16[(((unsigned long)((*p_u32)))) & 3]))) & 3]) << ((t_u8[(((unsigned long)(v0))) & 3]) & 15))) >> 2) & 255)]);
            v2 = (short)(f4(((unsigned short)(0x7fffffffUL) + (unsigned short)(t_s8[(((g_s16[1]) && (t_u16[(a0) & 3]))) & 3])), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a1) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(t_s32[(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((v1) && (g_s16[3]))) >> 2) & 15) << 8) + (((unsigned short)(g_s16[2]) >> 2) & 255)]) & 3]) & 3]) + (unsigned long)(g_s8[2]))) >> 2) & 255)], t_s8[(((long)(t_s16[(((unsigned short)(32767) | (unsigned short)(4660))) & 3]))) & 3]));
        } else {
            g_u16[2] = (unsigned short)((~(unsigned long)(((unsigned long)(0xffffffffUL) ^ (unsigned long)(g_s32[0])))));
            g_u32[2] = (unsigned long)(5);
        }
        a2 = (short)(((unsigned long)(f2(2, 2, 32768)) ^ (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u8[(((unsigned long)(t_s32[(0x80000000UL) & 3]) > (unsigned char)(t_u32[(((unsigned char)(t_s8[(a0) & 3]) > (unsigned char)(a1))) & 3]))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(a0) >> 2) & 255)])));
    } else {
        g_s8[3] = (signed char)(((unsigned short)(((unsigned char)(a2) * (unsigned char)(g_u32[3]))) % ((unsigned short)(t_s8[(((v0) ? ((*p_u32)) : (0))) & 3]) | 1)));
        if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_s32[0]) + (unsigned short)(t_s32[(((unsigned short)(t_s32[(v1) & 3]) >> ((a1) & 15))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((short)(a1))) >> 2) & 255)]) {
            v1 = (signed char)(((signed char)(f3(g_u32[0], g_s32[1], ((signed char)(v0) == (long)(v1)))) == (unsigned long)(f5(0, 3, ((unsigned char)(g_s8[0]) - (unsigned char)(0xdeadbeefUL))))));
            g_u16[0] = (unsigned short)(((unsigned short)(f6(g_u16[2], ((unsigned char)(a2) >> (((*p_u8)) & 7)), ((unsigned short)(4660) & (unsigned short)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v0) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u8[1]) >> 2) & 15) << 8) + (((unsigned short)(((g_s8[1]) ? (a0) : (t_s16[(((unsigned long)(t_s8[(((unsigned long)(g_s32[2]) << (((*p_u16)) & 31))) & 3]) ^ (unsigned long)(0))) & 3]))) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(t_u32[(((unsigned char)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u32)) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_s8[(((unsigned long)(t_u32[(((unsigned long)(g_s16[0]) <= (unsigned char)(32767))) & 3]) << ((g_s8[3]) & 31))) & 3]) ^ (unsigned short)(g_u32[0]))) >> 2) & 255)]) & 3]) << ((t_s32[(((unsigned short)(0x8000U) != (unsigned short)(0x7fffffffUL))) & 3]) & 7))) & 3]) >= (short)((*p_u8)))) >> 2) & 255)]) & 3])))) / ((unsigned short)(((unsigned long)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(256) + (unsigned char)(0x10000UL))) >> 2) & 15) << 8) + (((unsigned short)(((short)(255) > (unsigned short)((*p_u16)))) >> 2) & 255)]) & 3]) | (unsigned long)(0xdeadbeefUL))) | 1)));
        } else {
            (*p_u32) = (unsigned long)(f4(32768, 7, 300));
            (*p_u16) = (unsigned short)(f1(2, ((signed char)(a0) >> ((0x12345UL) & 7)), 100));
        }
    }
    if (((unsigned short)(((signed char)(v2) >> ((a2) & 7))))) {
        a2 = (short)(f1(32767, ((unsigned char)(t_u8[(((unsigned char)(g_s8[3]) & (unsigned char)((*p_u16)))) & 3]) == (unsigned char)(g_u16[1])), 0));
        for (i2 = 0; i2 < 2; i2++) {
            g_s16[3] = (short)(((unsigned char)(((short)(v0))) / ((unsigned char)((!(unsigned long)(g_s32[3]))) | 1)));
            (*p_u16) = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(4660))) >> 2) & 15) << 8) + (((unsigned short)(g_s16[0]) >> 2) & 255)]);
        }
    } else {
        for (i2 = 0; i2 < 3; i2++) {
            v1 = (signed char)(((unsigned char)(f2(3, a2, a2)) % ((unsigned char)(((unsigned long)(0) + (unsigned long)((*p_u16)))) | 1)));
            t_u8[(f4(0x12345UL, g_s32[2], t_s32[(1) & 3])) & 3] = (unsigned char)(((unsigned char)(f6(32768, 0, 2)) << ((f0(7, (!(unsigned short)(g_u32[3])), ((short)(a2) >> ((g_s8[0]) & 15)))) & 7)));
        }
        (void)f6(f2(((signed char)(v1) == (long)(g_s32[0])), a2, ((v0) ? (a2) : (v0))), f1(((unsigned long)(a1) ^ (unsigned long)(255)), g_s32[3], ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(0x8000U) - (unsigned long)(0x7fffffffUL))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(0) > (short)((*p_u16)))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((t_u16[(((short)(v1) >> ((3) & 15))) & 3]) || (4660))) >> 2) & 15) << 8) + (((unsigned short)(((short)(g_s32[0]) >> ((0) & 15))) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 255)]), f2(32768, 2, 7));
    }
    return (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((4660) ? (a0) : (v2))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_u16[(0) & 3]) == (unsigned char)(g_u16[0]))) >> 2) & 255)]);
}

static unsigned long f8(short a0, short a1, unsigned long a2)
{
    short v0 = (short)4660;
    unsigned char v1 = (unsigned char)256;
    long v2 = (long)1;
    unsigned char i1, i2, i3, i4;
    a2 = (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u8[(2) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(0x12345UL) + (unsigned long)(g_s32[3]))) >> 2) & 255)]);
    t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_u32[(((signed char)(t_u32[(((unsigned char)(256) % ((unsigned char)(5) | 1))) & 3]) <= (unsigned short)(a1))) & 3]) + (unsigned short)(0xffffffffUL))) >> 2) & 15) << 8) + (((unsigned short)(v1) >> 2) & 255)]) & 3] &= (unsigned long)(((unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(7) | (unsigned long)(g_u16[2]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_s16[(((unsigned char)(2) - (unsigned char)(t_s8[(((unsigned char)(a0) + (unsigned char)(a1))) & 3]))) & 3]) ^ (unsigned short)(g_s8[0]))) >> 2) & 255)]) != (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((~(unsigned short)(t_s8[(((unsigned char)(0x80000000UL) - (unsigned char)(127))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(g_s8[1]) >> 2) & 255)])));
    v2 = (long)(((signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(128) >> 2) & 15) << 8) + (((unsigned short)(t_s16[(t_s16[(((short)(a0) >> ((g_u8[1]) & 15))) & 3]) & 3]) >> 2) & 255)]) >> ((a0) & 7)));
    (void)f6(((unsigned long)(g_u32[3]) | (unsigned long)(0xffffffffUL)), ((unsigned char)(t_s16[(t_s16[(t_s32[(f4(((unsigned short)(a2) << ((g_u8[2]) & 15)), 3, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((v0) ? (v1) : (0xdeadbeefUL))) >> 2) & 15) << 8) + (((unsigned short)(t_u16[(((unsigned short)(v1) >> ((128) & 15))) & 3]) >> 2) & 255)])) & 3]) & 3]) & 3]) % ((unsigned char)(g_u16[2]) | 1)), f2(t_s32[(((long)(v2))) & 3], 2, ((signed char)(v0))));
    g_s8[0] = (signed char)(127);
    return (unsigned long)(((unsigned long)(f5(((unsigned short)(2) * (unsigned short)(v2)), 300, ((unsigned char)(0x8000U) | (unsigned char)(v1)))) >> ((f3(((short)(v2) == (short)(5)), 1, ((2) && (v1)))) & 31)));
}

static unsigned long f9(long a0, unsigned short a1, signed char a2)
{
    long v0 = (long)0x12345UL;
    unsigned short v1 = (unsigned short)0x10000UL;
    unsigned short v2 = (unsigned short)256;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((t_s32[(((unsigned short)(127) != (unsigned short)(3))) & 3]) ? (a0) : (g_u8[0]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_s8[3]) ^ (unsigned short)(a1))) >> 2) & 255)]);
    g_s32[2] = (long)(((unsigned long)(((unsigned long)(t_s8[(((3) ? (g_u16[1]) : (t_s32[(t_s32[(((t_s32[(((unsigned char)((*p_u16)) >= (long)(a0))) & 3]) ? ((*p_u8)) : (g_s8[0]))) & 3]) & 3]))) & 3]) ^ (unsigned long)(t_s32[(((unsigned short)(g_s8[3]) - (unsigned short)(t_u16[(((a1) ? (g_u32[1]) : (t_u8[(f2(((long)(t_u8[(((unsigned char)(a0))) & 3]) <= (unsigned long)(v0)), 300, 200)) & 3]))) & 3]))) & 3]))) ^ (unsigned long)(f1(((unsigned char)(a0) == (unsigned short)(v0)), 200, ((unsigned char)(t_u32[(((g_u16[3]) ? (t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a0) >> 2) & 15) << 8) + (((unsigned short)((*p_u8)) >> 2) & 255)]) & 3]) : (t_s32[(((signed char)(4660) <= (signed char)(g_s16[3]))) & 3]))) & 3]) >> ((a2) & 7))))));
    v2 -= (unsigned short)(f6(3, ((unsigned char)(v2) / ((unsigned char)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(3) >> 2) & 15) << 8) + (((unsigned short)(g_u8[1]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_s8[(((unsigned short)(t_s8[(((unsigned short)((*p_u16)) >> ((0x10000UL) & 15))) & 3]))) & 3]) | (unsigned short)(g_s32[1]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(v0) & (unsigned short)(a2))) >> 2) & 255)]) >> 2) & 255)]) & 3]) | 1)), 0));
    return (unsigned long)(f5(f6(g_s8[0], v1, g_s8[2]), ((unsigned short)(t_s32[((-(unsigned long)(g_u32[2]))) & 3]) / ((unsigned short)(a2) | 1)), ((unsigned short)(g_s16[3]) - (unsigned short)((*p_u16)))));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((long)fz_in[j][0], (long)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (unsigned char)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (unsigned char)fz_in[j][7], (signed char)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((short)fz_in[j][9], (unsigned short)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned short)fz_in[j][12], (signed char)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((short)fz_in[j][15], (long)fz_in[j][16], (unsigned char)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((short)fz_in[j][18], (unsigned char)fz_in[j][19], (unsigned char)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((long)fz_in[j][21], (unsigned short)fz_in[j][22], (short)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((short)fz_in[j][24], (short)fz_in[j][25], (unsigned long)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((long)fz_in[j][27], (unsigned short)fz_in[j][28], (signed char)fz_in[j][29]);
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
