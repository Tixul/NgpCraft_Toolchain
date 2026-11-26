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
    {0xffffb1d2UL, 0x6ad0UL, 0x2385UL, 0x80008ee5UL, 0x5322UL, 0x6a2dUL, 0x19c60UL, 0x18792UL, 0x17c94UL, 0xbc74UL, 0xf2cbUL, 0xac1UL, 0xb301UL, 0xffff8af0UL, 0x66bdUL, 0xfacdUL, 0x9eceUL, 0x6b9UL, 0x1017UL, 0x9538UL, 0x8000c369UL, 0xffff8908UL, 0x354fUL, 0x25dUL},
    {0xe532UL, 0xf3cbUL, 0xd2f4UL, 0xffff4213UL, 0xb857UL, 0xdeadab5aUL, 0x7fff4124UL, 0xb5deUL, 0x8000c10eUL, 0xe6c0UL, 0x80008b46UL, 0x7fff805aUL, 0x1103fUL, 0xdead3ddbUL, 0xcaadUL, 0x4d22UL, 0x7fff31edUL, 0xdead52d9UL, 0x919aUL, 0x13ce1UL, 0x17cdUL, 0xf269UL, 0x8251UL, 0x8b00UL},
    {0x80007f64UL, 0xdead8e04UL, 0xdead6cc4UL, 0xaec6UL, 0xf330UL, 0x7fffc9d6UL, 0x66adUL, 0x94faUL, 0x2362UL, 0x8000186cUL, 0xe42dUL, 0x5e00UL, 0x4b14UL, 0x6aaeUL, 0xb766UL, 0x1887dUL, 0x5e87UL, 0x9e44UL, 0xffff9096UL, 0x17472UL, 0x4b4bUL, 0xe104UL, 0x1d811UL, 0x81ecUL},
    {0x98e7UL, 0xffff4e14UL, 0xc190UL, 0xffff3bb4UL, 0xa82UL, 0x775eUL, 0xdead070bUL, 0xbbc6UL, 0xffff44adUL, 0x80003021UL, 0x1dc8UL, 0x3509UL, 0xe40UL, 0x6c1UL, 0xfffff130UL, 0x7747UL, 0x1090bUL, 0xcdbdUL, 0xcf12UL, 0x4dbdUL, 0x4e84UL, 0x3832UL, 0x8bbUL, 0x8965UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xbdd036e1UL, 0x86242d28UL, 0x2de58aacUL, 0xc2e83c35UL, 0x8f3df8abUL, 0x9b8d97f1UL, 0xd3b4f007UL, 0xca8e11caUL, 0xa77a99b9UL, 0x7c13ba36UL, 0x46a54f3aUL, 0x94b95964UL, 0xe076a2dfUL, 0xc1135b56UL, 0x4f9b4cf1UL, 0x2eb606e1UL, 0x2860f97fUL, 0x5ab66c73UL, 0x6927239UL, 0x8b04ffd0UL, 0xcd76e49aUL, 0x9cad3aeeUL, 0xd588540cUL, 0x77b1fe04UL, 0x8a65952fUL, 0x3cdcc2c8UL, 0xe144d121UL, 0xa243d918UL, 0x2bc53fe0UL, 0xb36ff8dUL, 0xa11a0cccUL, 0x552cdb6bUL, 0x1298bc81UL, 0x1609abadUL, 0xb163bc37UL, 0x6420a65aUL, 0x810e49eeUL, 0x8c0c22a3UL, 0xe45fc568UL, 0x37f3868cUL, 0x53d71671UL, 0xcf275134UL, 0x1ea41664UL, 0x6c6b838bUL, 0xaa69a8e3UL, 0x81078821UL, 0x4fd9cbecUL, 0x622b832eUL},
    {0x8a318244UL, 0x9f1146c1UL, 0x86c2c32bUL, 0x649a0f95UL, 0x6ba955ecUL, 0x24b56418UL, 0x53f1bda3UL, 0xb41fa4a5UL, 0x91651fa2UL, 0x89243f02UL, 0xc6b38530UL, 0x74eb819cUL, 0x663c77faUL, 0xa84589fdUL, 0xdce56bcUL, 0x18f12521UL, 0xaef3a4b5UL, 0x41145abbUL, 0x826d6800UL, 0xd4d1b3faUL, 0x5654702cUL, 0x5747b509UL, 0xc6cf8bcfUL, 0x6ea6aaffUL, 0x999bddeaUL, 0xdfa4febdUL, 0x1eeb21ecUL, 0xd212bf00UL, 0x4ac72ca2UL, 0x6952b01aUL, 0xb8e5ea7aUL, 0x74e062d2UL, 0x9868f3c5UL, 0x322314ceUL, 0xccb5ad25UL, 0x82809471UL, 0x370ea799UL, 0x35cd2dabUL, 0x4b4985ebUL, 0x1fd16776UL, 0x339a5a47UL, 0xdaabcd82UL, 0xf1b58030UL, 0x88ad67eaUL, 0xd456ef52UL, 0xbbaff4e6UL, 0x774287ceUL, 0x282de93bUL},
    {0x95f27cd1UL, 0x8c9e798dUL, 0x6b119585UL, 0xd8e0130bUL, 0x6272edfdUL, 0xae6feda8UL, 0xeeff5ec3UL, 0xa256381UL, 0x6281d4c0UL, 0xacd923c7UL, 0x19452e3aUL, 0x12c05352UL, 0x5436aaa8UL, 0xaad3634dUL, 0xea7cf177UL, 0xf0de29eUL, 0xf729e555UL, 0xbaef421fUL, 0x9291feaeUL, 0x8b4ec8edUL, 0x76142653UL, 0xb73e21adUL, 0x9bff0672UL, 0xf8cfe419UL, 0xb9e618cUL, 0xa8fee265UL, 0x7f7400fUL, 0x1e98a82UL, 0x9ab048b5UL, 0x3d05aea5UL, 0x36e91befUL, 0x675256eeUL, 0xe6cda854UL, 0x8474340fUL, 0x3237fcb5UL, 0xf47b7f7eUL, 0xad2e1120UL, 0x701c480cUL, 0xd9eb67f2UL, 0xa93536a8UL, 0x22318223UL, 0x91df79c4UL, 0x39481929UL, 0x45616ec6UL, 0xc7acf552UL, 0xd6599ef9UL, 0x29f0d5cdUL, 0xcbffd724UL},
    {0x460db333UL, 0xb4c05769UL, 0xb2f6fef3UL, 0x1e9919c5UL, 0xed318f5bUL, 0xc613f893UL, 0x88ab9863UL, 0x86bea60bUL, 0x36972cccUL, 0x51aefa3UL, 0xd3affab8UL, 0xa7bce291UL, 0x36decaebUL, 0x9e586233UL, 0x558e83c2UL, 0x7fe2ce7eUL, 0xb32ca045UL, 0x5ea8a62dUL, 0x9e9f16ebUL, 0x29fcbf06UL, 0xa221f10bUL, 0xf14713a3UL, 0xfd869d2bUL, 0xbd1ee03aUL, 0xd3078ef8UL, 0x9bb07180UL, 0x429e105UL, 0xd0f56d2bUL, 0x8027179dUL, 0x4c1e33cUL, 0xf2b0335cUL, 0x2b554e3eUL, 0xb2928a17UL, 0xbe7d22c1UL, 0xf28a9d51UL, 0x66262472UL, 0xbd7a787cUL, 0x9ddd6f0aUL, 0x743afec6UL, 0xa10cec01UL, 0x6f72dd7dUL, 0x30e5327dUL, 0x3d71a83bUL, 0xc9bf6e42UL, 0xfa32e9b4UL, 0x28504f44UL, 0x34d1ffebUL, 0xde597a17UL},
};

static long f3(signed char a0, signed char a1, unsigned long a2);

static long f3(signed char a0, signed char a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    if (01) {
        for (i2 = 0; i2 < 3; i2++) {
            a2 = (unsigned long)((unsigned long)((a2) && (t_s8[(g_s16[3]) & 3])) ^ (unsigned long)(a1));
        }
    } else {
    }
    t_s8[(g_u32[1]) & 3] = 00;
    if (0) {
    } else {
        if (1) {
            (*p_u32) = (unsigned long)(a2);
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
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (signed char)fz_in[j][10], (unsigned long)fz_in[j][11]);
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
