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
    {0xbec8UL, 0x800092dbUL, 0xec9eUL, 0x1a193UL, 0x7fffeb06UL, 0xffff066fUL, 0x7fffcebbUL, 0x402dUL, 0x312dUL, 0x1bd55UL, 0x16b8aUL, 0x9f95UL, 0x1ad28UL, 0x15dbdUL, 0x19756UL, 0xdb60UL, 0x5c57UL, 0x7d2bUL, 0x41e8UL, 0xb33eUL, 0x1ff7cUL, 0xd27aUL, 0x7dfeUL, 0xdc6UL, 0x7fffc4c2UL, 0xdffeUL, 0x218fUL, 0xab24UL, 0x1e02UL, 0x894aUL},
    {0xb45aUL, 0x7c0bUL, 0xb40cUL, 0x8000e73cUL, 0x4fc2UL, 0xfe94UL, 0xffffa14dUL, 0xc762UL, 0x80003bd4UL, 0x17867UL, 0x5fb4UL, 0x19664UL, 0x53bcUL, 0x799aUL, 0xb9faUL, 0xffff32b8UL, 0x88feUL, 0x1a85UL, 0x116a3UL, 0x30cUL, 0x5899UL, 0xdd08UL, 0x7fff6240UL, 0x3d97UL, 0x17739UL, 0xb227UL, 0x13ef5UL, 0x1b69cUL, 0x2a7dUL, 0xdeadcbd7UL},
    {0x1cfd1UL, 0x8000a05bUL, 0x12b01UL, 0x3dabUL, 0x10cecUL, 0x5310UL, 0xffffcb9cUL, 0xd164UL, 0x19925UL, 0xdead1f2eUL, 0xadebUL, 0x27d9UL, 0xb4UL, 0x19705UL, 0x7845UL, 0x80006cebUL, 0x7fff60f2UL, 0x1b665UL, 0xffff461bUL, 0x1d270UL, 0xb54bUL, 0xdead95faUL, 0xf344UL, 0x7c01UL, 0x6fe8UL, 0x3c94UL, 0x5b63UL, 0xdeadf2d1UL, 0x7fff707aUL, 0xdd13UL},
    {0xe456UL, 0xbf0bUL, 0x2390UL, 0x3186UL, 0xba43UL, 0x7476UL, 0x282bUL, 0x8444UL, 0xd679UL, 0x2435UL, 0x8000f03fUL, 0xa33fUL, 0x7de9UL, 0x2bbfUL, 0x1e429UL, 0x1eef2UL, 0x17605UL, 0xa0acUL, 0xce3aUL, 0xe377UL, 0xac8aUL, 0xffff90b8UL, 0x7fff3c1dUL, 0xee1UL, 0x41daUL, 0x8000f808UL, 0xa8eaUL, 0x7fffd2a6UL, 0x16c5fUL, 0x57ecUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x3fec300bUL, 0x364919d3UL, 0x6497beb3UL, 0xec836b4aUL, 0x3714b226UL, 0x9c35f354UL, 0x425047aeUL, 0xf713968cUL, 0x1c464682UL, 0xd0ef5cc6UL, 0x49152da7UL, 0x89c11020UL, 0xdc16efccUL, 0xcb0870beUL, 0x8156cfeUL, 0xec9597c0UL, 0x8c260a1bUL, 0x33ccdf9eUL, 0x663df976UL, 0x29079fa7UL, 0x2657deb2UL, 0xe320ca3bUL, 0x28753be4UL, 0x9cc7ed9aUL, 0x61419f19UL, 0x912b4691UL, 0x8b5cf670UL, 0xcbf5127fUL, 0xb172d4b8UL, 0xc408f4fUL, 0x30de2e12UL, 0xab188b81UL, 0xcdccadf9UL, 0x3288d6f0UL, 0x87d06a06UL, 0x49945d39UL, 0xb1ef9333UL, 0x858d892dUL, 0x471712f4UL, 0x6ecbf3f9UL, 0xec2ee3c8UL, 0x41e18b40UL, 0x5fa0d559UL, 0xc615bb92UL, 0x6ac872UL, 0x3c86d1e6UL, 0x3633a3a0UL, 0x144aa8a9UL},
    {0x6e4f8a58UL, 0xde17a05UL, 0x669f9eeeUL, 0x1d39aaedUL, 0x518b06ffUL, 0x6ac36ceeUL, 0xeaff78eaUL, 0x437da0bdUL, 0xdea7f6a6UL, 0x9082eed1UL, 0x26b911aaUL, 0x282e2f91UL, 0x37af93c3UL, 0x7f36b2d9UL, 0x6ebcba1aUL, 0x49781c9bUL, 0x66b3557bUL, 0x371ad25eUL, 0x294e1095UL, 0x128401e0UL, 0xa994f37fUL, 0xf7721b79UL, 0x93653605UL, 0x355471d9UL, 0x8df1b991UL, 0x3e69fbb0UL, 0x644a054fUL, 0xf40cc683UL, 0x802093ecUL, 0x886157cdUL, 0xec6ff6e7UL, 0x57506c6bUL, 0x3c8bf73UL, 0x882ad28eUL, 0x52291260UL, 0xd4cf938eUL, 0xdc72d332UL, 0xd29691ddUL, 0x8c9cfc9eUL, 0x3eec9d0cUL, 0x9359afe1UL, 0x4fbfbbdfUL, 0xedcdcc59UL, 0x85cb485fUL, 0x748ce451UL, 0x839f508bUL, 0x3a330a83UL, 0x7e008f37UL},
    {0xe558548cUL, 0x72688540UL, 0xe8fbadd0UL, 0x9b4e2fa6UL, 0xa4def553UL, 0x1b4f85acUL, 0xa5008111UL, 0xc3de83d3UL, 0x876c19e5UL, 0xb6240038UL, 0x91450226UL, 0x6b40100UL, 0x6cab84c9UL, 0x80c1c81cUL, 0x80138485UL, 0x188056b2UL, 0x80752d4bUL, 0x251517c3UL, 0x5a637a9fUL, 0xe6fde4d0UL, 0x5295ede0UL, 0x3d32d22dUL, 0xe63ca71cUL, 0xbfeda6bfUL, 0x47f1d84UL, 0x2e35733dUL, 0x9aab7481UL, 0x111d43f8UL, 0xdf2a5f33UL, 0xc0895c80UL, 0x70dc2b5fUL, 0x5b072a32UL, 0x2b726049UL, 0x1a284a42UL, 0xe354f03bUL, 0x8421c4f4UL, 0x85147053UL, 0x77f1cba6UL, 0x431fc1c1UL, 0x8dc547d5UL, 0x56ac1f32UL, 0x6b985516UL, 0x463fa6f1UL, 0x59044607UL, 0x3812a6f1UL, 0x750b1c9UL, 0x6b9e3766UL, 0x4e8d29bcUL},
    {0x7bc20736UL, 0x173d8b64UL, 0xd115bc0eUL, 0x9e859504UL, 0x18d56e10UL, 0x41661bb4UL, 0x66b1252cUL, 0x31243c41UL, 0xa7144330UL, 0xe0bd20f4UL, 0x91717693UL, 0x2fb46369UL, 0xc4af3d36UL, 0xd58e7f72UL, 0xe146b514UL, 0x58cff65UL, 0x16920920UL, 0x3f144e90UL, 0x64cd72UL, 0xe726da25UL, 0xc500a24UL, 0x4074a5b4UL, 0xe117d824UL, 0x5495e6b4UL, 0x2d0bd866UL, 0xa6f91de9UL, 0xe439b092UL, 0xdf42f20eUL, 0x93091b32UL, 0xba8b5d1cUL, 0x893939edUL, 0xe6e45525UL, 0xb4135c18UL, 0x1f256dc3UL, 0xfc0c2090UL, 0xff86cfe9UL, 0x625cea15UL, 0xef87f1b3UL, 0x8a4eb9f7UL, 0xa1e33bafUL, 0x213ae859UL, 0xbe21c813UL, 0x90b97a6bUL, 0x64a29123UL, 0x2b0123d0UL, 0x3822d761UL, 0x6c2f0dd5UL, 0x43ba47d8UL},
};

static unsigned short f0(short a0, unsigned long a1, short a2);
static unsigned long f1(signed char a0, long a1, signed char a2);
static signed char f2(unsigned long a0, signed char a1, unsigned long a2);
static signed char f3(short a0, unsigned char a1, unsigned char a2);
static long f4(unsigned short a0, unsigned short a1, long a2);
static signed char f5(long a0, unsigned char a1, signed char a2);
static short f6(signed char a0, short a1, long a2);
static long f7(unsigned long a0, unsigned short a1, unsigned short a2);
static short f8(short a0, unsigned char a1, unsigned short a2);
static unsigned long f9(unsigned long a0, unsigned short a1, unsigned short a2);

static unsigned short f0(short a0, unsigned long a1, short a2)
{
    unsigned char v0 = (unsigned char)2;
    unsigned char i1, i2, i3, i4;
    if (a2 == 1) return g_u32[2];
    return (unsigned short)(0x12345UL);
}

static unsigned long f1(signed char a0, long a1, signed char a2)
{
    unsigned char v0 = (unsigned char)128;
    unsigned char i1, i2, i3, i4;
    g_u8[2] = (unsigned char)(((unsigned char)(0x80000000UL) * (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((t_s32[(((long)(a1) >> ((v0) & 31))) & 3]) ? (127) : (t_u16[(4660) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(t_u8[(((short)(0x12345UL) < (long)(t_s16[(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((0x80000000UL) ? (256) : (0xffffffffUL))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a1) >> ((t_s8[(((unsigned long)(7) | (unsigned long)(t_u16[(((short)(2))) & 3]))) & 3]) & 15))) >> 2) & 255)]) & 3]) & 3]))) & 3]) >> 2) & 255)])));
    g_u8[3] = (unsigned char)(g_u16[0]);
    if (((v0) ? (v0) : (4660))) {
        (*p_u16) = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u16[(((short)(t_s32[(32767) & 3]))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a2) >> (((*p_u16)) & 7))) >> 2) & 255)]);
    } else {
        (*p_u16) = (unsigned short)(g_u8[3]);
    }
    return (unsigned long)(((unsigned char)((*p_u16)) + (unsigned char)(g_s32[2])));
}

static signed char f2(unsigned long a0, signed char a1, unsigned long a2)
{
    short v0 = (short)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(0x10000UL) ^ (unsigned char)(0x8000U))) >> 2) & 15) << 8) + (((unsigned short)((~(unsigned long)(0xffffU))) >> 2) & 255)]) & 3]) * (unsigned short)(v0))) >> 2) & 15) << 8) + (((unsigned short)(t_u8[(((long)(32767) >> ((a0) & 31))) & 3]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a1))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(127) >> 2) & 255)]);
    if (((0x80000000UL) || ((*p_u16)))) {
        g_u8[2] = (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(256) >> 2) & 15) << 8) + (((unsigned short)(t_s32[(g_u8[0]) & 3]) >> 2) & 255)]);
    } else {
        a0 = (unsigned long)(((unsigned short)(a0) > (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a0) & (unsigned char)(t_u32[(((unsigned short)(t_s32[(((unsigned long)(g_s16[1]) ^ (unsigned long)(g_u16[1]))) & 3]) + (unsigned short)(0))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(255) ^ (unsigned short)(a0))) >> 2) & 255)])));
    }
    return (signed char)(((unsigned char)(a2) & (unsigned char)(a0)));
}

static signed char f3(short a0, unsigned char a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)3;
    unsigned char i1, i2, i3, i4;
    a2 = (unsigned char)(((unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((a1) ? (32767) : ((*p_u16)))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(0xffffU) * (unsigned char)(a1))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u8[(((unsigned char)(32767) - (unsigned char)(g_u16[3]))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(g_u8[0]) >> 2) & 255)]) >> 2) & 255)]) | (unsigned long)(((2) ? (7) : (5)))));
    g_u32[3] = (unsigned long)(((unsigned long)(((unsigned char)((*p_u32)) * (unsigned char)(g_s32[0]))) & (unsigned long)(((g_u8[0]) ? (t_u32[(127) & 3]) : (1)))));
    if (((unsigned char)(t_s16[(((unsigned long)(t_u32[(((signed char)((*p_u16)) > (signed char)(0xffffU))) & 3]) ^ (unsigned long)(0xffffU))) & 3]) ^ (unsigned char)(t_s16[(((unsigned long)(a0) + (unsigned long)(a0))) & 3]))) {
        a0 = (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(0xffffffffUL) + (unsigned long)(a0))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(v0) <= (unsigned char)(a0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(0xdeadbeefUL) ^ (unsigned short)(0))) >> 2) & 255)]) >> 2) & 255)]);
    }
    return (signed char)(((unsigned char)(a1) + (unsigned char)(g_s32[1])));
}

static long f4(unsigned short a0, unsigned short a1, long a2)
{
    unsigned short v0 = (unsigned short)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned short)(a2);
    if (0xffffffffUL) {
        a0 = (unsigned short)(((unsigned char)(((long)(v0)))));
    }
    return (long)(((unsigned char)(32767) != (unsigned char)(a0)));
}

static signed char f5(long a0, unsigned char a1, signed char a2)
{
    unsigned char v0 = (unsigned char)255;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = (unsigned long)(((short)(((unsigned long)(1) + (unsigned long)(a0))) == (unsigned long)(((unsigned char)(t_s8[(((unsigned char)(0xdeadbeefUL) | (unsigned char)(t_u16[(a1) & 3]))) & 3]) ^ (unsigned char)(a1)))));
    if (((unsigned char)(a2) / ((unsigned char)((*p_u16)) | 1))) {
        a0 = (long)(((unsigned long)(((127) || (0xffffU))) - (unsigned long)(t_u8[((((*p_u8)) && (g_u16[1]))) & 3])));
    } else {
        t_u8[(((unsigned long)(0x8000U) & (unsigned long)(v0))) & 3] = (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u8[(5) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a1) % ((unsigned char)(a0) | 1))) >> 2) & 255)]);
    }
    return (signed char)(((unsigned long)(a2) >> ((1) & 31)));
}

static short f6(signed char a0, short a1, long a2)
{
    unsigned long v0 = (unsigned long)255;
    unsigned char i1, i2, i3, i4;
    if (a2 == 1) return 0x80000000UL;
    a0 = (signed char)(((unsigned char)(((unsigned long)(255) >> ((g_s32[3]) & 31))) & (unsigned char)(a0)));
    a2 = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(128) % ((unsigned char)(a0) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)((*p_u32)) != (signed char)(t_s32[(((unsigned char)(g_s32[1]) << ((g_s32[1]) & 7))) & 3]))) >> 2) & 255)]);
    return (short)(((a2) || (t_s32[(((unsigned char)(0xdeadbeefUL))) & 3])));
}

static long f7(unsigned long a0, unsigned short a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)0x12345UL;
    signed char v1 = (signed char)7;
    unsigned short v2 = (unsigned short)0;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned short)(f0(v0, t_u16[(((unsigned short)(256) | (unsigned short)(a1))) & 3], 100));
    v2 = (unsigned short)(f2(1, 32768, ((unsigned short)(v1) + (unsigned short)(t_s8[(((unsigned char)(0x7fffffffUL) * (unsigned char)((*p_u8)))) & 3]))));
    g_s32[2] = (long)((unsigned long)g_s32[2] - (unsigned long)(v0));
    g_s8[2] = (signed char)(f2(((unsigned long)(v2) & (unsigned long)(t_s8[((-(unsigned short)(0xffffffffUL))) & 3])), ((unsigned short)(g_u16[2]) << ((1) & 15)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((t_u16[(((long)(t_u32[(((unsigned short)(0xdeadbeefUL) * (unsigned short)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_s8[(((unsigned short)(t_u8[(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v1) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u16)) >> 2) & 15) << 8) + (((unsigned short)(a2) >> 2) & 255)]) >> 2) & 255)]) & 3]) & 3]) | (unsigned short)(0xffffffffUL))) & 3]) / ((unsigned char)(5) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)((*p_u16)) < (unsigned short)(a2))) >> 2) & 255)]) & 3]))) & 3]))) & 3]) && ((*p_u16)))) >> 2) & 15) << 8) + (((unsigned short)(0xdeadbeefUL) >> 2) & 255)]));
    t_u32[(f1(((v1) ? (a1) : (t_u16[(((unsigned short)(t_u16[(g_u8[3]) & 3]) * (unsigned short)(v2))) & 3])), ((unsigned char)(g_s8[0]) >= (unsigned short)(127)), ((unsigned short)(a2) | (unsigned short)(t_u32[(g_s8[1]) & 3])))) & 3] = (unsigned long)(2);
    return (long)(f5(2, (-(unsigned long)(t_u16[(((unsigned long)(4660))) & 3])), 100));
}

static short f8(short a0, unsigned char a1, unsigned short a2)
{
    short v0 = (short)1;
    signed char v1 = (signed char)32767;
    unsigned long v2 = (unsigned long)2;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        g_s16[0] = (short)(((((unsigned long)(0x8000U) >> ((256) & 31))) || (f2(t_s8[(((unsigned long)(t_u8[(f3((~(unsigned long)(t_u8[(((signed char)(v0))) & 3])), ((unsigned long)(0xffffffffUL) & (unsigned long)(0xdeadbeefUL)), ((unsigned short)(t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a0) >> 2) & 15) << 8) + (((unsigned short)(g_u32[3]) >> 2) & 255)]) & 3]) << ((g_u32[1]) & 15)))) & 3]) + (unsigned long)(g_s32[2]))) & 3], 256, t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(t_u16[(((g_s16[1]) ? ((*p_u8)) : (g_u32[3]))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(0) << ((a2) & 7))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(0x12345UL) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(127) << ((0xffffU) & 15))) >> 2) & 255)]) & 3]))));
        (*p_u8) = (unsigned char)(((unsigned short)(((signed char)(a2) == (short)(g_u8[1]))) ^ (unsigned short)(f6(300, ((unsigned short)(32767)), 2))));
        g_u16[3] -= (unsigned short)(((((unsigned long)(g_s32[1]) & (unsigned long)(0x12345UL))) ? (t_u32[(((v2) ? (127) : (1))) & 3]) : ((!(unsigned long)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(128) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(3) < (unsigned short)((*p_u8)))) >> 2) & 255)]) & 3])))));
    }
    if (f0(0, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(a1) >> ((255) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(v0) / ((unsigned short)(t_u16[((((*p_u16)) && (32767))) & 3]) | 1))) >> 2) & 255)], ((short)(g_u16[3]) >= (unsigned char)(0xffffU)))) {
        if (f0(32768, ((signed char)(0x12345UL)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a2) ^ (unsigned char)(t_s32[(((unsigned char)(a0) >> (((*p_u32)) & 7))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(5))) >> 2) & 255)])) {
            g_u32[3] = (unsigned long)(((unsigned char)(((unsigned char)(t_s16[(f6(0, 1, 2)) & 3]) + (unsigned char)(a1))) - (unsigned char)((*p_u16))));
        } else {
            a0 = (short)(((unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((g_u32[2]) && (a1))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(t_s8[(v2) & 3]))) >> 2) & 255)]) | (unsigned long)((*p_u8))));
            a1 = (unsigned char)(f5(t_s16[(((unsigned short)((*p_u16)) * (unsigned short)(g_u8[2]))) & 3], g_u8[0], ((v0) ? (t_u16[(((short)(g_s8[3]) >> ((a0) & 15))) & 3]) : (t_u32[(((a1) ? (0x7fffffffUL) : (0))) & 3]))));
        }
    } else {
        v0 = (short)(4660);
    }
    t_u8[(v0) & 3] ^= (unsigned char)(((unsigned long)(((long)(v1) <= (signed char)(g_u32[1])))));
    a0 = (short)((*p_u16));
    g_u16[3] = (unsigned short)(g_s16[2]);
    (*p_u8) = (unsigned char)(((signed char)(f2(t_u8[(g_u16[3]) & 3], g_u16[2], v1))));
    return (short)(((unsigned char)(((unsigned short)(32767))) * (unsigned char)(f1(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(0) * (unsigned short)(v1))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)((*p_u8)) <= (unsigned long)(127))) >> 2) & 255)], 2, 100))));
}

static unsigned long f9(unsigned long a0, unsigned short a1, unsigned short a2)
{
    signed char v0 = (signed char)5;
    unsigned long v1 = (unsigned long)128;
    short v2 = (short)256;
    unsigned char i1, i2, i3, i4;
    a2 |= (unsigned short)(1);
    if (g_s16[0]) {
        g_u8[1] &= (unsigned char)(f5(2, ((unsigned long)(t_s16[(((unsigned short)(128) < (unsigned char)(t_s8[(((unsigned char)(v0) % ((unsigned char)(0x8000U) | 1))) & 3]))) & 3]) + (unsigned long)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(1) << ((a0) & 7))) >> 2) & 15) << 8) + (((unsigned short)(127) >> 2) & 255)]) & 3])), ((unsigned short)(t_s16[(((unsigned long)((*p_u32)) << ((t_u32[(((unsigned char)(t_u32[(((unsigned char)((*p_u32)) << ((g_u8[0]) & 7))) & 3]) % ((unsigned char)((*p_u16)) | 1))) & 3]) & 31))) & 3]) % ((unsigned short)(a2) | 1))));
    } else {
        g_u16[2] &= (unsigned short)(f5(t_s16[(t_u8[(((unsigned long)(255) < (unsigned char)((*p_u8)))) & 3]) & 3], ((a0) ? (a2) : (a2)), 100));
        g_u32[2] |= (unsigned long)(t_u8[(((0xffffU) ? (a2) : (t_u8[(((unsigned short)(t_u16[((~(unsigned long)(t_u8[(g_u32[2]) & 3]))) & 3]) * (unsigned short)((*p_u8)))) & 3]))) & 3]);
    }
    v1 = (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a2) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(4660) >> ((v1) & 7))) >> 2) & 255)]);
    for (i1 = 0; i1 < 2; i1++) {
        p_u8 = &t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0x12345UL) >> 2) & 15) << 8) + (((unsigned short)(((a1) || ((*p_u16)))) >> 2) & 255)]) & 3];
    }
    return (unsigned long)(f2(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(1) * (unsigned short)(t_s32[(((unsigned short)(v0) << ((v2) & 15))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(t_u16[(((unsigned char)(0xdeadbeefUL) >= (short)(t_u8[(g_u32[3]) & 3]))) & 3]) <= (long)(0x80000000UL))) >> 2) & 255)], 100, 300));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((short)fz_in[j][0], (unsigned long)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (long)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (signed char)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((short)fz_in[j][9], (unsigned char)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned short)fz_in[j][12], (unsigned short)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((long)fz_in[j][15], (unsigned char)fz_in[j][16], (signed char)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (short)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((unsigned long)fz_in[j][21], (unsigned short)fz_in[j][22], (unsigned short)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((short)fz_in[j][24], (unsigned char)fz_in[j][25], (unsigned short)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((unsigned long)fz_in[j][27], (unsigned short)fz_in[j][28], (unsigned short)fz_in[j][29]);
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
