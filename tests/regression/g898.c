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
    {0x75dcUL, 0x562UL, 0xfe3eUL, 0xdc03UL, 0xffffd4afUL, 0x69cfUL, 0x80006c17UL, 0x3ac4UL, 0xe5efUL, 0x26c3UL, 0xffff7487UL, 0xffffd712UL, 0xffff2358UL, 0x7fff2948UL, 0x2c5fUL, 0x11e4UL, 0x1a11UL, 0x2fc1UL, 0xc7daUL, 0xa84eUL, 0x50c5UL, 0x7327UL, 0x7fffd350UL, 0xc9ccUL},
    {0x8a0fUL, 0x9bfUL, 0xdead81f3UL, 0xdead0a88UL, 0x4ddbUL, 0x7499UL, 0x5f6eUL, 0xba0cUL, 0x1cc7bUL, 0x26cdUL, 0x1fc92UL, 0x1e76fUL, 0x9416UL, 0x84adUL, 0x1afbUL, 0x154c8UL, 0x10272UL, 0x7ea1UL, 0x1bc2UL, 0x6fb6UL, 0xc5c0UL, 0xffff0f34UL, 0xab6bUL, 0x92beUL},
    {0xc391UL, 0xe716UL, 0x9645UL, 0x70d3UL, 0x4914UL, 0x4112UL, 0xdead3426UL, 0xffffded9UL, 0xb766UL, 0x80005510UL, 0xdeadb9b0UL, 0x1038UL, 0x1b33aUL, 0xdead22f5UL, 0xdcc1UL, 0x8000ab22UL, 0x1f7efUL, 0x2131UL, 0x9770UL, 0x65eUL, 0x47UL, 0x244fUL, 0xffff9f28UL, 0x67f1UL},
    {0xcffeUL, 0x3fbaUL, 0xd39fUL, 0x7fff3a68UL, 0xcfbUL, 0xc216UL, 0xa891UL, 0xffff6630UL, 0x71dcUL, 0x7fffa9dbUL, 0x5eabUL, 0x8950UL, 0x4895UL, 0x3e17UL, 0x6e5fUL, 0xba1fUL, 0x7ffff9e5UL, 0x166d4UL, 0x60daUL, 0x1a3aUL, 0xccbUL, 0x8068UL, 0x4d58UL, 0x919fUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xdc07dd6bUL, 0xe988d8acUL, 0x8cbf276UL, 0xe29a14dcUL, 0x109e6902UL, 0x9be28509UL, 0x13c10eb3UL, 0xadd7f2b2UL, 0xd912497fUL, 0x90849e49UL, 0xd4d1b86dUL, 0x2921dda8UL, 0xfb9ed566UL, 0x830a965bUL, 0xc1148f11UL, 0xc0fa6f10UL, 0x5735af8aUL, 0xb0f4732eUL, 0x59d9f3fUL, 0xa92e5406UL, 0x8d02cbf6UL, 0xaaa289fcUL, 0x35491afUL, 0x29bdb311UL, 0x1186fc69UL, 0x19894bb6UL, 0x4e3b40cfUL, 0xd964d87fUL, 0xd5d33222UL, 0x610f22dUL, 0x43f6a959UL, 0x1bcd9668UL, 0xaa1cbac7UL, 0xa77429caUL, 0x179ce9d2UL, 0x1fd6140bUL, 0x4be7b64aUL, 0x1f914253UL, 0x7c17e3cfUL, 0xc1bbbba3UL, 0xf169ceecUL, 0x90bcff77UL, 0x89084be5UL, 0xbbe2ae69UL, 0xe5845820UL, 0xa1c041c2UL, 0x5018a676UL, 0xc9ba9b53UL},
    {0x1322faeeUL, 0x87138eUL, 0xd14b3677UL, 0xe3ceeabaUL, 0x85afa93aUL, 0xfa0af434UL, 0x761f38c3UL, 0xe04a2aebUL, 0x7bb360ecUL, 0xb7ad2f45UL, 0xeedaf4b2UL, 0xfeccd719UL, 0x2a4a0ff1UL, 0x49b718cbUL, 0x44f3e065UL, 0xb248dbe4UL, 0xbd56afa1UL, 0x137460bUL, 0x37147d1eUL, 0xebe2a450UL, 0xf315c809UL, 0x610e573dUL, 0x3549e1f5UL, 0x96244fdeUL, 0x6e8137ffUL, 0x398adb25UL, 0xb23154afUL, 0xa8d3e620UL, 0x44d3d990UL, 0x9f93415UL, 0x25f0f9ffUL, 0xd7e0e730UL, 0x37ca42e6UL, 0x4fc59108UL, 0x4f1148e1UL, 0x3cb0744UL, 0x2d0d566fUL, 0x75741ccfUL, 0x74a0a200UL, 0xb7c972c4UL, 0xe9dd338UL, 0x76cc5ce8UL, 0xcd48beedUL, 0x50180972UL, 0xf33831f1UL, 0x16f024d1UL, 0x56ddb1f4UL, 0xa000ac91UL},
    {0xb3283961UL, 0x33322ea5UL, 0x61e7ce68UL, 0x918f968cUL, 0x861d1471UL, 0x7a39dadeUL, 0x72f8e078UL, 0xbda281e0UL, 0xb603f4fcUL, 0x69490a9dUL, 0x8363bff3UL, 0xe0dd016dUL, 0xd972bd33UL, 0xd199db90UL, 0xbaed263UL, 0xd409bf26UL, 0x1c5c20bUL, 0xa52cd233UL, 0x13fa707eUL, 0x367eb53dUL, 0x66198e49UL, 0x71a2b7cUL, 0x207b5b4UL, 0x513f1e19UL, 0x801f52fdUL, 0xeeafa1d9UL, 0x9325367eUL, 0xd7613050UL, 0xfd4ba6d8UL, 0x31431f4bUL, 0xbd04b0beUL, 0xd9937272UL, 0x100b8635UL, 0xf82c1e26UL, 0x3c4b432bUL, 0xc2550ec0UL, 0x8175e421UL, 0xdbfea64aUL, 0xd243f491UL, 0x6e0bdba3UL, 0x5177f58fUL, 0x138ec27bUL, 0xda86f82cUL, 0xff3b67feUL, 0x6eba2977UL, 0x193861f1UL, 0xa96ed34fUL, 0x88206e77UL},
    {0x4b821120UL, 0x60db2bb6UL, 0x7e97032dUL, 0xb257baf5UL, 0x48639de2UL, 0x330a7fedUL, 0xb50e6d91UL, 0xfa28cee8UL, 0x8e769305UL, 0x11f78fd9UL, 0xbba224bcUL, 0xeeb6b319UL, 0xb722ffeeUL, 0x1be799d3UL, 0x30fc674cUL, 0xced93746UL, 0xa122586cUL, 0x4d2c6a5UL, 0x7330363fUL, 0xefa1baceUL, 0x2dc2ac3eUL, 0x95c2b3d0UL, 0xddbdc6beUL, 0xf4ff2ed3UL, 0x3693357bUL, 0x3afb14a0UL, 0xc1b72ab8UL, 0xf1c1cfc9UL, 0xcd43234dUL, 0x49bdcab3UL, 0x3fd595a2UL, 0x160ff09UL, 0x3ca6ed31UL, 0x748063f7UL, 0x836bd186UL, 0x23be0b5cUL, 0x847aa66eUL, 0xfb28cfe2UL, 0x50280230UL, 0x9815db0UL, 0x7089476UL, 0x9384e8UL, 0xfe5e2af6UL, 0x90885054UL, 0x22794886UL, 0x670b741fUL, 0xf1272c4UL, 0x9c2f582aUL},
};

static unsigned long f7(unsigned long a0, unsigned short a1, unsigned long a2);

static unsigned long f7(unsigned long a0, unsigned short a1, unsigned long a2)
{
    unsigned long v2 = 02;
    unsigned char i1, i2, i3, i4;
    if (01 | 00) {
        for (i2 = 0; i2 < 3; i2++) {
            g_u16[2] = (unsigned short)((unsigned char)(a1) * (unsigned char)(a2));
        }
    } else {
    }
    v2 = 00;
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
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned long)fz_in[j][21], (unsigned short)fz_in[j][22], (unsigned long)fz_in[j][23]);
        fz_emp[j * 8 + 7] = fz_empreinte();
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
