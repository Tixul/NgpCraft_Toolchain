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
    {0x9505UL, 0xe094UL, 0x16321UL, 0xc80dUL, 0x1108UL, 0x2787UL, 0x3eebUL, 0xf994UL, 0xa456UL, 0xeaa6UL, 0x4121UL, 0x2583UL, 0x7fffb583UL, 0x4262UL, 0x36d0UL, 0xdeadc440UL, 0x3716UL, 0x118c4UL, 0x1c669UL, 0x23b8UL, 0xb270UL, 0x837fUL, 0xc570UL, 0x5cc2UL},
    {0x29fdUL, 0x8000064fUL, 0x6f01UL, 0xbc27UL, 0xffff4caeUL, 0xdead9a67UL, 0xaef3UL, 0x101dUL, 0x14dbeUL, 0x56cbUL, 0x8000ee4fUL, 0xffffa51bUL, 0xdead1d37UL, 0x2920UL, 0x639fUL, 0x35e5UL, 0x4760UL, 0x2c9fUL, 0x1661bUL, 0x8fe8UL, 0xffacUL, 0xbdbcUL, 0x10b6cUL, 0x8684UL},
    {0x6083UL, 0xba9bUL, 0x76f8UL, 0x7fff9b29UL, 0x53e9UL, 0xffff69b9UL, 0x1d007UL, 0x2870UL, 0xb833UL, 0x3453UL, 0x8287UL, 0x1ba3cUL, 0xffffcaefUL, 0xf79UL, 0x7fff883bUL, 0x3f6fUL, 0x4deUL, 0x8000cf18UL, 0xc2ceUL, 0xd6aUL, 0xa37bUL, 0xffff30c6UL, 0xc5a8UL, 0xaf37UL},
    {0xdead0dcdUL, 0x7fffdf7bUL, 0x1c85UL, 0x7d14UL, 0x640UL, 0xd66fUL, 0x11e88UL, 0xf514UL, 0x7fffd2e2UL, 0x8ea9UL, 0x800019b7UL, 0x8000a9d5UL, 0x6aUL, 0x11bUL, 0xc3e8UL, 0xf07UL, 0x1834UL, 0xf481UL, 0x4d74UL, 0x7fffe248UL, 0xaf41UL, 0x4a59UL, 0x15d09UL, 0x74a2UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xbb74882eUL, 0xaa975f13UL, 0x176595cfUL, 0x3090efcaUL, 0x72f6f706UL, 0xa921077eUL, 0xda5a3ac0UL, 0xef84443aUL, 0xd3a35f00UL, 0x29a23072UL, 0x9c051bbdUL, 0x5de64e99UL, 0x4c700b1bUL, 0x93887d4eUL, 0xde4064d7UL, 0xdd376c26UL, 0xb0fefeb1UL, 0x30693f65UL, 0x4f8ac734UL, 0x86c34c85UL, 0xf5f79252UL, 0xce802607UL, 0x7b224c01UL, 0xecd2a1caUL, 0x22adba0bUL, 0xbd693672UL, 0xdc911078UL, 0xf563fb5fUL, 0x11effb4bUL, 0x9af62e3fUL, 0x5380c981UL, 0x851af031UL, 0xa86bc50fUL, 0x90dc7ee6UL, 0xc6c70d56UL, 0xaca40f74UL, 0xfad90240UL, 0xf54e8e70UL, 0x275848aUL, 0xe9db479dUL, 0x5add95f4UL, 0xfc32c9beUL, 0xc0235eb4UL, 0xc2697a95UL, 0xad7cd65aUL, 0x883fb42UL, 0x2cbfa4f4UL, 0xb08d567bUL},
    {0xf067456eUL, 0xef785581UL, 0x94fb072fUL, 0xc38af44aUL, 0x91baabbbUL, 0x4520600dUL, 0x62ad7c5dUL, 0x44268c0UL, 0xec472fceUL, 0xe03e9b51UL, 0x28aeaa7aUL, 0x1ba77133UL, 0x647dc313UL, 0x64f2b738UL, 0x4973b742UL, 0x1b011db0UL, 0xae019ac0UL, 0x561249e5UL, 0xe382024bUL, 0xb37d5b19UL, 0xed7c035UL, 0xa75d3d01UL, 0x7b30ab3eUL, 0xd240884dUL, 0xbcee21f5UL, 0x4957fd6bUL, 0x35f7f99bUL, 0x75aae185UL, 0x51bec250UL, 0x8b88dbaaUL, 0xfe42ec0UL, 0xd9a4ebd7UL, 0x28e25c35UL, 0x91ab351fUL, 0x80e03433UL, 0x26fab16dUL, 0x75a2ac3fUL, 0xca75b84UL, 0xc9e27fd9UL, 0x997b07d9UL, 0x2961c7e1UL, 0xa0aff633UL, 0xde5f354fUL, 0x445873ceUL, 0x3b3b76e8UL, 0x9d555d6fUL, 0x2e24a17dUL, 0x90820091UL},
    {0x1f59537dUL, 0xa50ee21bUL, 0xa56eed7aUL, 0x1409d11UL, 0x7b38685UL, 0xcab5fbfdUL, 0x1d9e0cd2UL, 0xc0d4cf08UL, 0x9a39d1dfUL, 0x5108dc56UL, 0xc6bc3fbbUL, 0x51567b6UL, 0x68de672fUL, 0x32cd4accUL, 0x67883c8dUL, 0x69ceb274UL, 0x7aed4fdcUL, 0x1249497dUL, 0x745276cfUL, 0x3d28b6b9UL, 0x47ca2f50UL, 0x3f7637f7UL, 0xbd841320UL, 0x20bfe4eeUL, 0x72bfabadUL, 0xe6b9d6f5UL, 0xdbdc91b0UL, 0x80a52adaUL, 0x74bd7e33UL, 0x4c283e47UL, 0x94fb9887UL, 0x35472aa4UL, 0x29aeae12UL, 0x371f86f3UL, 0x3565841dUL, 0x318b014eUL, 0xa391f564UL, 0x31dd2c3cUL, 0x5a9f3edcUL, 0x15e93b21UL, 0xd118d529UL, 0xe57aaf73UL, 0x3238e723UL, 0x3fed8bafUL, 0x4571a74bUL, 0x52153288UL, 0x37481aebUL, 0xbb70e4fUL},
    {0xfe68dd0aUL, 0xdc7fef56UL, 0x83aeebbcUL, 0x9c77c4deUL, 0xd8221d32UL, 0xff817655UL, 0x23e15638UL, 0xaca5a43cUL, 0x75d03a03UL, 0xd0a253ecUL, 0xe3f2b7deUL, 0xedc0fee8UL, 0x32a37aabUL, 0xece53d3aUL, 0x790a2c2fUL, 0xd7448be1UL, 0xfa1dd4cdUL, 0x1f4e0474UL, 0x5d5a41ceUL, 0x8b72dd5bUL, 0x28ed47f4UL, 0x506473abUL, 0x54848c10UL, 0x1db0d772UL, 0xcb979d0bUL, 0x93fdcd47UL, 0x45cbc40cUL, 0x9ed9aebUL, 0x75f40313UL, 0x475e28c8UL, 0x53d64e9bUL, 0x36715baaUL, 0xedb7e670UL, 0xa07b7163UL, 0x73746026UL, 0x36bacadeUL, 0x3bae7b30UL, 0xa0c3d217UL, 0x48d74ac6UL, 0xf679d3aaUL, 0x39edb685UL, 0xfd3d8ea5UL, 0x84aafef7UL, 0xd61b32d1UL, 0x16d91b22UL, 0x4762e71cUL, 0x75dc35e1UL, 0xc34796e3UL},
};

static unsigned char f1(unsigned char a0, short a1, unsigned long a2);

static unsigned char f1(unsigned char a0, short a1, unsigned long a2)
{
    short v0 = (short)0x12345UL;
    short v2 = (short)0xdeadbeefUL;
    long v3 = 03;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        g_u32[3] = (unsigned long)((unsigned short)((unsigned char)(g_s16[1]) - (unsigned char)((unsigned char)(*p_u32) | 1)) * (unsigned short)((unsigned char)(v3) ^ (unsigned char)(t_u8[(v3) & 3])));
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
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned char)fz_in[j][3], (short)fz_in[j][4], (unsigned long)fz_in[j][5]);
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
