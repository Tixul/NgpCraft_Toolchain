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
    {0xc821UL, 0x8e4UL, 0x8000e732UL, 0x6ddUL, 0x87d8UL, 0xdead2387UL, 0xdeadfeacUL, 0xcd63UL, 0xf671UL, 0x5f98UL, 0xf227UL, 0x3a7bUL, 0x19f3UL, 0x564fUL, 0xffffc13bUL, 0x2708UL, 0xffff4dc0UL, 0xe82eUL, 0x4b7bUL, 0x8893UL, 0x12dffUL, 0x6164UL, 0x8affUL, 0x45c4UL},
    {0x14f72UL, 0xea55UL, 0xc039UL, 0x78f9UL, 0xf172UL, 0x8000bd90UL, 0x324dUL, 0x800034bcUL, 0x5f8bUL, 0x1333UL, 0xc608UL, 0x254eUL, 0x52aaUL, 0x2fd3UL, 0x8000ca2cUL, 0x333eUL, 0x1f6bfUL, 0x105eUL, 0xd471UL, 0x2f8eUL, 0x7fff3491UL, 0xc66aUL, 0x9f1aUL, 0x4d94UL},
    {0x90c8UL, 0x79ddUL, 0x1d247UL, 0x56abUL, 0x9b9aUL, 0xafeeUL, 0x7fffaaefUL, 0xdead1508UL, 0xab1aUL, 0x18acUL, 0x10e49UL, 0xdead9560UL, 0x8633UL, 0x7fffe069UL, 0x1c374UL, 0x1476UL, 0x7fffa810UL, 0x4649UL, 0xfffffa7eUL, 0xf483UL, 0xffff27cfUL, 0x550cUL, 0x539UL, 0xe907UL},
    {0x7fffee6bUL, 0x1cd5aUL, 0x8e2dUL, 0xa1f0UL, 0x18d9UL, 0x7952UL, 0xea9eUL, 0x14db0UL, 0xff15UL, 0xffffb687UL, 0x1bb6cUL, 0xd152UL, 0xe053UL, 0x57efUL, 0xf36aUL, 0x5087UL, 0x1a64dUL, 0x1530UL, 0x7fffe25aUL, 0x1498UL, 0xc1a6UL, 0xb97aUL, 0x45e5UL, 0x757cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xe6d611d9UL, 0x8a12f6d1UL, 0x93c81b5fUL, 0x647b5a75UL, 0x60331103UL, 0xb7c84ec0UL, 0x164940a5UL, 0x52d6c2e5UL, 0x69b1f93aUL, 0x9e8f6386UL, 0x9d79fe3bUL, 0x17f0b1c3UL, 0x57eca937UL, 0x7cc8a801UL, 0x1de4d74aUL, 0x84658488UL, 0xb17e601dUL, 0x1b590929UL, 0xdcc46720UL, 0xe15a35eeUL, 0x9ffb426fUL, 0xa9450fbcUL, 0x12b74a9bUL, 0xf830dab0UL, 0xefcaaaecUL, 0x415f7c20UL, 0x13e6c238UL, 0x1c9d4a2eUL, 0x673a162dUL, 0x277b9baUL, 0x18a29e60UL, 0xfeec9130UL, 0x117117aeUL, 0xe3a60a12UL, 0xfde78cc1UL, 0x3b6618c4UL, 0x52ef1046UL, 0xd1ea9c3fUL, 0x4585a3feUL, 0x92a41979UL, 0x48082a65UL, 0x729d8e59UL, 0x34f3acc8UL, 0xb2491311UL, 0xaaae9821UL, 0xee206cbfUL, 0xd075df4dUL, 0x74daa446UL},
    {0x1eb4613UL, 0x1f3e452bUL, 0x88c2a820UL, 0x9e76fc79UL, 0x314d7ffdUL, 0xf37894a0UL, 0xffa00f1cUL, 0xee62d46bUL, 0x6bde28caUL, 0xdb4841f5UL, 0x9f4c22b7UL, 0xecc8457dUL, 0xfb43c33fUL, 0xf7f5a4caUL, 0xdc58d7fcUL, 0xccbc4e3fUL, 0x87b75d02UL, 0xaeb8da38UL, 0x71c7b0ffUL, 0x4357ced6UL, 0xb6fd2cedUL, 0x2dd093f1UL, 0x1615a2eaUL, 0x66af421bUL, 0xd505b3ceUL, 0xec471ef8UL, 0x4c27ccbeUL, 0xd47c9813UL, 0x10ceaef3UL, 0x644d7d6fUL, 0xd217bb66UL, 0x8b2eccf2UL, 0xde430c89UL, 0x23461cfcUL, 0xb1b1e194UL, 0xd3904338UL, 0xc9438f31UL, 0x12248fd6UL, 0x57487d7UL, 0x8034f4deUL, 0x669e61e9UL, 0x23784d59UL, 0xa772d538UL, 0xac913b9UL, 0x507baceaUL, 0x88dc0e6fUL, 0x27e3c10eUL, 0xb2ff6cd1UL},
    {0xd153f572UL, 0xd8b841a1UL, 0x8cad6e83UL, 0x613effc3UL, 0x69562741UL, 0xb15793cUL, 0x54951775UL, 0x1425090bUL, 0xd0d296cfUL, 0xb1a4d284UL, 0x4456fef2UL, 0x6adc6c24UL, 0xee3abef8UL, 0x23ca1d8fUL, 0x55e9db87UL, 0xf901ecfcUL, 0x6d469a47UL, 0x44de0da7UL, 0x996aeb96UL, 0xf053ec27UL, 0x261d1bb4UL, 0x1f3c5b3UL, 0xd04c25faUL, 0xbfe4f7d5UL, 0xcbf70955UL, 0x83154878UL, 0x7d79fdf6UL, 0x9f185247UL, 0x8f73756aUL, 0xcbe12b32UL, 0x10d06538UL, 0x51702a4eUL, 0x93630982UL, 0xb334df5fUL, 0x36c3a864UL, 0xa9c09a0bUL, 0x84d1fa31UL, 0xf813984fUL, 0x71cc9d4eUL, 0x2fc4be58UL, 0xcc51c365UL, 0xfc3c7486UL, 0x8cff83c5UL, 0x322f2d79UL, 0x6e61cd3dUL, 0xf59177bcUL, 0x6f8c89c3UL, 0xaeb5fcd6UL},
    {0x63d96322UL, 0x8359080dUL, 0xa46c6c3fUL, 0xc8549ecbUL, 0x69ee5f01UL, 0x3e34aa1fUL, 0xbb35b86fUL, 0xac8d3c4cUL, 0x97670a37UL, 0x9b9fc1d7UL, 0x7251c022UL, 0xd54d90f4UL, 0x72c3800cUL, 0x682e6207UL, 0xd91d0013UL, 0x828bbd4eUL, 0xd0f8cdb5UL, 0x3c1defe3UL, 0xa40e2c3cUL, 0x90e7a30dUL, 0x5cbd22aeUL, 0xc5bda34aUL, 0x426c42cbUL, 0xd2c72cd8UL, 0x5ac3aa1aUL, 0xd3b20846UL, 0x8337c128UL, 0x1ba5f44fUL, 0x45e1cfdcUL, 0xcc8aee4UL, 0x897dc5c9UL, 0x536c7a9bUL, 0x7c2a4d2cUL, 0x797c1fbUL, 0x17aaf852UL, 0xc68a6572UL, 0x977cb8e1UL, 0x72d888d5UL, 0x3a070cccUL, 0x446db980UL, 0xc7d35781UL, 0xd2aa963UL, 0x9dcfbf1aUL, 0x9a63a576UL, 0xca8e688fUL, 0x2e24499fUL, 0x2da877a6UL, 0xf4604e4aUL},
};

static short f5(signed char a0, short a1, short a2);
static unsigned long f6(short a0, long a1, short a2);

static short f5(signed char a0, short a1, short a2)
{
    unsigned char v0 = (unsigned char)0x8000U;
    unsigned short v1 = (unsigned short)0xffffU;
    short v2 = (short)0x12345UL;
    signed char v3 = (signed char)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    return (short)(0);
}

static unsigned long f6(short a0, long a1, short a2)
{
    signed char v1 = 00;
    unsigned char v2 = 07;
    long v3 = (long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    if (*p_u16) {
    } else {
        if (0xdeadbeefUL) {
            v2 = (unsigned char)(f5(0, ((signed char)((unsigned short)((unsigned char)(5) * (unsigned char)(a1)) | 1) >> (((unsigned char)((a2) & 7) | (unsigned char)((unsigned char)(*p_u8) / ((unsigned char)(t_s16[((*p_u8) ? 0 : (v2)) & 3]) | 1))) & 7)), 0));
        } else {
        }
    }
    for (i1 = 0; i1 < 4; i1++) {
        p_u32 = &t_u32[((unsigned char)(g_s32[2]) - (unsigned char)(t_u32[((short)(g_u8[0]) >= (long)(v2)) & 3])) & 3];
    }
    for (i1 = 0; i1 < 3; i1++) {
        if (v1) {
        } else {
        }
    }
    return (unsigned long)(v3);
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
        fz_res[j * 8 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (short)fz_in[j][16], (short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((short)fz_in[j][18], (long)fz_in[j][19], (short)fz_in[j][20]);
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
