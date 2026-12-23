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
    {0xca6eUL, 0x9f70UL, 0x69cdUL, 0x16e02UL, 0xffe5UL, 0xdd19UL, 0x14084UL, 0x7d22UL, 0xa96eUL, 0x7fff185eUL, 0xa4a8UL, 0xa9f0UL, 0x8000d500UL, 0x17b8UL, 0x589cUL, 0x7ecaUL, 0xa977UL, 0xe853UL, 0x4b91UL, 0x8e14UL, 0x81aaUL, 0x1db1UL, 0xd493UL, 0xffffc97bUL},
    {0x35d6UL, 0xd06UL, 0x800073ceUL, 0xd47eUL, 0x1b2dUL, 0x3cd1UL, 0x5baeUL, 0x265eUL, 0xbf35UL, 0x1e15aUL, 0x7317UL, 0xdeadd601UL, 0x800075e9UL, 0x7251UL, 0x8faUL, 0x8ab0UL, 0x98f2UL, 0x5055UL, 0x656dUL, 0xf26eUL, 0xc287UL, 0xdeadfc80UL, 0xb21bUL, 0x7fff61f4UL},
    {0x42b6UL, 0x8000fe6aUL, 0x8000cd31UL, 0xc904UL, 0x7fff1d98UL, 0xa080UL, 0x6110UL, 0x3737UL, 0xb52dUL, 0x44bbUL, 0x8cfeUL, 0xbba2UL, 0x10158UL, 0x339aUL, 0x12d1bUL, 0x919aUL, 0x42a5UL, 0x4e15UL, 0xffff7113UL, 0xd091UL, 0x5256UL, 0x43eeUL, 0x7fffe9acUL, 0x6462UL},
    {0xe158UL, 0x1b59UL, 0xc408UL, 0x1e6dbUL, 0x4c97UL, 0x99e4UL, 0x1792dUL, 0xe0caUL, 0x6270UL, 0xee1eUL, 0x1d638UL, 0x18159UL, 0x3b80UL, 0x80009e13UL, 0x1eca7UL, 0x6dbaUL, 0xfda6UL, 0x18825UL, 0xfecUL, 0xbc44UL, 0x4f61UL, 0x4621UL, 0xdd49UL, 0x675eUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x587e079cUL, 0x5fa018aeUL, 0x676c82dfUL, 0xea80bb45UL, 0x155a0232UL, 0x40cfc004UL, 0xf0df9b62UL, 0x84d2353fUL, 0x789850feUL, 0xd67576eaUL, 0x6f0c33c4UL, 0xd8372a26UL, 0x8cf024faUL, 0x7529f96cUL, 0xf3e47582UL, 0xce55e94fUL, 0xfe68878fUL, 0x492d91c3UL, 0x89f28690UL, 0xd54f6648UL, 0xa15f1f7UL, 0xfa21202bUL, 0xa5bd995eUL, 0xc39f8a1UL, 0x58765667UL, 0x676d4a4UL, 0xb5c37cf5UL, 0x8e05ea29UL, 0xbcd45581UL, 0xea35dafaUL, 0x3e1049ceUL, 0xcba1f79bUL, 0x80a755a7UL, 0x641e743cUL, 0x7bfa78c4UL, 0x5eb03b7fUL, 0x5360d365UL, 0xed6acc9UL, 0xb37eacc3UL, 0x81aecaa9UL, 0xf5112238UL, 0x82a08edaUL, 0xdd13dae7UL, 0xd33cb8c6UL, 0x195b23b0UL, 0xc906ff82UL, 0xf97957fbUL, 0xd50f5039UL},
    {0x792d9778UL, 0x4fa0774cUL, 0x407b42daUL, 0x5f80827UL, 0xf2416196UL, 0x5f40bf5UL, 0x1e3ba7c0UL, 0x60b6f3e3UL, 0x4b3d81dUL, 0xd9b5d9aeUL, 0x4c82cbbbUL, 0xcb474454UL, 0x9ddcb3d2UL, 0x2d7c8089UL, 0x13805d04UL, 0x8c2ffb9fUL, 0x6911010eUL, 0x30c08da6UL, 0x7e0d69ebUL, 0xfc32b05cUL, 0x4d9ccd5aUL, 0xc3cd0c6fUL, 0x89d8baa5UL, 0x6a20b4f3UL, 0x61cf282fUL, 0x5aa8260eUL, 0x534070afUL, 0xe5f6efc7UL, 0x4ce6a5bfUL, 0x359c54afUL, 0x6339f368UL, 0xfc137125UL, 0x762a5142UL, 0x48022784UL, 0x4c4fc2c1UL, 0xa82ebfabUL, 0x252b4a2fUL, 0xa5283042UL, 0x39ba467dUL, 0xb6775bf0UL, 0xe5fd016aUL, 0x3d783cc1UL, 0xa7ddb096UL, 0xdd803a47UL, 0x83148493UL, 0x35173eedUL, 0xa78ebb68UL, 0x61e2707dUL},
    {0x5f93a94cUL, 0xd8458e6bUL, 0x83bc1b6cUL, 0xc6eaac0dUL, 0xa7f52cb2UL, 0x29418648UL, 0x4faf29b9UL, 0x46923edUL, 0x163391dbUL, 0x4e518927UL, 0xb1dbb8efUL, 0x40b839e0UL, 0x98f9fe58UL, 0x6740c5e9UL, 0x6c85fa61UL, 0xdb87a3dUL, 0x2067eb44UL, 0xce328f73UL, 0xb2de7f0eUL, 0x3cc10b94UL, 0x5de5a63aUL, 0xa0e094bdUL, 0x4c16c78UL, 0xebfb740cUL, 0x493ef6e3UL, 0x7089068cUL, 0xf9845af6UL, 0x9a1db0afUL, 0x43d93f1cUL, 0x4f00a480UL, 0x5386f86dUL, 0xe1489c1UL, 0x4909763dUL, 0xe21f855eUL, 0xd5616a29UL, 0x44d84c07UL, 0x51d35bf3UL, 0x1749337aUL, 0x4f65a34eUL, 0x4aab916dUL, 0xe2adb335UL, 0x102a7860UL, 0x9e5251fdUL, 0x7274217eUL, 0xdb3b2d26UL, 0x682e9cc0UL, 0xc016e46UL, 0x46e274c6UL},
    {0x74cf9b3dUL, 0xb37639d2UL, 0xb8267955UL, 0x51878a93UL, 0x9aefa734UL, 0x7a77fd66UL, 0xea0b8b03UL, 0xe2951cddUL, 0xfb680fc9UL, 0xf8c805aUL, 0x74a1c753UL, 0xb9c068f9UL, 0x855455ecUL, 0x14091694UL, 0x50a09513UL, 0x706934a3UL, 0x2e686fecUL, 0x65355987UL, 0x60df120aUL, 0xb998977cUL, 0xd705eee3UL, 0x51a57c07UL, 0x937b78d7UL, 0x820eaeaaUL, 0x8ee468e0UL, 0x8ecc5ddbUL, 0x938de1fbUL, 0x95ea94caUL, 0xc10b0fefUL, 0xee6089a2UL, 0xea671c4cUL, 0xb8d99fdcUL, 0xa706e2faUL, 0xaa9f1a95UL, 0x4e1e865fUL, 0x2e1a6f54UL, 0x72ee273dUL, 0x980523a1UL, 0x8621c750UL, 0x5949ef4cUL, 0xad3707dfUL, 0xc46b7b37UL, 0x26dc3f91UL, 0x4224ba5dUL, 0x6e98095fUL, 0xe6b5531UL, 0xd913ed1cUL, 0xc704c1ceUL},
};

static unsigned short f0(signed char a0, unsigned char a1, signed char a2);
static unsigned char f1(signed char a0, unsigned short a1, unsigned short a2);
static unsigned char f2(unsigned char a0, signed char a1, unsigned short a2);
static unsigned char f3(short a0, unsigned char a1, unsigned char a2);
static signed char f4(signed char a0, unsigned char a1, unsigned short a2);
static signed char f5(unsigned long a0, long a1, unsigned char a2);
static long f6(unsigned char a0, long a1, unsigned short a2);
static short f7(signed char a0, signed char a1, signed char a2);

static unsigned short f0(signed char a0, unsigned char a1, signed char a2)
{
    unsigned char v0 = (unsigned char)0x10000UL;
    unsigned char i1, i2, i3, i4;
    p_u16 = &t_u16[(((unsigned long)((*p_u16)) <= (unsigned long)(t_u32[(g_u16[2]) & 3]))) & 3];
    g_u32[0] = (unsigned long)(((unsigned char)(0) % ((unsigned char)((!(unsigned char)(t_u32[(((signed char)(t_s8[(((g_s16[2]) ? (a0) : (t_u8[(((long)(t_s8[(((g_s16[3]) ? ((*p_u8)) : (a2))) & 3]) == (short)(128))) & 3]))) & 3]) >> ((t_u32[(((unsigned short)(7) ^ (unsigned short)(t_s32[(t_s16[(g_u16[3]) & 3]) & 3]))) & 3]) & 7))) & 3]))) | 1)));
    a0 = (signed char)(((short)(((unsigned short)(v0) & (unsigned short)(g_s8[0])))));
    t_u16[(((unsigned long)(g_s8[2]) << (((*p_u8)) & 31))) & 3] = (unsigned short)(a0);
    if (t_s16[(((unsigned short)(g_s32[0]) == (signed char)(a1))) & 3]) {
        p_u8 = &t_u8[(a1) & 3];
        t_s32[(((signed char)(a1) >> ((g_u8[1]) & 7))) & 3] = (long)(((short)(((unsigned char)(((long)(a1))) ^ (unsigned char)(((unsigned long)(g_u16[1]) & (unsigned long)(g_u32[1]))))) >> ((((unsigned char)(((unsigned long)((*p_u16)) << ((t_s32[(((unsigned short)(a1) / ((unsigned short)(3) | 1))) & 3]) & 31))) ^ (unsigned char)(((t_s8[(((unsigned long)(a0) & (unsigned long)(a0))) & 3]) ? (a1) : (t_s32[(128) & 3]))))) & 15)));
        a2 = (signed char)(((unsigned long)(a0) >> ((5) & 31)));
    } else {
        for (i2 = 0; i2 < 4; i2++) {
            a2 = (signed char)(g_s32[2]);
            t_u16[(t_u8[(((unsigned short)(a2) / ((unsigned short)(v0) | 1))) & 3]) & 3] = (unsigned short)(((unsigned short)(((unsigned char)(a0) + (unsigned char)((-(unsigned short)(t_u8[(((unsigned char)(t_u16[(g_u32[0]) & 3]) | (unsigned char)(g_u8[0]))) & 3]))))) ^ (unsigned short)(((unsigned short)(((unsigned char)(t_u16[(((signed char)((*p_u16)) <= (unsigned char)(t_s16[(((unsigned short)(t_u8[(1) & 3]) + (unsigned short)(128))) & 3]))) & 3]) / ((unsigned char)(127) | 1)))))));
            a1 = (unsigned char)(((unsigned char)(((unsigned long)(((unsigned long)(g_s16[2]) - (unsigned long)(g_s8[2]))) <= (long)(a1))) ^ (unsigned char)(t_u32[(256) & 3])));
        }
        (*p_u16) = (unsigned short)(((unsigned long)(((long)(g_s8[1]) >> ((((unsigned char)(a1) + (unsigned char)(7))) & 31))) ^ (unsigned long)(a2)));
    }
    return (unsigned short)(((unsigned char)(((unsigned long)(t_u16[(((signed char)(t_u16[(((unsigned long)(g_s8[1]) - (unsigned long)(a0))) & 3]) >> ((g_s16[2]) & 7))) & 3]) + (unsigned long)(((unsigned long)(t_s8[(((unsigned long)(2) | (unsigned long)(2))) & 3]) >> ((t_s16[((-(unsigned char)(0xffffffffUL))) & 3]) & 31)))))));
}

static unsigned char f1(signed char a0, unsigned short a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)0x10000UL;
    unsigned short v1 = (unsigned short)128;
    unsigned char i1, i2, i3, i4;
    g_s32[3] = (long)((~(unsigned long)(((short)(((unsigned long)((*p_u16)) + (unsigned long)(g_u16[1]))) >= (unsigned long)(((g_u8[0]) && (t_s16[(((0) ? (g_s32[2]) : (0x10000UL))) & 3])))))));
    (*p_u8) = (unsigned char)(a1);
    if (((unsigned short)(((unsigned short)(t_u8[(0x8000U) & 3]) & (unsigned short)(t_s16[(t_u8[(g_u8[2]) & 3]) & 3]))) >> ((a2) & 15))) {
        (void)f0(((t_u8[(((unsigned short)(g_s8[3]) << ((g_s16[0]) & 15))) & 3]) ? ((*p_u8)) : (t_s8[(f0(0xffffffffUL, 2, a2)) & 3])), f0((*p_u16), (*p_u32), 256), (-(unsigned long)(t_s8[(((unsigned long)(t_s32[(((g_u8[1]) || (t_u8[(((long)(g_u8[0]))) & 3]))) & 3]) <= (unsigned long)(t_s16[(f0(t_u16[(((long)(v0) >> ((a1) & 31))) & 3], g_s32[2], t_u8[(((long)(t_u32[(t_s16[(v1) & 3]) & 3]))) & 3])) & 3]))) & 3])));
        t_u16[(((unsigned char)(a0) * (unsigned char)(a2))) & 3] = (unsigned short)(((unsigned short)(255) % ((unsigned short)((((*p_u8)) ? (((unsigned char)((*p_u8)) & (unsigned char)(t_u16[(a2) & 3]))) : (((unsigned char)(256))))) | 1)));
    } else {
        a2 = (unsigned short)(((unsigned long)(((unsigned long)(((unsigned char)(g_u32[0]) & (unsigned char)(127))) ^ (unsigned long)(((unsigned short)(t_s16[(f0(t_u32[((*p_u8)) & 3], 0x12345UL, a2)) & 3]) * (unsigned short)(1))))) != (unsigned long)(((signed char)((-(unsigned short)(7))) > (unsigned char)(a1)))));
        g_s16[1] = (short)((unsigned short)g_s16[1] | (unsigned short)(((unsigned char)(((unsigned long)(0x80000000UL) | (unsigned long)(128))) + (unsigned char)(((unsigned long)(g_u32[3]))))));
    }
    g_s16[0] = (short)((unsigned short)g_s16[0] ^ (unsigned short)((*p_u16)));
    (*p_u8) -= (unsigned char)(g_u32[3]);
    (*p_u16) = (unsigned short)((!(unsigned short)(((long)(((unsigned short)(7) < (unsigned short)(t_u8[(((short)(g_u8[0]) < (short)(t_u16[(((short)(v1) <= (unsigned char)(5))) & 3]))) & 3]))) != (signed char)((!(unsigned short)(0x7fffffffUL)))))));
    t_s16[(((unsigned char)(a2) * (unsigned char)(g_s16[1]))) & 3] = (short)(((short)(32767) == (unsigned char)(((unsigned char)(((unsigned short)(v0) % ((unsigned short)(a2) | 1)))))));
    return (unsigned char)(((unsigned long)(((unsigned long)(f0(2, 255, g_s32[1])) >> ((f0(0x12345UL, g_s16[2], t_u32[(((v1) ? (v1) : (0x7fffffffUL))) & 3])) & 31))) + (unsigned long)(((unsigned short)(((unsigned long)(g_u32[1]) - (unsigned long)(g_s32[2]))) << ((((unsigned long)(t_s8[(((unsigned char)(a1) & (unsigned char)(a2))) & 3]) != (unsigned long)(t_s32[(((unsigned short)(t_s16[(((unsigned long)((*p_u8)) & (unsigned long)(v0))) & 3]) ^ (unsigned short)(255))) & 3]))) & 15)))));
}

static unsigned char f2(unsigned char a0, signed char a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)255;
    signed char v1 = (signed char)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    t_u32[(127) & 3] = (unsigned long)(((long)(3)));
    g_u16[2] -= (unsigned short)(((unsigned long)(((unsigned long)(g_s8[0])))));
    t_s16[(((signed char)(a2) >> ((255) & 7))) & 3] = (short)(((unsigned short)(t_u8[(((unsigned long)(4660) ^ (unsigned long)(4660))) & 3]) ^ (unsigned short)(a2)));
    return (unsigned char)(((unsigned char)(((short)(((unsigned char)(5) | (unsigned char)(a1))) >> ((((unsigned short)(t_u32[(((unsigned short)(0xffffffffUL) < (unsigned char)(v1))) & 3]) >> ((a1) & 15))) & 15))) % ((unsigned char)(((unsigned char)(((unsigned long)(t_s16[(((unsigned long)(a0) - (unsigned long)(v0))) & 3]) ^ (unsigned long)(g_s32[1]))) ^ (unsigned char)(((a0) ? (a0) : (g_s16[2]))))) | 1)));
}

static unsigned char f3(short a0, unsigned char a1, unsigned char a2)
{
    short v0 = (short)0xffffffffUL;
    short v1 = (short)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[(((signed char)(t_s16[((~(unsigned char)(0xffffffffUL))) & 3]))) & 3];
    for (i1 = 0; i1 < 1; i1++) {
        p_u32 = &t_u32[(((unsigned short)(g_s16[0]) & (unsigned short)(g_s16[3]))) & 3];
        g_s32[0] = (long)(((unsigned short)(t_s32[(g_u16[2]) & 3])));
        g_s32[0] = (long)(f0(((unsigned char)(((long)(t_u32[(((unsigned char)(v0) + (unsigned char)(0xffffffffUL))) & 3]) <= (unsigned short)(a1))) >> ((g_s32[3]) & 7)), ((unsigned char)(((unsigned short)((*p_u8)))) - (unsigned char)(((unsigned short)(a0) * (unsigned short)(t_u32[(a1) & 3])))), 256));
    }
    if (((short)(((unsigned long)(v1) | (unsigned long)(t_u16[(((0xdeadbeefUL) || (a0))) & 3]))) >> (((~(unsigned short)(t_u8[(0xffffU) & 3]))) & 15))) {
        a2 &= (unsigned char)(((short)(((unsigned short)(5) * (unsigned short)(g_u32[0])))));
        a0 = (short)((unsigned short)a0 + (unsigned short)(((unsigned char)(((unsigned short)(2))) - (unsigned char)(((unsigned long)(t_u16[(((unsigned short)(255) % ((unsigned short)(t_u8[(a1) & 3]) | 1))) & 3]) | (unsigned long)(g_u8[3]))))));
    } else {
        (void)f1((-(unsigned long)((*p_u16))), ((unsigned char)(a2) ^ (unsigned char)(t_u32[(((unsigned long)(v0) + (unsigned long)(v0))) & 3])), 256);
    }
    t_s8[(v1) & 3] = (signed char)((~(unsigned long)(((unsigned short)(((unsigned long)(2) != (unsigned long)(0))) >> ((((0x12345UL) || (t_u16[(g_u32[0]) & 3]))) & 15)))));
    if (((unsigned char)(((short)(t_s32[(((t_u16[(((unsigned short)(0) % ((unsigned short)(0x8000U) | 1))) & 3]) ? ((*p_u8)) : (g_u16[0]))) & 3]) != (signed char)(0xdeadbeefUL))) / ((unsigned char)(((unsigned short)(t_s16[(t_s8[(((unsigned short)(255) & (unsigned short)(g_u32[0]))) & 3]) & 3]) >> ((t_s32[(t_s32[(((unsigned short)(a1) & (unsigned short)(0xffffU))) & 3]) & 3]) & 15))) | 1))) {
        v0 = (short)(((unsigned char)(((unsigned long)(((unsigned long)(g_s32[1]))) | (unsigned long)(t_s8[(((unsigned short)(g_s16[0]) << (((*p_u32)) & 15))) & 3])))));
        (void)f2(a2, ((unsigned short)(5) % ((unsigned short)(2) | 1)), ((unsigned short)(a1) > (unsigned long)(a0)));
        a1 = (unsigned char)(((128) ? (((unsigned char)(a1))) : (((unsigned short)(((short)(0x8000U) < (unsigned char)(v0))) & (unsigned short)(((unsigned char)((*p_u8)) / ((unsigned char)(g_u16[3]) | 1)))))));
    } else {
        a1 = (unsigned char)(f0((*p_u32), 1, t_u16[(((unsigned short)(a1) ^ (unsigned short)(a0))) & 3]));
    }
    g_s8[0] = (signed char)(((unsigned long)(((unsigned char)(((unsigned short)(t_u32[(v0) & 3]) >> ((0xdeadbeefUL) & 15))) >> ((256) & 7))) << ((((unsigned long)(((unsigned long)(a1))) >> (((*p_u32)) & 31))) & 31)));
    return (unsigned char)(t_u32[(((unsigned short)(4660) / ((unsigned short)(t_s16[(0xffffU) & 3]) | 1))) & 3]);
}

static signed char f4(signed char a0, unsigned char a1, unsigned short a2)
{
    short v0 = (short)128;
    long v1 = (long)0x12345UL;
    short v2 = (short)0;
    long v3 = (long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (((unsigned char)(g_u16[1]) << ((((unsigned char)(v3))) & 7))) {
        (*p_u8) ^= (unsigned char)((-(unsigned long)(((unsigned short)((*p_u16)) - (unsigned short)(g_s8[1])))));
        if (g_s16[2]) {
            g_u8[3] = (unsigned char)(f1(v0, ((short)(((signed char)(127) == (unsigned long)(3))) >= (unsigned short)(((unsigned long)(g_s32[3]) - (unsigned long)(7)))), (*p_u32)));
            g_u8[2] = (unsigned char)(((short)(((unsigned short)(((unsigned char)(t_u32[(v1) & 3]) >= (unsigned long)(a1))) - (unsigned short)(((short)(g_s16[1]) >> ((t_u8[(((unsigned char)(t_s32[(((signed char)(a2) == (unsigned short)(t_s16[((*p_u32)) & 3]))) & 3]) * (unsigned char)(t_u8[(((unsigned short)(v0) / ((unsigned short)(t_u32[(t_s32[(((unsigned char)(g_u8[1]) >> ((v2) & 7))) & 3]) & 3]) | 1))) & 3]))) & 3]) & 15))))) >> (((-(unsigned long)(((unsigned short)(g_s32[3]) << ((t_u32[(((signed char)(t_u8[(((unsigned short)(t_u16[(((unsigned long)((*p_u16)) - (unsigned long)(v1))) & 3]) & (unsigned short)(7))) & 3]) >> ((v3) & 7))) & 3]) & 15))))) & 15)));
            t_s32[(g_u8[2]) & 3] = (long)(((unsigned char)(((unsigned short)((-(unsigned char)(a1))) - (unsigned short)(((unsigned long)(a1) << ((a1) & 31))))) % ((unsigned char)(((unsigned char)(((unsigned short)(0x12345UL))))) | 1)));
        } else {
            g_u32[2] = (unsigned long)(t_u32[(((unsigned short)(v0) + (unsigned short)(t_u16[((!(unsigned short)(v1))) & 3]))) & 3]);
        }
        for (i2 = 0; i2 < 4; i2++) {
            v1 = (long)(((unsigned short)(((unsigned char)(v1) << ((((unsigned char)(g_u16[2]) & (unsigned char)((*p_u16)))) & 7))) * (unsigned short)(((unsigned long)(((unsigned char)(2) < (short)(0))) | (unsigned long)(((0xffffffffUL) || ((*p_u8))))))));
            v0 = (short)(((unsigned short)(((unsigned long)(((short)(0x80000000UL) >> ((256) & 15))) & (unsigned long)(((short)(g_s8[0]) >> ((256) & 15))))) < (unsigned char)(((unsigned long)(((v1) || (g_u8[3]))) >= (unsigned short)(((unsigned char)(3) == (unsigned char)(a0)))))));
            v0 = (short)(((unsigned short)(((unsigned char)(t_s16[(t_s16[(((signed char)(t_u8[(((short)(a1))) & 3]) >> ((g_s32[3]) & 7))) & 3]) & 3]) - (unsigned char)(((unsigned char)(t_s8[(((unsigned long)(5) << ((g_u8[3]) & 31))) & 3]) / ((unsigned char)(g_u32[0]) | 1))))) * (unsigned short)((!(unsigned short)(((unsigned char)((*p_u32)) - (unsigned char)(256)))))));
        }
    } else {
        (void)f1(((unsigned short)(0x10000UL) >> ((a2) & 15)), ((short)(0xffffU) >> (((*p_u16)) & 15)), ((unsigned char)(0xdeadbeefUL) / ((unsigned char)(a2) | 1)));
    }
    g_u8[2] = (unsigned char)((~(unsigned long)(((unsigned char)(((unsigned long)(256) | (unsigned long)(255))) ^ (unsigned char)((~(unsigned short)(g_s8[3])))))));
    for (i1 = 0; i1 < 3; i1++) {
        if ((~(unsigned long)(((unsigned short)(g_u16[3]))))) {
            t_s8[(((unsigned char)((*p_u16)) << ((a2) & 7))) & 3] = (signed char)(((short)(a0) >> ((((signed char)((*p_u16)) >> ((((v0) && (5))) & 7))) & 15)));
        } else {
            g_u32[2] = (unsigned long)((~(unsigned short)(g_u8[1])));
        }
    }
    t_u8[(((unsigned char)(v2) & (unsigned char)(a0))) & 3] = (unsigned char)(((long)(((unsigned char)(((v0) ? (t_u16[(((unsigned short)(g_u8[0]) << ((g_u32[1]) & 15))) & 3]) : (g_s8[3]))) != (signed char)(((unsigned char)(v2) >> (((*p_u16)) & 7))))) == (unsigned long)(t_s32[(3) & 3])));
    v1 = (long)(f1(((unsigned short)((~(unsigned long)(t_u32[(((unsigned long)(g_u8[0]) << ((g_s8[3]) & 31))) & 3]))) >> ((((unsigned long)(32767) >= (unsigned char)(t_s16[(4660) & 3]))) & 15)), ((long)(((unsigned short)(t_u32[(f1(t_s8[(((signed char)(0xffffU) >> ((t_s16[(((unsigned short)(g_s8[2]) >= (unsigned short)(0x7fffffffUL))) & 3]) & 7))) & 3], 256, 3)) & 3]) + (unsigned short)(g_s16[1])))), ((unsigned long)(((unsigned char)(t_u8[(((unsigned long)(t_s8[(v0) & 3]) | (unsigned long)(g_u8[3]))) & 3]) + (unsigned char)(t_u8[(((unsigned long)(127))) & 3]))) ^ (unsigned long)(((long)((*p_u16)) >> ((g_u8[1]) & 31))))));
    return (signed char)(((((unsigned long)(((g_u16[3]) && (0x7fffffffUL))) > (long)(((short)(t_s32[(((unsigned long)(5) ^ (unsigned long)(a1))) & 3]) != (unsigned short)(v1))))) || (((v2) ? (((unsigned short)(256) ^ (unsigned short)(7))) : ((!(unsigned long)(v2)))))));
}

static signed char f5(unsigned long a0, long a1, unsigned char a2)
{
    short v0 = (short)2;
    unsigned short v1 = (unsigned short)0x7fffffffUL;
    signed char v2 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    t_s16[(g_u8[2]) & 3] = (short)(((((((unsigned short)(v0) ^ (unsigned short)(32767))) ? (f2(g_u16[0], g_u32[0], t_s16[(a2) & 3])) : (((unsigned char)(0xdeadbeefUL) / ((unsigned char)(t_s16[(g_s32[0]) & 3]) | 1))))) && (f3(f0(t_s8[(0xffffffffUL) & 3], t_s32[(((unsigned short)(t_s16[(((unsigned short)(0x7fffffffUL) + (unsigned short)(t_u16[(((unsigned short)(v2) + (unsigned short)(g_s8[1]))) & 3]))) & 3]) << ((t_s16[(((unsigned long)((*p_u16)))) & 3]) & 15))) & 3], g_s16[2]), ((0x10000UL) && ((*p_u32))), ((unsigned short)(g_u32[3]) << ((255) & 15))))));
    (*p_u16) &= (unsigned short)(((unsigned long)(((unsigned long)(g_u32[2]) ^ (unsigned long)(v1))) >> ((((unsigned short)(0xffffffffUL))) & 31)));
    a2 |= (unsigned char)(((unsigned short)(((unsigned short)(g_u8[2]) ^ (unsigned short)(0))) + (unsigned short)(g_u8[3])));
    if (((unsigned short)(((long)(a2) >> ((0xffffU) & 31))) & (unsigned short)(((unsigned char)(0xffffffffUL) > (short)(0x10000UL))))) {
        if (((signed char)(((unsigned char)(g_u16[3]) + (unsigned char)(t_u8[(((unsigned long)(256) & (unsigned long)(g_s32[3]))) & 3]))) >= (unsigned short)(((unsigned short)((*p_u8)) * (unsigned short)(g_s32[0]))))) {
            g_u16[2] = (unsigned short)(a0);
        } else {
            t_s8[(((short)(g_s8[1]) != (long)(0xffffffffUL))) & 3] = (signed char)(((unsigned char)(f0(((long)(128) >> ((v1) & 31)), ((signed char)(t_s8[(((unsigned short)(1))) & 3])), ((short)(v0) != (signed char)(a2)))) + (unsigned char)((!(unsigned char)(((short)(0xffffU) >> ((0) & 15)))))));
            t_u16[(((unsigned short)(t_s8[(((unsigned long)(g_u16[0]) <= (long)(g_s32[0]))) & 3]) > (signed char)(t_s8[(a2) & 3]))) & 3] = (unsigned short)(((unsigned long)((~(unsigned short)(((unsigned long)(7) & (unsigned long)(a1))))) << (((-(unsigned short)(t_u16[(f2(255, v0, g_u16[0])) & 3]))) & 31)));
        }
        t_u32[(((unsigned short)(g_u32[1]) % ((unsigned short)(t_s16[(((unsigned short)(g_u32[1]) * (unsigned short)((*p_u8)))) & 3]) | 1))) & 3] = (unsigned long)(((unsigned short)(((short)(((unsigned char)(g_u8[1]) % ((unsigned char)(v1) | 1))) != (unsigned long)(((unsigned short)(a1) * (unsigned short)(t_u16[(((signed char)((*p_u16)))) & 3]))))) - (unsigned short)(((unsigned char)(((unsigned char)(1))) * (unsigned char)(0xdeadbeefUL)))));
        t_s32[(((v0) ? (t_u16[((((*p_u32)) ? (a2) : (t_s8[(((long)(0x12345UL))) & 3]))) & 3]) : (v1))) & 3] = (long)(((long)(((signed char)(v0) <= (long)(((unsigned char)(g_u32[0]) ^ (unsigned char)(g_u32[1]))))) > (unsigned char)(((unsigned char)(t_s8[(((unsigned long)(t_s32[(((unsigned char)(256) % ((unsigned char)(t_s16[((((*p_u16)) && (v0))) & 3]) | 1))) & 3]) + (unsigned long)(t_s16[((~(unsigned long)(v2))) & 3]))) & 3]) - (unsigned char)(((unsigned short)(255) / ((unsigned short)(4660) | 1)))))));
    } else {
        (*p_u8) = (unsigned char)(((unsigned long)(((unsigned short)(((unsigned short)(0xdeadbeefUL) > (unsigned short)(v2))))) ^ (unsigned long)(a2)));
    }
    (*p_u8) |= (unsigned char)((!(unsigned short)(((unsigned short)(0x7fffffffUL) + (unsigned short)(v1)))));
    return (signed char)(3);
}

static long f6(unsigned char a0, long a1, unsigned short a2)
{
    short v0 = (short)5;
    unsigned char v1 = (unsigned char)0;
    unsigned char i1, i2, i3, i4;
    (void)f5(t_u16[(((short)(256))) & 3], 0x80000000UL, g_s16[1]);
    a1 = (long)((unsigned long)a1 | (unsigned long)(((unsigned char)(t_u32[(((short)(a1))) & 3]) << ((((unsigned short)(t_s16[(a0) & 3]) | (unsigned short)(t_s8[(((short)(32767))) & 3]))) & 7))));
    a1 = (long)(t_s8[((*p_u16)) & 3]);
    (*p_u16) -= (unsigned short)(g_s8[1]);
    a1 = (long)(0x80000000UL);
    v0 = (short)((unsigned short)v0 - (unsigned short)(((((unsigned short)((*p_u8)) % ((unsigned short)(g_s16[3]) | 1))) ? (t_u32[(0xdeadbeefUL) & 3]) : (((unsigned char)(g_s32[3]) <= (unsigned char)(a1))))));
    return (long)(((((unsigned long)(((unsigned char)(t_u32[((!(unsigned long)(t_s32[(f4(0, g_u8[3], t_u8[(((unsigned char)(0xffffU) / ((unsigned char)(t_u16[(((unsigned char)(0x8000U) | (unsigned char)(255))) & 3]) | 1))) & 3])) & 3]))) & 3]) >= (unsigned long)(v1))) << ((1) & 31))) ? (((unsigned char)(((unsigned char)(g_s8[3]) | (unsigned char)((*p_u8)))) >= (short)(t_u32[(((short)(g_u8[2]) >> (((*p_u8)) & 15))) & 3]))) : (((unsigned long)(((a1) && (2))) - (unsigned long)(((unsigned long)(t_u32[(((v1) ? (0x7fffffffUL) : (g_u16[0]))) & 3]) >> ((t_s8[(t_u16[(((g_s32[1]) && (g_s16[0]))) & 3]) & 3]) & 31)))))));
}

static short f7(signed char a0, signed char a1, signed char a2)
{
    unsigned char v0 = (unsigned char)0xdeadbeefUL;
    unsigned char v1 = (unsigned char)32767;
    short v2 = (short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)(f6(7, (*p_u16), (*p_u16))) | (unsigned long)(g_u16[2]))) {
        v2 = (short)(a2);
    } else {
        t_u32[(((unsigned short)(255) != (signed char)(t_s16[(((a0) && (0xdeadbeefUL))) & 3]))) & 3] = (unsigned long)(g_u32[2]);
        (*p_u16) = (unsigned short)(7);
    }
    t_u16[(f5(v1, t_u8[(g_u32[2]) & 3], a2)) & 3] |= (unsigned short)(((unsigned char)(a1) << ((((a1) ? (t_u8[(((unsigned char)(t_u8[(f4(32767, g_s8[0], 0xdeadbeefUL)) & 3]) < (unsigned char)(t_s8[(f5(t_s32[(((unsigned long)(255) | (unsigned long)(0x8000U))) & 3], 0x80000000UL, t_s16[(((unsigned char)(v1) & (unsigned char)(t_u8[(((unsigned char)(32767) / ((unsigned char)(v1) | 1))) & 3]))) & 3])) & 3]))) & 3]) : (g_s16[2]))) & 7)));
    for (i1 = 0; i1 < 2; i1++) {
        p_u32 = &t_u32[(a1) & 3];
        (*p_u32) -= (unsigned long)(0x10000UL);
        g_u8[0] = (unsigned char)(((unsigned short)(v0) * (unsigned short)(f1(((unsigned long)(0x8000U) << ((g_s16[0]) & 31)), ((unsigned char)(4660) ^ (unsigned char)(g_s8[0])), v0))));
    }
    a2 = (signed char)(((unsigned char)(((f4(g_s16[3], (*p_u32), 1)) ? (((t_s16[(((unsigned long)(32767))) & 3]) ? (t_s16[(((unsigned long)(g_s16[2]) - (unsigned long)((*p_u16)))) & 3]) : (t_s32[(((long)(g_u16[1]))) & 3]))) : (((unsigned long)((*p_u32)) + (unsigned long)(t_s32[(((unsigned short)(v2) | (unsigned short)(a1))) & 3]))))) + (unsigned char)(((t_s32[(g_s8[3]) & 3]) || (((unsigned char)((*p_u8)) >> ((0) & 7)))))));
    if (((unsigned char)(((unsigned long)(t_u32[(((unsigned short)(g_s16[1]) > (long)(t_u32[(((unsigned short)(g_u16[0]))) & 3]))) & 3]) >> ((3) & 31))) == (unsigned short)((*p_u32)))) {
        p_u32 = &t_u32[(t_s16[(((unsigned long)(g_u8[0]))) & 3]) & 3];
        g_u32[2] = (unsigned long)(((unsigned char)(((256) ? (((unsigned short)(g_s8[2]) <= (unsigned char)(a0))) : (t_s8[(0xffffffffUL) & 3])))));
    } else {
        (void)f6(g_u32[2], ((unsigned long)(t_s8[(((unsigned short)(a2) * (unsigned short)(a1))) & 3]) + (unsigned long)(g_u16[2])), ((signed char)(a0)));
    }
    return (short)(((unsigned long)(0)));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((signed char)fz_in[j][0], (unsigned char)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (unsigned short)fz_in[j][4], (unsigned short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (signed char)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (unsigned char)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((signed char)fz_in[j][12], (unsigned char)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (long)fz_in[j][16], (unsigned char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (long)fz_in[j][19], (unsigned short)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((signed char)fz_in[j][21], (signed char)fz_in[j][22], (signed char)fz_in[j][23]);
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
