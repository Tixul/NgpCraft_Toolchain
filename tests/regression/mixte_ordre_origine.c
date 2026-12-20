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
    {0x4138UL, 0x93b6UL, 0xc8d5UL, 0xcfa9UL, 0xb2b8UL, 0x654aUL, 0x369dUL, 0x8000e6ecUL, 0xffffa031UL, 0xffff9414UL, 0x6b6UL, 0x1dadcUL, 0x5dedUL, 0xf665UL, 0x2dc5UL, 0xdead1984UL, 0x9bc3UL, 0x7fff1b0cUL, 0x431eUL, 0xdead9ec8UL, 0xffff052fUL, 0x6038UL, 0xc996UL, 0xaa7UL},
    {0x667dUL, 0x7a3eUL, 0xa5c4UL, 0xdead3b83UL, 0xfd50UL, 0xa305UL, 0x546fUL, 0xef89UL, 0xf166UL, 0xd511UL, 0x1f6e4UL, 0xabf2UL, 0xcf38UL, 0x19d90UL, 0x1b442UL, 0x5459UL, 0xeffdUL, 0x140bfUL, 0x72f9UL, 0x28cdUL, 0xdd39UL, 0xe3c2UL, 0xe391UL, 0x8446UL},
    {0x8000aac0UL, 0xffff00bbUL, 0x7fff8aa8UL, 0xd47cUL, 0xb5b6UL, 0x3f43UL, 0xa5ffUL, 0x8000c254UL, 0x8000e6b8UL, 0x4c8dUL, 0xec82UL, 0x18826UL, 0xdead66ddUL, 0x3142UL, 0xb8aeUL, 0x7fff5bfbUL, 0xcf5UL, 0xb821UL, 0x602aUL, 0xc5c1UL, 0xe9aaUL, 0xe136UL, 0x9cb7UL, 0xf65cUL},
    {0xaa33UL, 0x35acUL, 0xdead0cdbUL, 0x14a42UL, 0x851fUL, 0x7f0UL, 0xe1f6UL, 0xffff4ceeUL, 0xffff113aUL, 0x196bdUL, 0xa30cUL, 0x601cUL, 0x35bUL, 0x8e1eUL, 0xf6dcUL, 0x1a800UL, 0x1bd3dUL, 0x2f95UL, 0x351bUL, 0x8000edcbUL, 0x29c3UL, 0xe59UL, 0x1bc2eUL, 0xffffaf05UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xac8aebd9UL, 0xdd2cbeb6UL, 0xdc993cc7UL, 0x3eb006f4UL, 0xce5197b2UL, 0xc12ad910UL, 0x70f04a51UL, 0xcee955fUL, 0xe761c307UL, 0x35a9dcb2UL, 0xc55da056UL, 0x3c57f4fcUL, 0x27045751UL, 0x694dba82UL, 0xa172e9f1UL, 0x5f009a9dUL, 0xfead156UL, 0xac6bf651UL, 0x9fcb08fUL, 0xbf6b53e7UL, 0xbb0d2b2UL, 0xd8663be4UL, 0x85c7f584UL, 0xbca8dc08UL, 0x8c604b17UL, 0x36b9dfd6UL, 0x22254a93UL, 0x26724469UL, 0x8cefc23bUL, 0x922d1cbUL, 0xcfe35f0fUL, 0x5d88c915UL, 0x3d7bc29aUL, 0x6a6bf589UL, 0xd66fd61aUL, 0x26cc721eUL, 0xc05ba85eUL, 0x78e4a6c1UL, 0x38958ce2UL, 0xb4ea323fUL, 0xcc65d010UL, 0xc4ff849eUL, 0x7de160a0UL, 0xfa802fd6UL, 0x7f626642UL, 0x2fe2c31eUL, 0x52482aebUL, 0xb62c5fe4UL},
    {0xb9eb9641UL, 0x52f1e1a4UL, 0x8094cbe8UL, 0xa5884f81UL, 0x96d41895UL, 0x34a84ff9UL, 0x529612c8UL, 0x1adc8666UL, 0xb628066UL, 0x9f4b15bUL, 0xb17f2085UL, 0x3cca17dbUL, 0xaccd474bUL, 0x92d7e5bfUL, 0x9a2e652eUL, 0xc44fec14UL, 0x3d82e0c4UL, 0xcf686d3eUL, 0x52b2cf3dUL, 0x2bb38e27UL, 0xf964c756UL, 0xb10e81eUL, 0x19102e2eUL, 0x4bcccebcUL, 0x65a84916UL, 0x360b2074UL, 0x4f78902UL, 0x889f130eUL, 0x72c72990UL, 0xc525356aUL, 0x5eef9c93UL, 0xbca89155UL, 0xc12ef012UL, 0x251a4667UL, 0x2a4eb3c9UL, 0x3b019783UL, 0x7c4b4fb8UL, 0x4400ac60UL, 0x6e629d73UL, 0x67112c1fUL, 0xd14d46c8UL, 0x6f287853UL, 0xe634a33bUL, 0x17210e8cUL, 0xc4449032UL, 0x3f4f4d88UL, 0x85fe55caUL, 0x70e2fbedUL},
    {0x2fd44524UL, 0x7e92bdb8UL, 0xe6be17eeUL, 0x9f8bbce0UL, 0x908b8bcUL, 0xee6c06fUL, 0x2c63597dUL, 0x677118faUL, 0x8bb0b099UL, 0xe8e37b1aUL, 0xe6f6a1e5UL, 0x35778d4dUL, 0xa4e0134dUL, 0xfaa0ed86UL, 0xa0c0d52aUL, 0x9b968915UL, 0xfd90e8a6UL, 0x6fdc40a3UL, 0x41e64007UL, 0x63845d72UL, 0x55517726UL, 0xed3b38d3UL, 0x69b62b5UL, 0xfb895851UL, 0xd2d2f797UL, 0x792f99UL, 0xc9887587UL, 0x309a335bUL, 0x9ca568ceUL, 0xfc32a331UL, 0x8f14d124UL, 0x87ac37a9UL, 0xe1cfa72bUL, 0x6271f7f5UL, 0xbc1aedf7UL, 0x2d92efcaUL, 0x41b1e39cUL, 0xb1d4b99cUL, 0xa493807eUL, 0x3197897cUL, 0xe9f733a8UL, 0x555d1c0dUL, 0xfcf3ce27UL, 0xe7760a12UL, 0x97f5739cUL, 0xc5343379UL, 0x95d59472UL, 0x28c7c2afUL},
    {0x77eb182aUL, 0x1ca5d1a7UL, 0x37a5475eUL, 0xa9b40f67UL, 0xab612f9eUL, 0xd3ffa153UL, 0xba17bd0cUL, 0xe9e2aee7UL, 0x89d93b71UL, 0xf6fc4d72UL, 0x66b443f3UL, 0xf7f1bcf0UL, 0x36e31f16UL, 0xffeecf39UL, 0x1b66cf36UL, 0xa16a9dbdUL, 0xfe267c4UL, 0xbb976c76UL, 0x10299975UL, 0x8abc9e1bUL, 0xf88a542dUL, 0x7a8123d5UL, 0x29c6456aUL, 0xa141fcc7UL, 0x2f60d28UL, 0x5b86c542UL, 0x62ca9e93UL, 0x38f468aeUL, 0x84969fb2UL, 0xabeed1a6UL, 0x9a2ecfa5UL, 0xbf9fd84eUL, 0xc122f9a6UL, 0x7609b75eUL, 0x3e30e601UL, 0x8aa510dUL, 0x65bc3db4UL, 0xdd0cd2e5UL, 0x79624dccUL, 0xe5eab005UL, 0x79072a86UL, 0xf0744a2aUL, 0xe1819b89UL, 0x125fd415UL, 0xf7c7e767UL, 0xcc92cb78UL, 0xd80584faUL, 0x9fee9b3fUL},
};

static unsigned long f2(long a0, long a1, short a2);
static signed char f4(unsigned short a0, unsigned char a1, short a2);
static unsigned char f5(long a0, short a1, unsigned short a2);

static unsigned long f2(long a0, long a1, short a2)
{
    unsigned char i1, i2, i3, i4;
    g_u8[2] += 01;
    return 00;
}

static signed char f4(unsigned short a0, unsigned char a1, short a2)
{
    unsigned long v0 = (unsigned long)0x8000U;
    long v2 = (long)0x12345UL;
    unsigned char i1, i2, i3, i4;
    g_s32[1] = (long)(g_u8[2]);
    return 00;
}

static unsigned char f5(long a0, short a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)0xffffU;
    unsigned long v1 = (unsigned long)0x8000U;
    unsigned short v2 = (unsigned short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if (1) {
        (*p_u8) = (unsigned char)((unsigned char)(f2(a2, t_u16[(0) & 3], a0)) != (signed char)(f4(v2, 0, v1)));
    } else {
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
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (long)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned short)fz_in[j][12], (unsigned char)fz_in[j][13], (short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((long)fz_in[j][15], (short)fz_in[j][16], (unsigned short)fz_in[j][17]);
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
