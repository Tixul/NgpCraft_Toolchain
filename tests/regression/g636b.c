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
    {0x6f62UL, 0x8000bed4UL, 0xc0c6UL, 0x512bUL, 0x481UL, 0xb95dUL, 0x2f73UL, 0xedf0UL, 0xbffcUL, 0x2da0UL, 0x1a467UL, 0xa02dUL, 0xa04dUL, 0xffffeaffUL, 0xf17UL, 0x84e4UL, 0x8000261fUL, 0xa5cdUL, 0x23dfUL, 0xdf02UL, 0x9e02UL, 0xe693UL, 0x7fff8f42UL, 0x897fUL},
    {0x7e77UL, 0x8c83UL, 0x345cUL, 0xea13UL, 0xdead3108UL, 0x80002b0eUL, 0x7085UL, 0x12bb5UL, 0xf6d5UL, 0x7fff59a4UL, 0x27acUL, 0x6109UL, 0xffff891eUL, 0xd432UL, 0x80000318UL, 0x17e52UL, 0x6520UL, 0x7fff2d2eUL, 0xf085UL, 0xb593UL, 0xd092UL, 0xb834UL, 0xffff96caUL, 0x17955UL},
    {0xf6d2UL, 0x1765UL, 0x80003743UL, 0x17c4fUL, 0xc3c2UL, 0xf1c2UL, 0x821aUL, 0xfabfUL, 0x1d5dUL, 0xf38cUL, 0x882UL, 0x896dUL, 0x4ba3UL, 0x31cfUL, 0x8000527bUL, 0x80004e87UL, 0xf9b5UL, 0x2f1bUL, 0xf162UL, 0x49efUL, 0x9a86UL, 0xa170UL, 0x13b1eUL, 0xffff6cfaUL},
    {0x69f0UL, 0x7fff7795UL, 0xeaa6UL, 0xffff2fc7UL, 0x8c98UL, 0x17ca7UL, 0xffff06feUL, 0x7c21UL, 0x255bUL, 0x1dd0UL, 0xf2aUL, 0x9780UL, 0x1e68UL, 0xdead3e25UL, 0x1bf57UL, 0x16ef3UL, 0x8172UL, 0x15d50UL, 0x7fff84aeUL, 0x8000a631UL, 0xebccUL, 0xdead0659UL, 0xffffcc11UL, 0x9d15UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x92d59166UL, 0xa01dc636UL, 0xebff5e4bUL, 0x1d0a2387UL, 0xf2b6eb63UL, 0x5be94b27UL, 0x6bf72076UL, 0x68c0344fUL, 0x97ccc0bfUL, 0x13ce54b7UL, 0x9da8d97fUL, 0x68ba3ae4UL, 0x3e7cdae1UL, 0xbfc3a879UL, 0x3d6f2c1dUL, 0xc9f2d913UL, 0xf1d49cf5UL, 0x8f25990eUL, 0x6e250648UL, 0xe0588b20UL, 0xf71c3c3aUL, 0x8e67977fUL, 0xdb4350deUL, 0x902f79d5UL, 0xde7acd65UL, 0xc6e1370UL, 0x71770837UL, 0xd9281154UL, 0x55f78fdeUL, 0x58fe53bcUL, 0xcb71e83fUL, 0x6e1aa9d0UL, 0x8f705480UL, 0x5a9670cfUL, 0xda8fe811UL, 0x9e4ce197UL, 0x9281d1faUL, 0x2492518bUL, 0xb663be37UL, 0x4b0da041UL, 0xf28774eaUL, 0x23bd364UL, 0x7872c403UL, 0xb1f7febdUL, 0x9aae4c1eUL, 0x85e176e9UL, 0x61ec81c0UL, 0xde93a82bUL},
    {0x1841b545UL, 0x7e9134fbUL, 0xff71f89cUL, 0x9ff1f68fUL, 0x4d23be41UL, 0x7f22068aUL, 0x4e0d01adUL, 0x2531f8a0UL, 0x7b11b7bcUL, 0x8de38278UL, 0x4ea4075fUL, 0xe5d958afUL, 0x3384cde4UL, 0xd806350UL, 0x2a704f7cUL, 0xf084700bUL, 0x51120325UL, 0x5c74225eUL, 0x7433b53eUL, 0x6cde7415UL, 0x43bb0039UL, 0xef352772UL, 0x49bdd653UL, 0xe038ade8UL, 0x588cc925UL, 0x5c9e613aUL, 0xe5903780UL, 0x3f581e6cUL, 0xb6e8c5a5UL, 0x64476a50UL, 0xe9c5ab40UL, 0x4462d54UL, 0x6ad12629UL, 0x3f8aee6fUL, 0xa4141606UL, 0x8da4c2baUL, 0xdef40d06UL, 0x1b746394UL, 0x88e7d7c7UL, 0xd0988d31UL, 0xb7832277UL, 0x41415881UL, 0xd323918fUL, 0xf171b47aUL, 0x9f9e1be6UL, 0x8e355216UL, 0x51b77f37UL, 0x64d26b5fUL},
    {0x37df4b69UL, 0x173ef381UL, 0xecefa107UL, 0x8f6473eaUL, 0x4c172522UL, 0x7029b943UL, 0x446f34dfUL, 0x90bb2404UL, 0x9e89335aUL, 0x795f2512UL, 0xc55bb991UL, 0x4878a269UL, 0xded494b6UL, 0xd1aca16bUL, 0x8d1bafcfUL, 0x76b66996UL, 0x89837d1fUL, 0x53960408UL, 0x86476edeUL, 0xea594367UL, 0x5cf6317fUL, 0xc79802e7UL, 0xa6e31581UL, 0x9af3e9fcUL, 0x6e3019dbUL, 0xd25fca5dUL, 0x6ddfea47UL, 0x2e45c892UL, 0x2833a077UL, 0x97e1853fUL, 0x519bdce1UL, 0xd1f8d302UL, 0xd7afc912UL, 0x8a5bd016UL, 0xaad8b09cUL, 0xad469dceUL, 0x756f304cUL, 0x1e63374cUL, 0x9565f6bdUL, 0x184e8bb6UL, 0x141e490dUL, 0x6d13bd59UL, 0x4b8c2319UL, 0xa9fe1d1eUL, 0xf68c90feUL, 0xaa568c7aUL, 0x68aaab43UL, 0x40afc293UL},
    {0x2bac4ffbUL, 0x27788eadUL, 0x52fc9a18UL, 0x856f0bedUL, 0x2f2b0572UL, 0x65f4db73UL, 0xa29144baUL, 0x84bf6535UL, 0xa987fe9UL, 0x358a96c9UL, 0x403fbe4bUL, 0x602a684UL, 0xbaaa11ddUL, 0xe5b12c5bUL, 0xfbf80e34UL, 0xe2068fccUL, 0xd8c2e749UL, 0x217553e1UL, 0xbad31f5bUL, 0xbd249621UL, 0x2a50f913UL, 0x2bd3eee9UL, 0x84b0962bUL, 0x42134047UL, 0x7f508acfUL, 0xd837ccUL, 0x5d4deae2UL, 0x9f6819f8UL, 0x8c1fb8f1UL, 0x4beb97ffUL, 0x8b4384c2UL, 0xa8b47ce8UL, 0x73df5995UL, 0xea6bcbe4UL, 0x678b5ff6UL, 0x782fb338UL, 0x8fe65211UL, 0xa13ba38aUL, 0xc26b0a1UL, 0x74e30892UL, 0xa6a1626UL, 0xf2b2c51dUL, 0x368a9210UL, 0xf76c30a7UL, 0xec707a65UL, 0x4fe01918UL, 0xc17705bbUL, 0xa8b7783dUL},
};

static signed char f0(unsigned char a0, signed char a1, long a2);
static signed char f2(signed char a0, unsigned char a1, signed char a2);

static signed char f0(unsigned char a0, signed char a1, long a2)
{
    unsigned short v2 = (unsigned short)0x12345UL;
    short v3 = (short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (00 % 1) {
    } else {
        (*p_u16) = 00;
    }
    return 00;
}

static signed char f2(signed char a0, unsigned char a1, signed char a2)
{
    long v0 = 032767;
    unsigned char v1 = 03;
    unsigned long v3 = 02;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
    }
    if ((signed char)(t_u8[(2) & 3]) >> (((long)(*p_u16) >> ((*p_u8) & 31)) & 7)) {
        for (i2 = 0; i2 < 2; i2++) {
            (*p_u16) = (unsigned short)(((unsigned long)(*p_u8) - (unsigned long)((unsigned short)(v0) % ((unsigned short)((unsigned short)(a0) | (unsigned short)(a0)) | 1))) || (v3));
            (*p_u16) = (unsigned short)((unsigned short)((unsigned char)((t_s8[((unsigned char)(v3) == 00) & 3]) && (t_u8[((unsigned long)(v1) > 10) & 3])) | 1) & (unsigned short)(v3));
        }
    } else {
    }
    return (signed char)(0);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (signed char)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (unsigned char)fz_in[j][7], (signed char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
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
