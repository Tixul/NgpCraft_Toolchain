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
    {0x17792UL, 0x7fff52eeUL, 0x310UL, 0xa2e1UL, 0xffffef93UL, 0xc6bcUL, 0xad69UL, 0xcadbUL, 0x1252eUL, 0xdead6b4eUL, 0xb2c2UL, 0x8000eb29UL, 0xd44UL, 0x1e4UL, 0x7fffc8a5UL, 0x925dUL, 0x4253UL, 0x9df0UL, 0x8dc6UL, 0x1d6e9UL, 0xdeadef3dUL, 0x7fff7342UL, 0x1718eUL, 0xe408UL, 0xed9cUL, 0xdeadc567UL, 0x7f9eUL, 0x4561UL, 0x7fff602bUL, 0x6655UL},
    {0x1e178UL, 0x4f72UL, 0x529dUL, 0xe939UL, 0xdead673eUL, 0xffff1928UL, 0x2ec6UL, 0x16e7UL, 0x3697UL, 0x2cf4UL, 0xffff33baUL, 0x89cdUL, 0x1840bUL, 0x800074ffUL, 0x5cUL, 0xb732UL, 0xffff7424UL, 0x47faUL, 0x8b6fUL, 0x71a5UL, 0x86dbUL, 0x6d8bUL, 0x4cdbUL, 0x7b36UL, 0x186e0UL, 0x1373bUL, 0x1dd3UL, 0x6f62UL, 0xffff50c9UL, 0xc2c1UL},
    {0xad43UL, 0xf202UL, 0xde45UL, 0x148ceUL, 0x685cUL, 0x800013b4UL, 0xffff1b50UL, 0xdead5e21UL, 0x19f7aUL, 0x9e9aUL, 0xc74aUL, 0xff5bUL, 0x80c3UL, 0xffff117eUL, 0x7fffbadeUL, 0x165f1UL, 0x358dUL, 0xdabdUL, 0xd766UL, 0x12dedUL, 0x1e6dUL, 0x729fUL, 0xdead741cUL, 0xffff616fUL, 0xc960UL, 0x4cf9UL, 0xe981UL, 0xbbb9UL, 0x78e1UL, 0xaa6cUL},
    {0xb7cdUL, 0xeb5eUL, 0x347cUL, 0x4ca1UL, 0x95aeUL, 0x3beaUL, 0xbd80UL, 0x92b5UL, 0xe6beUL, 0xb2d7UL, 0xbaa0UL, 0xfdfcUL, 0x356dUL, 0xd287UL, 0x2d40UL, 0x52eeUL, 0xd9c6UL, 0x3a81UL, 0x733dUL, 0xa9c2UL, 0x3429UL, 0x1a61eUL, 0x193a6UL, 0xcf23UL, 0xf3f0UL, 0x6ea8UL, 0x18f8dUL, 0x7fff3e44UL, 0x1a428UL, 0x80004106UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x8b7dd262UL, 0x82f5641aUL, 0xbe748259UL, 0x4a511673UL, 0x3ab917cbUL, 0x28ed52a9UL, 0xf3cb0ee4UL, 0x755342a1UL, 0x6a070fd8UL, 0xb24bfa31UL, 0xa35a0448UL, 0xce1dc1b9UL, 0xe4409e99UL, 0x80b47ba2UL, 0xcaaff875UL, 0xdaa091e7UL, 0xcc826a60UL, 0x5acacae4UL, 0x88a5b4faUL, 0x8913ecfeUL, 0x21624bacUL, 0x3afd1eddUL, 0xa897f537UL, 0xe7767c26UL, 0x8a231be0UL, 0xd8b4fcc2UL, 0x6f4d4324UL, 0xe843126aUL, 0x350abecfUL, 0x2bf35f0dUL, 0x33a3c7ddUL, 0xde721e8cUL, 0x7efb1a18UL, 0xbd4af981UL, 0xced3abcaUL, 0x4de8acdcUL, 0xaf936928UL, 0xd1e7ddb4UL, 0x5af3ed16UL, 0x868d9b08UL, 0xf667662aUL, 0x6535df0UL, 0x28545d50UL, 0x7ca423e5UL, 0x5a180bc4UL, 0xa9bff63dUL, 0x7d807be8UL, 0x144417d4UL},
    {0x5d14b7beUL, 0x991c601eUL, 0xf47ed8b8UL, 0x7711c1eUL, 0x23d98b96UL, 0x32b7eb37UL, 0x9d32dd57UL, 0xf6649efbUL, 0x71beff63UL, 0xaaca050fUL, 0x89a487f8UL, 0x8537341cUL, 0x432f5e25UL, 0x9f84353fUL, 0xe3ca0773UL, 0x952f67d5UL, 0x8aa9c2c6UL, 0x8e11a2c4UL, 0xc3282c26UL, 0x559a67a7UL, 0x7ac2bf88UL, 0xcd65f7ebUL, 0x6143d125UL, 0xa8488a8dUL, 0xc658a4f7UL, 0x62f19a05UL, 0x41335c1eUL, 0x77f285daUL, 0x47fd6fd6UL, 0xc854b785UL, 0x6fa1058dUL, 0x29bd7c9aUL, 0x51d7a511UL, 0xc6aa8fcfUL, 0xb28e3eb0UL, 0x239524c7UL, 0x8b49bf25UL, 0x3e9a3bc0UL, 0xfa1405deUL, 0xca819aa3UL, 0x92b4305dUL, 0x34c4b8d7UL, 0xfce57b25UL, 0x3d80c49aUL, 0x568eb907UL, 0x4e0b118eUL, 0xff855786UL, 0x469ed031UL},
    {0xc406123cUL, 0xc7f406fdUL, 0x88710dedUL, 0xd7568448UL, 0xfb93408dUL, 0xd249b465UL, 0x4e24b8eUL, 0xf522e5ffUL, 0xfa7d5bb6UL, 0xdfa91395UL, 0x4f44a15cUL, 0xdf5c81a8UL, 0xbfef1ca4UL, 0xb78b8ef5UL, 0x7cacf106UL, 0x727d28fcUL, 0x853947baUL, 0xe1d22e5fUL, 0x2c317b8aUL, 0x3b22f3cbUL, 0xa9a1745dUL, 0xca438d36UL, 0xf1aa0b9dUL, 0x341742f8UL, 0xa3fd5ef2UL, 0xe73ff584UL, 0xf9f9b8b6UL, 0x66dde20UL, 0x773c1d0fUL, 0x5b7c095aUL, 0x7efb9534UL, 0x1442ace5UL, 0xb5d54dbfUL, 0xb3d00940UL, 0x27d7296eUL, 0x209556a9UL, 0xa57608eeUL, 0x3508c774UL, 0xced1ca93UL, 0xcc5ec40dUL, 0x2fe45cadUL, 0xe285025bUL, 0x59376357UL, 0x7d92ee97UL, 0x5e1c8fbfUL, 0x63e555a8UL, 0x7778cc9fUL, 0x4c64d6d1UL},
    {0x880dc642UL, 0x1f0bf951UL, 0x1d1eae49UL, 0xedf661f2UL, 0x751da75aUL, 0xe5b7ad7aUL, 0xc7548211UL, 0xdf383086UL, 0xe944d698UL, 0x8def65d3UL, 0xa9651fccUL, 0xfa594519UL, 0x8daf07a5UL, 0x659ddf11UL, 0xc046273eUL, 0x46d78799UL, 0xc9c0050fUL, 0x6fa63000UL, 0xfab98759UL, 0xc10d7899UL, 0x4a689c1fUL, 0xbfeeb513UL, 0x13313876UL, 0xae984c3dUL, 0x21967feeUL, 0x9880830dUL, 0x4da83664UL, 0x667c0771UL, 0x86ab7525UL, 0x3e2de2a4UL, 0xfab8deb6UL, 0x3957b65cUL, 0x9a1a002UL, 0xede771a4UL, 0x2e6fde5aUL, 0xf29fa18eUL, 0xb336fd05UL, 0xd8d0793cUL, 0xa1b71eecUL, 0x49aa9b6eUL, 0xbafe1413UL, 0xfbfefa53UL, 0x1aa3d87dUL, 0x43cd74b8UL, 0xe562c514UL, 0xb8089fa8UL, 0x585e1acUL, 0xcd53a450UL},
};

static long f0(unsigned short a0, unsigned char a1, short a2);
static unsigned long f1(unsigned short a0, signed char a1, unsigned char a2);
static signed char f2(unsigned char a0, unsigned long a1, unsigned short a2);
static unsigned short f3(unsigned long a0, unsigned char a1, unsigned long a2);
static unsigned long f4(unsigned char a0, unsigned char a1, unsigned short a2);
static long f5(unsigned long a0, signed char a1, unsigned char a2);
static unsigned short f6(unsigned char a0, signed char a1, unsigned short a2);
static long f7(short a0, signed char a1, unsigned short a2);
static unsigned long f8(unsigned char a0, unsigned char a1, long a2);
static long f9(long a0, long a1, unsigned char a2);

static long f0(unsigned short a0, unsigned char a1, short a2)
{
    signed char v0 = (signed char)0xffffU;
    unsigned char i1, i2, i3, i4;
    t_s8[(((unsigned short)(0x10000UL) | (unsigned short)(5))) & 3] = (signed char)(((signed char)(((unsigned char)(0) * (unsigned char)(a2))) < (unsigned short)(((unsigned long)(t_u16[(g_s16[2]) & 3]) - (unsigned long)(a1)))));
    a1 = (unsigned char)((~(unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(t_s32[(((unsigned short)(g_u32[0]))) & 3]) >> ((v0) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(a2) >> ((t_u16[(a0) & 3]) & 31))) >> 2) & 255)])));
    if (g_s8[3]) {
        t_s8[(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_u16[(((unsigned short)(t_u16[(((unsigned long)(0x8000U) >> ((a1) & 31))) & 3]) * (unsigned short)(a1))) & 3]) ^ (unsigned char)(g_u32[2]))) >> 2) & 15) << 8) + (((unsigned short)(g_u32[1]) >> 2) & 255)]) & 3]) & 3] = (signed char)(((long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u32[2]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_u32[0]) - (unsigned short)(a0))) >> 2) & 255)]) >> ((((unsigned short)(t_s16[(3) & 3]) % ((unsigned short)(v0) | 1))) & 31)));
    }
    return (long)(((unsigned short)(t_s16[(g_s32[0]) & 3]) - (unsigned short)(7)));
}

static unsigned long f1(unsigned short a0, signed char a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)4660;
    unsigned char i1, i2, i3, i4;
    if (a0 == 0) return a2;
    if (((unsigned short)(a0) ^ (unsigned short)(5))) {
        g_u8[2] = (unsigned char)(((unsigned char)(((32767) ? (g_s32[3]) : (128))) * (unsigned char)(a2)));
    } else {
        g_s8[1] = (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u32[1]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a1) * (unsigned short)((*p_u16)))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a1) + (unsigned short)(g_s8[2]))) >> 2) & 255)]);
    }
    return (unsigned long)(((unsigned short)((*p_u32)) & (unsigned short)(t_s32[(((unsigned char)(t_s16[(t_s8[(((unsigned char)((*p_u16)) << ((128) & 7))) & 3]) & 3]) * (unsigned char)(g_s8[1]))) & 3])));
}

static signed char f2(unsigned char a0, unsigned long a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    return (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(128) >> 2) & 15) << 8) + (((unsigned short)(t_u8[(((0x7fffffffUL) ? (0xdeadbeefUL) : (7))) & 3]) >> 2) & 255)]);
}

static unsigned short f3(unsigned long a0, unsigned char a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    return (unsigned short)(0);
}

static unsigned long f4(unsigned char a0, unsigned char a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)127;
    unsigned char i1, i2, i3, i4;
    (*p_u8) = (unsigned char)(((signed char)(((unsigned short)(0x7fffffffUL) * (unsigned short)(7))) >> ((((unsigned short)((*p_u32)) - (unsigned short)(0x80000000UL))) & 7)));
    return (unsigned long)(((unsigned short)(t_s8[(32767) & 3])));
}

static long f5(unsigned long a0, signed char a1, unsigned char a2)
{
    unsigned char i1, i2, i3, i4;
    return (long)(((unsigned char)(a2) | (unsigned char)(a0)));
}

static unsigned short f6(unsigned char a0, signed char a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)0x8000U;
    unsigned char i1, i2, i3, i4;
    if (a0 == 2) return (*p_u8);
    return (unsigned short)((!(unsigned long)(t_s16[(((unsigned long)(g_u32[3]) - (unsigned long)(g_s8[1]))) & 3])));
}

static long f7(short a0, signed char a1, unsigned short a2)
{
    signed char v0 = (signed char)0;
    long v1 = (long)4660;
    unsigned short v2 = (unsigned short)7;
    unsigned char i1, i2, i3, i4;
    g_s32[3] = (long)(f3(3, 32767, ((long)(v1) >> ((g_s32[3]) & 31))));
    v1 = (long)(((short)(((a0) ? (g_s16[0]) : (0x7fffffffUL))) != (unsigned short)(f4(v1, 0xffffffffUL, ((unsigned char)(a1) == (unsigned char)(t_u8[(((unsigned long)(0x8000U) | (unsigned long)(127))) & 3]))))));
    (*p_u16) -= (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(t_s8[(t_s32[(((unsigned char)(a2) - (unsigned char)(v2))) & 3]) & 3]) > (long)(g_u8[0]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_u8[2]) + (unsigned char)(t_s8[(((unsigned short)(v2) % ((unsigned short)(t_s16[(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_u8[(((unsigned short)(g_u32[3]))) & 3]) & (unsigned char)(g_s16[3]))) >> 2) & 15) << 8) + (((unsigned short)((*p_u8)) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v2) ^ (unsigned char)(0x7fffffffUL))) >> 2) & 255)]) & 3]) & 3]) | 1))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_s32[(((unsigned char)(255) < (long)(0x10000UL))) & 3]) % ((unsigned char)(v0) | 1))) >> 2) & 255)]) >> 2) & 255)]);
    p_u16 = &t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u16[0]) >> 2) & 15) << 8) + (((unsigned short)(a0) >> 2) & 255)]) & 3];
    return (long)(((f1(4660, ((unsigned short)(5) ^ (unsigned short)(v2)), 127)) ? (f2(((unsigned long)(0x80000000UL) | (unsigned long)(g_s16[3])), t_u32[(((unsigned short)(32767) & (unsigned short)((*p_u32)))) & 3], t_u8[(((7) ? (t_u32[(((signed char)(a2) >> ((t_s16[((*p_u16)) & 3]) & 7))) & 3]) : (g_u8[0]))) & 3])) : (((unsigned long)(255) | (unsigned long)(4660)))));
}

static unsigned long f8(unsigned char a0, unsigned char a1, long a2)
{
    long v0 = (long)2;
    long v1 = (long)32767;
    signed char v2 = (signed char)127;
    unsigned char i1, i2, i3, i4;
    g_s32[3] = (long)(((a2) || ((~(unsigned char)((*p_u32))))));
    a1 = (unsigned char)(f5(((unsigned long)(128) > (signed char)(t_s16[(((short)((*p_u8)) != (unsigned char)(t_s8[((*p_u8)) & 3]))) & 3])), 256, a1));
    t_u8[(2) & 3] = (unsigned char)(((long)(((v0) ? (v1) : (v0))) >= (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_u8[(g_u16[0]) & 3]) >> ((v1) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((long)(g_s16[0]))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(a2) >> ((5) & 31))) >> 2) & 255)])));
    return (unsigned long)(((long)(a1) < (unsigned short)(f1(v0, 1, a1))));
}

static long f9(long a0, long a1, unsigned char a2)
{
    short v0 = (short)32767;
    long v1 = (long)0x8000U;
    long v2 = (long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    if (f5((0), 7, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_u8[2]) / ((unsigned char)(g_s16[1]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_u16[3]) * (unsigned short)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(t_u16[(g_u16[3]) & 3]) == (long)(t_u16[(((unsigned char)(t_s16[(((unsigned short)(t_s8[(((unsigned long)(v1) - (unsigned long)(a0))) & 3]) / ((unsigned short)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(255) % ((unsigned char)(t_u32[(g_s32[1]) & 3]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(0xffffffffUL))) >> 2) & 15) << 8) + (((unsigned short)(((short)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((127) && ((*p_u32)))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a1) / ((unsigned short)(0xffffU) | 1))) >> 2) & 255)]) & 3]) >= (long)(v1))) >> 2) & 255)]) >> 2) & 255)]) & 3]) | 1))) & 3]) | (unsigned char)(a0))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((a0) && (t_u16[(((long)(0x8000U) >> ((t_u32[(((unsigned long)(g_s32[1]) << ((v0) & 31))) & 3]) & 31))) & 3]))) >> 2) & 255)]) & 3]))) >> 2) & 15) << 8) + (0)]) >> 2) & 255)])) {
    } else {
        t_s32[(((short)(g_u8[3]))) & 3] = (long)(((long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a1) >> 2) & 15) << 8) + (((unsigned short)(t_u32[(((unsigned short)(v1) + (unsigned short)(t_u32[(((short)(g_u32[3]) == (short)((*p_u16)))) & 3]))) & 3]) >> 2) & 255)]) != (short)(255)));
    }
    return (long)(((unsigned short)(((g_u16[0]) && (v2))) + (unsigned short)(f3(((unsigned short)((*p_u32)) >> ((5) & 15)), 2, v0))));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (unsigned char)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (signed char)fz_in[j][4], (unsigned char)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (unsigned long)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (unsigned char)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (unsigned char)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (signed char)fz_in[j][16], (unsigned char)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (signed char)fz_in[j][19], (unsigned short)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((short)fz_in[j][21], (signed char)fz_in[j][22], (unsigned short)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned char)fz_in[j][24], (unsigned char)fz_in[j][25], (long)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((long)fz_in[j][27], (long)fz_in[j][28], (unsigned char)fz_in[j][29]);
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
