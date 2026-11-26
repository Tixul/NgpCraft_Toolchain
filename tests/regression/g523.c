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
    {0x7fff968dUL, 0x8021UL, 0x61c6UL, 0x2639UL, 0x5497UL, 0x7763UL, 0xb376UL, 0xffff3cb6UL, 0xc074UL, 0x12abdUL, 0xffff9c1cUL, 0x4425UL, 0xbb7eUL, 0x930cUL, 0xa8feUL, 0x7fffd866UL, 0x12e38UL, 0xffff8f62UL, 0xf21cUL, 0xb326UL, 0xcde0UL, 0xd5c8UL, 0x5debUL, 0x789eUL},
    {0x8000045dUL, 0x7f0aUL, 0x7fff2dbfUL, 0xb0c2UL, 0xa159UL, 0x32deUL, 0xffffb0e1UL, 0xdb66UL, 0xa545UL, 0xffff5037UL, 0x1c840UL, 0x1e344UL, 0x9206UL, 0x1d212UL, 0xc2bUL, 0x6a53UL, 0xc3a9UL, 0xdeadd2c7UL, 0xcda9UL, 0xef30UL, 0x11b5aUL, 0x6818UL, 0xe706UL, 0x1b160UL},
    {0xa6c4UL, 0x543fUL, 0xdeadac1fUL, 0x22bbUL, 0x1380dUL, 0x1904UL, 0xffff13bdUL, 0xbd87UL, 0x80007241UL, 0x800022e4UL, 0xb73cUL, 0xdead5137UL, 0x7d6cUL, 0x196c9UL, 0x9412UL, 0x5cf4UL, 0xe296UL, 0x10a4dUL, 0xe4dbUL, 0xc5f0UL, 0x480aUL, 0xa590UL, 0xff5aUL, 0x7fff59b3UL},
    {0xaae3UL, 0x1bbfUL, 0x8211UL, 0xfed3UL, 0xd27dUL, 0xcca7UL, 0x89b4UL, 0xfffff264UL, 0x6debUL, 0x56b5UL, 0xaf8cUL, 0x7503UL, 0x7fff03d5UL, 0x16e85UL, 0x7fff4f74UL, 0x25bdUL, 0x7411UL, 0xffffbbc9UL, 0xd331UL, 0x8000fbdaUL, 0x1fffaUL, 0x6e10UL, 0x4083UL, 0x5351UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x9038e432UL, 0x96e9b00aUL, 0xa22a109aUL, 0xf1cbd38UL, 0x80689fcfUL, 0x51cb2f49UL, 0x4279ed1UL, 0x289e7bd4UL, 0x5aaf4e65UL, 0x93e65e72UL, 0x18baffb4UL, 0x49929065UL, 0x1286e0c9UL, 0x2b839348UL, 0x83de3eb9UL, 0x34c2f025UL, 0x7b9b8d7cUL, 0x849fb51cUL, 0x4b284ba2UL, 0xd077c335UL, 0xd9650a90UL, 0xf20053deUL, 0xda85979aUL, 0x8b89988dUL, 0xa5f58743UL, 0x610ef029UL, 0x44c3d01UL, 0xbe582191UL, 0xd24879cUL, 0x47b95e75UL, 0xb9b70b86UL, 0x2e0ba7dbUL, 0x715ee592UL, 0x4c9e072dUL, 0x79524f7dUL, 0xb94dc100UL, 0xaeaf2bdfUL, 0x86477907UL, 0x8a4f8b9dUL, 0xca8b2525UL, 0xa5c1dffbUL, 0xdf648ffeUL, 0xc33cc69cUL, 0x20a12f6UL, 0x7c0de4e1UL, 0xef62fb4cUL, 0x32822ce3UL, 0x566f0e5eUL},
    {0xfff2796cUL, 0x4309a063UL, 0xa29fd8b3UL, 0x460bec9bUL, 0xb4a15015UL, 0x448755baUL, 0x28ed48d8UL, 0x894ae73fUL, 0x2d3a689eUL, 0x4a2c66cdUL, 0xa4bcab57UL, 0xac231f1fUL, 0x220fa0f2UL, 0x6e0ac0adUL, 0x505d245dUL, 0x60fa90ecUL, 0x85667476UL, 0xdc0cb01bUL, 0xeeb346feUL, 0x458968a7UL, 0x13403c41UL, 0x61ee0511UL, 0xa74a1503UL, 0x83e749baUL, 0x93018fe2UL, 0xa3de71e9UL, 0x2b68a93cUL, 0x77b7e946UL, 0xba663d33UL, 0x2059c2f3UL, 0x3c681c20UL, 0x4854a70eUL, 0x81625d09UL, 0xf42400efUL, 0xe98af90cUL, 0x137d9c5eUL, 0x86fc5872UL, 0x562d5dc2UL, 0x5050f9a4UL, 0xedab2f3dUL, 0xa8f4987eUL, 0xb7f860a5UL, 0x2bcef078UL, 0x89754e13UL, 0xd8a37f3aUL, 0x45790022UL, 0xf26807cUL, 0xb9fa5184UL},
    {0xa656cfadUL, 0x6b0f06efUL, 0x80d2065bUL, 0x7a1542c0UL, 0xf51bcf58UL, 0x299f9233UL, 0xa4bc8654UL, 0x1fc6a624UL, 0xac853506UL, 0xaa3f30f4UL, 0xc4166e7dUL, 0x802021dbUL, 0x608bc8b1UL, 0x692b0810UL, 0xdb44c8beUL, 0x7a9d0d76UL, 0x750fec27UL, 0xa4769e0aUL, 0x8ae0f209UL, 0x663de5c4UL, 0x64257936UL, 0xa91c7950UL, 0xf47f5698UL, 0x9d6c22fdUL, 0x2cce23b9UL, 0x2c15daaeUL, 0x73f8df57UL, 0x580eacf4UL, 0x1849a27fUL, 0x452476adUL, 0x2b6cf7e2UL, 0xeaaffeb6UL, 0x54087298UL, 0x1ca72c09UL, 0x9eeac31cUL, 0x534f55f5UL, 0xb0ef3450UL, 0x880d3de2UL, 0xad2e6bfcUL, 0x59a1f7baUL, 0x64795ceeUL, 0x3a2af34dUL, 0xbbcffee8UL, 0xcef38177UL, 0x6a3bb600UL, 0xac7ebbeUL, 0x366ecb67UL, 0xc431bfcfUL},
    {0xfdae4ac8UL, 0xc1017f96UL, 0x850de45fUL, 0x8dc62096UL, 0x9c9da50cUL, 0xb422d6e0UL, 0xe1497c40UL, 0x628476caUL, 0x9d3af093UL, 0xc310b681UL, 0x9aa12a9UL, 0xebebb08bUL, 0x2e83e9b5UL, 0x77f2473cUL, 0xe4b892fbUL, 0x5e16e0dcUL, 0x85b6e463UL, 0x785df2bbUL, 0xed545ab3UL, 0xc3ddcc01UL, 0xd32c4775UL, 0x1762074bUL, 0xf531d930UL, 0x9136c11eUL, 0x604c7c4UL, 0xef594f0dUL, 0x8dcdd04fUL, 0x6ce40f73UL, 0x383741f7UL, 0xb38fd711UL, 0x71af25cfUL, 0xe660177eUL, 0x3e0b191dUL, 0xcf78b4dcUL, 0x70070607UL, 0x66a3a51UL, 0x4ab40148UL, 0x76d78691UL, 0x9b8b9009UL, 0xecc90a8UL, 0xc96554f0UL, 0x15312623UL, 0x16d23d04UL, 0x9f34d1b0UL, 0xb0dc3f33UL, 0x4e4e00ebUL, 0x3d8c37e6UL, 0xd3f2a0bfUL},
};

static long f1(short a0, long a1, short a2);
static unsigned long f3(unsigned short a0, long a1, unsigned short a2);

static long f1(short a0, long a1, short a2)
{
    long v1 = 01;
    long v2 = (long)0x7fffffffUL;
    short v3 = (short)0xffffU;
    unsigned char i1, i2, i3, i4;
    t_s8[((long)(3) >> ((v3) & 31)) & 3] = (signed char)((unsigned char)t_s8[0 & 3] ^ (unsigned char)(~(unsigned long)(t_s16[(a0) & 3])));
    t_s32[(v1) & 3] = 00;
    t_u16[((unsigned long)(a0) - (unsigned long)(g_u32[1])) & 3] += 01;
    return 00;
}

static unsigned long f3(unsigned short a0, long a1, unsigned short a2)
{
    long v0 = (long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        for (i2 = 0; i2 < 1; i2++) {
            (*p_u16) = (unsigned short)(f1(t_s8[0 & 3], 256, a0));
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
        fz_res[j * 8 + 1] = (unsigned long)f1((short)fz_in[j][3], (long)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned short)fz_in[j][9], (long)fz_in[j][10], (unsigned short)fz_in[j][11]);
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
