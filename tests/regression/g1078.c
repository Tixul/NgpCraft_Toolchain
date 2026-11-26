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
    {0xefb7UL, 0xdead00bbUL, 0x8000a0a1UL, 0x5467UL, 0x183afUL, 0x1f69bUL, 0x7747UL, 0xbdffUL, 0xfe9cUL, 0x7fff2b95UL, 0x8f3cUL, 0x892dUL, 0xf261UL, 0xc21aUL, 0x993cUL, 0x22f5UL, 0x8328UL, 0xaa06UL, 0x6846UL, 0x4370UL, 0xffffb0c7UL, 0x6a96UL, 0xd702UL, 0xdaabUL},
    {0xc020UL, 0x7fffd6f9UL, 0xdead5d57UL, 0x16e6fUL, 0x3f43UL, 0xe88UL, 0x984eUL, 0xcc4bUL, 0xfffffc21UL, 0x4d19UL, 0xfaa2UL, 0xbc3fUL, 0xffff8d5cUL, 0xbdf3UL, 0x106d8UL, 0x4552UL, 0xdb32UL, 0xde3bUL, 0xdead5deeUL, 0x2632UL, 0xf709UL, 0x7fff179aUL, 0x4193UL, 0x7fe2UL},
    {0xa16dUL, 0x31caUL, 0x1f53UL, 0x4848UL, 0xc192UL, 0x26a5UL, 0xe357UL, 0xffffb70cUL, 0x7ffffdc3UL, 0x18ee4UL, 0xd23dUL, 0xffffb241UL, 0xcedaUL, 0x3b0dUL, 0x127fUL, 0xdeadb9a3UL, 0xbe6aUL, 0xfcffUL, 0xb10UL, 0xc221UL, 0xdd64UL, 0x8000c021UL, 0x7fffb177UL, 0x4d90UL},
    {0x83f2UL, 0xc955UL, 0x1635dUL, 0x4cc8UL, 0xf9e6UL, 0xd7b8UL, 0x2a06UL, 0xffffdac0UL, 0x7fff0446UL, 0x7aeeUL, 0xd549UL, 0xdead8675UL, 0xfcb5UL, 0x2a7dUL, 0xffff72e0UL, 0xfcd5UL, 0xb42aUL, 0x5f39UL, 0x7ffff68aUL, 0x4ddaUL, 0x16450UL, 0x6a62UL, 0x963dUL, 0x1c0b2UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xfde41982UL, 0xdb3f7058UL, 0x4ad63155UL, 0xd80b7915UL, 0x9eed14ffUL, 0xfd457c3fUL, 0x70eed678UL, 0x4137115aUL, 0x6e9bb023UL, 0x114e6f24UL, 0xb53155b1UL, 0x5aa3f0ceUL, 0xf5b8db78UL, 0xd39a45d2UL, 0xfda0b2cfUL, 0xe824ff33UL, 0x89bee528UL, 0xbe2fd245UL, 0x5f33a301UL, 0xad4520cUL, 0x7b92de5fUL, 0x885071abUL, 0x6cd0f8dcUL, 0x31fc2b6cUL, 0x70322db2UL, 0x4d44889eUL, 0x27c08135UL, 0xacbe9440UL, 0xc357868aUL, 0xb69f708fUL, 0xdc383d3aUL, 0x41043a7dUL, 0x983e8d5UL, 0x6b30adf6UL, 0xaf6a1f9aUL, 0x91d043a6UL, 0x7a22109fUL, 0x324dba1cUL, 0x1b567f5UL, 0xebc94f1aUL, 0x2d8b9992UL, 0xbc1852UL, 0xfdfa24abUL, 0xeb7f6409UL, 0x747f8c41UL, 0x5cef4229UL, 0xcb6f98acUL, 0xcff7742eUL},
    {0x6f167bb6UL, 0xec845805UL, 0xdaa56d74UL, 0x1b4d6eddUL, 0xc9d1a26UL, 0x84d139d3UL, 0xed362d9bUL, 0xdadbd465UL, 0x85aa8fcdUL, 0x47ebc28UL, 0x5ada9cceUL, 0xef27f576UL, 0xe464a96UL, 0x963c281UL, 0xd2fc4ceeUL, 0x32f1b4a8UL, 0x92f491b5UL, 0x1c7e7858UL, 0xf17ed15UL, 0x5a6abb3aUL, 0x56b3bcd7UL, 0xb75767aUL, 0xbacad05bUL, 0xe555ae1eUL, 0xecaaada4UL, 0x410dce5dUL, 0xd523267fUL, 0xed4f5644UL, 0x10a0f680UL, 0x7ddb1d87UL, 0x6ca9f39UL, 0x3913ede6UL, 0x3855987bUL, 0xf5053b28UL, 0x41af71b6UL, 0x63b33621UL, 0x8a2d5167UL, 0x44bf0f5bUL, 0x52dd8797UL, 0x8abe237cUL, 0x7ac5cUL, 0x648c8c84UL, 0x3bfea8bfUL, 0xdadb7480UL, 0xe0c8eda7UL, 0x3da80a04UL, 0x494e37e4UL, 0x1458b03bUL},
    {0x29e36d7UL, 0x2573ed68UL, 0xc67dc3eUL, 0xb9da37afUL, 0xfbeeccaaUL, 0xf56b48f7UL, 0xfab694e0UL, 0x3711a6c4UL, 0x1d18d210UL, 0x87e6e8eaUL, 0xa1b9db32UL, 0xa6de5cdbUL, 0x314849abUL, 0x20b4c3f8UL, 0xe118e6e9UL, 0xd9fc56abUL, 0x9594e8b9UL, 0x12c2bcceUL, 0xa83cf43bUL, 0x8b031418UL, 0x84b1c4b4UL, 0x1ccb99e8UL, 0x1d8ad40bUL, 0xc3c9b1cUL, 0x7dfc33a3UL, 0xc1bc8863UL, 0xe781961UL, 0x2f65edfdUL, 0x17f7a220UL, 0xa213984aUL, 0x7f5fdd22UL, 0x1fcd7f76UL, 0x396972cdUL, 0xc08b06c9UL, 0x6c034cb7UL, 0x405663b5UL, 0x1fea6bb0UL, 0xb27cb28fUL, 0xa13b4f96UL, 0x4e23182fUL, 0x8ecb7f21UL, 0xc2f866caUL, 0x2973c18aUL, 0xc7f1485fUL, 0x17176105UL, 0xfbd7bb69UL, 0x74b5c9b4UL, 0xa98eda69UL},
    {0x90897c9bUL, 0xc3d809c7UL, 0x6f1d1d1aUL, 0x785fbbeUL, 0xc0efe931UL, 0xf772528dUL, 0xe37e31b1UL, 0xea7944ddUL, 0x4caa4309UL, 0x386f579bUL, 0x8c3da47bUL, 0xb197d7b1UL, 0xe95e59adUL, 0xd9c34bf0UL, 0x7cc7239aUL, 0x8214fd47UL, 0x48597a3fUL, 0x4328680dUL, 0x50954b25UL, 0x67a3f2bdUL, 0xa160fec7UL, 0x6ac0be8aUL, 0x3d3b43e6UL, 0xe3efc648UL, 0xe9939346UL, 0x17a0061dUL, 0xaafb612UL, 0xe7a35a7eUL, 0x540c6d5cUL, 0xe7191bfcUL, 0x4cd156a9UL, 0x42628a29UL, 0xaf31cffcUL, 0xe6813b9fUL, 0x6d9b8e26UL, 0xc30258eUL, 0xee99794bUL, 0x279dd89aUL, 0xbc7db96bUL, 0x6875952dUL, 0x5d6ee832UL, 0xf6ab4d83UL, 0xb4273cb2UL, 0x419ce0d8UL, 0xf4822b39UL, 0xe2e47c5UL, 0x4eb25d6cUL, 0x51abfd35UL},
};

static unsigned char f0(signed char a0, short a1, short a2);

static unsigned char f0(signed char a0, short a1, short a2)
{
    unsigned char v0 = 032767;
    unsigned short v1 = 02;
    short v2 = (short)0x8000U;
    unsigned char i1, i2, i3, i4;
    t_s32[(00 >> ((v0) & 7)) & 3] = (long)((unsigned char)((unsigned long)(*p_u8) - (unsigned long)(t_u32[(*p_u16) & 3])) * (unsigned char)(0 || (v2)));
    t_u32[0 & 3] = (unsigned long)((long)(v2) >> ((v1) & 31));
    return (unsigned char)(t_s32[0 & 3]);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((signed char)fz_in[j][0], (short)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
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
