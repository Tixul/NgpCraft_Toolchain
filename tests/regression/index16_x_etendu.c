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
    {0x80006086UL, 0x17080UL, 0xffffa8adUL, 0xf7faUL, 0x5627UL, 0x800048b8UL, 0x3034UL, 0xb4bUL, 0x1f69bUL, 0x1f87fUL, 0x7fff9f37UL, 0xffff8897UL, 0x80001fceUL, 0x7fff7a04UL, 0x9b19UL, 0x8000689dUL, 0x7fffa9b9UL, 0xf326UL, 0xbf95UL, 0xed70UL, 0xcc08UL, 0x51b0UL, 0x3a02UL, 0x4200UL},
    {0x17abdUL, 0xdead6bf0UL, 0xef24UL, 0xfb76UL, 0x4809UL, 0x20a2UL, 0x71a9UL, 0x8000eb44UL, 0x90cfUL, 0x6b8fUL, 0xb981UL, 0x4201UL, 0xffff7ca6UL, 0xebf6UL, 0x1873fUL, 0x997aUL, 0xc69cUL, 0x151f6UL, 0xea0dUL, 0xcbdeUL, 0xffff5acbUL, 0x1862cUL, 0x15f8UL, 0x796aUL},
    {0x17718UL, 0x4d2UL, 0x16fe1UL, 0xc5d9UL, 0x86dfUL, 0xaaaeUL, 0x4507UL, 0x1426cUL, 0x8000cf9dUL, 0xffff63c8UL, 0x3cbfUL, 0x92b1UL, 0x82cdUL, 0xd022UL, 0x33ebUL, 0xb750UL, 0xa8ebUL, 0xc636UL, 0x5f3dUL, 0xda85UL, 0x5bf2UL, 0x7366UL, 0x7fff54beUL, 0x16cbcUL},
    {0xdead4c4aUL, 0x69d0UL, 0xd8eeUL, 0xef70UL, 0xe51dUL, 0x339fUL, 0x1b7ceUL, 0x7fff1d3cUL, 0x5958UL, 0x4bf3UL, 0xf868UL, 0x7fff7754UL, 0x32cdUL, 0xffff8c96UL, 0x7b66UL, 0x6a1aUL, 0x3250UL, 0xde28UL, 0x80001ed8UL, 0x7fff1002UL, 0xfb79UL, 0x6480UL, 0x3873UL, 0x2707UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x3f203ef8UL, 0x8aa92f63UL, 0x4c656799UL, 0x9491ed40UL, 0x61812682UL, 0x4ae16d3aUL, 0xd726ace0UL, 0xec99c42fUL, 0xa1bc6504UL, 0x64a1f0ddUL, 0xedadcba7UL, 0x1df75674UL, 0xa3edc36UL, 0xb7a81addUL, 0xb35f7b2UL, 0x1bd187ffUL, 0x99fb21e1UL, 0xabca7ae8UL, 0xa771c517UL, 0x5e2f04ccUL, 0xac937a65UL, 0x2719677dUL, 0xda35ea41UL, 0xa446581bUL, 0x7f38c5bUL, 0x1ec0ec82UL, 0x508ba27cUL, 0x100fae21UL, 0x3a54c8a6UL, 0xa71bb6b3UL, 0x3f5acdaeUL, 0xbcbf4c0dUL, 0x72703be5UL, 0x6acdfa9bUL, 0x253332a3UL, 0xee5ffd5UL, 0x87361008UL, 0xf289f9ddUL, 0x4ae9d33cUL, 0x24ce6d5bUL, 0xeb8c2a25UL, 0x768475d2UL, 0x2c82246cUL, 0x87dbb252UL, 0x510dbeaeUL, 0x2beeb9a6UL, 0xd5da9ebdUL, 0x601a4e61UL},
    {0x3504ce12UL, 0xfa79a7c3UL, 0xbc4abf37UL, 0xfc7538faUL, 0xd3c9bedcUL, 0xe87006b9UL, 0x7ac4b93cUL, 0x30b5c840UL, 0x871007aeUL, 0x7532f9d0UL, 0x5fb545fcUL, 0x516eeabcUL, 0x5b3316a6UL, 0xdafd71f1UL, 0x8e9946c5UL, 0x860037fbUL, 0x23926d54UL, 0xaea64dc1UL, 0x4901eabcUL, 0x536ea9d1UL, 0x9a785f80UL, 0x32771240UL, 0x70f3081cUL, 0x50388d85UL, 0x7d30f32bUL, 0xefa4b153UL, 0x11bb8af3UL, 0x69c59947UL, 0xadc68a43UL, 0x422f4a0bUL, 0xa71e5930UL, 0xf8454d3cUL, 0x29ef0df6UL, 0xf7b5baeUL, 0x3750d9f9UL, 0x1cca0ba6UL, 0xb55f9b46UL, 0xdcec1b36UL, 0x1c42e788UL, 0xe75d83dcUL, 0xab083d23UL, 0x8719a460UL, 0x88693e41UL, 0xae7769edUL, 0xd125937dUL, 0xe1d0a7d0UL, 0xd20ac119UL, 0x9d104cd4UL},
    {0x662ae361UL, 0x82603db0UL, 0xba371469UL, 0x3064f4dbUL, 0x43a1fb33UL, 0xd51da683UL, 0x29c45346UL, 0xc0a3a54cUL, 0xaca1ad54UL, 0x489658c9UL, 0xeeca06faUL, 0x4fc227d4UL, 0xf6aa822dUL, 0xd35074d8UL, 0xe51aa2edUL, 0x2a215dcbUL, 0xbb23e185UL, 0xec0495c8UL, 0x4a7817ccUL, 0x3cbb57a5UL, 0x2382937UL, 0xd39d6eb0UL, 0x3035fd41UL, 0x83b11f17UL, 0x50ec369cUL, 0xf26120d7UL, 0x58b9351UL, 0x14ea90d2UL, 0xaf74b9afUL, 0x2fd38943UL, 0x190f1eaeUL, 0x3b115339UL, 0xbc0fd01UL, 0x3bf83b51UL, 0x34671848UL, 0x380b6ff3UL, 0x737480b2UL, 0xd2226521UL, 0x46e436edUL, 0x9fd90c32UL, 0x3e7fff26UL, 0x98c534f5UL, 0x94a5d681UL, 0xb72c1e4dUL, 0x570d6651UL, 0xe9da41bbUL, 0xf6eb6dd2UL, 0x9184d720UL},
    {0x230f95f0UL, 0x4c405f7dUL, 0x9b3361efUL, 0xb9826ce2UL, 0xbb517e41UL, 0xf35ddb62UL, 0x650cef74UL, 0xc7160873UL, 0x40c921e7UL, 0xca904bd0UL, 0xcc5088ebUL, 0x2661ef41UL, 0xc32ca7d4UL, 0xf8fed107UL, 0x5794dbb8UL, 0xbb5c30a3UL, 0x93a9b1a4UL, 0x4af190e2UL, 0xf9dd47d3UL, 0x268f5140UL, 0xac7df3efUL, 0xaa2f7b60UL, 0x344dc4fcUL, 0x1b7976feUL, 0xbafc0a3dUL, 0xc083873bUL, 0x54eaa8e6UL, 0x5bba87f0UL, 0xf14df400UL, 0x3607d804UL, 0x4d33789eUL, 0x14a02b5dUL, 0xce1c41e7UL, 0xb8cf0618UL, 0x545bb3fbUL, 0x94b1c6d6UL, 0xa61ecb62UL, 0xfaaa926UL, 0x8c8799ceUL, 0x51726e7fUL, 0x3000d82eUL, 0xea5db570UL, 0x7284d041UL, 0xbaab325cUL, 0x274c6dbcUL, 0xf154afe4UL, 0x180d1948UL, 0x4a843799UL},
};

static signed char f4(long a0, long a1, long a2);

static signed char f4(long a0, long a1, long a2)
{
    signed char v0 = (signed char)0xffffffffUL;
    unsigned char v1 = (unsigned char)0x8000U;
    unsigned char i1, i2, i3, i4;
    v1 -= (unsigned char)((unsigned short)(3) >> (((short)(*p_u32)) & 15));
    t_s8[((signed char)(g_s8[0]) >> ((v1) & 7)) & 3] = (signed char)((unsigned long)((unsigned char)(a1) ^ (unsigned char)(t_s8[(t_s8[((g_s32[0]) ? (g_s16[1]) : (*p_u8)) & 3]) & 3])) & (unsigned long)(t_u32[((unsigned long)(a2) ^ (unsigned long)0) & 3]));
    t_s32[(t_s8[((unsigned char)(t_u32[((a1) ? 0 : (v0)) & 3]) << 0) & 3]) & 3] = (long)((unsigned short)(((unsigned short)(t_s8[0 & 3]) - (unsigned short)0) ? ((unsigned char)(g_s16[1]) << ((t_u8[(g_s16[2]) & 3]) & 7)) : ((unsigned short)(*p_u8))) << ((((unsigned long)(g_u16[0]) >> ((a2) & 31)) && ((unsigned char)(*p_u8) / ((unsigned char)(v0) | 1))) & 15));
    return (signed char)((unsigned char)(g_s32[1]) & (unsigned char)(t_s8[(a0) & 3]));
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
        fz_res[j * 8 + 4] = (unsigned long)f4((long)fz_in[j][12], (long)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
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
