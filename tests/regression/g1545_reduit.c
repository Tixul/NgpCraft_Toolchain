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
    {0x7fffd53bUL, 0xe966UL, 0x155cUL, 0x80006254UL, 0x4a40UL, 0x7dd5UL, 0x5661UL, 0xa80fUL, 0x2124UL, 0x7fff4556UL, 0x8000214dUL, 0x4249UL, 0x3e33UL, 0x7fff4e56UL, 0x1413UL, 0x9b67UL, 0x9b27UL, 0x3d71UL, 0x8000b296UL, 0x891fUL, 0x73dbUL, 0x75abUL, 0x3cebUL, 0x1d9a8UL},
    {0x26ddUL, 0x3b73UL, 0xd93fUL, 0xdeadad9dUL, 0x80001328UL, 0xdead39f3UL, 0xdead357bUL, 0xfb00UL, 0xffffd84cUL, 0xdead83deUL, 0xe678UL, 0xa248UL, 0x7fcfUL, 0xf302UL, 0x269aUL, 0x8fb5UL, 0xbedbUL, 0xa6aUL, 0xd573UL, 0x1a879UL, 0x1ca3UL, 0xe0e5UL, 0xf4ddUL, 0xdac9UL},
    {0xdead0417UL, 0x1ee66UL, 0xf7ddUL, 0xccd4UL, 0xbcf9UL, 0x8706UL, 0xb99dUL, 0xf757UL, 0xc908UL, 0xc489UL, 0x8000063eUL, 0x7694UL, 0xc068UL, 0x7fff49acUL, 0xdead277bUL, 0x9148UL, 0x21c0UL, 0x934cUL, 0x11b47UL, 0x7fff5bb2UL, 0xdead1c01UL, 0x45d4UL, 0x19c5UL, 0x876UL},
    {0xffff38deUL, 0xdeadac5aUL, 0xb978UL, 0x3628UL, 0x8759UL, 0x1a4f6UL, 0xdeadc4e0UL, 0x82d2UL, 0xa24dUL, 0xdead2f86UL, 0xdeadb85cUL, 0x7fff663dUL, 0xe084UL, 0xbd05UL, 0xbafcUL, 0x7fffee9aUL, 0x7fff45a2UL, 0xffff1aceUL, 0xcb28UL, 0xdead3476UL, 0x373cUL, 0x8000e9fcUL, 0x7e2eUL, 0xdead86d0UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xcfb9946eUL, 0xfc19967aUL, 0x589ee73cUL, 0xc9a0cc22UL, 0x9a8d1ee3UL, 0xdc568c74UL, 0x5a28fabaUL, 0x2628cb1bUL, 0xe51f1b5cUL, 0xdf6ecbf9UL, 0xc1061d1cUL, 0x5930646cUL, 0xd45537e2UL, 0xc7ade97fUL, 0xa59ee02eUL, 0x43854b69UL, 0xa92883a7UL, 0x6b453fUL, 0xf05afddUL, 0xc016e41UL, 0xc3d65326UL, 0x7fc40f0fUL, 0x1116d68cUL, 0x8dc24308UL, 0xb24d748fUL, 0xaaaf2585UL, 0x29e89f5bUL, 0x469c65d7UL, 0xddf8727dUL, 0x786c4854UL, 0xebd080e2UL, 0xb91fa3d1UL, 0x3446dd30UL, 0xaf716666UL, 0x2fe5b9f6UL, 0x853e6690UL, 0x34abfeb8UL, 0x3900f22UL, 0x48e830b0UL, 0x9aabddbfUL, 0x5bcc11ffUL, 0xced2e6fdUL, 0x9ae5306UL, 0xf3305c83UL, 0x5b01e0a5UL, 0x15a07b8UL, 0x9c28e8b8UL, 0x77a2e1ceUL},
    {0x8167915eUL, 0x9fd9c420UL, 0xbd3847caUL, 0xd1bb5f3bUL, 0xedd016e5UL, 0xe53b9f88UL, 0x6f98c87UL, 0x9a00042bUL, 0xe231bd61UL, 0x9ae957cdUL, 0x9475ebf9UL, 0x53ff868eUL, 0x5a3af767UL, 0xebea6d3aUL, 0x4db19ec4UL, 0xf651487cUL, 0xdfab373eUL, 0x10d6e25dUL, 0x381dae07UL, 0xb64cac8fUL, 0x35b12df0UL, 0xb24b9079UL, 0x64492820UL, 0x51f5e87dUL, 0xc931be0aUL, 0x26047182UL, 0xa875cfbdUL, 0x6048a168UL, 0x45fd8bb2UL, 0x657f7efeUL, 0xb4acdaf3UL, 0xca7c889eUL, 0xe9d82832UL, 0x58fff69UL, 0xf8027d62UL, 0x47fd5227UL, 0x249116b3UL, 0x2c7c0a33UL, 0xd48cdca5UL, 0x3a67f89fUL, 0x54e22becUL, 0x4271d6deUL, 0x5a51c79fUL, 0x1a961770UL, 0x9e07b75dUL, 0x9064692bUL, 0x490ed58bUL, 0x21d41bafUL},
    {0x9c69e1b1UL, 0xbc8589b8UL, 0x907b3059UL, 0x9c150d01UL, 0xd71bfb62UL, 0xa933c027UL, 0x65271adcUL, 0x3cfc37bcUL, 0x6f92b18fUL, 0xb807cdaUL, 0xd2664122UL, 0x7184cc37UL, 0x9b845f71UL, 0x697ff7bdUL, 0xa5ccd1b1UL, 0x27f9e2b4UL, 0x86f9d6f0UL, 0xdd2a8479UL, 0xc4227e98UL, 0xb7c3d1bcUL, 0x67be9287UL, 0x6a7c0bb0UL, 0xdaa79c9eUL, 0xb59bc031UL, 0x951e505dUL, 0xcf7c2a47UL, 0x6fe087e5UL, 0x6b22c3beUL, 0x42d802c7UL, 0xecbb0baUL, 0x24ea674UL, 0xd743abddUL, 0xc62bd6abUL, 0x7dfe7feaUL, 0x70e49a5eUL, 0xc5ca4f61UL, 0x4583c87dUL, 0x7c9480c1UL, 0x49804fa2UL, 0x7142218bUL, 0xfd16bc87UL, 0x1d99f644UL, 0x826d1dUL, 0x8129825aUL, 0x86c3a1f2UL, 0x87da02e5UL, 0x598c98d5UL, 0xc58f2aaeUL},
    {0x3c8adc25UL, 0xab2aa854UL, 0x4257a847UL, 0x73a95387UL, 0xf8de6c40UL, 0x7138ad5UL, 0xca39c293UL, 0x28e2189aUL, 0x67722eb3UL, 0x3c5662b0UL, 0xeabe740eUL, 0xb7bfa73eUL, 0x45b21b99UL, 0xb1cc1455UL, 0xbed350d4UL, 0x55b13be9UL, 0x18f3fc42UL, 0x2c8cad61UL, 0xf6b2b3d3UL, 0x94d87a09UL, 0xead114bcUL, 0x804d0532UL, 0xd0a44f1cUL, 0x3e010d88UL, 0x3641655UL, 0xc599e14eUL, 0xa60a0d80UL, 0x848cd472UL, 0xb1c9a949UL, 0x6ee4301eUL, 0x70d35d7bUL, 0x6ef00a90UL, 0x62b3e199UL, 0x73b1dffUL, 0x5c112UL, 0x3a741a60UL, 0x6a046376UL, 0x82894fbUL, 0x7889b9bfUL, 0x1d6258edUL, 0xa8c5a834UL, 0xc6badb51UL, 0x46e2bf8dUL, 0xd143b2a7UL, 0x336dfe0bUL, 0xb6475530UL, 0xe6500291UL, 0x587aef8UL},
};

static signed char f0(unsigned short a0, signed char a1, signed char a2);
static signed char f1(unsigned long a0, signed char a1, unsigned short a2);

static signed char f0(unsigned short a0, signed char a1, signed char a2)
{
    unsigned char i1, i2, i3, i4;
    return 01;
}

static signed char f1(unsigned long a0, signed char a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)0xffffffffUL;
    unsigned long v1 = 00;
    long v2 = (long)0x7fffffffUL;
    long v3 = (long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    if ((f0(g_s8[0], g_u32[1], 0)) & 15) {
        t_u32[(t_s8[0 & 3]) & 3] = (unsigned long)(((unsigned long)(1) ^ (unsigned long)(*p_u32)) && (g_u32[1]));
        for (i2 = 0; i2 < 1; i2++) {
            g_s32[0] = (long)(((unsigned short)(v1) << ((*p_u32) & 15)) || ((unsigned char)(g_u32[0]) | 1));
        }
    } else {
        (*p_u16) = (unsigned short)(((unsigned short)(v0) >> ((v3) & 15)) ? ((unsigned char)(v2) + (unsigned char)(0)) : 0);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (signed char)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (signed char)fz_in[j][4], (unsigned short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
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
