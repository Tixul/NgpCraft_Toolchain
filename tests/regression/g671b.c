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
    {0x7fff100eUL, 0xdeade71bUL, 0xfefbUL, 0xa80eUL, 0x6505UL, 0xd4ffUL, 0xa81eUL, 0xb38UL, 0x1883UL, 0x37baUL, 0xc6c6UL, 0x2eafUL, 0x1567UL, 0x4c4bUL, 0x15c4bUL, 0x772dUL, 0x277aUL, 0x7850UL, 0x4c5eUL, 0x58c4UL, 0x1aa18UL, 0x12c55UL, 0xa6f2UL, 0x16323UL},
    {0xffff5ec1UL, 0x2c79UL, 0xbd47UL, 0xdead93fbUL, 0x7fffb242UL, 0x7c74UL, 0x6583UL, 0x4e3eUL, 0xd226UL, 0x9f12UL, 0x640eUL, 0x7fff0f84UL, 0x3707UL, 0xfd88UL, 0x6028UL, 0xffffd159UL, 0x9dcaUL, 0xa27cUL, 0x462dUL, 0xbac4UL, 0xc023UL, 0x3a00UL, 0xffffd0b9UL, 0xb903UL},
    {0xf07cUL, 0xca42UL, 0x2597UL, 0x40fdUL, 0xd884UL, 0xe813UL, 0x7b03UL, 0x66baUL, 0xc6d6UL, 0x13a1dUL, 0x58b2UL, 0x455dUL, 0xdcfbUL, 0x913aUL, 0x80009787UL, 0x19644UL, 0x5881UL, 0xa044UL, 0x8000c337UL, 0xdae9UL, 0xffffa0fdUL, 0x8000376cUL, 0xee4fUL, 0xbd2dUL},
    {0x63a5UL, 0xff5UL, 0x2e01UL, 0xd47bUL, 0x9394UL, 0x8000158fUL, 0x2410UL, 0xed90UL, 0x8000b0b5UL, 0x1bc6UL, 0x56a3UL, 0xdead82a7UL, 0xac22UL, 0x1c39bUL, 0x80009f0fUL, 0xbad0UL, 0x8d3UL, 0x1d64UL, 0x86c2UL, 0x5ee9UL, 0x2dccUL, 0xdeadc534UL, 0x1c9adUL, 0xf1a4UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x50cfaf4aUL, 0xbb9cee9cUL, 0x2412778bUL, 0xfea5974aUL, 0xdf630384UL, 0x5a2c01f2UL, 0x20221b45UL, 0x6d16fd1fUL, 0x5dee895dUL, 0xb604f33dUL, 0x1b6b334cUL, 0x64850023UL, 0x4ae46c3UL, 0x87e3e26aUL, 0x15c1eee8UL, 0x871f6e40UL, 0xe2cfb757UL, 0x160bae85UL, 0x973ada6fUL, 0x40d1b4dUL, 0xbccb61c7UL, 0x3d982735UL, 0x75964948UL, 0x9e670f02UL, 0x5bce2ea3UL, 0xdfcc997eUL, 0x1e3cf8d3UL, 0xb452fb87UL, 0x58a316a6UL, 0xa027a14bUL, 0x3c3c6207UL, 0xe7a3ad86UL, 0x2ad680adUL, 0x559f6c3eUL, 0x92fa3ed3UL, 0x961498b4UL, 0x51c9c5afUL, 0xe039c0efUL, 0xdf604a61UL, 0x1a54f949UL, 0x3f5c6f57UL, 0x5ee8bdfaUL, 0xba3c6cfUL, 0x4eb31d47UL, 0xd56b33a3UL, 0x7785f5f3UL, 0xff7a8a4bUL, 0x550c631bUL},
    {0x4a525a8aUL, 0x48dfe867UL, 0xf54b44ecUL, 0x120d7a16UL, 0x63bf1a5eUL, 0xb61e7f2UL, 0xb58a3d31UL, 0xd003531UL, 0x5468a04UL, 0x8b701099UL, 0x32ba3d16UL, 0x1ffe5b15UL, 0xb8903e08UL, 0x8336a5fbUL, 0x22cfcdb5UL, 0xcc9b2136UL, 0x908fa09dUL, 0xeabafe0UL, 0xbe4c7cb5UL, 0x3fdea3bcUL, 0x538e42aeUL, 0xc1216063UL, 0x500e02ffUL, 0xd03c31dbUL, 0x90e35a59UL, 0x89bbdad9UL, 0xaceba204UL, 0x9100ecfeUL, 0x8279f419UL, 0xc67db673UL, 0x389caaebUL, 0x1ebb8793UL, 0x21ce83f6UL, 0x11c5d2e4UL, 0x97b03461UL, 0xdda0c924UL, 0x18f24ca8UL, 0x88f88977UL, 0xebea4eabUL, 0xe067b405UL, 0x5fa6ecf8UL, 0xd903a6ceUL, 0x89b794a7UL, 0xf65d999UL, 0x46b97cfeUL, 0x203ab0a6UL, 0x54c0c113UL, 0x9c8291dcUL},
    {0x28ce73a5UL, 0xcdcad436UL, 0x29c22031UL, 0x33f254cUL, 0xe56697e2UL, 0x720aa0c8UL, 0xb339f23cUL, 0x76144f36UL, 0x43b255c1UL, 0x1e1b06f2UL, 0x197109d7UL, 0x906499c6UL, 0xe36e64ddUL, 0xc1b7f85cUL, 0x9be0c22aUL, 0xcef0a2e7UL, 0x6273eaafUL, 0xb5240e1UL, 0xf57031f8UL, 0xa9cebf7eUL, 0x69c235e6UL, 0xebe55431UL, 0x36468682UL, 0xe53a6176UL, 0xaeef1e44UL, 0x1daebbbfUL, 0x94baece7UL, 0x1d52ed1aUL, 0xd1cb79c5UL, 0xc8230023UL, 0xf8e2d64eUL, 0x75a42f6UL, 0x3f21a6a4UL, 0xcc703a3dUL, 0x31ec617aUL, 0x84c47ed4UL, 0xe2bafa98UL, 0xbab08d5UL, 0xb12edb1dUL, 0x837329dfUL, 0x225f04d0UL, 0x524fdd42UL, 0x6831b122UL, 0xb774b2ebUL, 0x6aaf2cb5UL, 0xeda0bb16UL, 0x36a83346UL, 0xf7b5696UL},
    {0xd77caf07UL, 0x2ac45deeUL, 0xc2bf109eUL, 0xa958f46UL, 0x44260ca2UL, 0xdd1be297UL, 0xf917dba4UL, 0xaf50d3d7UL, 0xb440ffdUL, 0x7682d65fUL, 0xa7a2c261UL, 0x14244197UL, 0x5ae66214UL, 0x29dbf128UL, 0x41d0a32fUL, 0x61cd3518UL, 0xb739fa5eUL, 0xbae58d04UL, 0x3dcece75UL, 0x716a976UL, 0x29ac4aeeUL, 0x7cb415fUL, 0xfc9040e0UL, 0x6ef9aad7UL, 0x5976391cUL, 0x3609596cUL, 0x511fde89UL, 0x14375f85UL, 0x16c7dee1UL, 0xfea0f165UL, 0x2eb8a525UL, 0x9f8298a1UL, 0xf6fe7629UL, 0xb973a47bUL, 0x1fedfd1bUL, 0xe1844bb3UL, 0x3bdc66c9UL, 0x5949d441UL, 0x8f3c0183UL, 0xb45fbf82UL, 0x11980d44UL, 0x2b75dc77UL, 0xf9d10bb3UL, 0x7fca9789UL, 0xfa82c84cUL, 0xc79bf2dUL, 0xb269ad1bUL, 0x6604cf0eUL},
};

static signed char f1(unsigned long a0, unsigned char a1, unsigned long a2);
static short f4(short a0, unsigned long a1, unsigned long a2);

static signed char f1(unsigned long a0, unsigned char a1, unsigned long a2)
{
    long v0 = (long)0xffffU;
    unsigned char i1, i2, i3, i4;
    g_u16[0] = (unsigned short)((a2) & 15);
    return 00;
}

static short f4(short a0, unsigned long a1, unsigned long a2)
{
    long v0 = 0127;
    unsigned char i1, i2, i3, i4;
    return (short)((unsigned long)((long)(f1(3, a0, g_u16[1])) >> ((f1(128, g_s8[0], 0)) & 31)) + (unsigned long)(f1(v0, g_s32[1], g_u32[0])));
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
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (unsigned char)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((short)fz_in[j][12], (unsigned long)fz_in[j][13], (unsigned long)fz_in[j][14]);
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
