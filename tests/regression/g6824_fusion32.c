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
    {0xb66UL, 0x8000ac33UL, 0x9210UL, 0x17ebbUL, 0x8dcbUL, 0x26abUL, 0x6f67UL, 0xdead02c7UL, 0xbf9dUL, 0xa580UL, 0x3897UL, 0xdead8afaUL, 0x7fff1233UL, 0x78eaUL, 0x78ceUL, 0x19b0UL, 0x2c80UL, 0xed82UL, 0xffffbed1UL, 0x3138UL, 0x9fb2UL, 0xdead3b65UL, 0x7882UL, 0x1e133UL},
    {0x53d3UL, 0x7bc8UL, 0x1e46eUL, 0x8000ade6UL, 0xffff5401UL, 0x1a669UL, 0xdeadb2e7UL, 0xb16aUL, 0x17f2UL, 0x80005163UL, 0xa587UL, 0x75d0UL, 0xf25dUL, 0x80a0UL, 0x65c4UL, 0xfeeUL, 0xb4eaUL, 0xbc5dUL, 0x4db3UL, 0xdcddUL, 0x14a7fUL, 0xaf77UL, 0xaa31UL, 0x9c4cUL},
    {0xc796UL, 0x604fUL, 0xda7UL, 0x80003f4dUL, 0xffff2daeUL, 0xce70UL, 0xb91eUL, 0xabf4UL, 0x1ca5UL, 0x2aa0UL, 0x6b30UL, 0x5329UL, 0x3d5cUL, 0xbd15UL, 0xdead0415UL, 0xf151UL, 0xdd4cUL, 0x83c9UL, 0x7fff5646UL, 0xe697UL, 0x1aa7bUL, 0x4bcUL, 0x7fffa6dbUL, 0xc2c3UL},
    {0x172fUL, 0x11918UL, 0x7fffd8ecUL, 0xffff723dUL, 0xc801UL, 0xae3dUL, 0x4bd0UL, 0x8ab0UL, 0xe8a5UL, 0xfdf1UL, 0xdfe5UL, 0x78fdUL, 0x4a1bUL, 0x7fffc568UL, 0x5656UL, 0x7fffd5cfUL, 0x7a02UL, 0x6690UL, 0x8000e027UL, 0x97bcUL, 0x80001955UL, 0xfffff95aUL, 0x771eUL, 0xbd14UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x164e4748UL, 0xb9d42066UL, 0xad94a363UL, 0xa8ed81b4UL, 0x52b9c7cdUL, 0x7bf09482UL, 0x4863e4f7UL, 0xf69307eaUL, 0x8f1bd5daUL, 0x18d27a3dUL, 0x61394076UL, 0x9a5965beUL, 0x1572f777UL, 0x26722bd5UL, 0x7380ec60UL, 0x4581846fUL, 0xd1c801baUL, 0xfd00be0eUL, 0x5b14689bUL, 0x604f5babUL, 0x7543996eUL, 0x8a258610UL, 0x8e0d2149UL, 0xaf0916cdUL, 0x162e76e1UL, 0x501af6dUL, 0x2d648c5eUL, 0x697a0682UL, 0xb19132d7UL, 0x1cb50bb1UL, 0x2d9425baUL, 0xfbc33acfUL, 0xdca0b24eUL, 0x216b057aUL, 0x5e754779UL, 0x27b64349UL, 0x6221a5f6UL, 0x5150942bUL, 0x4170b87fUL, 0xb4df07ceUL, 0xee2dcf4UL, 0xad164c75UL, 0x6bfc8a46UL, 0xfa9ea1f4UL, 0x3c197cfaUL, 0x6fce1bf9UL, 0x1aa0fbe8UL, 0x5165507cUL},
    {0x7114e479UL, 0x3d9a009dUL, 0xfd4f0c1fUL, 0x68f109ebUL, 0x9463b2d5UL, 0x1495521fUL, 0xe6098a4cUL, 0xa4168648UL, 0xf8d69d4eUL, 0x54e76611UL, 0xa936c1fUL, 0xf0edd662UL, 0xe19daaa2UL, 0xe33efc82UL, 0x63cbdeeaUL, 0x8c3efbb4UL, 0x96220364UL, 0x8d280200UL, 0x764614c2UL, 0xbeb8e885UL, 0x21288b48UL, 0xaf4a9316UL, 0xaff4b492UL, 0xf664bb05UL, 0xe746b0dcUL, 0x6f9b4f4eUL, 0xf82c2e2UL, 0x645f6a68UL, 0x369bf42bUL, 0x20c82a05UL, 0x3199e7cUL, 0x646ed843UL, 0x795fc4e9UL, 0x716f5a1cUL, 0x1d7d0c98UL, 0xa2950ac7UL, 0xbfd00d3dUL, 0xaa2521d8UL, 0x87cfbf7dUL, 0x893db0eUL, 0x7df9f958UL, 0xf1aba832UL, 0xf1a895d0UL, 0x3cb141c9UL, 0x8c16a28aUL, 0x769a8053UL, 0x95898afUL, 0x7c5ae062UL},
    {0xf70560d9UL, 0x655ee55dUL, 0x5620799UL, 0xb663002UL, 0x4e1c73e7UL, 0x94423e47UL, 0x2e588740UL, 0xada931e6UL, 0x66a56920UL, 0xb432484cUL, 0x298ced40UL, 0xeed2dd2eUL, 0xc439440UL, 0xf3d30939UL, 0x66834059UL, 0x84704de9UL, 0xeb5a3899UL, 0x4d2ec6efUL, 0x32bb80dfUL, 0x10a858daUL, 0x6c9a73d1UL, 0xb94110bdUL, 0x36d86cf2UL, 0x5d80fc08UL, 0xe581ccb4UL, 0xd3187ef4UL, 0x9a03fd6bUL, 0x867407f2UL, 0x97f5e4b3UL, 0x65554ea9UL, 0x61797aaaUL, 0x1424f13cUL, 0x56b529a6UL, 0xc7393486UL, 0x93f5d569UL, 0x6d7a3aa7UL, 0x5b14a97dUL, 0x8d2c3419UL, 0x6d16cfbdUL, 0xf10102b8UL, 0xcb1a291bUL, 0x3cfc656aUL, 0xcf7e3ee3UL, 0x903ce0fdUL, 0xe2689bb2UL, 0x9efe4123UL, 0xbdd89f57UL, 0xcaefc399UL},
    {0x28988de1UL, 0x998f1acaUL, 0x481af256UL, 0x80254445UL, 0x76a337ccUL, 0xe9fb1c76UL, 0x1e3fc275UL, 0x3112d40aUL, 0xbed76dafUL, 0x5a367109UL, 0xeb74cf0bUL, 0xba6da14fUL, 0x9e87532fUL, 0x4d098bafUL, 0xa7f7f3b7UL, 0x8b879269UL, 0x795d0901UL, 0x4bf2e494UL, 0x33489295UL, 0x482adceUL, 0x6b228131UL, 0xfc38df37UL, 0x4c079621UL, 0xeaf7dc2aUL, 0xa14a4634UL, 0x834180aaUL, 0x9ced8e35UL, 0x3191fdddUL, 0xd50519a9UL, 0xdfdf8286UL, 0x4a4580b2UL, 0x56534562UL, 0x1773f2efUL, 0xa0385521UL, 0xccfbf500UL, 0x1d2bcc40UL, 0x2237442fUL, 0xc33bd16eUL, 0xc410a7c0UL, 0x6774d0c6UL, 0xf566ea25UL, 0xaf551969UL, 0xc0da57f1UL, 0xbf41560eUL, 0xc7d320ebUL, 0x98da0470UL, 0xf35adbd5UL, 0x5e1f8097UL},
};

static long f3(unsigned long a0, unsigned long a1, signed char a2);
static unsigned char f5(unsigned long a0, signed char a1, unsigned char a2);

static long f3(unsigned long a0, unsigned long a1, signed char a2)
{
    unsigned char v3 = (unsigned char)0x10000UL;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned char f5(unsigned long a0, signed char a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)0xffffffffUL;
    unsigned long v1 = (unsigned long)0xffffU;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = (unsigned long)(t_s32[((unsigned char)(g_s16[2]) << ((t_s32[0 & 3]) & 7)) & 3]);
    if ((unsigned long)(t_s16[(*p_u16) & 3]) == (unsigned char)((unsigned short)(v1) - (unsigned short)(t_s8[0 & 3]))) {
        for (i2 = 0; i2 < 1; i2++) {
        }
        if ((unsigned long)(t_s16[(g_u16[3]) & 3]) << ((t_s16[((short)(*p_u8) == (short)(*p_u16)) & 3]) & 31)) {
        } else {
            t_u8[((a0) & 7) & 3] = (unsigned char)((t_s16[(t_s32[(1) & 3]) & 3]) && ((t_u16[0 & 3]) ? 0 : (t_s16[(a2) & 3])));
        }
    } else {
        for (i2 = 0; i2 < 5; i2++) {
            v1 = (unsigned long)((unsigned char)(*p_u8) - (unsigned char)((unsigned short)((unsigned short)(t_s8[0 & 3]) * (unsigned short)(g_u8[2])) & (unsigned short)(a1)));
        }
        t_u8[0 & 3] = (unsigned char)((t_u32[0 & 3]) ? (((unsigned char)(a1) + 00) ? ((unsigned long)(t_s8[0 & 3]) + 00) : (00 == 00)) : (5));
    }
    if (t_s16[0 & 3]) {
        t_s16[(f3(g_s16[1], 0, 127)) & 3] = (short)((unsigned long)((t_u32[(g_s8[1]) & 3]) ? 0 : 0) + (unsigned long)(*p_u32));
    } else {
    }
    for (i1 = 0; i1 < 3; i1++) {
        (void)f3(0, v1, t_s32[(5) & 3]);
    }
    return (unsigned char)(v0);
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
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (unsigned long)fz_in[j][10], (signed char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (signed char)fz_in[j][16], (unsigned char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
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
