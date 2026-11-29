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
    {0x23e4UL, 0x58b3UL, 0x46a1UL, 0xf7e7UL, 0x7fff11e9UL, 0x1826fUL, 0x2e82UL, 0x56d0UL, 0x6e4fUL, 0xe57eUL, 0x10e7UL, 0xbe91UL, 0x258UL, 0x8bd6UL, 0xfc54UL, 0x649fUL, 0x6508UL, 0xffff7841UL, 0xdead5f70UL, 0xd821UL, 0x54f2UL, 0xdeade5f7UL, 0x872fUL, 0xdeadd6beUL},
    {0x9cfbUL, 0x9eccUL, 0x3b9UL, 0xfffff1f6UL, 0x7fffbb8bUL, 0xfe94UL, 0x7fffe886UL, 0x17329UL, 0xe3a8UL, 0xffff90b4UL, 0x3993UL, 0xa5d0UL, 0xa494UL, 0x160e8UL, 0xde79UL, 0xdeadfc1dUL, 0x7fff531bUL, 0xa8b7UL, 0x192d8UL, 0xda68UL, 0x7a0fUL, 0x939UL, 0xbaebUL, 0x1e5UL},
    {0x3c6eUL, 0x28dfUL, 0x8402UL, 0x8000ff56UL, 0xe88dUL, 0x142eUL, 0x16973UL, 0x800012cfUL, 0x8e6aUL, 0xdead1353UL, 0xba77UL, 0x7ffff811UL, 0x1973UL, 0xffff6d5eUL, 0x478fUL, 0xc38aUL, 0xabafUL, 0xf553UL, 0xdad2UL, 0xc8d6UL, 0xa918UL, 0x80007952UL, 0xe547UL, 0xd77dUL},
    {0x6c1UL, 0xe356UL, 0x208aUL, 0xe236UL, 0x1ca21UL, 0x12c34UL, 0x86fUL, 0xd668UL, 0x614fUL, 0x628cUL, 0xbb4UL, 0xf892UL, 0xb938UL, 0x4b94UL, 0x1a0dUL, 0x378cUL, 0x5b42UL, 0xcceUL, 0xffff26beUL, 0xb7deUL, 0x9cd8UL, 0x3567UL, 0x3c6aUL, 0x18b0UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x1fc88748UL, 0x5f5169c7UL, 0x1d65300fUL, 0x44ee14d2UL, 0x575fc330UL, 0x7877c236UL, 0x71ce114dUL, 0xaec1d29aUL, 0x6592c46UL, 0xac1dcfeeUL, 0xcdde9b35UL, 0x3f70abe7UL, 0xe0a8eeeeUL, 0xd4e4b854UL, 0x7e0e7c5eUL, 0x1e34da98UL, 0xb88e5fe2UL, 0x560ef4a7UL, 0xce7c8c50UL, 0xaf5cf63fUL, 0xa482a84UL, 0x92754677UL, 0xc026f739UL, 0x2f1e3ab2UL, 0x527b5b97UL, 0xe4f83802UL, 0x37b54d32UL, 0x2d0ae9a3UL, 0xffe3271dUL, 0x7d10dc48UL, 0xa06f4b33UL, 0xf4bd492bUL, 0xa24548acUL, 0x9ade8525UL, 0x8c1c96eaUL, 0xf5d143eUL, 0xd4d1df18UL, 0x143d76bUL, 0xab8331dcUL, 0x1e317ea3UL, 0x6da92bb9UL, 0xdf10da68UL, 0x44559104UL, 0xb0736a8bUL, 0x2646a8d1UL, 0x8a6b8eb4UL, 0xfd5ee601UL, 0x7a7c0352UL},
    {0x34459825UL, 0x16dbcf3eUL, 0xb74a1ca3UL, 0xb1ec24UL, 0x4ba15706UL, 0x58da381UL, 0xfe251c4bUL, 0x8be19133UL, 0x5ebab2b2UL, 0x26b8a563UL, 0x3f7ef5e3UL, 0xf64e46fbUL, 0x902850eeUL, 0x16a910b5UL, 0xf4e888daUL, 0xb17dfa1bUL, 0x91de1fc4UL, 0xb7a1b40cUL, 0x3855fb45UL, 0xc0f10747UL, 0x643d1a6cUL, 0xdbd4e7e5UL, 0xe5339266UL, 0x4e76e97UL, 0xd41a4656UL, 0xa62d2b10UL, 0xe5c977feUL, 0xea5573c3UL, 0x816411e0UL, 0x8b94a93fUL, 0x94ca8367UL, 0xa5ef2c69UL, 0x42bd88a0UL, 0x14def361UL, 0x1f6107b9UL, 0x551776bbUL, 0x79b1ebadUL, 0x25e5dc40UL, 0x346b1b8eUL, 0xd12519b1UL, 0x953aeb88UL, 0x3781e9b8UL, 0xfbcf581eUL, 0x936e98e0UL, 0x174e38b8UL, 0x5b46e11bUL, 0x7e8f90d5UL, 0x8fc27fbUL},
    {0x253a7185UL, 0xa50d2b47UL, 0xaee0e6b0UL, 0xa863996bUL, 0x926a3c1bUL, 0x7c99cc5eUL, 0x5212ac7bUL, 0xadf4192bUL, 0xec7cceb5UL, 0xec09dca5UL, 0xd5de8718UL, 0xd2c6411eUL, 0x5a3cf240UL, 0x6832e7f4UL, 0xf4550e13UL, 0xe80f51b1UL, 0x433dc769UL, 0x21188daeUL, 0x7019a290UL, 0xb66d9ae5UL, 0x8e94bd5eUL, 0xbb2d48e6UL, 0x1b7a517UL, 0x37938721UL, 0xaf88388eUL, 0x3175ba95UL, 0xbfb17356UL, 0x1625ec35UL, 0xab8eaa8cUL, 0xa040f9beUL, 0x228ba0ebUL, 0x307a5fdaUL, 0x8980a613UL, 0x50fff71aUL, 0x6d279b65UL, 0xfd5445c9UL, 0x746203bcUL, 0x47c4c854UL, 0xd8c590acUL, 0xd83a5419UL, 0x6a0cccd2UL, 0xf30e7e95UL, 0xb8d0e2f8UL, 0x20f760c6UL, 0x3c30b894UL, 0xcc66d1c0UL, 0xadca5758UL, 0xe993e23UL},
    {0x68b06601UL, 0xafd9ab90UL, 0xc2d2ea03UL, 0x2f5e587bUL, 0x42a2e605UL, 0x88b3a77fUL, 0x277f27a8UL, 0x8a9afc19UL, 0x8f764598UL, 0x7e3ea3f6UL, 0xe696c46cUL, 0x69afedc5UL, 0xe3b1c9bUL, 0xfd1fe1dbUL, 0xb7c2fc4cUL, 0x77974035UL, 0xd02102ecUL, 0xec118dd0UL, 0xe1a8d627UL, 0x54c144b6UL, 0x4c4329abUL, 0x9aa3f006UL, 0x3ab59c1bUL, 0xa83bb71fUL, 0x472a6752UL, 0x723d174bUL, 0xd0d58129UL, 0x4d185d4fUL, 0xe43e716cUL, 0xb5b93cb7UL, 0x4741c7e3UL, 0xcb9e3d8dUL, 0xee65390cUL, 0x512d759bUL, 0x45840457UL, 0xc4d65d6bUL, 0xdc4a00e5UL, 0xa23f9dafUL, 0x4c2cb251UL, 0xee42d869UL, 0xda2bfc81UL, 0x502e0cc7UL, 0xd8342cd2UL, 0x64691358UL, 0x705a1930UL, 0x82a7c4efUL, 0x2adbb197UL, 0x14057240UL},
};

static unsigned short f3(unsigned long a0, signed char a1, unsigned long a2);

static unsigned short f3(unsigned long a0, signed char a1, unsigned long a2)
{
    unsigned short v0 = (unsigned short)0xdeadbeefUL;
    long v1 = 1128;
    unsigned long v2 = (unsigned long)0x8000U;
    unsigned char i1, i2, i3, i4;
    g_u8[2] = (unsigned char)((00 - (unsigned short)(a0)) && ((unsigned long)(t_s8[((unsigned long)(a2) + (unsigned long)(t_s16[(a1) & 3])) & 3]) - (unsigned long)(v0)));
    if (00 ^ 00) {
        a0 = (unsigned long)(00 >> (((unsigned short)(7) >= (unsigned char)(*p_u32)) & 15));
    } else {
    }
    t_u32[(*p_u16) & 3] ^= (unsigned long)(v2);
    return (unsigned short)(v1);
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
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (signed char)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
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
