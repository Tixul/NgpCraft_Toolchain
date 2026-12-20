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
    {0x13e6eUL, 0x5139UL, 0x22aUL, 0x22efUL, 0x5ed2UL, 0x2c3aUL, 0xf34eUL, 0xffff9c72UL, 0xeebaUL, 0xf711UL, 0xadb1UL, 0xffff5c81UL, 0x4079UL, 0xebd0UL, 0x7dabUL, 0x848dUL, 0x28eeUL, 0x28ccUL, 0xffffe9daUL, 0xe3caUL, 0x4daUL, 0x72dcUL, 0x7fff7a9cUL, 0xee4cUL},
    {0x335eUL, 0x8000e2fdUL, 0xffff1fd6UL, 0x7326UL, 0x11286UL, 0x11fecUL, 0xd4d6UL, 0x8000fdffUL, 0xd0f6UL, 0x3842UL, 0xd9d8UL, 0xf6f0UL, 0x9d3cUL, 0x748aUL, 0xf371UL, 0xb97dUL, 0xd472UL, 0x59e3UL, 0x80004743UL, 0xc1fdUL, 0xffffffdfUL, 0x17098UL, 0x49ddUL, 0xe227UL},
    {0x859dUL, 0xe33dUL, 0xf834UL, 0xc158UL, 0x3e03UL, 0x58a2UL, 0x9cc3UL, 0x8f3aUL, 0x4c16UL, 0x1e11cUL, 0xd018UL, 0x57ddUL, 0x8fe6UL, 0x5aaUL, 0x90fdUL, 0xc150UL, 0x5fe0UL, 0x1b354UL, 0x3338UL, 0x5b6fUL, 0xc01eUL, 0x32b1UL, 0x192a8UL, 0xd58aUL},
    {0xb563UL, 0xf3eeUL, 0xf318UL, 0x56c1UL, 0xf681UL, 0x8f80UL, 0x14a8aUL, 0xffff8705UL, 0xdead3e6dUL, 0x92b5UL, 0xd28aUL, 0x7baUL, 0x5484UL, 0x3fbaUL, 0x7d71UL, 0x14940UL, 0x2545UL, 0x98edUL, 0x191afUL, 0xc13cUL, 0xdeadd81fUL, 0xfea4UL, 0x1ed2UL, 0xdead7dd8UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x4a70505cUL, 0x46f68b85UL, 0x711b2ba6UL, 0xc8b24cbcUL, 0x7ba1eac8UL, 0x97e579f5UL, 0x44bcea8bUL, 0x8e05043dUL, 0x799f9e20UL, 0x6f01af6bUL, 0xbcd12e63UL, 0x52f96d83UL, 0x75a83a15UL, 0xf5488443UL, 0x9b2a92e4UL, 0x6ba7f8e6UL, 0x7df266f6UL, 0xb2f84afdUL, 0x4dd8921UL, 0x4f02612cUL, 0x56e97e19UL, 0xb50df9a7UL, 0x983a9389UL, 0xb8c29af1UL, 0x229a50b6UL, 0x96cf0c25UL, 0xbae87e73UL, 0xe4756713UL, 0xd9d3fe03UL, 0xb074ba9fUL, 0x17c7a74dUL, 0x9e1a1cUL, 0x277119b5UL, 0x6642d8a5UL, 0x953d203bUL, 0x63b61c8cUL, 0x38dd4f81UL, 0x4fac3e8cUL, 0x66854dffUL, 0x668a4015UL, 0x48878372UL, 0x2a22a746UL, 0x6f965e43UL, 0xf8ba96e4UL, 0x6e3ae830UL, 0xffcc0ed4UL, 0xb546319bUL, 0xcfdc5b95UL},
    {0xba1a9931UL, 0x9d127017UL, 0x3181a7cfUL, 0x73b2698aUL, 0x761c6690UL, 0xf81997abUL, 0x3f9d7355UL, 0x9bb530ddUL, 0x913da2a1UL, 0x658df301UL, 0x7c15ffeUL, 0xd3f8a069UL, 0x6b37321UL, 0x2357acd8UL, 0x319283a4UL, 0xd9ce34e3UL, 0x7332280cUL, 0xa60199fUL, 0xc00b8277UL, 0x72e87fdfUL, 0x37592b2UL, 0x5bac27e6UL, 0x9b66332aUL, 0xe43acc09UL, 0x43249a1bUL, 0x592303b6UL, 0x4d431f87UL, 0x442ef74eUL, 0x7b68ff5cUL, 0xb0f6e389UL, 0xb456b3cfUL, 0x92ff464fUL, 0x2c1ec540UL, 0x176a49a8UL, 0x900a3c39UL, 0x9ad50c5eUL, 0x40c4e7aUL, 0xe40274cUL, 0xb233a6f7UL, 0x85591353UL, 0x2047ab46UL, 0x2dbddf23UL, 0x20c88461UL, 0x168e859UL, 0x6df83a1dUL, 0x67cedb0eUL, 0x8390a449UL, 0x6396e933UL},
    {0xf495d404UL, 0xc7240e18UL, 0xb042b159UL, 0xe507daddUL, 0x51226595UL, 0x1bad661fUL, 0xef08aceUL, 0xc23aef04UL, 0x21dd4dc8UL, 0x712697f3UL, 0x57c7d22dUL, 0x99a24ff6UL, 0x26a1c518UL, 0xa11551a4UL, 0x8dcf3bfeUL, 0x7ef0ab11UL, 0x1eff2000UL, 0xb1bb3499UL, 0xad9e8ff6UL, 0x5a9a6011UL, 0x293c133bUL, 0x8180d00fUL, 0xbfbb84a9UL, 0xfa586bdfUL, 0x89d99d3bUL, 0x31642e13UL, 0x77a0154fUL, 0xdc35680fUL, 0x2906cd8dUL, 0x75ddfc0dUL, 0xe8366dfcUL, 0x52893f74UL, 0xae8940c6UL, 0xf1ba132dUL, 0xa353c99cUL, 0x48d0803dUL, 0x6b4b794eUL, 0x70260dabUL, 0x5032c0a2UL, 0xba08181cUL, 0xe0f45839UL, 0x1754264cUL, 0x57694377UL, 0x4a7f2c28UL, 0x9ee9fc5fUL, 0x45740e34UL, 0xb8466da4UL, 0x64c9bf4fUL},
    {0xd1fc5ad4UL, 0x35566438UL, 0xa8bc9696UL, 0x7d32910cUL, 0x90c90b39UL, 0xc2b82bdaUL, 0x9e061937UL, 0xd30ed31aUL, 0x60dbc0f3UL, 0x3d7be650UL, 0x6da9019dUL, 0x602dd977UL, 0xef380564UL, 0x5bf37337UL, 0x6a767344UL, 0xc56d22f4UL, 0xac6d5932UL, 0xd28f83faUL, 0x85e5cd51UL, 0x9ab0fb9dUL, 0xbe6a160UL, 0x2f9f0d55UL, 0xff50f30fUL, 0xfbbf3913UL, 0xf8d3d589UL, 0x833a5c99UL, 0xb339248aUL, 0x682f3a5bUL, 0x477f172bUL, 0x26262859UL, 0x86eb8ecdUL, 0xe97bbbceUL, 0x8c99e294UL, 0xaeb7634UL, 0xac0847e7UL, 0x5929a2e1UL, 0xc8ddfe0dUL, 0x4b327cc7UL, 0xcdfe63c1UL, 0x92dae200UL, 0x34b22746UL, 0xc43e2e63UL, 0xb3d5b36bUL, 0x34351c8cUL, 0xfbe5a6c0UL, 0x2f706d74UL, 0xe7670dbdUL, 0xdceaa7abUL},
};

static unsigned long f0(long a0, unsigned long a1, signed char a2);

static unsigned long f0(long a0, unsigned long a1, signed char a2)
{
    long v0 = (long)0xffffU;
    short v1 = (short)0x8000U;
    long v2 = 0256;
    unsigned short v3 = (unsigned short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 5; i1++) {
    }
    t_s8[(a2) & 3] = (signed char)((unsigned char)(g_s32[2]) - (unsigned char)((*p_u32) & 7));
    for (i1 = 0; i1 < 5; i1++) {
        if (v0) {
            (*p_u8) = (unsigned char)(t_s8[0 & 3]);
        } else {
            v2 = (long)((t_s8[(*p_u32) & 3]) & 7);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (unsigned long)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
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
