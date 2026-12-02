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
    {0xdeadf44fUL, 0x32afUL, 0x4a34UL, 0x2b41UL, 0xaa7fUL, 0x8000f3acUL, 0x1eabUL, 0x100aUL, 0xfffffe21UL, 0x2e0eUL, 0x2daUL, 0x148e9UL, 0x7fff6c5cUL, 0x5c63UL, 0x7dc9UL, 0x2632UL, 0x162aeUL, 0x4d2bUL, 0xdeadcc89UL, 0xf49fUL, 0xffff1afcUL, 0x1b71UL, 0x210dUL, 0x1311aUL},
    {0xdead4e2fUL, 0x42c3UL, 0x7fff650dUL, 0x742eUL, 0xf128UL, 0xde85UL, 0x7fff1883UL, 0xf2f8UL, 0x92eaUL, 0xa52eUL, 0xbf17UL, 0xdeadc214UL, 0xdc07UL, 0x5e5UL, 0x4055UL, 0x2c4UL, 0xbc68UL, 0xffff5eb0UL, 0x169UL, 0xc269UL, 0xbb69UL, 0x6bdbUL, 0x4291UL, 0xfe2cUL},
    {0x6087UL, 0xffffdc0dUL, 0xaaa5UL, 0x9e21UL, 0xf7faUL, 0x7fff241cUL, 0x7fffdf1bUL, 0x1d983UL, 0xdb33UL, 0x10edUL, 0x7fff8c89UL, 0x7ec7UL, 0x1a19cUL, 0x86caUL, 0x1375bUL, 0x4b8dUL, 0xdead4f98UL, 0x2accUL, 0x17cbUL, 0x7970UL, 0xd217UL, 0x485UL, 0xd6d9UL, 0x9d78UL},
    {0xfffffec5UL, 0xdead080aUL, 0x17034UL, 0x46e1UL, 0x4c16UL, 0x3055UL, 0x17135UL, 0x2debUL, 0xcab8UL, 0x6d84UL, 0x1b8c8UL, 0x1bb1UL, 0x7fff8548UL, 0x122b4UL, 0x7fff2c95UL, 0x6ebcUL, 0xb09eUL, 0x14f1UL, 0x4258UL, 0x1dddUL, 0xf0a3UL, 0x3eeaUL, 0xffffc198UL, 0x5c78UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xcd0d1c22UL, 0x32b50078UL, 0x1669bd37UL, 0xdd4fdb38UL, 0xe332b502UL, 0xfb53dd0dUL, 0xaa036823UL, 0x87d65f9bUL, 0x2ed96a1eUL, 0x44c02d25UL, 0xbd25dacaUL, 0x2421f3d1UL, 0x8c42c254UL, 0x6b9c9550UL, 0x4c729e4UL, 0xb4f5f648UL, 0x172784d7UL, 0x7087952fUL, 0x928c3993UL, 0xfaab2f71UL, 0x9c6c8768UL, 0xf55c5d22UL, 0xc61b7376UL, 0x667edd72UL, 0xeb9892c4UL, 0x3edf797cUL, 0x932f53f4UL, 0xfd9baf38UL, 0x8b1932ecUL, 0x7a107321UL, 0xa441bbaeUL, 0x274676feUL, 0xc93e0106UL, 0x8ed30b04UL, 0xce07eb7aUL, 0x55aec8a5UL, 0x31177116UL, 0x83e0e4e5UL, 0xa4b6e2cfUL, 0x5ad1af40UL, 0x106e810fUL, 0x32607944UL, 0x90450cfaUL, 0x5b09c72UL, 0xb15090e9UL, 0xb52c226dUL, 0xae14280cUL, 0xce4df220UL},
    {0x96070f11UL, 0xc476b45eUL, 0x4230ee27UL, 0xed2ae28dUL, 0xa0ac3f60UL, 0xbb86151cUL, 0x162baaecUL, 0x138fc474UL, 0x6e3c306aUL, 0xb36ec9f1UL, 0x7dd4b98cUL, 0x5979c5c0UL, 0x8d44d400UL, 0xef8a6a19UL, 0xd4e22963UL, 0x125df322UL, 0xad57d38bUL, 0x2a1887faUL, 0x83ff1bd8UL, 0xff4df753UL, 0xd133480fUL, 0x233ef9d5UL, 0x142dc05bUL, 0x8df8d8e6UL, 0xf11661f8UL, 0xe840f266UL, 0xfc142a5aUL, 0x5b0a447UL, 0xcf98d295UL, 0xad27e358UL, 0xb8967a1aUL, 0xc43918f8UL, 0xc72e090UL, 0x170fc22eUL, 0x213c1c51UL, 0x753f76ecUL, 0xd6db53f2UL, 0x56a880c9UL, 0x323787d5UL, 0x57cf43aaUL, 0xdef4d78cUL, 0xd7c6c673UL, 0x90dfc923UL, 0x3ad50b25UL, 0xc6a3aceeUL, 0x17ba36caUL, 0xdaf7d3b2UL, 0xb00dff13UL},
    {0x9911c98UL, 0xadcb1fc5UL, 0x39548db3UL, 0xd1e46689UL, 0x150679a9UL, 0x33ac633dUL, 0xdd897948UL, 0x8808955bUL, 0xb2581466UL, 0x861af6d4UL, 0x82832d98UL, 0xf5a382f3UL, 0x490eb6bdUL, 0x3528523dUL, 0x48d6d496UL, 0x1a1f212aUL, 0x1cb8d0eeUL, 0x12497a58UL, 0xd12ec9b1UL, 0xa7830083UL, 0x90a77059UL, 0x52246a64UL, 0x8b51e13fUL, 0xe9d65f73UL, 0xa2a99ee6UL, 0x4f186ffUL, 0x7f24745UL, 0xd89e2aa2UL, 0xd4fd5e4eUL, 0xc5b32184UL, 0xe241a44aUL, 0x1ee12043UL, 0x830ac33eUL, 0xa93a568bUL, 0xc362f29UL, 0x3a5149b3UL, 0x4591e44dUL, 0xd005f04aUL, 0x4c29cc24UL, 0xfe0e9f26UL, 0x1f0261ebUL, 0xb2479904UL, 0x77249974UL, 0xd0c3e7aeUL, 0x74235926UL, 0x838b4250UL, 0x60669703UL, 0x1d0cd590UL},
    {0x9a95b7fcUL, 0x4820c54bUL, 0x58afee94UL, 0xd9b921e5UL, 0xce4ee92aUL, 0x3be4554cUL, 0x7aded4bdUL, 0x67fd8b7aUL, 0x12faeae9UL, 0xc45ab5c2UL, 0xc88f7ea3UL, 0x7858744cUL, 0xe1fe5ce6UL, 0x9c407e29UL, 0x4bbfb952UL, 0x2a87b190UL, 0xd74280ccUL, 0x3b4a10c5UL, 0x7df7ab59UL, 0x9d3c1344UL, 0xe8faecefUL, 0x8ab058fbUL, 0x4a8208bdUL, 0xec920740UL, 0x1630c07dUL, 0xe056b92bUL, 0x75e07340UL, 0x63590f8dUL, 0xa1c0bcacUL, 0x65dca279UL, 0xcd5f7844UL, 0xf0b40336UL, 0x3acc4468UL, 0x3700c8aUL, 0x9ae52b71UL, 0x77d5234eUL, 0x78c8d511UL, 0xe9464113UL, 0x54819cd6UL, 0xb44c0f25UL, 0xbbe662c8UL, 0x1ebe3ddaUL, 0x86643d56UL, 0x46f3653dUL, 0x9c52b159UL, 0xc5bec27dUL, 0x56205083UL, 0xa0441b56UL},
};

static long f1(short a0, short a1, unsigned short a2);
static signed char f4(short a0, signed char a1, unsigned short a2);

static long f1(short a0, short a1, unsigned short a2)
{
    unsigned char i1, i2, i3, i4;
    return (long)(0);
}

static signed char f4(short a0, signed char a1, unsigned short a2)
{
    long v0 = 00;
    long v2 = (long)0xdeadbeefUL;
    signed char v3 = (signed char)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        t_u32[0 & 3] = (unsigned long)((unsigned char)(v0) >> ((f1(0, 0, 4660)) & 7));
        v0 = 01;
    }
    v3 = (signed char)(g_u32[1]);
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
        fz_res[j * 8 + 1] = (unsigned long)f1((short)fz_in[j][3], (short)fz_in[j][4], (unsigned short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((short)fz_in[j][12], (signed char)fz_in[j][13], (unsigned short)fz_in[j][14]);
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
