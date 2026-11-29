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
    {0xe595UL, 0x16d9UL, 0xdc55UL, 0x2f3fUL, 0x433eUL, 0xdead0207UL, 0xcdUL, 0x1f6aUL, 0xbd8dUL, 0x92ebUL, 0x800045c5UL, 0x3b91UL, 0x452dUL, 0xfac8UL, 0x55deUL, 0x120dUL, 0x4c14UL, 0xe9e1UL, 0x7f83UL, 0x8000a00bUL, 0x7fe2UL, 0xe379UL, 0x7fff8cf9UL, 0xf13cUL},
    {0xb233UL, 0xffff021bUL, 0x99f1UL, 0x1662UL, 0xcf53UL, 0xad81UL, 0x3a03UL, 0xb940UL, 0xffffb56dUL, 0xc1a2UL, 0x92abUL, 0x4896UL, 0x7d72UL, 0xa528UL, 0xf0aeUL, 0x754eUL, 0x8034UL, 0xca5cUL, 0x93e4UL, 0xef14UL, 0x800090ecUL, 0x1c738UL, 0x3f5bUL, 0x961fUL},
    {0x8bcUL, 0x81eUL, 0xb979UL, 0xa5fdUL, 0x8000f058UL, 0xc203UL, 0x18febUL, 0x588aUL, 0x2c53UL, 0x7291UL, 0x34a0UL, 0xe701UL, 0xa0d6UL, 0x7fff9ebeUL, 0xb61bUL, 0xa9dUL, 0x86ddUL, 0xaddcUL, 0x8936UL, 0x5b0fUL, 0x6444UL, 0xb445UL, 0x8b51UL, 0xa5acUL},
    {0xd8b6UL, 0xe0e0UL, 0x70d0UL, 0x8000eb32UL, 0x8000120dUL, 0x77UL, 0xf5UL, 0xae8dUL, 0x319aUL, 0x3b32UL, 0x1fdd3UL, 0x8992UL, 0x7b9cUL, 0x1487fUL, 0xe544UL, 0xbbb1UL, 0x98dUL, 0xbb73UL, 0x552aUL, 0x7d8UL, 0x587dUL, 0x2448UL, 0xc042UL, 0x3a67UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xfaed9d68UL, 0x631b93bbUL, 0xa244ae8dUL, 0x5ec3d6c4UL, 0xabd2df58UL, 0xafadbc59UL, 0x30102cc1UL, 0xc2215c59UL, 0xe64b7c9dUL, 0x4d5ba17UL, 0x804d772bUL, 0xb585b051UL, 0x8bbb82edUL, 0xe1d60acaUL, 0x70a536bdUL, 0x7f22516cUL, 0x28b214c3UL, 0xb59fccf4UL, 0x827c9779UL, 0x196c61fcUL, 0x2cf38a82UL, 0x11477cd5UL, 0x4724d166UL, 0xbe5ddd5cUL, 0x2e837efbUL, 0x3efa06b4UL, 0xc83d3da9UL, 0x92a948f7UL, 0x8e663f3dUL, 0x9f261346UL, 0x4d04f6c0UL, 0x6e4fe447UL, 0x5365f35cUL, 0x9d74ade7UL, 0x36893960UL, 0x530b0919UL, 0xacca55d9UL, 0xc6829cdfUL, 0x9693f241UL, 0x46f02445UL, 0x95628622UL, 0xb5f9e45fUL, 0xa8881219UL, 0xaf2332c6UL, 0x67f9cce9UL, 0x8c55d3bcUL, 0xb82aec68UL, 0xd5b63e7cUL},
    {0xb0b9781UL, 0x141124b4UL, 0xcc3d00c6UL, 0x870811dUL, 0x800b90f0UL, 0x5a167824UL, 0xbb9e0841UL, 0x751a8e26UL, 0x94e309aUL, 0xd9828c90UL, 0xc8fc404fUL, 0xafaf237eUL, 0xb8587e9aUL, 0xe68dab72UL, 0x30cd4953UL, 0xe6749f03UL, 0x3ccefa12UL, 0xdc9a0634UL, 0x978fe409UL, 0x1b1235f7UL, 0x3330489dUL, 0x71aec3a9UL, 0x57882795UL, 0xd4fd36d9UL, 0x9149b55cUL, 0xcb149fe7UL, 0x5f345311UL, 0x44117064UL, 0x86da057fUL, 0x1d3fcc61UL, 0xb03ed5f0UL, 0xffc92bbeUL, 0x99122f16UL, 0xc35c0b7UL, 0xa68beb15UL, 0xed489d0dUL, 0xff2e56c8UL, 0xf67565c8UL, 0xc383ba58UL, 0x47610d5eUL, 0x6c210697UL, 0xe51afc1aUL, 0x8dc1fb10UL, 0x1e84e0abUL, 0x93f6a310UL, 0xce0c5e2fUL, 0x404c5f52UL, 0x3adf0f99UL},
    {0xff4110ebUL, 0x652354ccUL, 0xe7a28907UL, 0xbb2b3c47UL, 0x5300f493UL, 0xdc45fd84UL, 0x7b47ee98UL, 0xa5a7826dUL, 0xf67d2177UL, 0xad2146a2UL, 0x44d8bfe1UL, 0x16e4827fUL, 0x6099bc6dUL, 0xb8146be4UL, 0x30f1cfa8UL, 0xbf8f83a7UL, 0x435bb27fUL, 0x7b627eb1UL, 0x68c4def9UL, 0xf08b0fadUL, 0x6d91989aUL, 0x3e1c0d27UL, 0xf73ec726UL, 0x6afa71e2UL, 0x662cc78eUL, 0xe68bbb62UL, 0xc6cec5beUL, 0xdf691ba5UL, 0x4a10299cUL, 0x45699b99UL, 0x7b89e2b4UL, 0x96d397c2UL, 0x100b19a0UL, 0x2a56d74aUL, 0x971ab3fbUL, 0x32790926UL, 0xeda811e9UL, 0x29db3771UL, 0xeb3e0a9fUL, 0xefc878a8UL, 0x6a98c138UL, 0xd6665128UL, 0x439cb0f4UL, 0x50245431UL, 0xd2ebcdceUL, 0xe8a4fa37UL, 0x83d90195UL, 0x6e993caeUL},
    {0x560cf640UL, 0x7d1b77bcUL, 0x3afaf8c0UL, 0xed76201eUL, 0x9714546aUL, 0xb529104dUL, 0x7b5e9d1eUL, 0x41ed383dUL, 0xb5b39725UL, 0x7dbbb3b0UL, 0x49552f6cUL, 0xa87f67deUL, 0x76412b8bUL, 0x133ea022UL, 0x5b8b4519UL, 0x69dce949UL, 0x9d3f6133UL, 0xb8b1aa0cUL, 0x651782f5UL, 0x5561a1c3UL, 0x17c1d409UL, 0xe9d1c523UL, 0x426151f4UL, 0xef00dcfaUL, 0x99cca18fUL, 0xc6d94e74UL, 0x4c5b6770UL, 0xbacd8212UL, 0xdf5b476bUL, 0x6760cb6UL, 0x80b10091UL, 0xc327cfb1UL, 0xcc0ee343UL, 0xed42d72cUL, 0xb5703eb2UL, 0x88a2c32dUL, 0x8e8e6fbUL, 0x3adb3c2eUL, 0x7dfaea0cUL, 0xad1ae411UL, 0xf26c7174UL, 0x8cae58aeUL, 0xe01eae6cUL, 0x1352bf4UL, 0xcafba6afUL, 0xea794143UL, 0x48058450UL, 0x102cc7caUL},
};

static short f1(long a0, unsigned long a1, long a2);
static unsigned long f3(short a0, signed char a1, unsigned char a2);
static short f5(unsigned long a0, signed char a1, long a2);

static short f1(long a0, unsigned long a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned long f3(short a0, signed char a1, unsigned char a2)
{
    signed char v2 = 07;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
        v2 = (signed char)(f1(a2, 0, 0));
    }
    t_s8[0 & 3] = (signed char)((unsigned char)(t_u16[(t_u32[0 & 3]) & 3]) >= (signed char)(g_s32[1]));
    return 00;
}

static short f5(unsigned long a0, signed char a1, long a2)
{
    long v0 = (long)0x7fffffffUL;
    signed char v2 = 0127;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        g_s8[3] = (signed char)((unsigned char)(f3(t_s8[0 & 3], g_s8[2], 0x8000U)) & (unsigned char)(v2));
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
        fz_res[j * 8 + 1] = (unsigned long)f1((long)fz_in[j][3], (unsigned long)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (signed char)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (signed char)fz_in[j][16], (long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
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
