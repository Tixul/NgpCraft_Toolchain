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
    {0xee2cUL, 0xc158UL, 0x8534UL, 0x7b88UL, 0x568fUL, 0x5acUL, 0x7fff5f9cUL, 0xc723UL, 0x98c9UL, 0x54baUL, 0x1052eUL, 0x8000dbd4UL, 0xb9b3UL, 0x7fff5997UL, 0xbb72UL, 0xe822UL, 0xfcbeUL, 0xb0a7UL, 0x7586UL, 0x6043UL, 0xde56UL, 0xbe5fUL, 0xaca8UL, 0xd2bdUL},
    {0xb3f7UL, 0x111eUL, 0x8975UL, 0x4d55UL, 0x1f40bUL, 0xf899UL, 0x3586UL, 0xcfe0UL, 0x8e16UL, 0x76a5UL, 0x620UL, 0x3831UL, 0xb137UL, 0x3641UL, 0x4593UL, 0x6187UL, 0xdead363bUL, 0xab8dUL, 0x8719UL, 0xd6a8UL, 0xd6efUL, 0x9cf1UL, 0x662dUL, 0x7fffeb07UL},
    {0x848UL, 0x41f5UL, 0xfaf6UL, 0xd41cUL, 0xf92UL, 0xdeaddafbUL, 0xe09eUL, 0xa740UL, 0x1a107UL, 0xdeada451UL, 0x1755dUL, 0xefb5UL, 0x16dfUL, 0xb1d2UL, 0xdc4dUL, 0x289UL, 0xffffba13UL, 0x3f76UL, 0x66bdUL, 0xdeadd863UL, 0x8b69UL, 0xa246UL, 0xdead4918UL, 0x7fff46adUL},
    {0x15daUL, 0xfc51UL, 0xffffe47cUL, 0x39c8UL, 0x8000cb55UL, 0xfffff6beUL, 0x82b2UL, 0x6f20UL, 0x6021UL, 0x1addaUL, 0xffffbe3dUL, 0x26f4UL, 0x6b16UL, 0x7fff3749UL, 0x9dbeUL, 0x7a55UL, 0x6937UL, 0xffff8e5fUL, 0x1ed8UL, 0x6193UL, 0xd6d0UL, 0x13776UL, 0x2116UL, 0xedUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x22ef8aeeUL, 0x1125a906UL, 0x3ea6702bUL, 0x954df768UL, 0xbaf1632UL, 0x4e7e7658UL, 0x9adc33b9UL, 0x6d5b4358UL, 0xda7639dfUL, 0x53c88787UL, 0x85203e10UL, 0xc262e09fUL, 0x7794f229UL, 0x23a2e82UL, 0xa4e7a393UL, 0xb90ed2e9UL, 0xfdcbdc0cUL, 0x79d3623aUL, 0xa6260132UL, 0x3237db07UL, 0xf6b63017UL, 0x291175c4UL, 0xdb0f8aeUL, 0x4d667051UL, 0xd04198d5UL, 0xd99fd237UL, 0xbc8116b8UL, 0x50cb0321UL, 0xb058e981UL, 0x11a7061UL, 0x1fdd5658UL, 0xbd8f466fUL, 0x3b61caf7UL, 0x9bd22f56UL, 0x9feb7800UL, 0xf289a60eUL, 0x8b992b44UL, 0x216bfbf0UL, 0x6d2acf21UL, 0x4ec0767UL, 0xc3ad9fe9UL, 0x6516453cUL, 0x46d08f73UL, 0x3cc8474dUL, 0x7f5f7acdUL, 0x9f491870UL, 0x9b8f72baUL, 0x10ddc8d6UL},
    {0x970d9f51UL, 0x4815a1eUL, 0x76853a15UL, 0x2a612cd3UL, 0xa38738abUL, 0x8c53f1fbUL, 0x7f104a8dUL, 0x16234f1dUL, 0x84634e37UL, 0x4b83e6c7UL, 0x5ee9e9e2UL, 0xa5580fd8UL, 0x1b86e343UL, 0x3df27f1fUL, 0x5a764c04UL, 0xf444a751UL, 0x72da060UL, 0xa11283faUL, 0x592d53bdUL, 0x8d4972d9UL, 0xd2ab7268UL, 0x43a55a77UL, 0x4d322ec3UL, 0x3daba04aUL, 0x207f59caUL, 0x8166f926UL, 0xa472b915UL, 0xd9d43d9dUL, 0xb85dd64cUL, 0x8b4697fUL, 0x5873562aUL, 0xdfd28890UL, 0x944b5efcUL, 0xcc5202d3UL, 0x63bc18adUL, 0xa45c8a9bUL, 0x1e38bcc3UL, 0xca65262eUL, 0x8d7dca3dUL, 0x977462ecUL, 0xdc173b6aUL, 0x8dd34324UL, 0xe3429c0UL, 0x54dfc526UL, 0x6b3758a2UL, 0x2ca86afaUL, 0x7a52ac1bUL, 0x5991df01UL},
    {0x5c771eUL, 0x63d880c0UL, 0x93169ffdUL, 0xc56d819eUL, 0x5961611fUL, 0x32906c84UL, 0xa05d8bbUL, 0xfbd341abUL, 0x99a50ba3UL, 0x18de4681UL, 0xb5966a6aUL, 0xb1d42201UL, 0xc5a6b265UL, 0xec3c2d20UL, 0xa620580bUL, 0xf3a77799UL, 0x9c43389aUL, 0xd9d62029UL, 0xe12fbd4aUL, 0xdc1114d6UL, 0xb8eb1a50UL, 0xb63619d9UL, 0x18fa9239UL, 0x6a2e3e3UL, 0xae87bd0eUL, 0x63bb99eeUL, 0x3041f93eUL, 0x6833c2b8UL, 0x76c73672UL, 0xab6de7d3UL, 0x659a1b61UL, 0x9a12cd73UL, 0x88f2aeffUL, 0xabb45193UL, 0x1d77832cUL, 0x4e0c9f9aUL, 0x94dbad2eUL, 0xe4a714f7UL, 0x277b2984UL, 0xa383a8a7UL, 0xe9aa5437UL, 0x27d77800UL, 0x663f1feaUL, 0x1df1ee1bUL, 0x8ea1abeaUL, 0x950871e7UL, 0x6dc9409eUL, 0xba09dcc6UL},
    {0xe1f84e1cUL, 0xe7b70ddfUL, 0xbb653accUL, 0xfb1a7e5bUL, 0x75c2dfd2UL, 0xefb9982dUL, 0xe63c3469UL, 0xe4024327UL, 0xacd4a007UL, 0x3658e9a4UL, 0xf4504cdUL, 0x84f007acUL, 0xd727ccc8UL, 0xe2ff35fcUL, 0x4b3853ffUL, 0x58be16fcUL, 0x526702f9UL, 0x6a1c580bUL, 0x20d8dea9UL, 0xbd99658fUL, 0x9821a0a4UL, 0x149a5c10UL, 0x32b020e8UL, 0xfa696be1UL, 0xfb043b6eUL, 0x424f7c2cUL, 0x8780e382UL, 0xd108b126UL, 0x5315258UL, 0x71a7bf9eUL, 0x2db39d5dUL, 0x63083b2eUL, 0xa2d54f58UL, 0xb2ce14cUL, 0x8fc78860UL, 0x11d0f45UL, 0x381eb5acUL, 0xcd87f054UL, 0x634388ecUL, 0x2e281297UL, 0xc0d37178UL, 0x6ee63977UL, 0x134f1f4UL, 0xc8b463fbUL, 0xe350af1UL, 0xd08dab5dUL, 0x6c702c32UL, 0x7ca7b4efUL},
};

static short f0(signed char a0, short a1, unsigned short a2);

static short f0(signed char a0, short a1, unsigned short a2)
{
    unsigned long v0 = 032767;
    unsigned char i1, i2, i3, i4;
    t_s32[((unsigned short)(0x12345UL) ^ (unsigned short)(v0)) & 3] = (long)((unsigned long)t_s32[((unsigned short)(0x12345UL) ^ (unsigned short)(v0)) & 3] - (unsigned long)((t_s32[0 & 3]) & 7));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((signed char)fz_in[j][0], (short)fz_in[j][1], (unsigned short)fz_in[j][2]);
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
