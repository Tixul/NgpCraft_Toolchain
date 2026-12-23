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
    {0xd6c5UL, 0xb094UL, 0x9c24UL, 0x3bc0UL, 0x28d5UL, 0xae55UL, 0xffff9901UL, 0x80005de9UL, 0xce1cUL, 0x92fdUL, 0x7fff0b4aUL, 0xdead70eaUL, 0xffff9aa5UL, 0xf366UL, 0xfffff0daUL, 0xffffb429UL, 0xb079UL, 0x7b3aUL, 0xba6cUL, 0x13631UL, 0xafbeUL, 0x942UL, 0xdead67b7UL, 0x7664UL},
    {0xbd6dUL, 0xc1cbUL, 0x651aUL, 0x73cdUL, 0x1a7cbUL, 0x8284UL, 0xe29aUL, 0xf5feUL, 0xe7UL, 0xdead3387UL, 0x5905UL, 0xcf79UL, 0xffff6b78UL, 0x1de5cUL, 0x3c5aUL, 0x8b69UL, 0x721eUL, 0x8000eb2fUL, 0x94a8UL, 0xdead0592UL, 0xe2bcUL, 0xb1bUL, 0x7fffc504UL, 0x1d659UL},
    {0xdc0UL, 0x8000af3bUL, 0x68c3UL, 0xdead6cb2UL, 0x9632UL, 0x9ea2UL, 0xc5e4UL, 0x842eUL, 0xffff89cbUL, 0x28dUL, 0x11f94UL, 0x17f2UL, 0x1f8b7UL, 0x690fUL, 0xace6UL, 0x438aUL, 0xbc8cUL, 0x2e0bUL, 0xba93UL, 0x3041UL, 0xea67UL, 0x4e4dUL, 0x4383UL, 0x80UL},
    {0x2c4fUL, 0xc4beUL, 0x1ab97UL, 0x95aUL, 0x1561UL, 0x1b964UL, 0xae09UL, 0x4c4fUL, 0x966bUL, 0xc9beUL, 0x81d3UL, 0xfe11UL, 0x159daUL, 0xbdf7UL, 0xffffe64fUL, 0xfffffc5dUL, 0x9115UL, 0xa8d4UL, 0xcb2bUL, 0x1099dUL, 0xa83aUL, 0x7957UL, 0x12324UL, 0xf1f9UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x10ad8953UL, 0xc007426fUL, 0x8b9fd014UL, 0x5772926cUL, 0x6948bf79UL, 0xc63c587bUL, 0x4ad6e055UL, 0x8efcbcaaUL, 0xa8a0a92UL, 0x7b53fe20UL, 0xb14d75efUL, 0xc62973baUL, 0x5ebba03fUL, 0xb64b7192UL, 0x11ac4576UL, 0x32e2af89UL, 0x57c79dcaUL, 0x98cbbb2aUL, 0x53ed2cc8UL, 0x442f2e98UL, 0x4fddc5ebUL, 0xf616a31fUL, 0x9ad87e57UL, 0xf8d2c1f8UL, 0xa9384682UL, 0x954f9389UL, 0xe82bc681UL, 0xfccd9f82UL, 0x862e34a8UL, 0x948e73baUL, 0xa67c0202UL, 0x5a367794UL, 0x55503303UL, 0xdf6eae85UL, 0x78533852UL, 0xa6c3ae8aUL, 0xd0e04536UL, 0xf35fde24UL, 0x92409b32UL, 0x512dc21cUL, 0xd96062ceUL, 0x74610c66UL, 0x303f693bUL, 0x1524e259UL, 0x8bccf9c8UL, 0x3d7288e5UL, 0x15bbe569UL, 0x3d67125eUL},
    {0xd60e5e19UL, 0xaaf78ae5UL, 0x24324f75UL, 0x7ad6499bUL, 0x611f2477UL, 0xde4bbc9eUL, 0x7f7e4762UL, 0x28b914d3UL, 0x74188e7dUL, 0xfd667b5UL, 0x3fc7df12UL, 0x8f4f4269UL, 0xcb5bc079UL, 0x5720eb3aUL, 0xce9d2694UL, 0x689fd7b2UL, 0x9063f133UL, 0x2c92de69UL, 0xd6a71034UL, 0x9bd5c2b4UL, 0xe51b3dbdUL, 0xcc04dfeUL, 0x8db42c1dUL, 0x404b53feUL, 0xbc948498UL, 0x2802c557UL, 0x497c2badUL, 0xc7d03f22UL, 0x2e1dab51UL, 0xd6b43dfeUL, 0xe6fd3ad9UL, 0x1c1907eUL, 0xc2c57dfcUL, 0xcea84015UL, 0x7eaacf9cUL, 0xd5821ce6UL, 0xbeb93b75UL, 0xae3153b3UL, 0xf40e8aebUL, 0x50472d39UL, 0x5515d546UL, 0xd201ac16UL, 0xfce70a41UL, 0x3680158UL, 0xd98ddf36UL, 0xc3f0ec7fUL, 0x18da1e24UL, 0xac5eb600UL},
    {0x6b995e77UL, 0x24178320UL, 0x6f750cabUL, 0x5ea89f1eUL, 0xfdfb1dadUL, 0x44991a82UL, 0xae1ad080UL, 0xc90ca144UL, 0xfaa36b5eUL, 0xecf6bb5bUL, 0xae3b6b26UL, 0xc0437858UL, 0x78988375UL, 0x2e048663UL, 0xd7428a6aUL, 0xe7b6056aUL, 0xed0fadd7UL, 0x4ed79aa5UL, 0x872fbe30UL, 0x3d70d76fUL, 0x8b7bb261UL, 0xb9e66928UL, 0xc97ee373UL, 0x9cac3a1bUL, 0x6fe9da66UL, 0x27371ccfUL, 0x9ddc2402UL, 0x38479607UL, 0x60b5deb2UL, 0xa9adb49eUL, 0x39693ba7UL, 0xf2df6a09UL, 0x9e9fef36UL, 0x2380d461UL, 0xed0adba3UL, 0xb4210c97UL, 0x967b9805UL, 0x29990bb9UL, 0x760880e7UL, 0x8ddd2b38UL, 0x38d9e559UL, 0x66d3c408UL, 0xebb88c2dUL, 0x6c090f43UL, 0xa7f243cdUL, 0xa2cb99b7UL, 0x7b4535a5UL, 0x7422b6f1UL},
    {0x1ade0b6aUL, 0x964776d9UL, 0xc0b778e6UL, 0x93945b42UL, 0x29dd462cUL, 0x5e0cc92bUL, 0xbe4f77f1UL, 0x86d3d54dUL, 0xcbacc6d2UL, 0x1f8bfc51UL, 0x77988f1UL, 0x2b5ca03cUL, 0x5855279bUL, 0x25fbee32UL, 0x8790f10eUL, 0xbae19be0UL, 0x97b91456UL, 0x7c5c1b81UL, 0x55d61fa8UL, 0xe2a3decbUL, 0x64f8e282UL, 0x87f0aa6fUL, 0x7e28005dUL, 0x3fad30aeUL, 0x92d76525UL, 0x1f25adc9UL, 0xb404c558UL, 0x94e111c7UL, 0x3ef25434UL, 0xcc67f054UL, 0x7dbafc8eUL, 0xe7bd110fUL, 0x722dcf63UL, 0x4f8a1688UL, 0xb6092d61UL, 0x3cd43f9dUL, 0xcf6865bbUL, 0xd1a9e52dUL, 0xf9a159a7UL, 0xdd2345feUL, 0xfb44d6aaUL, 0x27faa8eUL, 0xa2786bf3UL, 0xf3612dd0UL, 0xed8b469cUL, 0xadb9acf4UL, 0x7124d47cUL, 0xb894fd82UL},
};

static unsigned long f0(short a0, long a1, unsigned short a2);
static signed char f1(signed char a0, signed char a1, long a2);
static unsigned long f2(signed char a0, short a1, short a2);
static long f3(unsigned char a0, long a1, unsigned long a2);
static unsigned short f4(signed char a0, long a1, unsigned short a2);
static unsigned short f5(short a0, unsigned char a1, unsigned short a2);
static short f6(unsigned short a0, unsigned long a1, long a2);
static unsigned char f7(short a0, long a1, short a2);

static unsigned long f0(short a0, long a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)0x10000UL;
    short v1 = (short)7;
    signed char v2 = (signed char)0;
    unsigned char *q0 = m_u8[1];
    unsigned char i1, i2, i3, i4;
    q0 = (((long)(q0[(((unsigned short)(q0[(((a0) ? (v2) : (a1))) & 1]) * (unsigned short)(7))) & 1]) >> (((*q0)) & 31))) ? m_u8[1] : m_u8[1];
    for (i1 = 0; i1 < 1; i1++) {
        if (((unsigned char)(((unsigned short)(t_u16[(((unsigned short)((*q0)) ^ (unsigned short)(0))) & 3]))) / ((unsigned char)(((unsigned char)(t_s16[(((signed char)(v0) > (unsigned long)(q0[1]))) & 3]))) | 1))) {
            g_u16[0] = (unsigned short)(((unsigned char)(((short)(((short)(q0[1]) >> ((q0[(a0) & 1]) & 15))) >= (long)(a0))) > (signed char)(((unsigned char)(q0[((((*q0)) ? (t_u8[(((short)(q0[(((long)(5))) & 1]) >> (((*p_u8)) & 15))) & 3]) : (t_u8[(((unsigned char)((*p_u8)) / ((unsigned char)((*p_u8)) | 1))) & 3]))) & 1]) + (unsigned char)(t_s32[(((unsigned short)(7) ^ (unsigned short)((*p_u16)))) & 3])))));
        } else {
            (*p_u8) = (unsigned char)(t_s32[(((unsigned short)(t_u8[(((unsigned char)(a2) >> ((g_s16[3]) & 7))) & 3]) * (unsigned short)(t_s16[(128) & 3]))) & 3]);
        }
        q0[0] = (unsigned char)(q0[(((unsigned short)((*p_u16)) ^ (unsigned short)(t_s32[(((v0) ? (t_s32[(((short)(q0[1]) >> ((g_s8[1]) & 15))) & 3]) : (q0[(((unsigned char)(t_u8[(2) & 3]) - (unsigned char)(q0[(((v0) ? (t_u16[(q0[1]) & 3]) : (t_s16[(t_s32[(((unsigned char)((*q0)))) & 3]) & 3]))) & 1]))) & 1]))) & 3]))) & 1]);
        q0++;
    }
    q0 = m_u8[0];
    (*q0) = (unsigned char)((*p_u32));
    q0 = (((q0[(((unsigned long)(q0[(((unsigned char)((*q0)) & (unsigned char)(q0[(((unsigned char)(7) * (unsigned char)(0))) & 1]))) & 1]) >= (long)(0x7fffffffUL))) & 1]) ? ((*q0)) : (q0[(((unsigned char)((*q0)) / ((unsigned char)(7) | 1))) & 1]))) ? m_u8[1] : m_u8[(((unsigned char)(g_u16[1]))) & 1];
    if (v1) {
        if (((unsigned short)(((unsigned short)(127) | (unsigned short)(t_s8[((((*q0)) ? (t_u8[(((unsigned char)(v2) - (unsigned char)(q0[(3) & 1]))) & 3]) : (127))) & 3]))) << (((*q0)) & 15))) {
            q0 = &m_u8[2][(((unsigned char)(t_s8[(((unsigned char)(q0[(g_s32[2]) & 1]) >> ((q0[(((unsigned char)(g_u16[2]) * (unsigned char)(a1))) & 1]) & 7))) & 3]))) & 1];
            g_u8[0] = (unsigned char)(((((long)((!(unsigned char)(7))) > (short)(((unsigned long)(t_u8[(((unsigned short)(5) % ((unsigned short)(t_u32[(q0[(((q0[1]) ? (a1) : (g_s32[0]))) & 1]) & 3]) | 1))) & 3]) == (unsigned long)(t_s16[((*p_u16)) & 3]))))) ? (((unsigned long)(a1) + (unsigned long)(q0[(((unsigned long)(q0[1]) >> ((g_u16[0]) & 31))) & 1]))) : (((unsigned char)(((0x8000U) || (0))) ^ (unsigned char)(q0[(((unsigned long)((*q0)) ^ (unsigned long)(v0))) & 1])))));
        } else {
            g_u16[0] = (unsigned short)(q0[1]);
        }
        for (i2 = 0; i2 < 3; i2++) {
            a2 = (unsigned short)((*q0));
            q0[((!(unsigned char)(q0[(((unsigned long)(t_u16[(((unsigned long)(g_s8[2]) << ((g_s32[0]) & 31))) & 3]) ^ (unsigned long)(v0))) & 1]))) & 1] = (unsigned char)((*p_u32));
            (*p_u16) = (unsigned short)(((unsigned char)(((unsigned short)(((unsigned short)(127) - (unsigned short)((*p_u16)))) >> ((t_u32[((-(unsigned short)(v0))) & 3]) & 15))) & (unsigned char)(q0[(((unsigned long)(q0[1]))) & 1])));
        }
    } else {
        g_u16[3] |= (unsigned short)(((unsigned long)(((unsigned long)(q0[(((255) && (a2))) & 1]) >> (((*p_u32)) & 31))) == (short)(((unsigned long)(g_s8[3]) << ((t_u8[(((unsigned long)(v1))) & 3]) & 31)))));
        t_u32[(((unsigned short)(5) + (unsigned short)((*q0)))) & 3] = (unsigned long)((*p_u32));
    }
    t_s16[(((signed char)(t_u16[(q0[(((short)(t_s8[(((unsigned short)(q0[1]) <= (signed char)(g_u8[2]))) & 3]))) & 1]) & 3]) != (unsigned long)(g_u16[3]))) & 3] = (short)((-(unsigned long)(((unsigned short)(((signed char)(q0[(a0) & 1]) >> ((a2) & 7))) >> ((((unsigned long)((*q0)) ^ (unsigned long)(v2))) & 15)))));
    return (unsigned long)(((long)((*q0)) > (long)(((unsigned long)(a0) ^ (unsigned long)(((unsigned char)(t_u8[(((unsigned char)(g_s16[0]) * (unsigned char)(a0))) & 3])))))));
}

static signed char f1(signed char a0, signed char a1, long a2)
{
    long v0 = (long)0xffffffffUL;
    short v1 = (short)0xdeadbeefUL;
    unsigned long *q0 = m_u32[1];
    S *r0 = s_t;
    unsigned char i1, i2, i3, i4;
    q0 = &m_u32[0][1];
    r0 = (((short)(t_u8[(7) & 3]))) ? &s_t[(((unsigned short)(2) - (unsigned short)((*p_u8)))) & 1] : s_t;
    for (i1 = 0; i1 < 2; i1++) {
        q0 = &m_u32[0][(r0->b) & 1];
        r0->e[1] = (unsigned char)(((((g_s32[1]) || (32767))) || (4660)));
        r0++;
    }
    r0 = s_t;
    if (g_u16[1]) {
        g_u16[2] -= (unsigned short)((*q0));
        p_u8 = &t_u8[(f0(0x80000000UL, q0[1], t_s32[(((t_u8[(((unsigned char)((*q0)) ^ (unsigned char)(g_s8[1]))) & 3]) ? (g_u32[3]) : (r0->f))) & 3])) & 3];
        a2 = (long)((unsigned long)a2 + (unsigned long)(((unsigned short)(((long)(r0->f) < (unsigned long)(v0))) + (unsigned short)(((unsigned short)(127) | (unsigned short)(g_s16[1]))))));
    } else {
        t_s32[(((unsigned char)(a1) / ((unsigned char)(a1) | 1))) & 3] = (long)(t_u8[(((long)(a2) != (short)(0x8000U))) & 3]);
        g_u8[1] = (unsigned char)(((0x7fffffffUL) && (((unsigned char)(((unsigned char)(v1) + (unsigned char)((*q0)))) <= (unsigned long)(((unsigned long)(a0) >> (((*p_u32)) & 31)))))));
    }
    a2 = (long)(((v0) ? (t_u8[(((unsigned short)(q0[(t_s32[(q0[(((g_u32[2]) ? (r0->c) : ((*q0)))) & 1]) & 3]) & 1]) | (unsigned short)(r0->e[(((unsigned char)(v1) >> ((t_u32[((((*p_u16)) && (q0[(((unsigned long)(g_u8[1]) + (unsigned long)(128))) & 1]))) & 3]) & 7))) & 1]))) & 3]) : (((unsigned char)(g_s8[2]) | (unsigned char)(((unsigned short)(q0[1]) | (unsigned short)(3)))))));
    q0 = m_u32[(((unsigned char)(v0) | (unsigned char)(r0->c))) & 1];
    for (i1 = 0; i1 < 2; i1++) {
        r0 = &s_t[1];
        for (i2 = 0; i2 < 4; i2++) {
            t_s32[(((unsigned char)(q0[(((unsigned long)(0x12345UL))) & 1]) < (unsigned short)(a0))) & 3] = (long)(4660);
            r0 = (((unsigned long)(t_u8[(((unsigned char)(t_s16[(((g_s16[0]) && (4660))) & 3]) / ((unsigned char)(q0[(((unsigned long)(v0) & (unsigned long)((*p_u32)))) & 1]) | 1))) & 3]))) ? s_t : &s_t[(((g_s16[2]) && (q0[(((unsigned short)(q0[(((unsigned long)((*p_u16)) + (unsigned long)(g_u32[0]))) & 1]) - (unsigned short)(t_s32[(((unsigned long)(a2) << ((1) & 31))) & 3]))) & 1]))) & 1];
        }
        q0[1] = (unsigned long)(((unsigned short)(((unsigned short)(g_s32[1]) * (unsigned short)(v1))) / ((unsigned short)(g_u8[2]) | 1)));
        q0 += 1;
    }
    q0 = m_u32[0];
    a2 = (long)(((unsigned long)(((unsigned char)(f0(r0->d, q0[(((a1) && (g_u8[1]))) & 1], r0->e[(0x8000U) & 1])) >> ((v0) & 7))) < (long)(((unsigned char)(((unsigned short)(r0->f) << ((t_u8[(((short)(t_s32[(((unsigned short)(q0[(g_s16[0]) & 1]))) & 3]) >> ((g_s16[0]) & 15))) & 3]) & 15))) % ((unsigned char)(((unsigned short)((*p_u16)) != (unsigned long)(q0[(g_s8[0]) & 1]))) | 1)))));
    for (i1 = 0; i1 < 5; i1++) {
        r0 = (((unsigned short)(g_u16[3]) % ((unsigned short)((*q0)) | 1))) ? s_t : &s_t[(((4660) ? (4660) : (q0[1]))) & 1];
        for (i2 = 0; i2 < 2; i2++) {
            a1 = (signed char)(((unsigned char)(((unsigned short)(((unsigned short)(a2) >> ((0) & 15))) | (unsigned short)(((unsigned long)(g_u8[3]) != (long)(32767))))) | (unsigned char)((!(unsigned char)(((unsigned char)(a0) >> ((a0) & 7)))))));
            q0 = (q0[(g_s16[1]) & 1]) ? &m_u32[2][0] : &m_u32[2][0];
            r0->e[1] = (unsigned char)(((unsigned long)(0x7fffffffUL) ^ (unsigned long)(((unsigned char)(g_u16[3]) >= (short)(127)))));
            r0++;
        }
        r0 = s_t;
        v1 = (short)((unsigned short)v1 ^ (unsigned short)(g_u16[2]));
    }
    return (signed char)(((unsigned long)(q0[(f0(q0[(((unsigned char)(g_u16[2]) > (short)(q0[(((unsigned long)(q0[(((unsigned short)(a0) / ((unsigned short)(a0) | 1))) & 1]) - (unsigned long)(v1))) & 1]))) & 1], q0[(((long)(2))) & 1], t_s8[(((unsigned long)(0xdeadbeefUL) == (unsigned short)((*q0)))) & 3])) & 1])));
}

static unsigned long f2(signed char a0, short a1, short a2)
{
    signed char v0 = (signed char)3;
    unsigned short *q0 = m_u16[1];
    S *r0 = s_t;
    unsigned char i1, i2, i3, i4;
    v0 = (signed char)((unsigned char)v0 & (unsigned char)(((short)((((*p_u8)) ? (g_u16[0]) : (1))) >> ((q0[(((unsigned char)(0xdeadbeefUL) | (unsigned char)((*q0)))) & 1]) & 15))));
    t_s16[(((unsigned short)((*q0)) - (unsigned short)(q0[1]))) & 3] = (short)(((r0->e[(((unsigned long)(r0->e[(((unsigned char)(t_s16[(((unsigned short)(t_u16[(((unsigned long)(q0[1]) == (unsigned char)(v0))) & 3]) ^ (unsigned short)(r0->a))) & 3]) - (unsigned char)(r0->e[(((g_s16[0]) || (a0))) & 1]))) & 1]))) & 1]) && (((signed char)(((unsigned short)(0xffffU) >> ((r0->d) & 15))) >> (((*p_u32)) & 7)))));
    r0 = (((short)(0))) ? &s_t[(((unsigned short)(127))) & 1] : s_t;
    for (i1 = 0; i1 < 2; i1++) {
        q0 = &m_u16[(((unsigned char)(127) == (unsigned char)(a1))) & 1][(((unsigned short)(g_s32[1]) + (unsigned short)(0xffffffffUL))) & 1];
        for (i2 = 0; i2 < 2; i2++) {
            v0 = (signed char)(((short)(((short)(((unsigned short)(t_s8[(((signed char)(v0) >> ((r0->b) & 7))) & 3]) == (short)(r0->a))))) >= (unsigned long)(((unsigned short)(((unsigned short)(a0) * (unsigned short)(a2))) & (unsigned short)(((r0->e[((-(unsigned long)(0x8000U))) & 1]) ? ((*q0)) : (g_u8[2])))))));
            *q0++ = (unsigned short)(((unsigned long)(((r0->f) && (0xffffU))) - (unsigned long)(((short)(r0->e[(((unsigned long)(2) ^ (unsigned long)(r0->b))) & 1])))));
        }
        q0 = m_u16[0];
        r0->e[1] = (unsigned char)((*p_u8));
        r0++;
    }
    r0 = s_t;
    if (3) {
        p_u32 = &t_u32[(((signed char)(3))) & 3];
        g_u16[3] = (unsigned short)((!(unsigned short)(((unsigned long)(((0xffffU) ? (a0) : (q0[(((unsigned short)(q0[(((unsigned long)(127))) & 1]))) & 1]))) ^ (unsigned long)(((unsigned short)(7) % ((unsigned short)(q0[(((unsigned char)(v0) & (unsigned char)(t_s16[(((unsigned long)(0x7fffffffUL) >> ((r0->e[(((unsigned long)((*p_u8)) & (unsigned long)((*p_u8)))) & 1]) & 31))) & 3]))) & 1]) | 1)))))));
    } else {
        (*p_u8) = (unsigned char)(((long)((*p_u8)) < (unsigned char)(0x10000UL)));
    }
    a0 = (signed char)((unsigned char)a0 + (unsigned char)(r0->d));
    t_s32[(t_s8[(((unsigned char)(g_u32[0]) | (unsigned char)(256))) & 3]) & 3] = (long)(((short)(((signed char)(((unsigned short)(r0->f) << (((*p_u32)) & 15)))))));
    q0 = &m_u16[(((unsigned char)(a0) != (unsigned short)(r0->f))) & 1][(f0(a0, t_s16[(((unsigned char)(5) / ((unsigned char)(r0->c) | 1))) & 3], 4660)) & 1];
    return (unsigned long)((~(unsigned short)(r0->e[(((unsigned short)(v0) % ((unsigned short)(0x12345UL) | 1))) & 1])));
}

static long f3(unsigned char a0, long a1, unsigned long a2)
{
    long v0 = (long)4660;
    unsigned char v1 = (unsigned char)127;
    long v2 = (long)2;
    short v3 = (short)0x7fffffffUL;
    unsigned long *q0 = m_u32[1];
    S *r0 = s_t;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[(r0->f) & 3];
    for (i1 = 0; i1 < 2; i1++) {
        q0 = (((r0->a) ? (g_s8[1]) : (t_u16[(q0[1]) & 3]))) ? &m_u32[2][((*p_u32)) & 1] : &m_u32[0][(((unsigned char)(0x10000UL) << ((t_s8[(((unsigned short)(t_s32[(0x80000000UL) & 3]) * (unsigned short)(r0->e[(((unsigned char)(r0->a) & (unsigned char)(g_s8[3]))) & 1]))) & 3]) & 7))) & 1];
        g_s32[3] = (long)(v1);
        (void)f1(f2(3, a1, r0->e[((*q0)) & 1]), ((unsigned char)(t_u16[(((unsigned short)(0x80000000UL) / ((unsigned short)(t_s32[(((unsigned short)(q0[(a1) & 1]) >> (((*q0)) & 15))) & 3]) | 1))) & 3]) % ((unsigned char)((*p_u8)) | 1)), ((unsigned char)(3) / ((unsigned char)(q0[(((long)(a2))) & 1]) | 1)));
    }
    p_u8 = &t_u8[(r0->f) & 3];
    p_u8 = &t_u8[((~(unsigned char)(q0[((*p_u16)) & 1]))) & 3];
    return (long)(((unsigned char)(r0->c) ^ (unsigned char)(((unsigned char)(((unsigned char)(v2) * (unsigned char)(g_s16[0]))) % ((unsigned char)((~(unsigned char)(a2))) | 1)))));
}

static unsigned short f4(signed char a0, long a1, unsigned short a2)
{
    signed char v0 = (signed char)0xffffU;
    unsigned char v1 = (unsigned char)7;
    long v2 = (long)1;
    unsigned short *q0 = m_u16[1];
    unsigned short *q1 = m_u16[2];
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        for (i2 = 0; i2 < 4; i2++) {
            q1 = &m_u16[1][(a0) & 1];
            q0[1] = (unsigned short)((*q1));
        }
    }
    a1 = (long)(((unsigned char)(((short)(((long)(0x10000UL))) >> ((((unsigned short)(q0[1]) * (unsigned short)(g_s8[1]))) & 15))) - (unsigned char)(v1)));
    q1[(((unsigned char)(v0) >> ((t_u32[(((unsigned long)(0x80000000UL))) & 3]) & 7))) & 1] = (unsigned short)(q0[((*q0)) & 1]);
    a2 = (unsigned short)(v2);
    for (i1 = 0; i1 < 4; i1++) {
        g_u16[0] |= (unsigned short)(((unsigned long)(((unsigned long)(v2) <= (unsigned char)(g_s32[3]))) > (unsigned long)(((signed char)(t_u32[(((short)(g_u8[3]))) & 3]) >> ((q1[1]) & 7)))));
    }
    (void)f1(((unsigned short)(0x12345UL) - (unsigned short)(q1[(((unsigned short)(q1[(((unsigned long)(g_u8[0]) | (unsigned long)(4660))) & 1]) & (unsigned short)(v0))) & 1])), g_u8[1], ((unsigned char)(0x80000000UL) <= (short)(v2)));
    return (unsigned short)(((unsigned long)(((unsigned short)(((short)(128) < (long)((*q0)))) * (unsigned short)((~(unsigned short)(g_s16[0]))))) & (unsigned long)(g_u8[1])));
}

static unsigned short f5(short a0, unsigned char a1, unsigned short a2)
{
    signed char v0 = (signed char)256;
    short v1 = (short)0xdeadbeefUL;
    long v2 = (long)256;
    short v3 = (short)0x10000UL;
    unsigned short *q0 = m_u16[1];
    unsigned char i1, i2, i3, i4;
    (void)f4(((unsigned short)(g_u32[3]) * (unsigned short)((*q0))), ((short)(t_s16[(((unsigned char)(q0[1]) != (unsigned long)(g_u16[3]))) & 3])), ((t_u8[(((unsigned short)(32767) | (unsigned short)(5))) & 3]) || (a2)));
    if ((-(unsigned char)(((unsigned char)(q0[1]) + (unsigned char)(q0[(((unsigned short)(t_s8[(((g_u32[0]) ? (127) : (t_s16[(((unsigned char)(q0[1]) / ((unsigned char)(g_s8[3]) | 1))) & 3]))) & 3]) | (unsigned short)(g_s16[1]))) & 1]))))) {
        q0 = (((unsigned long)(g_u16[3]) >> ((a0) & 31))) ? &m_u16[0][(((unsigned short)((*q0)) ^ (unsigned short)(a1))) & 1] : &m_u16[1][0];
        for (i2 = 0; i2 < 2; i2++) {
            g_u16[3] = (unsigned short)(((unsigned short)(t_u32[(((unsigned char)(0x8000U))) & 3]) * (unsigned short)(32767)));
            v3 = (short)(((unsigned long)((~(unsigned long)(((unsigned long)(t_u8[(3) & 3]) | (unsigned long)(t_s32[(((g_s32[2]) && (t_s8[(((unsigned short)(q0[1]) * (unsigned short)(a1))) & 3]))) & 3]))))) >> ((((unsigned short)(((unsigned long)(0xdeadbeefUL) > (short)(a1))) % ((unsigned short)((((*p_u16)) || (g_u8[3]))) | 1))) & 31)));
            q0[1] = (unsigned short)(((unsigned char)((!(unsigned char)(127))) % ((unsigned char)(((unsigned char)(v0) % ((unsigned char)((*p_u16)) | 1))) | 1)));
            q0 += 1;
        }
        q0 = m_u16[0];
    } else {
        if ((*p_u8)) {
            (*q0) = (unsigned short)(g_s32[2]);
            q0 = ((((*p_u16)) ? (a2) : (g_u16[1]))) ? &m_u16[1][0] : m_u16[2];
            a1 = (unsigned char)((*p_u32));
        } else {
            q0[1] = (unsigned short)(((((signed char)((*p_u16)) >> ((((long)(256))) & 7))) ? (((((unsigned short)(g_u32[2]) / ((unsigned short)(q0[(((unsigned char)(g_s16[2]) * (unsigned char)(q0[1]))) & 1]) | 1))) || ((((*p_u32)) && (2))))) : (((unsigned short)(((unsigned short)(0xdeadbeefUL) * (unsigned short)(2)))))));
            a0 = (short)(((unsigned char)(q0[1]) & (unsigned char)(q0[(((unsigned short)(a1))) & 1])));
        }
        a2 += (unsigned short)(((unsigned long)(((signed char)(v3))) | (unsigned long)(((long)(q0[(((short)((*q0)) >= (unsigned short)(v0))) & 1])))));
    }
    q0 = &m_u16[2][1];
    for (i1 = 0; i1 < 2; i1++) {
        if (((((unsigned short)((*p_u8)) | (unsigned short)(a2))) ? (((unsigned char)(0xffffffffUL) | (unsigned char)(a2))) : (((unsigned long)(q0[(((unsigned char)((*q0)) % ((unsigned char)(t_s16[(((unsigned short)(0x7fffffffUL) ^ (unsigned short)(g_s16[0]))) & 3]) | 1))) & 1]) & (unsigned long)(g_s32[1]))))) {
            g_u16[3] = (unsigned short)(((unsigned short)(g_s16[2]) / ((unsigned short)(((((unsigned char)(q0[1]) + (unsigned char)(g_u32[0]))) ? (((unsigned short)(g_u16[3]) % ((unsigned short)(0x10000UL) | 1))) : (((unsigned char)(g_s8[1]))))) | 1)));
        } else {
            a1 = (unsigned char)(g_s32[3]);
        }
        q0[1] = (unsigned short)(((unsigned char)(((unsigned char)((*q0)) & (unsigned char)(q0[1]))) / ((unsigned char)(v3) | 1)));
        q0 += 1;
    }
    q0 = m_u16[0];
    q0 = &m_u16[1][(((signed char)((*p_u16)) >> ((t_u16[((*q0)) & 3]) & 7))) & 1];
    for (i1 = 0; i1 < 2; i1++) {
        g_u8[0] = (unsigned char)(((signed char)(v0)));
        *q0++ = (unsigned short)(((unsigned char)(((unsigned short)(t_u16[(((unsigned char)(v2))) & 3]) >> ((t_s32[((~(unsigned short)(g_s8[0]))) & 3]) & 15))) >> ((f1(0, g_s16[0], 0x7fffffffUL)) & 7)));
    }
    q0 = m_u16[0];
    for (i1 = 0; i1 < 3; i1++) {
        for (i2 = 0; i2 < 3; i2++) {
            q0[(a1) & 1] = (unsigned short)((~(unsigned short)(g_s16[2])));
            (*q0) = (unsigned short)(((unsigned char)((-(unsigned char)(((unsigned char)(g_s8[1]) | (unsigned char)(g_s8[2]))))) & (unsigned char)(g_s16[2])));
            (*q0) = (unsigned short)(q0[(((unsigned long)(q0[(((unsigned char)(5) | (unsigned char)(t_u8[(t_s32[(((unsigned short)(t_u8[(((unsigned char)(g_u32[3]) < (long)((*q0)))) & 3]) * (unsigned short)(t_u16[(((unsigned long)((*q0)) ^ (unsigned long)(q0[(((short)(q0[(f3(g_s16[0], (*q0), g_s32[1])) & 1]) >= (short)(t_s8[(((unsigned short)(q0[1]) >= (long)(g_u16[0]))) & 3]))) & 1]))) & 3]))) & 3]) & 3]))) & 1]) >> (((*p_u16)) & 31))) & 1]);
        }
        q0[(((unsigned long)(0x80000000UL) ^ (unsigned long)(q0[(((unsigned long)(t_u16[(((unsigned long)((*p_u8)) + (unsigned long)(g_u8[0]))) & 3]) ^ (unsigned long)(q0[(((unsigned short)((*q0)))) & 1]))) & 1]))) & 1] = (unsigned short)(((unsigned short)(((unsigned long)(((unsigned char)(v1) == (unsigned long)(v2))) | (unsigned long)(((unsigned long)(q0[1]) << ((t_s16[(((unsigned short)(q0[((*p_u16)) & 1]) / ((unsigned short)(t_u8[(g_s32[3]) & 3]) | 1))) & 3]) & 31))))) * (unsigned short)(((long)(((unsigned char)(v2)))))));
        a2 += (unsigned short)(f4(((unsigned char)(t_s16[(g_u16[2]) & 3]) - (unsigned char)(v0)), ((unsigned short)(q0[(v0) & 1]) & (unsigned short)(v1)), ((unsigned long)(g_u8[1]) + (unsigned long)(a1))));
    }
    q0 = (((unsigned short)(v0) == (signed char)(0xffffffffUL))) ? &m_u16[2][((!(unsigned short)(q0[1]))) & 1] : m_u16[1];
    for (i1 = 0; i1 < 1; i1++) {
        q0[(((long)(127))) & 1] = (unsigned short)(((((unsigned long)(q0[(((long)(t_s16[(((g_s16[0]) ? (q0[(((unsigned char)((*q0)) ^ (unsigned char)(0x12345UL))) & 1]) : (q0[(((long)(0) >> ((a0) & 31))) & 1]))) & 3]) >> ((t_u16[(((unsigned char)(0x8000U) << ((g_s32[2]) & 7))) & 3]) & 31))) & 1]) & (unsigned long)(v0))) ? (((signed char)(((unsigned short)(1) << ((0xdeadbeefUL) & 15))))) : (((unsigned short)((*q0)) * (unsigned short)(((unsigned char)((*p_u16)) & (unsigned char)(q0[1])))))));
        *q0++ = (unsigned short)((!(unsigned long)(((unsigned long)(a1) << ((g_s16[3]) & 31)))));
    }
    q0 = m_u16[0];
    return (unsigned short)(q0[1]);
}

static short f6(unsigned short a0, unsigned long a1, long a2)
{
    long v0 = (long)0xdeadbeefUL;
    unsigned long v1 = (unsigned long)0xffffU;
    unsigned long v2 = (unsigned long)0xdeadbeefUL;
    unsigned long v3 = (unsigned long)0x8000U;
    unsigned long *q0 = m_u32[1];
    unsigned long *q1 = m_u32[2];
    S *r0 = s_t;
    unsigned char i1, i2, i3, i4;
    g_s16[0] = (short)((unsigned short)g_s16[0] | (unsigned short)(((unsigned short)(((unsigned short)(t_s16[(((unsigned char)(g_u8[3]) * (unsigned char)(q0[1]))) & 3]) << ((g_u8[1]) & 15))))));
    if (f1((-(unsigned short)(t_u8[(((short)(t_u8[(((unsigned char)(t_s8[(((unsigned char)(q0[(f5(g_u8[3], q1[1], g_u8[3])) & 1]) & (unsigned char)(r0->c))) & 3]) - (unsigned char)(r0->a))) & 3]) >= (short)(t_s8[(((signed char)(v1))) & 3]))) & 3])), a1, g_u8[1])) {
        if (((unsigned char)((*p_u32)) & (unsigned char)((((*q0)) ? (v0) : (a2))))) {
            a2 = (long)(q0[(((unsigned long)(v2) + (unsigned long)(0x7fffffffUL))) & 1]);
        } else {
            g_u32[3] = (unsigned long)(t_u8[(v1) & 3]);
            g_u16[2] = (unsigned short)(3);
        }
    } else {
        q1[(((unsigned short)(v1) / ((unsigned short)((*p_u16)) | 1))) & 1] &= (unsigned long)(((long)(2)));
    }
    q1 = (((unsigned short)(q1[(((unsigned char)(t_s16[(((unsigned long)(a2) | (unsigned long)(g_u32[2]))) & 3]) | (unsigned char)(g_s32[0]))) & 1]) / ((unsigned short)(t_u32[(((unsigned short)(0x10000UL) & (unsigned short)(t_u8[(r0->f) & 3]))) & 3]) | 1))) ? &m_u32[0][(((unsigned short)(0xffffU) | (unsigned short)(3))) & 1] : m_u32[0];
    for (i1 = 0; i1 < 1; i1++) {
        r0 = ((-(unsigned char)(g_s16[0]))) ? &s_t[(f5(q1[1], 0x8000U, g_u16[0])) & 1] : s_t;
        q1[1] = (unsigned long)(((unsigned long)(((short)(g_u16[0]) <= (long)(r0->c)))));
        q1 += 1;
    }
    q1 = m_u32[0];
    return (short)(g_u16[3]);
}

static unsigned char f7(short a0, long a1, short a2)
{
    short v0 = (short)7;
    long v1 = (long)2;
    unsigned long *q0 = m_u32[1];
    S *r0 = s_t;
    unsigned char i1, i2, i3, i4;
    r0->e[(g_s32[0]) & 1] = (unsigned char)(((unsigned long)(((unsigned long)(f2(g_u16[0], q0[1], t_u16[(r0->b) & 3])) + (unsigned long)(((short)(a2) == (unsigned char)(32767))))) | (unsigned long)(((unsigned char)(t_u16[(g_u16[3]) & 3]) | (unsigned char)(t_u8[(32767) & 3])))));
    q0 = (((unsigned short)(127) << (((*p_u16)) & 15))) ? &m_u32[2][(((unsigned short)(g_s16[3]) & (unsigned short)(a0))) & 1] : m_u32[1];
    t_u8[((*p_u8)) & 3] = (unsigned char)(((unsigned char)(((unsigned short)(g_u8[1]) ^ (unsigned short)(0x7fffffffUL))) << ((t_s8[((!(unsigned long)(v1))) & 3]) & 7)));
    q0[(((short)(g_u16[0]))) & 1] = (unsigned long)(((signed char)(f5(((unsigned short)(t_s32[(((long)(0x12345UL) == (unsigned long)(r0->e[(255) & 1]))) & 3]) | (unsigned short)(g_u32[3])), ((short)(v0) >> (((*p_u8)) & 15)), ((unsigned char)(r0->b) | (unsigned char)(t_u8[(0x80000000UL) & 3]))))));
    for (i1 = 0; i1 < 3; i1++) {
        q0 = m_u32[(((7) && (g_s32[2]))) & 1];
    }
    for (i1 = 0; i1 < 4; i1++) {
        r0->c = (signed char)(0x7fffffffUL);
    }
    return (unsigned char)(((unsigned char)(1) | (unsigned char)(((unsigned short)(t_s8[(((unsigned char)(t_u32[(((long)((*p_u8)))) & 3]) - (unsigned char)(3))) & 3]) / ((unsigned short)(((unsigned short)(a1) & (unsigned short)(t_u16[(f4((*p_u32), (*p_u16), q0[(((unsigned long)(g_u32[2]) & (unsigned long)(4660))) & 1])) & 3]))) | 1)))));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (long)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (signed char)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (short)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned char)fz_in[j][9], (long)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((signed char)fz_in[j][12], (long)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((short)fz_in[j][15], (unsigned char)fz_in[j][16], (unsigned short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (unsigned long)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((short)fz_in[j][21], (long)fz_in[j][22], (short)fz_in[j][23]);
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
