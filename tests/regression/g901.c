/* Genere par scripts/fuzz/gen.py, ne pas editer. */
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
    {0x2798UL, 0x19b83UL, 0xc5e6UL, 0xacd1UL, 0x966aUL, 0x6f7cUL, 0xdd77UL, 0x1e052UL, 0x8e1dUL, 0xd49eUL, 0x80003300UL, 0x1192UL, 0x98ddUL, 0x96d9UL, 0x5ff1UL, 0xb1e4UL, 0x7fffaf8dUL, 0x5375UL, 0xaf00UL, 0x661dUL, 0xffff637cUL, 0x7fff4068UL, 0xee6UL, 0x1e410UL},
    {0x56e0UL, 0xdf70UL, 0x7fff7f29UL, 0x9a5eUL, 0x1b7e0UL, 0x1e765UL, 0x4520UL, 0x7fff3f30UL, 0x70c6UL, 0xf1a2UL, 0x5dc9UL, 0xa740UL, 0x8fa8UL, 0x40aeUL, 0x8000268fUL, 0x32c5UL, 0x95f7UL, 0x7fffe8b8UL, 0x14addUL, 0x18644UL, 0x2fa5UL, 0x670fUL, 0x2424UL, 0xfffff70aUL},
    {0xc3bfUL, 0x2245UL, 0x187f0UL, 0x1d45fUL, 0xe718UL, 0xf3c3UL, 0xffff9a1eUL, 0x10c0UL, 0x9a18UL, 0x14ef4UL, 0xdeaddd30UL, 0x251bUL, 0xd24eUL, 0x90a9UL, 0xdd82UL, 0x1950UL, 0x8d68UL, 0x73b8UL, 0xedebUL, 0x5b21UL, 0x7ffffdd3UL, 0x80008911UL, 0x2e52UL, 0x1f26UL},
    {0xfc4cUL, 0x4ac0UL, 0xfd00UL, 0x7fff9f61UL, 0xbe28UL, 0xaac4UL, 0xb6aaUL, 0xddaUL, 0x3dbfUL, 0xb745UL, 0x8f33UL, 0x64cbUL, 0xe9c4UL, 0xd622UL, 0xe5adUL, 0xf9dcUL, 0xba41UL, 0x1cb23UL, 0x4c70UL, 0x74a8UL, 0x587aUL, 0xf334UL, 0xbc00UL, 0x7fffd45aUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xfba6b74bUL, 0x7c703e0aUL, 0x7f6c455fUL, 0xe015956UL, 0xb8a27b9cUL, 0xace87cc8UL, 0x5410b8d1UL, 0xf42c2a09UL, 0x17f4a119UL, 0xaa920175UL, 0x461afec9UL, 0x504856dUL, 0x58c5e5daUL, 0x4b150187UL, 0x7d04ef6cUL, 0x99f1e29dUL, 0x40b2f261UL, 0xa6a78c1eUL, 0x8ea8a780UL, 0x8f62914UL, 0x720b3d85UL, 0xbfe0acd2UL, 0xae936de3UL, 0x5963a7ebUL, 0xe9583bbcUL, 0x66cb66caUL, 0x1f07e19aUL, 0x84f6136bUL, 0x5031eb0bUL, 0xa94aff5bUL, 0xcdbcb056UL, 0xcc8908bfUL, 0xc02f8343UL, 0xd667245UL, 0x14e1de15UL, 0xe54d36a7UL, 0xa897b350UL, 0x7de8e157UL, 0xe68e04c0UL, 0xea9e61f9UL, 0xa144f994UL, 0x7ed2e301UL, 0x4c96f257UL, 0xb4d8eb67UL, 0x75a79adeUL, 0x92b0c497UL, 0xae89d7e0UL, 0xd19b84eUL},
    {0x4d881fcUL, 0x35d03d2fUL, 0xefbf12e4UL, 0xd75e018eUL, 0x1342eeb1UL, 0x8921ccdUL, 0xc2302092UL, 0x86c704bfUL, 0xd6502081UL, 0x3253627aUL, 0xbc57bceeUL, 0x113a7577UL, 0xde4d837aUL, 0x1683421fUL, 0xe3dc34c4UL, 0xae3227a6UL, 0x8fbf0cfcUL, 0xc678f665UL, 0x5977ba10UL, 0x6b95e3fdUL, 0x78e2a11fUL, 0x5811e278UL, 0xd0b865cUL, 0x853a197aUL, 0xf0a7c4eUL, 0xad1920adUL, 0x3d5a8475UL, 0xf44c7832UL, 0x33539048UL, 0x41798d91UL, 0x133cbde5UL, 0xd404ee0bUL, 0x1069119cUL, 0xed161ad7UL, 0x648f74ddUL, 0xdd0b0772UL, 0x113b5b2cUL, 0x8a47b878UL, 0xd416cc28UL, 0x767b9d30UL, 0xbae0a888UL, 0x276673b8UL, 0x4f38075fUL, 0x9fd753eUL, 0x2041e42fUL, 0x4f01ee7eUL, 0xad89343dUL, 0x2ca98785UL},
    {0x48bfdb44UL, 0xdba1bf94UL, 0x86b649c8UL, 0xf6c1afeeUL, 0xa8405a5fUL, 0x690e4f5fUL, 0x2332a679UL, 0x8c3efd04UL, 0x6efe7ecaUL, 0xe181fa72UL, 0xc0d899a4UL, 0xfdf2897fUL, 0xab3263b3UL, 0xcff9b186UL, 0xe7eb410dUL, 0xf8af94ebUL, 0x74ede366UL, 0xc1e0c3f9UL, 0x75446048UL, 0xb39742cfUL, 0xe0ea2d79UL, 0x63086bccUL, 0x52b4054UL, 0xaadf59f4UL, 0x528659f6UL, 0xa711b60cUL, 0x1521d444UL, 0x51079abaUL, 0x1dd780ceUL, 0x5bf2e507UL, 0xf795fd49UL, 0xa6a5ff8bUL, 0xbe37dc6UL, 0x31b077cbUL, 0x41814c47UL, 0x8087b301UL, 0x2a79e6ffUL, 0xc4e66b9cUL, 0xd7fbfad0UL, 0xc2dd858dUL, 0x3699fe42UL, 0x6e225ee4UL, 0xa6644ee2UL, 0x3f7a369fUL, 0x5e49d950UL, 0x52febf9dUL, 0x2cc90a26UL, 0xdd4560c9UL},
    {0x27a20ceeUL, 0x6f827ce5UL, 0x12847acUL, 0xf92b4b87UL, 0x421a7f18UL, 0xd40ec8deUL, 0x2295e743UL, 0xa27a85cbUL, 0xfe0b7553UL, 0xe5207e07UL, 0x93aa6b42UL, 0x8dfb6e1UL, 0xd9f0b485UL, 0x7e8ad5fbUL, 0x415896a5UL, 0xabea61c7UL, 0xe23670cdUL, 0x311abd47UL, 0x382ffb25UL, 0x1d642168UL, 0x59c2fa5fUL, 0x19fffe21UL, 0xb4007c97UL, 0x1d3b66d7UL, 0x55bf85baUL, 0xd05d1784UL, 0x51feb826UL, 0xdf4194b4UL, 0x477c0d87UL, 0x19bbf6d8UL, 0xa1116bb3UL, 0xa4a2d395UL, 0x3efb4210UL, 0xdb3a3cafUL, 0x672cce0eUL, 0xde007de9UL, 0xea051a5dUL, 0xe28f0026UL, 0xd05caf01UL, 0x91ab2d0UL, 0x2197477fUL, 0xb86d7764UL, 0xe51667eeUL, 0x82ffa3fcUL, 0x91184171UL, 0x2ed3ff85UL, 0x8576db36UL, 0x43db870fUL},
};

static signed char f3(unsigned short a0, unsigned long a1, signed char a2);
static unsigned char f5(unsigned char a0, unsigned long a1, unsigned char a2);

static signed char f3(unsigned short a0, unsigned long a1, signed char a2)
{
    unsigned long v0 = (unsigned long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned char f5(unsigned char a0, unsigned long a1, unsigned char a2)
{
    long v1 = 04660;
    signed char v2 = (signed char)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    return (unsigned char)((unsigned char)((unsigned short)(f3(v1, 0x80000000UL, 128)) | 1) >= (long)(0xffffffffUL));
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
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned short)fz_in[j][9], (unsigned long)fz_in[j][10], (signed char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (unsigned long)fz_in[j][16], (unsigned char)fz_in[j][17]);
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
