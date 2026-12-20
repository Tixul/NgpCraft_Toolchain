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
    {0x1f11cUL, 0x4258UL, 0x722eUL, 0x1517bUL, 0x9efbUL, 0x12e46UL, 0xcae4UL, 0x13b7UL, 0xdbdcUL, 0xc516UL, 0xfddfUL, 0x53fcUL, 0xdf3bUL, 0x122bUL, 0xe7acUL, 0x4c99UL, 0xdeadddf2UL, 0x7fff9052UL, 0x8000dc56UL, 0x41bcUL, 0x7b99UL, 0x7fff7f2eUL, 0xec90UL, 0x7fff66acUL},
    {0xbe49UL, 0xbbcaUL, 0x1d1a6UL, 0xffff5ba4UL, 0xdeadd8f0UL, 0xccf3UL, 0xdead7bb6UL, 0x926fUL, 0x80005990UL, 0x4304UL, 0xffffcba0UL, 0xced6UL, 0xdeadd0cbUL, 0x3974UL, 0xf106UL, 0x429aUL, 0x81fdUL, 0x6d6cUL, 0x484cUL, 0x11d0UL, 0xff4aUL, 0xd28fUL, 0xeb8fUL, 0xcd80UL},
    {0xdeadee2cUL, 0x7fffe595UL, 0x897bUL, 0x23bbUL, 0x1cd02UL, 0x7446UL, 0x5c5fUL, 0x927eUL, 0x7fffa153UL, 0xd550UL, 0x6f8dUL, 0x7f3bUL, 0xdead32b4UL, 0xa71bUL, 0x1bc1dUL, 0x181dUL, 0x1f92aUL, 0x529UL, 0xd0a3UL, 0xffff6dc0UL, 0x80009314UL, 0x34d7UL, 0xe137UL, 0xac2UL},
    {0x6d58UL, 0x2797UL, 0x661eUL, 0x11accUL, 0x6b14UL, 0xb367UL, 0x4db6UL, 0x7fff9582UL, 0xf79dUL, 0xdead4b6dUL, 0x1ddf4UL, 0x80005ea8UL, 0xa873UL, 0xf0b1UL, 0xdc56UL, 0x85d5UL, 0xf110UL, 0xa03cUL, 0xf17bUL, 0xf1b7UL, 0x8a0bUL, 0xd197UL, 0x8000e0f3UL, 0x8364UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xc1f05adfUL, 0xfc2d6a33UL, 0xd19b9dbdUL, 0xc4b3176aUL, 0xb3537b6eUL, 0x3ffdbbf2UL, 0x91be994fUL, 0x8545acfeUL, 0xcf08a4b9UL, 0x19c11872UL, 0xd06c8cbaUL, 0x4ee50bd1UL, 0x916e376eUL, 0xa2240469UL, 0x7dff1b8eUL, 0x2f30ec13UL, 0x690c662UL, 0xcfd93bdaUL, 0xfbf296aeUL, 0x5590d2a0UL, 0x12b9a835UL, 0x62faf469UL, 0x8bfc55aaUL, 0x69afec78UL, 0xc97d888cUL, 0xe1b3dd27UL, 0x736cda1fUL, 0x70ecbbc3UL, 0xb3cf9668UL, 0x3bfe732bUL, 0x9493e349UL, 0x1cdbee54UL, 0x9e014a1dUL, 0x67de9dfaUL, 0x8fbfbe9UL, 0x4f378cb4UL, 0x9f11d1a5UL, 0x6e97d99aUL, 0xcd6cef2cUL, 0x936657abUL, 0xf58ca5aUL, 0x39f5c763UL, 0x5dc20e20UL, 0x29833f5eUL, 0x2527771fUL, 0x20a57cb6UL, 0xdbdd93d2UL, 0x1d36ba45UL},
    {0x81f49795UL, 0x7a333804UL, 0x6f6ffd13UL, 0x31478bfbUL, 0x502ffee2UL, 0x5cac45ebUL, 0x9213435fUL, 0xd96024edUL, 0xeadb9b99UL, 0x71d0c9cUL, 0x177443feUL, 0xeaf51aebUL, 0xde911b3eUL, 0x2e05cf13UL, 0x2511aa61UL, 0xc757ba6eUL, 0x8c5ec47UL, 0x30fedfb0UL, 0x2aac674cUL, 0x53970e82UL, 0xbfd3730cUL, 0xa051bf5eUL, 0x158dcd04UL, 0x2d8005c5UL, 0x46c4d43aUL, 0xf7bc8975UL, 0x8a1a9502UL, 0x1b32536bUL, 0x5fc16cd1UL, 0xb8e7ed6bUL, 0x42efadf3UL, 0x99e1ef79UL, 0x42ea3becUL, 0x2d98c928UL, 0x54874aeeUL, 0xea5099f5UL, 0xfd932581UL, 0x84246861UL, 0x2393ab4aUL, 0x31c2cd33UL, 0x50a03118UL, 0xc24ed381UL, 0x8a3f02beUL, 0xc7b036f4UL, 0x72918052UL, 0xba0d4e5eUL, 0x786ab38cUL, 0x6455b1e7UL},
    {0xadf7d811UL, 0xab3f7157UL, 0x647eec3UL, 0x644995e5UL, 0x6e9f29dcUL, 0xfd5fa942UL, 0xcc2cf554UL, 0xd5b1b992UL, 0xe2721bceUL, 0xc1c291bfUL, 0xe03d4c60UL, 0x8a85599aUL, 0x29af3a5fUL, 0x2b4ed525UL, 0x9ccf47d4UL, 0xc0e2bc17UL, 0x90d3a634UL, 0xf9082042UL, 0x426024f7UL, 0xb1e0789cUL, 0xce047d6dUL, 0x67356a0UL, 0xac5f2ed9UL, 0x56489914UL, 0xbb3ceaf9UL, 0x9291d0adUL, 0x7f48a7b1UL, 0x8fcb9b09UL, 0xa4b3eec6UL, 0x21898487UL, 0xadefef78UL, 0xd1b451c4UL, 0x4175df81UL, 0x6ccb8c23UL, 0x3a679f82UL, 0x3a575696UL, 0x5c9862f0UL, 0xe412f6f8UL, 0x49a59663UL, 0x6ec2e2e6UL, 0xede338c8UL, 0x5af48da3UL, 0x6c1bba3dUL, 0x3dc1cd40UL, 0xc2e111c3UL, 0xa36a6e64UL, 0xf3c9d5bUL, 0xe836145UL},
    {0xa4689041UL, 0x722fd83eUL, 0xad6336b3UL, 0x94b3855aUL, 0x3c632e82UL, 0x4941659fUL, 0xf3653cf0UL, 0x7d3ed315UL, 0x121d4deaUL, 0xb331172UL, 0x8086c676UL, 0x606f827UL, 0x569b3d9cUL, 0xf0ecd654UL, 0x68444b58UL, 0xa9df9f34UL, 0x8b0e7004UL, 0x6adc605cUL, 0x58d3a358UL, 0x67427937UL, 0x156878cfUL, 0x6023334aUL, 0x422cc6d7UL, 0x376ea09aUL, 0x47d61a7bUL, 0x7de759e3UL, 0x3f8e7138UL, 0x78e7b908UL, 0x8243e01cUL, 0x9d4934b0UL, 0x78f94a5UL, 0xfc58e066UL, 0xf1d65e53UL, 0x7a44db70UL, 0x3b07e6fcUL, 0x4c5b00cbUL, 0x3f73adb4UL, 0xa6142dc6UL, 0x767019c2UL, 0x21221260UL, 0x173b5f13UL, 0xf183381dUL, 0xf103fe6cUL, 0xd2d99d6bUL, 0x703aabc7UL, 0x71514303UL, 0x19f79bb8UL, 0x542472edUL},
};

static unsigned char f0(unsigned short a0, signed char a1, unsigned short a2);
static short f1(unsigned char a0, long a1, signed char a2);
static unsigned char f2(long a0, unsigned char a1, signed char a2);
static unsigned char f6(short a0, unsigned long a1, short a2);
static unsigned char f7(unsigned char a0, signed char a1, unsigned char a2);

static unsigned char f0(unsigned short a0, signed char a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (a0) {
        (*p_u32) = 01;
    } else {
        (*p_u16) = 01;
    }
    for (i1 = 0; i1 < 1; i1++) {
    }
    return 00;
}

static short f1(unsigned char a0, long a1, signed char a2)
{
    signed char v0 = (signed char)0x12345UL;
    short v1 = 00;
    unsigned char v2 = 02;
    unsigned char i1, i2, i3, i4;
    if (00 >= (unsigned long)(f0(a0, v0, 0))) {
        (*p_u8) = (unsigned char)0;
    } else {
    }
    return 00;
}

static unsigned char f2(long a0, unsigned char a1, signed char a2)
{
    long v0 = (long)0x10000UL;
    unsigned char i1, i2, i3, i4;
    (void)f1(((unsigned short)0 / 1), 0, f0(g_s32[0], a2, 255));
    if (*p_u8) {
        if (t_s16[0 & 3]) {
        } else {
        }
        if (0) {
        } else {
        }
    } else {
        (*p_u16) = 00;
    }
    return 00;
}

static unsigned char f6(short a0, unsigned long a1, short a2)
{
    unsigned char v0 = 01;
    unsigned char v1 = 01;
    signed char v2 = 02;
    long v3 = 0127;
    unsigned char i1, i2, i3, i4;
    if (0 & 31) {
    } else {
    }
    t_u32[(0) & 3] -= 00;
    for (i1 = 0; i1 < 4; i1++) {
        (void)f1(a0, 0, 0);
    }
    for (i1 = 0; i1 < 2; i1++) {
        (*p_u32) = 01;
        for (i2 = 0; i2 < 3; i2++) {
            t_s32[0 & 3] = (long)(0);
        }
        t_u16[0 & 3] &= (unsigned short)(f2(7, 2, t_u8[0 & 3]));
    }
    return (unsigned char)0;
}

static unsigned char f7(unsigned char a0, signed char a1, unsigned char a2)
{
    unsigned char v0 = 03;
    unsigned short v1 = 03;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        if ((unsigned long)1 > (unsigned long)(t_s32[(((signed char)1 >> ((t_s32[(a2) & 3]) & 7))) & 3])) {
            g_u16[1] = (unsigned short)((unsigned short)((unsigned long)(f1(0x8000U, 0, a2)) + (unsigned long)(f6(t_u16[0 & 3], a1, 128))) * (unsigned short)((unsigned char)(f6(255, a0, g_u16[2])) / 1));
        } else {
        }
    }
    return 00;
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (signed char)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned char)fz_in[j][3], (long)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (unsigned char)fz_in[j][7], (signed char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((short)fz_in[j][18], (unsigned long)fz_in[j][19], (short)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (signed char)fz_in[j][22], (unsigned char)fz_in[j][23]);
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
