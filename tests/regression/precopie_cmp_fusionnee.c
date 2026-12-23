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
unsigned char m_u8[3][4];
unsigned short m_u16[3][4];
unsigned long m_u32[3][4];
typedef struct { unsigned char a; unsigned short b; signed char c; long d; unsigned char e[2]; short f; } S;
S s_t[4];
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;

static const unsigned long fz_in[4][24] = {
    {0x19493UL, 0x138UL, 0x1a3faUL, 0xdf8dUL, 0xc07UL, 0x6b09UL, 0xdead9f0cUL, 0xfedfUL, 0x30ceUL, 0xeaebUL, 0xe2a5UL, 0x5532UL, 0x3754UL, 0x17decUL, 0xb554UL, 0xc4c6UL, 0xab4aUL, 0x10e54UL, 0xdead1e37UL, 0x5294UL, 0x7fff612aUL, 0x17b7UL, 0x19f37UL, 0x8957UL},
    {0x80000c58UL, 0x4297UL, 0x6ac9UL, 0xc3aeUL, 0x19941UL, 0x5427UL, 0x1630UL, 0xdaacUL, 0x7dd3UL, 0xd29dUL, 0x1c6c8UL, 0xa717UL, 0x93daUL, 0x994fUL, 0x9196UL, 0x7ffffb77UL, 0x17b1fUL, 0x4af3UL, 0xbe98UL, 0x1634UL, 0x7ccdUL, 0x11b0UL, 0xa6d5UL, 0x60beUL},
    {0x17376UL, 0x5c0bUL, 0x12efbUL, 0x7fff6073UL, 0xdead5d68UL, 0xf06cUL, 0xfffff501UL, 0xc7e4UL, 0xdeada4d4UL, 0x7fff3d4aUL, 0xdeadb9f1UL, 0xd510UL, 0xe144UL, 0xdead6fe8UL, 0x1b58cUL, 0x3434UL, 0xc57bUL, 0x7845UL, 0x124dUL, 0x54caUL, 0x81baUL, 0x6534UL, 0x1ac4eUL, 0x7fffa6f7UL},
    {0x733eUL, 0x8ec9UL, 0x9ff5UL, 0x1e9fUL, 0xdead17b3UL, 0x8cc9UL, 0xe378UL, 0xd20UL, 0xffff423dUL, 0x48f0UL, 0x9bbaUL, 0x155b1UL, 0x60faUL, 0x188f7UL, 0xe48dUL, 0x5e07UL, 0x1b2feUL, 0xa418UL, 0x1b75UL, 0x89fdUL, 0xaaeeUL, 0xb24dUL, 0xa1d4UL, 0x1e989UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x2623169dUL, 0xb6dd1e0cUL, 0x46823e7bUL, 0x953ad0edUL, 0xbd5d913fUL, 0xe08d4dfbUL, 0x737b0398UL, 0xba8566d6UL, 0xd9bc1b5aUL, 0xf229f5d3UL, 0xf935b93fUL, 0xddafc47cUL, 0x435dc779UL, 0x69ab8356UL, 0x53f0b104UL, 0xfad17404UL, 0xeb91971aUL, 0x60710fb8UL, 0x47cc027bUL, 0xd6c99150UL, 0x5544486dUL, 0x3c82ccd2UL, 0xc38b7ff2UL, 0xa9f6bed8UL, 0x130e7b4UL, 0x5bfc8abfUL, 0xa3c1b1aaUL, 0xa9944274UL, 0xc425196fUL, 0xe62c6381UL, 0xdcc1edd6UL, 0xcbc96427UL, 0x6e43a6afUL, 0x4975017aUL, 0xb1a72119UL, 0xfef9c93eUL, 0x9c87b516UL, 0xdd25b1fbUL, 0xed4549e9UL, 0x4442d1a3UL, 0xd1dcd335UL, 0xac21f39cUL, 0x6c295f96UL, 0x4dcaf8edUL, 0x58e3cc5aUL, 0xbad28e7fUL, 0x244d4280UL, 0xc51a4ee6UL},
    {0x8948b4fUL, 0xef5aae6dUL, 0x987c8da9UL, 0x7be7b60fUL, 0x2dc73800UL, 0x6d64dc0UL, 0xea211ae7UL, 0x6cdd8414UL, 0xa7b6cecUL, 0x4d25c42dUL, 0x4cb5c681UL, 0x2c6bb6c7UL, 0x71d98f95UL, 0xa10e79e8UL, 0xde7a4dadUL, 0x82dcab31UL, 0xfd073cbcUL, 0xa4b0dcbfUL, 0x52d58671UL, 0x50fa6261UL, 0xef6a4950UL, 0x3a13e700UL, 0x91ae4c62UL, 0x342a1da8UL, 0x3020d1f2UL, 0x39ae6dc8UL, 0xd7b7b0a0UL, 0x6feb8862UL, 0x6431fbfUL, 0x217d6a1dUL, 0x54bdd699UL, 0xc982f7b6UL, 0x727f9db9UL, 0x6084c7e8UL, 0xbc30f54eUL, 0xa9236933UL, 0xb4c3be3cUL, 0x5f175726UL, 0x474aca42UL, 0x85d354bbUL, 0x19ac73f6UL, 0xb618e0f8UL, 0xdf3ffc7bUL, 0x9164644UL, 0xe6e4b424UL, 0xd93903fUL, 0x7a6007bUL, 0x2ae857deUL},
    {0x336da15eUL, 0x4f39c1d7UL, 0x7694bfaaUL, 0xdda28b33UL, 0x3ac2b160UL, 0x32847da9UL, 0xe4b4e293UL, 0xb107ad39UL, 0xab9314ebUL, 0xa11b8013UL, 0x3200566UL, 0xb64bec68UL, 0x84fe5f3cUL, 0xcf06b28bUL, 0x81079a4bUL, 0x56eb2c05UL, 0x2767d1f0UL, 0x604ddda5UL, 0xe7f46ad3UL, 0x136c0cbeUL, 0x62a144b3UL, 0xbe0f0ca5UL, 0x31ae024UL, 0xf3906d0fUL, 0xba744dc9UL, 0x71f0aeeUL, 0x7833d63dUL, 0x5bccd4b2UL, 0x306d7486UL, 0x88626778UL, 0xd16b59e7UL, 0x3a9313ffUL, 0xb936d74bUL, 0x23fe8c9eUL, 0xc820a12eUL, 0x57dcc20dUL, 0x9c6ca89dUL, 0xb0ed8e8dUL, 0x1a8f4246UL, 0xaf39593eUL, 0xabf680e0UL, 0x7bfc2baUL, 0xac042c82UL, 0xed2ac4efUL, 0xaa5d9c32UL, 0x70750337UL, 0x5e10a80dUL, 0xb8dd0629UL},
    {0xb7ae39dfUL, 0x856423e0UL, 0x2ae54000UL, 0xfe8c474eUL, 0x1004fbc6UL, 0x71d77577UL, 0x345ffff6UL, 0x7e390486UL, 0xed7f73ddUL, 0x1bd5e968UL, 0xe5975dfaUL, 0xea3c1c7cUL, 0xe72bd2bbUL, 0xa4a451d6UL, 0x169ed5ecUL, 0xb3fb6fc3UL, 0xcd7c1471UL, 0x74113e4cUL, 0xe6e65a39UL, 0x563adbc6UL, 0x3980a35eUL, 0x3116b66eUL, 0x68724ab5UL, 0x12253ed2UL, 0xa6d5ff50UL, 0xf422d857UL, 0x79d65b6fUL, 0x8b9035e9UL, 0xb3bfd68dUL, 0x50a487b4UL, 0x924db788UL, 0xcbbc2362UL, 0x686a0c4bUL, 0x70b7c99dUL, 0xf21376aeUL, 0x83075ed2UL, 0xd3f364UL, 0x9af713a5UL, 0x93203a20UL, 0x233f645bUL, 0x95769846UL, 0xdf670e37UL, 0x5aa3196cUL, 0xced57a6UL, 0x8e6cef42UL, 0xb0252467UL, 0x89d3db3cUL, 0x318ca5bUL},
};

static long f0(unsigned short a0, short a1, unsigned long a2);
static short f1(signed char a0, long a1, signed char a2);
static unsigned long f2(short a0, unsigned long a1, long a2);
static unsigned long f3(signed char a0, unsigned short a1, signed char a2);
static long f4(unsigned char a0, unsigned char a1, unsigned short a2);
static short f5(unsigned short a0, signed char a1, signed char a2);
static short f6(signed char a0, short a1, unsigned long a2);
static unsigned short f7(unsigned short a0, long a1, unsigned char a2);

static long f0(unsigned short a0, short a1, unsigned long a2)
{
    short v0 = (short)3;
    short v1 = (short)32767;
    short v2 = (short)7;
    unsigned char *q0 = m_u8[1];
    unsigned char i1, i2, i3, i4;
    g_s32[1] = (long)((unsigned long)g_s32[1] ^ (unsigned long)((!(unsigned long)((*p_u32)))));
    q0 = m_u8[2];
    for (i1 = 0; i1 < 1; i1++) {
        q0[(((unsigned short)(0x8000U) + (unsigned short)(q0[1]))) & 1] = (unsigned char)(((unsigned char)(((unsigned long)(((unsigned short)(a1) - (unsigned short)(5))) == (unsigned long)(t_u16[(((long)(2))) & 3]))) > (unsigned long)(((unsigned short)(q0[(q0[(((unsigned short)(256) % ((unsigned short)(255) | 1))) & 1]) & 1]) << ((0) & 15)))));
        if (a1) {
            q0[(((unsigned long)(0x7fffffffUL) - (unsigned long)((*p_u32)))) & 1] = (unsigned char)(g_s16[3]);
        } else {
            g_u16[1] = (unsigned short)(((signed char)((*p_u8)) != (unsigned short)(((unsigned char)(g_u16[0]) ^ (unsigned char)(q0[(q0[1]) & 1])))));
        }
        q0[1] = (unsigned char)(3);
        q0 += 1;
    }
    q0 = m_u8[0];
    if (((long)(((unsigned char)(q0[1]) & (unsigned char)(v2))))) {
        g_s32[2] = (long)(((unsigned short)(a0) - (unsigned short)((~(unsigned long)(((unsigned short)(256) & (unsigned short)(t_u32[(((a2) ? (t_u8[((*q0)) & 3]) : (v0))) & 3])))))));
        for (i2 = 0; i2 < 1; i2++) {
            v0 = (short)(((unsigned long)((~(unsigned long)(((unsigned char)(a0) + (unsigned char)((*q0)))))) & (unsigned long)(q0[((-(unsigned long)((*q0)))) & 1])));
        }
    } else {
        g_s32[3] = (long)(1);
        t_u16[((!(unsigned char)(v0))) & 3] = (unsigned short)(((signed char)(((unsigned short)(((unsigned char)(a0) * (unsigned char)(q0[1]))) % ((unsigned short)(q0[(((g_s8[1]) ? (t_u16[(((unsigned short)(t_s16[(((unsigned char)((*p_u8)) * (unsigned char)(q0[1]))) & 3]) >> ((t_u8[(v0) & 3]) & 15))) & 3]) : (t_u8[(((32767) || ((*p_u16)))) & 3]))) & 1]) | 1))) >> ((((unsigned char)((*p_u32)) + (unsigned char)(((unsigned short)(0xffffffffUL) & (unsigned short)(0xdeadbeefUL))))) & 7)));
    }
    return (long)(((unsigned char)(t_s8[(((unsigned char)(g_s16[1]) * (unsigned char)(q0[(((unsigned long)(a0) << (((*q0)) & 31))) & 1]))) & 3]) & (unsigned char)(((short)(0x8000U)))));
}

static short f1(signed char a0, long a1, signed char a2)
{
    long v0 = (long)4660;
    signed char v1 = (signed char)4660;
    unsigned long v2 = (unsigned long)0x8000U;
    long v3 = (long)0xffffU;
    unsigned char *q0 = m_u8[1];
    unsigned short *q1 = m_u16[2];
    S *r0 = s_t;
    unsigned char i1, i2, i3, i4;
    p_u8 = &t_u8[(0xdeadbeefUL) & 3];
    p_u8 = &t_u8[(f0(0x8000U, q0[(a2) & 1], v1)) & 3];
    t_s8[(g_u8[0]) & 3] = (signed char)(0xffffU);
    if (((unsigned char)(f0(0xdeadbeefUL, v2, a2)) + (unsigned char)(((unsigned short)(v2))))) {
        q1 = m_u16[0];
        for (i2 = 0; i2 < 1; i2++) {
            q1[(((unsigned long)((*p_u8)) | (unsigned long)(g_u32[2]))) & 1] = (unsigned short)(((long)(r0->c)));
            q1[1] = (unsigned short)(((long)(a0)));
            q1 += 1;
        }
        q1 = m_u16[0];
        if (((long)(q0[1]) >> ((t_u16[(((unsigned short)(a0) / ((unsigned short)(0xdeadbeefUL) | 1))) & 3]) & 31))) {
            a0 = (signed char)(v1);
            v0 = (long)((~(unsigned char)(((unsigned char)(((unsigned char)(q1[1]))) << ((((unsigned char)(q1[(((unsigned char)(v3))) & 1]) * (unsigned char)(a2))) & 7)))));
        } else {
            t_s16[(a0) & 3] = (short)(((signed char)(((unsigned char)(((long)(v2) >> ((q0[(((unsigned char)(a2) / ((unsigned char)(g_s16[1]) | 1))) & 1]) & 31))) / ((unsigned char)(((long)(a1) >> ((0xdeadbeefUL) & 31))) | 1)))));
        }
    } else {
        if (r0->e[((!(unsigned short)(a1))) & 1]) {
            (*q1) = (unsigned short)(2);
            g_s16[2] = (short)(r0->c);
            q0 = &m_u8[((-(unsigned long)((*q1)))) & 1][0];
        } else {
            (*p_u32) = (unsigned long)(((unsigned long)(g_s8[3]) << ((((unsigned short)(((signed char)(g_s32[3]))) < (unsigned char)(r0->e[(((unsigned long)(g_u16[1]) << ((v3) & 31))) & 1]))) & 31)));
            (*q1) = (unsigned short)(((unsigned long)(((unsigned short)(((unsigned char)(q0[(((unsigned short)(v1) * (unsigned short)(r0->a))) & 1]) - (unsigned char)(r0->d))) < (long)(((unsigned long)(q0[1]) <= (short)(t_u16[(((long)((*p_u16)) != (signed char)(q1[1]))) & 3]))))) << ((((unsigned long)(f0(t_u8[(q1[(q1[(((unsigned char)(g_s8[1]) - (unsigned char)(t_u32[(((unsigned char)(g_u16[1]) & (unsigned char)(t_s16[(((unsigned short)((*p_u32)) < (unsigned long)(0x10000UL))) & 3]))) & 3]))) & 1]) & 1]) & 3], g_s16[0], 0x8000U)) ^ (unsigned long)(((unsigned char)(q1[1]) + (unsigned char)(a0))))) & 31)));
        }
    }
    return (short)(((unsigned short)(q1[(((unsigned long)(127))) & 1]) | (unsigned short)(((unsigned long)((((*p_u8)) ? (v3) : ((*q0)))) - (unsigned long)(((short)(t_s16[(f0(t_s8[(((unsigned short)((*q1)) - (unsigned short)(0x7fffffffUL))) & 3], 0xffffU, (*q0))) & 3]) >> ((a0) & 15)))))));
}

static unsigned long f2(short a0, unsigned long a1, long a2)
{
    unsigned char v0 = (unsigned char)256;
    long v1 = (long)0x80000000UL;
    unsigned char *q0 = m_u8[1];
    unsigned long *q1 = m_u32[2];
    unsigned char i1, i2, i3, i4;
    if (v0) {
        v1 = (long)((unsigned long)v1 | (unsigned long)(((signed char)(((unsigned char)(0xffffffffUL) == (signed char)(a1))) != (signed char)(((unsigned short)(q1[(((unsigned char)(g_s8[2]) & (unsigned char)(1))) & 1]) + (unsigned short)(g_s16[3]))))));
        (*p_u32) = (unsigned long)(((unsigned long)((!(unsigned long)((*p_u16)))) ^ (unsigned long)(((long)(((unsigned short)(q0[(((v1) && (a0))) & 1]) << ((2) & 15))) >> ((((signed char)(a2) >> ((q1[(((unsigned long)(q1[(a2) & 1]) >= (long)(t_s16[(((signed char)(t_s8[(((unsigned short)(0xffffffffUL) >> ((t_u8[(((unsigned long)(0x8000U) + (unsigned long)(t_u16[(f1((*p_u32), 0xffffU, g_u32[2])) & 3]))) & 3]) & 15))) & 3]))) & 3]))) & 1]) & 7))) & 31)))));
    } else {
        q0[(((unsigned char)(t_u32[(t_u8[(((unsigned char)(q1[(q1[1]) & 1]) + (unsigned char)(t_s32[(((unsigned long)(a1))) & 3]))) & 3]) & 3]) | (unsigned char)((*p_u16)))) & 1] = (unsigned char)(((unsigned short)(((signed char)(((unsigned char)(q1[(((unsigned char)(t_s16[(((q1[1]) ? (q1[(((unsigned short)(q0[(f1(v1, 256, (*p_u32))) & 1]) < (short)(t_u16[((~(unsigned short)(v1))) & 3]))) & 1]) : (a2))) & 3]) / ((unsigned char)(q0[((-(unsigned char)((*p_u16)))) & 1]) | 1))) & 1]) << ((3) & 7))) >> ((((unsigned short)(t_u32[((~(unsigned long)(0x10000UL))) & 3]) - (unsigned short)(a2))) & 7))) % ((unsigned short)(((unsigned long)(((unsigned long)((*q0)) | (unsigned long)((*q1)))) << ((((unsigned short)((*q1)) > (signed char)(g_s32[2]))) & 31))) | 1)));
        g_s16[3] = (short)(((unsigned char)(((unsigned short)(((unsigned char)(128) * (unsigned char)(t_s8[(((unsigned short)(0xffffffffUL) - (unsigned short)(q1[(0x12345UL) & 1]))) & 3]))) >= (unsigned short)(((unsigned char)(q0[1]) >> ((a2) & 7))))) / ((unsigned char)(((((unsigned long)(q0[1]) >> (((*q0)) & 31))) ? (((short)(v1))) : (((unsigned short)(g_u16[3]) >> ((v0) & 15))))) | 1)));
    }
    q0 = (((unsigned short)(0xdeadbeefUL) & (unsigned short)((*q0)))) ? m_u8[(t_s32[(((unsigned long)(g_u8[0]))) & 3]) & 1] : m_u8[2];
    return (unsigned long)(t_u32[(g_u8[1]) & 3]);
}

static unsigned long f3(signed char a0, unsigned short a1, signed char a2)
{
    unsigned short v0 = (unsigned short)0xffffffffUL;
    unsigned long v1 = (unsigned long)0xffffU;
    signed char v2 = (signed char)0;
    unsigned long *q0 = m_u32[1];
    unsigned long *q1 = m_u32[2];
    S *r0 = s_t;
    unsigned char i1, i2, i3, i4;
    r0 = s_t;
    (*q1) = (unsigned long)(((unsigned short)(128) > (unsigned long)(g_s8[1])));
    r0 = &s_t[(((long)(r0->b))) & 1];
    for (i1 = 0; i1 < 2; i1++) {
        (*p_u16) = (unsigned short)(((signed char)(((unsigned short)(((t_s32[(((short)(32767) >> ((g_u32[0]) & 15))) & 3]) ? (1) : (q1[(((unsigned short)(g_u16[1]) + (unsigned short)(q0[1]))) & 1]))) >= (short)(((a2) && (t_s8[(((unsigned short)(v1) >> ((4660) & 15))) & 3]))))) >> ((f0(((unsigned short)(r0->c) + (unsigned short)((*p_u8))), ((unsigned long)(g_s16[0]) >> ((v0) & 31)), (*q1))) & 7)));
        r0->d = (long)(f1(((short)((*p_u32))), ((unsigned char)(t_u8[((((*p_u16)) ? (r0->c) : (a2))) & 3])), ((signed char)(256) > (short)(g_u32[0]))));
        r0++;
    }
    r0 = s_t;
    r0->c = (signed char)(g_u16[2]);
    v2 = (signed char)(((unsigned long)(0x12345UL) | (unsigned long)(f0(((unsigned long)(t_s32[(((unsigned long)(g_u16[1]) + (unsigned long)((*p_u8)))) & 3]) < (signed char)(a0)), ((0x10000UL) && (r0->f)), ((unsigned short)(q1[((-(unsigned char)(2))) & 1]) * (unsigned short)(r0->f))))));
    return (unsigned long)(((long)(1)));
}

static long f4(unsigned char a0, unsigned char a1, unsigned short a2)
{
    short v0 = (short)4660;
    signed char v1 = (signed char)0xffffU;
    short v2 = (short)127;
    signed char v3 = (signed char)0x8000U;
    unsigned long *q0 = m_u32[1];
    S *r0 = s_t;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
        for (i2 = 0; i2 < 2; i2++) {
            (*q0) = (unsigned long)(((((unsigned short)(((unsigned short)(q0[(g_s16[3]) & 1]) != (long)(0x7fffffffUL))) * (unsigned short)((*q0)))) ? (((unsigned char)(((unsigned char)((*p_u8)) / ((unsigned char)(7) | 1))) - (unsigned char)(((unsigned short)(q0[(((unsigned char)((*p_u16)) % ((unsigned char)(a1) | 1))) & 1]) - (unsigned short)(g_u32[1]))))) : (((unsigned long)(f1(t_s8[(3) & 3], t_s8[(((unsigned short)(t_u8[(q0[1]) & 3]) << ((v0) & 15))) & 3], t_u32[(((unsigned short)(r0->e[(0x8000U) & 1]) - (unsigned short)(t_s8[(((unsigned short)(q0[(q0[(((unsigned char)((*q0)) / ((unsigned char)(255) | 1))) & 1]) & 1]) * (unsigned short)(0x7fffffffUL))) & 3]))) & 3])) == (unsigned short)(g_s16[0])))));
            t_u8[((((*p_u16)) ? ((*q0)) : (a2))) & 3] = (unsigned char)(((f1(((short)((*p_u32))), g_s32[2], ((short)(a0)))) || (((unsigned short)(t_s16[(127) & 3]) << ((((unsigned short)(a1) - (unsigned short)(v0))) & 15)))));
        }
    }
    r0 = &s_t[(((unsigned short)(r0->d))) & 1];
    for (i1 = 0; i1 < 2; i1++) {
        p_u32 = &t_u32[(((unsigned short)(g_u8[1]) >> ((t_u32[(0x12345UL) & 3]) & 15))) & 3];
        r0->e[(((unsigned long)(r0->b))) & 1] = (unsigned char)(((short)(f2(((unsigned long)(t_s32[(((unsigned short)(r0->c) ^ (unsigned short)(t_u8[(a1) & 3]))) & 3]) | (unsigned long)(7)), ((signed char)(a1)), ((unsigned char)(t_s32[(((unsigned long)(r0->e[(0xffffU) & 1]) >> (((*q0)) & 31))) & 3]) | (unsigned char)(127)))) > (signed char)(q0[1])));
        r0->f = (short)(((long)(((unsigned short)(q0[(((unsigned char)(v3) != (long)(q0[(((unsigned char)(2) ^ (unsigned char)(0x12345UL))) & 1]))) & 1]) >> ((r0->e[(((unsigned char)(7) & (unsigned char)(g_u32[1]))) & 1]) & 15))) != (short)(g_u16[3])));
        r0++;
    }
    r0 = s_t;
    a0 = (unsigned char)(0xffffU);
    q0[1] += (unsigned long)(((unsigned short)(((unsigned short)(g_u8[0]) * (unsigned short)((*p_u16)))) / ((unsigned short)(((unsigned long)(0x12345UL))) | 1)));
    r0 = &s_t[(((unsigned char)(t_s32[(g_u32[0]) & 3]) ^ (unsigned char)(q0[(((signed char)(q0[(f0(t_u8[(((unsigned short)(a1) ^ (unsigned short)(r0->a))) & 3], g_u32[3], g_s32[1])) & 1]) >> ((t_u8[(((unsigned char)(32767))) & 3]) & 7))) & 1]))) & 1];
    q0 = ((((*q0)) ? (32767) : (a0))) ? m_u32[(((g_u16[3]) ? (r0->f) : (a2))) & 1] : m_u32[2];
    for (i1 = 0; i1 < 2; i1++) {
        (*p_u32) += (unsigned long)(((f1((*p_u8), v3, 1)) || (((signed char)(t_u32[((!(unsigned long)((*q0)))) & 3]) == (short)(r0->e[(g_u16[1]) & 1])))));
        if (((unsigned char)(v1) >> ((((long)(g_s16[0]) <= (long)(q0[(((unsigned short)(t_u32[(((unsigned short)(0xdeadbeefUL) + (unsigned short)(128))) & 3]) < (unsigned char)(a1))) & 1]))) & 7))) {
            r0 = &s_t[1];
            t_u32[(v0) & 3] = (unsigned long)(((unsigned long)(((unsigned char)(((unsigned short)(a1) << ((0x8000U) & 15))) & (unsigned char)(((long)(r0->a) >> (((*p_u32)) & 31))))) | (unsigned long)(((signed char)(((unsigned short)(t_u8[(((unsigned long)(a1) & (unsigned long)(0x80000000UL))) & 3]) % ((unsigned short)((*p_u8)) | 1))) < (unsigned char)(((unsigned short)(q0[1]) % ((unsigned short)(g_s16[2]) | 1)))))));
            g_s16[0] = (short)(((unsigned short)(r0->f) % ((unsigned short)(((signed char)(((v3) ? ((*p_u32)) : (v1))) != (unsigned short)(0xffffffffUL))) | 1)));
        } else {
            r0->c = (signed char)(((unsigned long)(((unsigned long)(((g_u32[1]) && (r0->b))) << ((a1) & 31))) << ((((unsigned char)(((unsigned short)(r0->a) * (unsigned short)(t_s8[(((unsigned short)(r0->a) * (unsigned short)(r0->e[(((signed char)((*p_u32)))) & 1]))) & 3]))) + (unsigned char)(((unsigned short)(t_u8[(((unsigned char)(g_u8[1]))) & 3]) >> ((v3) & 15))))) & 31)));
            (*p_u8) = (unsigned char)(((signed char)(((short)(((short)(r0->d) >> ((r0->b) & 15))) >= (short)(((long)(0x7fffffffUL))))) >> (((((-(unsigned long)(r0->d))) ? (((unsigned long)(0x12345UL) | (unsigned long)(g_u32[3]))) : (((unsigned short)(r0->c) & (unsigned short)((*p_u32)))))) & 7)));
        }
        *q0++ = (unsigned long)(((signed char)((!(unsigned short)(a0)))));
    }
    q0 = m_u32[0];
    return (long)(((unsigned long)(((unsigned short)(((unsigned long)(255) << ((q0[1]) & 31))) < (unsigned short)(a1)))));
}

static short f5(unsigned short a0, signed char a1, signed char a2)
{
    unsigned long v0 = (unsigned long)128;
    unsigned char v1 = (unsigned char)4660;
    signed char v2 = (signed char)0x80000000UL;
    unsigned short *q0 = m_u16[1];
    unsigned char i1, i2, i3, i4;
    p_u16 = &t_u16[(((unsigned char)((*p_u32)) * (unsigned char)(t_s8[(((unsigned char)((*q0)) < (unsigned long)(q0[1]))) & 3]))) & 3];
    q0 = (q0[(v1) & 1]) ? m_u16[1] : &m_u16[2][0];
    for (i1 = 0; i1 < 2; i1++) {
        p_u8 = &t_u8[(0x80000000UL) & 3];
        (*p_u32) = (unsigned long)(((long)(((unsigned short)(((unsigned char)((*p_u16)) / ((unsigned char)(g_u8[3]) | 1))) * (unsigned short)(((q0[(((unsigned long)(4660) & (unsigned long)((*q0)))) & 1]) && (g_s16[0]))))) >> ((4660) & 31)));
        q0[1] = (unsigned short)(((((long)(a2) >> ((t_u16[(((unsigned long)(q0[(((unsigned long)(128) | (unsigned long)(t_u16[(((unsigned long)(g_s32[3]) << ((q0[1]) & 31))) & 3]))) & 1]) | (unsigned long)((*q0)))) & 3]) & 31))) && (((unsigned short)(q0[1]) * (unsigned short)(q0[1])))));
        q0 += 1;
    }
    q0 = m_u16[0];
    v1 = (unsigned char)(((unsigned char)(((unsigned long)(q0[1]) << (((*p_u8)) & 31))) + (unsigned char)(((long)(((unsigned long)(g_u8[3]) <= (long)(0))) != (unsigned short)(((unsigned char)(q0[(g_u32[0]) & 1]) / ((unsigned char)(128) | 1)))))));
    v0 = (unsigned long)(((long)(((long)((*q0)) >> ((((short)((*p_u16)) >= (long)(0x8000U))) & 31))) >> ((((signed char)(((short)(q0[(((unsigned char)((*p_u16)) * (unsigned char)(q0[(f2(255, g_u32[1], v0)) & 1]))) & 1]))))) & 31)));
    for (i1 = 0; i1 < 3; i1++) {
        if (((unsigned char)(((unsigned long)(256) + (unsigned long)(0xffffU))) % ((unsigned char)(((unsigned long)(q0[(((long)(v1) <= (unsigned long)(5))) & 1]) < (unsigned short)(t_s32[(((unsigned long)(t_s32[(f0((*q0), (*q0), t_u16[(((q0[(((short)(a1))) & 1]) && ((*p_u16)))) & 3])) & 3]) | (unsigned long)((*q0)))) & 3]))) | 1))) {
            q0[(((signed char)((*q0)) < (signed char)(7))) & 1] = (unsigned short)(((unsigned short)(((unsigned short)(((unsigned short)(t_u8[(((v0) || (v0))) & 3]) * (unsigned short)(g_s16[3]))) ^ (unsigned short)(((unsigned long)(a1) + (unsigned long)(a1))))) * (unsigned short)(((unsigned short)(((short)(q0[1]) == (unsigned long)((*p_u32))))))));
        } else {
            (*q0) = (unsigned short)(f1(q0[1], ((short)(((127) ? ((*p_u8)) : (t_u8[(((unsigned long)(0) + (unsigned long)(v2))) & 3])))), (*p_u16)));
        }
        p_u16 = &t_u16[(((unsigned short)(0x10000UL) % ((unsigned short)(g_s8[0]) | 1))) & 3];
    }
    a0 -= (unsigned short)(((unsigned char)(t_u32[(a1) & 3]) >> ((t_s8[(((unsigned long)(t_u8[((*q0)) & 3]))) & 3]) & 7)));
    return (short)((!(unsigned char)(((unsigned short)(f3(v2, g_s8[1], (*q0))) & (unsigned short)(((unsigned char)(g_u8[2]) & (unsigned char)(32767)))))));
}

static short f6(signed char a0, short a1, unsigned long a2)
{
    signed char v0 = (signed char)0x7fffffffUL;
    unsigned short v1 = (unsigned short)127;
    short v2 = (short)0x12345UL;
    unsigned short *q0 = m_u16[1];
    unsigned char i1, i2, i3, i4;
    if (((signed char)(((unsigned short)((*p_u8)) ^ (unsigned short)(q0[((!(unsigned short)(0x8000U))) & 1]))) >> ((((unsigned short)(g_u8[3]) & (unsigned short)(t_s8[(3) & 3]))) & 7))) {
        if (2) {
            t_s16[(((unsigned short)((*p_u32)))) & 3] = (short)(((signed char)(0xffffffffUL) <= (unsigned long)(((((v2) ? ((*q0)) : (a2))) && (((unsigned char)(a1) >> ((g_u16[2]) & 7)))))));
            g_s32[1] = (long)(((long)(((unsigned char)(t_u16[(((unsigned short)(t_s32[(f3(v1, (*p_u8), g_u8[3])) & 3]) & (unsigned short)(t_u32[(t_u8[(((unsigned short)(v0) >> ((v2) & 15))) & 3]) & 3]))) & 3]) / ((unsigned char)((~(unsigned char)(q0[1]))) | 1)))));
            q0[(((unsigned short)((*q0)))) & 1] = (unsigned short)(((((unsigned short)(((unsigned short)(0xffffffffUL) & (unsigned short)(5))))) ? (((((unsigned char)(v0) < (unsigned short)(q0[(f2(a2, a0, t_s32[(((unsigned char)(g_s32[2]) << ((q0[(v1) & 1]) & 7))) & 3])) & 1]))) && (((unsigned char)(q0[1]) * (unsigned char)(v2))))) : (((unsigned short)(v2) % ((unsigned short)(((short)(q0[(((unsigned char)((*p_u32)) << ((g_u16[2]) & 7))) & 1]) >> ((256) & 15))) | 1)))));
        } else {
            q0 = &m_u16[1][0];
        }
    } else {
        q0 = &m_u16[(((unsigned char)(q0[1]) << ((q0[1]) & 7))) & 1][(((short)(a0) >= (long)(q0[1]))) & 1];
    }
    return (short)(((signed char)(g_s32[1]) >> (((*p_u8)) & 7)));
}

static unsigned short f7(unsigned short a0, long a1, unsigned char a2)
{
    short v0 = (short)127;
    short v1 = (short)0x8000U;
    unsigned char *q0 = m_u8[1];
    unsigned long *q1 = m_u32[2];
    S *r0 = s_t;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[(t_s8[(((unsigned short)(g_u32[2]) > (long)(q0[1]))) & 3]) & 3];
    q0[1] = (unsigned char)(r0->a);
    r0->d = (long)(f1(((short)(((unsigned char)((*p_u8)) * (unsigned char)((*p_u16)))) >= (unsigned long)(((unsigned short)((*q1)) << ((v1) & 15)))), ((short)(32767) == (short)(((unsigned long)(t_u8[(((long)((*p_u16)))) & 3]) - (unsigned long)((*p_u8))))), (-(unsigned short)(((unsigned long)(t_u32[(0xffffU) & 3]) | (unsigned long)(t_s8[((*p_u8)) & 3]))))));
    q1 = &m_u32[1][1];
    t_u32[(((unsigned char)((*p_u16)) >= (unsigned short)((*q0)))) & 3] = (unsigned long)(((unsigned short)(a0) / ((unsigned short)(((unsigned long)(((unsigned long)((*q1)) << ((t_s32[(((unsigned long)(1) & (unsigned long)(g_s16[3]))) & 3]) & 31))) & (unsigned long)(7))) | 1)));
    return (unsigned short)(t_u16[(((signed char)(r0->a))) & 3]);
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
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[0][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[0][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[0][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[0][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[1][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[1][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[1][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[1][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[2][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[2][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[2][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[2][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[0][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[0][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[0][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[0][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[1][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[1][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[1][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[1][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[2][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[2][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[2][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[2][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[0][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[0][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[0][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[0][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[1][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[1][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[1][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[1][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[2][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[2][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[2][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[2][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].a;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].b;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].c;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].d;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].e[0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].e[1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].f;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].a;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].b;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].c;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].d;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].e[0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].e[1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].f;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].a;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].b;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].c;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].d;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].e[0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].e[1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].f;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].a;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].b;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].c;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].d;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].e[0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].e[1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].f;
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
        m_u8[0][0] = (unsigned char)(fz_gl[j][0] ^ 0);
        m_u8[0][1] = (unsigned char)(fz_gl[j][1] ^ 37);
        m_u8[0][2] = (unsigned char)(fz_gl[j][2] ^ 74);
        m_u8[0][3] = (unsigned char)(fz_gl[j][3] ^ 111);
        m_u8[1][0] = (unsigned char)(fz_gl[j][4] ^ 148);
        m_u8[1][1] = (unsigned char)(fz_gl[j][5] ^ 185);
        m_u8[1][2] = (unsigned char)(fz_gl[j][6] ^ 222);
        m_u8[1][3] = (unsigned char)(fz_gl[j][7] ^ 8);
        m_u8[2][0] = (unsigned char)(fz_gl[j][8] ^ 45);
        m_u8[2][1] = (unsigned char)(fz_gl[j][9] ^ 82);
        m_u8[2][2] = (unsigned char)(fz_gl[j][10] ^ 119);
        m_u8[2][3] = (unsigned char)(fz_gl[j][11] ^ 156);
        m_u16[0][0] = (unsigned short)(fz_gl[j][12] ^ 193);
        m_u16[0][1] = (unsigned short)(fz_gl[j][13] ^ 230);
        m_u16[0][2] = (unsigned short)(fz_gl[j][14] ^ 16);
        m_u16[0][3] = (unsigned short)(fz_gl[j][15] ^ 53);
        m_u16[1][0] = (unsigned short)(fz_gl[j][16] ^ 90);
        m_u16[1][1] = (unsigned short)(fz_gl[j][17] ^ 127);
        m_u16[1][2] = (unsigned short)(fz_gl[j][18] ^ 164);
        m_u16[1][3] = (unsigned short)(fz_gl[j][19] ^ 201);
        m_u16[2][0] = (unsigned short)(fz_gl[j][20] ^ 238);
        m_u16[2][1] = (unsigned short)(fz_gl[j][21] ^ 24);
        m_u16[2][2] = (unsigned short)(fz_gl[j][22] ^ 61);
        m_u16[2][3] = (unsigned short)(fz_gl[j][23] ^ 98);
        m_u32[0][0] = (unsigned long)(fz_gl[j][24] ^ 135);
        m_u32[0][1] = (unsigned long)(fz_gl[j][25] ^ 172);
        m_u32[0][2] = (unsigned long)(fz_gl[j][26] ^ 209);
        m_u32[0][3] = (unsigned long)(fz_gl[j][27] ^ 246);
        m_u32[1][0] = (unsigned long)(fz_gl[j][28] ^ 32);
        m_u32[1][1] = (unsigned long)(fz_gl[j][29] ^ 69);
        m_u32[1][2] = (unsigned long)(fz_gl[j][30] ^ 106);
        m_u32[1][3] = (unsigned long)(fz_gl[j][31] ^ 143);
        m_u32[2][0] = (unsigned long)(fz_gl[j][32] ^ 180);
        m_u32[2][1] = (unsigned long)(fz_gl[j][33] ^ 217);
        m_u32[2][2] = (unsigned long)(fz_gl[j][34] ^ 3);
        m_u32[2][3] = (unsigned long)(fz_gl[j][35] ^ 40);
        s_t[0].a = (unsigned char)(fz_gl[j][36] ^ 77);
        s_t[0].b = (unsigned short)(fz_gl[j][37] ^ 114);
        s_t[0].c = (signed char)(fz_gl[j][38] ^ 151);
        s_t[0].d = (long)(fz_gl[j][39] ^ 188);
        s_t[0].e[0] = (unsigned char)(fz_gl[j][40] ^ 225);
        s_t[0].e[1] = (unsigned char)(fz_gl[j][41] ^ 11);
        s_t[0].f = (short)(fz_gl[j][42] ^ 48);
        s_t[1].a = (unsigned char)(fz_gl[j][43] ^ 85);
        s_t[1].b = (unsigned short)(fz_gl[j][44] ^ 122);
        s_t[1].c = (signed char)(fz_gl[j][45] ^ 159);
        s_t[1].d = (long)(fz_gl[j][46] ^ 196);
        s_t[1].e[0] = (unsigned char)(fz_gl[j][47] ^ 233);
        s_t[1].e[1] = (unsigned char)(fz_gl[j][0] ^ 19);
        s_t[1].f = (short)(fz_gl[j][1] ^ 56);
        s_t[2].a = (unsigned char)(fz_gl[j][2] ^ 93);
        s_t[2].b = (unsigned short)(fz_gl[j][3] ^ 130);
        s_t[2].c = (signed char)(fz_gl[j][4] ^ 167);
        s_t[2].d = (long)(fz_gl[j][5] ^ 204);
        s_t[2].e[0] = (unsigned char)(fz_gl[j][6] ^ 241);
        s_t[2].e[1] = (unsigned char)(fz_gl[j][7] ^ 27);
        s_t[2].f = (short)(fz_gl[j][8] ^ 64);
        s_t[3].a = (unsigned char)(fz_gl[j][9] ^ 101);
        s_t[3].b = (unsigned short)(fz_gl[j][10] ^ 138);
        s_t[3].c = (signed char)(fz_gl[j][11] ^ 175);
        s_t[3].d = (long)(fz_gl[j][12] ^ 212);
        s_t[3].e[0] = (unsigned char)(fz_gl[j][13] ^ 249);
        s_t[3].e[1] = (unsigned char)(fz_gl[j][14] ^ 35);
        s_t[3].f = (short)(fz_gl[j][15] ^ 72);
        p_u8 = t_u8; p_u16 = t_u16; p_u32 = t_u32;
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (short)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (long)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((short)fz_in[j][6], (unsigned long)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned short)fz_in[j][10], (signed char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (unsigned char)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned short)fz_in[j][15], (signed char)fz_in[j][16], (signed char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (short)fz_in[j][19], (unsigned long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned short)fz_in[j][21], (long)fz_in[j][22], (unsigned char)fz_in[j][23]);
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
