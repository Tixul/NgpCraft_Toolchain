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
    {0x8000549cUL, 0x67ddUL, 0x7fff5550UL, 0xdeade1c0UL, 0xffff6a0bUL, 0x16f4UL, 0x62ccUL, 0x5136UL, 0xfa2aUL, 0xdcf8UL, 0x2641UL, 0x2b81UL, 0x6baUL, 0x7fffbe6dUL, 0x1835dUL, 0x7fff5b65UL, 0x19b5UL, 0xdc28UL, 0xd008UL, 0x504bUL, 0xe71cUL, 0xac7eUL, 0xe6cfUL, 0x6b66UL},
    {0x11ce1UL, 0xe631UL, 0xbb5dUL, 0x9083UL, 0xdc3UL, 0x15be9UL, 0xaf55UL, 0xdead5a1fUL, 0x6404UL, 0x8b7dUL, 0x7fffef3aUL, 0xdead073bUL, 0x1591UL, 0xc8a8UL, 0xdead8810UL, 0x186a9UL, 0x4b5dUL, 0x2de0UL, 0x747aUL, 0x6b44UL, 0x9b72UL, 0xb7beUL, 0x5451UL, 0x18c11UL},
    {0x8ccfUL, 0x20e1UL, 0xd407UL, 0x80adUL, 0xafecUL, 0xc008UL, 0x58c5UL, 0x870eUL, 0x2a52UL, 0xc4abUL, 0x4772UL, 0x11321UL, 0x18bedUL, 0xdcc0UL, 0x4543UL, 0x95cbUL, 0x6377UL, 0x1d675UL, 0x2bafUL, 0xcf26UL, 0x7fffa734UL, 0xdead04c8UL, 0x2bb7UL, 0x8e9bUL},
    {0x82c6UL, 0x1875UL, 0xdead7e0bUL, 0x632fUL, 0x2591UL, 0xb1UL, 0xc6b6UL, 0x1052dUL, 0x3834UL, 0xafaaUL, 0x13dbUL, 0x799fUL, 0xa15bUL, 0x5e2cUL, 0xf43bUL, 0x4ca2UL, 0xdeadc817UL, 0x1fb1UL, 0x5be7UL, 0xdead9576UL, 0xffff3f7aUL, 0xd58aUL, 0x587eUL, 0x80008d24UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xf8353bb6UL, 0xd8a2421aUL, 0xc982c588UL, 0xd9e9a000UL, 0x8b22603fUL, 0x8fdbf4a9UL, 0xbe3fe8a4UL, 0xa27266dfUL, 0xf5089a73UL, 0xafaee855UL, 0x4d1f755aUL, 0x6cdcd7a9UL, 0xd8fad5e8UL, 0x69b78db2UL, 0xbf939524UL, 0x2e06a2edUL, 0xedf0fb0bUL, 0x2afea79UL, 0xdcf94d9bUL, 0x2f2a39fUL, 0x5f93e8beUL, 0xd946246cUL, 0x8144a177UL, 0xb1f0df93UL, 0xe1228UL, 0xafb25590UL, 0x236cf99UL, 0x334b23cUL, 0x6725b8cdUL, 0x3e48301aUL, 0x91817751UL, 0xdb8b3541UL, 0x18ea6bb4UL, 0xcee0938cUL, 0x26b15f8UL, 0xae611b46UL, 0xc9b16108UL, 0x1b468f57UL, 0x8d6c49d9UL, 0xb21242c5UL, 0xe15a22eUL, 0x97929122UL, 0x90dfa108UL, 0xf6b61524UL, 0x3343c9e2UL, 0xd2bed620UL, 0x9c800f6cUL, 0xfa0b42c2UL},
    {0x5db4f965UL, 0x4a7c7057UL, 0xa030a1bUL, 0x3b421b21UL, 0x7a441693UL, 0x18fd5c39UL, 0x6edb7e31UL, 0x3338214cUL, 0xbc7b5cd8UL, 0xe4bfd1d9UL, 0x7d60fdfeUL, 0x45bf91b0UL, 0x631e26f0UL, 0x6c577837UL, 0xf1cf2b32UL, 0xb8418e69UL, 0x2a122b44UL, 0x9776f1f2UL, 0x530cbe40UL, 0x5f4bd987UL, 0xa6c1163fUL, 0x76b8a2f8UL, 0x596769f6UL, 0x813827abUL, 0x5b69907bUL, 0xbe5f3da2UL, 0xe5e46f6fUL, 0x77f0ee69UL, 0x349e0c3aUL, 0xaa48569aUL, 0xd70d4df3UL, 0x93b7aafbUL, 0xab0912eaUL, 0x39656a69UL, 0x199bd1efUL, 0xa2896346UL, 0xae0b9eacUL, 0xa9dd37b1UL, 0x8b9b523UL, 0x7fdc579cUL, 0xe1c35e93UL, 0x1d76cecdUL, 0x8bc33ccfUL, 0x8aa1efe3UL, 0xc12fb136UL, 0xcd19948cUL, 0xa630a17fUL, 0xd71a5d97UL},
    {0xb575521fUL, 0x9d347528UL, 0x9d844547UL, 0x982eaccUL, 0xc2701b28UL, 0x543f37aeUL, 0xfe831c9dUL, 0xdded1907UL, 0x2bdcad28UL, 0xe75c32ccUL, 0xd028b791UL, 0x374a4f92UL, 0x7da7ba16UL, 0x4149be00UL, 0xc4c560f9UL, 0xa2de2015UL, 0x6bac0ac5UL, 0x2c36c44UL, 0x8c4373bfUL, 0xf4879230UL, 0x5d8e37adUL, 0xf21e06adUL, 0x3457583cUL, 0xab5aaa43UL, 0x1b73f172UL, 0x48f35395UL, 0xb8ca772bUL, 0xc22b97d9UL, 0x80f860d1UL, 0xe5c22899UL, 0x8b3e6d1eUL, 0xaee34cb5UL, 0x44b5f02aUL, 0x424214a6UL, 0x2097c1e1UL, 0x126c1472UL, 0x5a3fbf69UL, 0x84bc4fcaUL, 0xa92eeec0UL, 0x11c31011UL, 0x2099d48cUL, 0xf41a993dUL, 0x3430f03aUL, 0x4662f9c3UL, 0x6a892186UL, 0xf2fcb849UL, 0x21bdaaa3UL, 0xd1482375UL},
    {0x6217d6e4UL, 0x1dd828f0UL, 0x2f7b456eUL, 0x89b12c5eUL, 0x502b9476UL, 0xa5acc2d2UL, 0x2ee6ad18UL, 0xe64b0a20UL, 0x85ce6fffUL, 0xee2260c1UL, 0x876918e2UL, 0x84a1d434UL, 0x706ef79dUL, 0x21e7b09UL, 0x190a0e69UL, 0xabd18c93UL, 0xb6920503UL, 0xccbd1d8dUL, 0x1a861352UL, 0xd1b1f298UL, 0xe764f01eUL, 0x1c8b4ef8UL, 0x4b838841UL, 0x7b0e6b29UL, 0x64831747UL, 0x5f3995cUL, 0xd1e7e0bUL, 0xe993c530UL, 0x4bc626a8UL, 0x379f2057UL, 0x402869eaUL, 0xf1330d26UL, 0xb6a0ba79UL, 0x8be30a4UL, 0xc246cdc7UL, 0x8006181UL, 0x61dba44UL, 0x5c199a99UL, 0x10dbc343UL, 0xa16a2904UL, 0x78ced584UL, 0xbd38794fUL, 0x508f969bUL, 0x3436cdaaUL, 0x86f8b5c5UL, 0xcab76996UL, 0x2f1ddf1dUL, 0x2e92ac46UL},
};

static unsigned long f0(unsigned short a0, unsigned char a1, unsigned short a2);
static unsigned short f1(short a0, unsigned char a1, unsigned char a2);
static unsigned short f3(unsigned char a0, unsigned short a1, unsigned char a2);

static unsigned long f0(unsigned short a0, unsigned char a1, unsigned short a2)
{
    unsigned char i1, i2, i3, i4;
    if (a1) {
        (*p_u32) = 01;
    } else {
    }
    return 00;
}

static unsigned short f1(short a0, unsigned char a1, unsigned char a2)
{
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned short f3(unsigned char a0, unsigned short a1, unsigned char a2)
{
    long v0 = (long)0x8000U;
    unsigned char i1, i2, i3, i4;
    (void)f1(0, 0xdeadbeefUL, t_u32[(a0) & 3]);
    for (i1 = 0; i1 < 2; i1++) {
        if (g_s8[1]) {
            v0 = (long)((unsigned short)(g_u16[1]) & (unsigned short)(01 * (unsigned short)(g_u32[0])));
            t_s16[((unsigned short)(g_u8[1]) * (unsigned short)(*p_u8)) & 3] = (short)(t_u16[((unsigned short)(v0) * (unsigned short)(*p_u32)) & 3]);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (unsigned char)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((short)fz_in[j][3], (unsigned char)fz_in[j][4], (unsigned char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned char)fz_in[j][9], (unsigned short)fz_in[j][10], (unsigned char)fz_in[j][11]);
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
