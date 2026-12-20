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
    {0x2843UL, 0x145f3UL, 0x789eUL, 0xecaeUL, 0x1402UL, 0xa2e6UL, 0xcc8cUL, 0x1faUL, 0x10bdUL, 0x9df9UL, 0xd3ccUL, 0x6960UL, 0x80006404UL, 0x829bUL, 0x115dUL, 0x858aUL, 0x4a7dUL, 0x671cUL, 0x5b66UL, 0x7fff1612UL, 0x7fff3245UL, 0x5445UL, 0x4528UL, 0x1d09dUL},
    {0x12219UL, 0xffff631fUL, 0x800004c6UL, 0x4c5cUL, 0xdead84ceUL, 0x111fUL, 0x55e4UL, 0xb996UL, 0x7fff397bUL, 0x305fUL, 0xc4dbUL, 0x8c7cUL, 0xc04cUL, 0x7fff8a2dUL, 0x1332eUL, 0x2564UL, 0xffffff31UL, 0x65e2UL, 0xffff0e1bUL, 0xffffd727UL, 0x7fff8885UL, 0xaa52UL, 0x9aa6UL, 0x16a5UL},
    {0xc9ffUL, 0x626fUL, 0x3dd8UL, 0xdeaddd34UL, 0x8000201aUL, 0xffff4e78UL, 0x7fff5376UL, 0x6d1dUL, 0x3073UL, 0x5a9eUL, 0x8f80UL, 0xb847UL, 0xdead01dfUL, 0x1232bUL, 0x6c7bUL, 0x88baUL, 0xe98dUL, 0x5e8dUL, 0xce58UL, 0xfc9UL, 0x277aUL, 0xf47eUL, 0xdead81d3UL, 0x109fUL},
    {0xdffaUL, 0x823fUL, 0x8000a038UL, 0x655eUL, 0x680aUL, 0x99cbUL, 0x9a1aUL, 0x8000904bUL, 0x14b9UL, 0xce2cUL, 0x85a6UL, 0x255bUL, 0xaf9aUL, 0x5f9cUL, 0x80006ab2UL, 0x8df0UL, 0x46e3UL, 0x95e2UL, 0x13dcUL, 0x9092UL, 0x22a6UL, 0xffff71d3UL, 0xbb4UL, 0xdead0716UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x17b4042eUL, 0xd1afcbb0UL, 0xd1e00f9eUL, 0xa7d9d564UL, 0x921c3018UL, 0x82f2ac9bUL, 0x7f5492a4UL, 0x54d04965UL, 0xdd01ab6UL, 0xe651b90fUL, 0xd4c66139UL, 0xdfad0326UL, 0xe9bf0dafUL, 0x4d7af588UL, 0xb353fc12UL, 0x6ee2b95cUL, 0x8431546eUL, 0xfc259df2UL, 0xd39fe1b0UL, 0xf04135f1UL, 0xa47ad6d3UL, 0x32b0ac97UL, 0x4cfee5f1UL, 0xd4a3208UL, 0x785612a4UL, 0xc403238eUL, 0xf618fd52UL, 0xf970be04UL, 0x25327da7UL, 0x8d572b6UL, 0x6ac7aba1UL, 0xe8bba2f7UL, 0xc24b0a24UL, 0xf7087e56UL, 0xebf09dcfUL, 0xab6c02bcUL, 0xeca9deadUL, 0x702feaadUL, 0xa53d62d2UL, 0xd816af71UL, 0x4c3a41deUL, 0xbbdfef89UL, 0xf225c243UL, 0x32f68a75UL, 0xa6a0a0f4UL, 0xb6db76cdUL, 0x88b20df0UL, 0xc30e0996UL},
    {0xb93eb5b1UL, 0x1120b7e2UL, 0x52c5daffUL, 0xb5547c8eUL, 0x34b1524eUL, 0xcf73259fUL, 0xad1dc4aaUL, 0xd33beb2eUL, 0xfb3c1961UL, 0xb11a1eadUL, 0x2c2ea4b3UL, 0x88373f5dUL, 0xf10a50b2UL, 0x9ec2d9d7UL, 0xf3b22d4fUL, 0xe17dd4fbUL, 0x3cf0675dUL, 0x858c6aaaUL, 0x65515552UL, 0xc25e3260UL, 0xf7d237eaUL, 0xf3857544UL, 0xcd0d3365UL, 0x7be1a449UL, 0xe72bd6b6UL, 0x51015553UL, 0x6237b685UL, 0x4ab94c9eUL, 0xb4e3e265UL, 0xf7ff5274UL, 0xeb620d79UL, 0xef48c779UL, 0x685a8794UL, 0x11a42394UL, 0x88a9eb1aUL, 0x72a58adfUL, 0x1e80be63UL, 0x71b1d128UL, 0x45354853UL, 0x7f68d81fUL, 0xf548ee80UL, 0x2c3bbf0bUL, 0xbdfba345UL, 0x508e1c8bUL, 0x15d6eb48UL, 0xf6135f24UL, 0xa3925c9dUL, 0xa7fb45cbUL},
    {0xc97c4437UL, 0x4115aca4UL, 0xde9d2a30UL, 0xea82896dUL, 0xe85935a4UL, 0xe480b8c3UL, 0x2c0b881dUL, 0x33092659UL, 0xf841cf5bUL, 0xe1820f8fUL, 0xb2d29112UL, 0xf774874dUL, 0x53e1f59cUL, 0x8c6784e7UL, 0xbba61af7UL, 0xf56a74bUL, 0x409e79a1UL, 0xd2710953UL, 0xc6a97c43UL, 0xee3be93eUL, 0x27a6db6eUL, 0x306b543eUL, 0xbc045aa6UL, 0x2f9b77a0UL, 0xb522e610UL, 0x5dd369f6UL, 0x411b7dfdUL, 0xeb112f84UL, 0x8d3c6efaUL, 0x73934638UL, 0xf83b30caUL, 0xae58ea75UL, 0x9204f66fUL, 0xe3088c9cUL, 0xce66f618UL, 0x36413831UL, 0x6eb833aaUL, 0x2b6ef5d6UL, 0x2aba0e5aUL, 0x5bb4bcfeUL, 0xeafa2240UL, 0xa8ee27c4UL, 0xafc388b4UL, 0x5779bbe1UL, 0x2890f6bbUL, 0x1999b4beUL, 0x1f51bf4fUL, 0xc3e5ee70UL},
    {0x57984e6cUL, 0x68c0313bUL, 0xb8bdd94eUL, 0x3737eee5UL, 0x79d98f55UL, 0x1c30deafUL, 0x257991dfUL, 0x7c5bbf91UL, 0x38aaa2dfUL, 0x1fe2fb94UL, 0xf5b8e601UL, 0xae3049caUL, 0xb57cbc4cUL, 0x1ce374b2UL, 0x4d63443UL, 0x66b0ff9dUL, 0xaaeede18UL, 0xfbf2b923UL, 0x45b979f4UL, 0x49348243UL, 0xc59f3586UL, 0x1c75215aUL, 0xf89a6fc7UL, 0xb91074e3UL, 0x896d4d25UL, 0xa50412ceUL, 0xefa31d9UL, 0xb3817815UL, 0x6901d253UL, 0x6fc8ff26UL, 0x62e284c8UL, 0xd109892dUL, 0xd08a48cUL, 0xc5e224feUL, 0xcb21ea07UL, 0x4106f79dUL, 0x18e8de0aUL, 0x1fcadb65UL, 0xef430d6aUL, 0xb66e529bUL, 0x31b23c18UL, 0x724ec5d6UL, 0x7aae870bUL, 0xa5395b11UL, 0x8e3212d5UL, 0x1a298afcUL, 0x4dfae3e6UL, 0xa154974dUL},
};

static short f6(long a0, unsigned long a1, unsigned short a2);

static short f6(long a0, unsigned long a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)0x12345UL;
    unsigned short v1 = (unsigned short)0x8000U;
    unsigned char i1, i2, i3, i4;
    t_s32[((short)(0xffffffffUL) > (unsigned char)(t_s16[(0) & 3], g_s16[3], t_s8[0 & 3])) & 3] = 00;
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
        fz_res[j * 8 + 6] = (unsigned long)f6((long)fz_in[j][18], (unsigned long)fz_in[j][19], (unsigned short)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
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
