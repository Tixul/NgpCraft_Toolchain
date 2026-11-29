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
    {0xc731UL, 0x13d0dUL, 0x6142UL, 0xdead3a2cUL, 0x8ee6UL, 0x1a777UL, 0xdf6aUL, 0xdead3402UL, 0xbf10UL, 0x289cUL, 0x13596UL, 0xeb24UL, 0x10f1UL, 0x3e4bUL, 0x1a82eUL, 0x5700UL, 0xfb4aUL, 0x2140UL, 0x1e6a2UL, 0xa66dUL, 0xc253UL, 0x68b2UL, 0xdead8659UL, 0xe775UL},
    {0xbd34UL, 0x1d4cUL, 0x516UL, 0xf77eUL, 0x403bUL, 0xffff1738UL, 0xd01UL, 0xb63bUL, 0x7093UL, 0x40f1UL, 0x7fffb32fUL, 0x80007685UL, 0x82acUL, 0x5bcdUL, 0xfca1UL, 0x8000bcfaUL, 0x6567UL, 0x4b65UL, 0x51f7UL, 0x6ec3UL, 0x55aaUL, 0x7a3UL, 0x3d55UL, 0xcae3UL},
    {0x8d2dUL, 0x7fff811dUL, 0xf2c1UL, 0x52f6UL, 0x80009b8bUL, 0x17367UL, 0xffff39c9UL, 0x4130UL, 0xffffda25UL, 0xb8a9UL, 0x25b3UL, 0xea07UL, 0x7fff2774UL, 0x584bUL, 0xacc9UL, 0x1552UL, 0xc687UL, 0x80007028UL, 0x1ef51UL, 0xbac0UL, 0x7fff654cUL, 0x9585UL, 0xabaUL, 0x8000529cUL},
    {0x80007d29UL, 0xc480UL, 0x199e1UL, 0xffff3fc1UL, 0xdeadad41UL, 0x2bd6UL, 0xeae9UL, 0xde3eUL, 0xb518UL, 0x5b2fUL, 0x61f3UL, 0xce9aUL, 0x687cUL, 0x348dUL, 0xe7bdUL, 0x1f08bUL, 0xdeada003UL, 0x4448UL, 0x3d0eUL, 0xdead966eUL, 0x7fff0227UL, 0x7245UL, 0xa26cUL, 0x8238UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x2e51fb9eUL, 0x32be28c6UL, 0x30169f28UL, 0x4d2fee46UL, 0x8c88900dUL, 0xe3c1d9cdUL, 0x5a8823d2UL, 0x9e63775cUL, 0x80d7d69dUL, 0xfe5730fcUL, 0x97aac6c7UL, 0xd5c81c21UL, 0x1c9929beUL, 0xffb101eeUL, 0xd4f3b903UL, 0xc2567fdUL, 0xc02d89d6UL, 0x684c3e0fUL, 0x4a826111UL, 0x661e4764UL, 0x1245f39cUL, 0xfc426fc6UL, 0xebe4bd41UL, 0x45ef7ea1UL, 0x4d7b441bUL, 0xb6cceefdUL, 0xe386b270UL, 0xf8c606e1UL, 0xa459540aUL, 0x4b7f89f1UL, 0xd556997dUL, 0xd70e1d37UL, 0x64a7742dUL, 0xd8cdb86dUL, 0xad85518bUL, 0xe798a557UL, 0xf64cd52dUL, 0xcecd981UL, 0x60d0fa4eUL, 0x270080deUL, 0xd273a5d9UL, 0x72994300UL, 0x32bc59d1UL, 0x6ecd1775UL, 0x9284a11dUL, 0xd42a7d6cUL, 0x9fd074d7UL, 0x505bc9ecUL},
    {0x6fcce77dUL, 0x9f7a0251UL, 0x500f6d86UL, 0x8820e471UL, 0xeceff8d0UL, 0xdffbf090UL, 0x5beadb82UL, 0x739d5e1fUL, 0xa1f3c782UL, 0x9622e6b4UL, 0x790e0baaUL, 0x5ade6c3UL, 0xf99eae93UL, 0x87181571UL, 0xe7901deeUL, 0xe7af275dUL, 0x7c632849UL, 0x7fa46ecfUL, 0xe6f9175bUL, 0x63fcb815UL, 0xacde0c6eUL, 0xa15c778cUL, 0xb75ef24dUL, 0xd0edab1UL, 0x9c87d37eUL, 0x4e760994UL, 0xc7bc7c99UL, 0xf532b29eUL, 0x4640498aUL, 0xe061ea5eUL, 0x6303e5cfUL, 0x80be40a1UL, 0x1971ba25UL, 0x2b3d2a40UL, 0x32541dbeUL, 0xefe6b150UL, 0xa51e615dUL, 0xf34dbc5eUL, 0x8567dd41UL, 0x38cea40aUL, 0xfe315e5bUL, 0x33dd9f9eUL, 0xb122fc5bUL, 0x2612c6beUL, 0xeb26d078UL, 0x3b9aa7e1UL, 0x151c4ebbUL, 0xa6a730d2UL},
    {0x55c9a1c2UL, 0x4c376beaUL, 0x555455a3UL, 0xdf848595UL, 0xb100875aUL, 0x73e2a625UL, 0xcc2f9d49UL, 0x77d5d749UL, 0xc073b40fUL, 0xd300d96aUL, 0xa15fb9e3UL, 0x9192c251UL, 0x343cd6f6UL, 0x4d76cfb3UL, 0x591ee43bUL, 0x36efed5aUL, 0x733d5b60UL, 0xa1445cbbUL, 0x2833c88cUL, 0xffa9d4e9UL, 0x854a687cUL, 0x318446e1UL, 0x131c4eafUL, 0x7591ef33UL, 0xbc5a03a4UL, 0xda44fd42UL, 0x53a0f82UL, 0x5e19b963UL, 0xa73e3e93UL, 0xc6d900dUL, 0xbf5f9dc2UL, 0x4f7d8dd5UL, 0x2b4ec830UL, 0x63b0e963UL, 0x6d9956ecUL, 0xfa4d4e0aUL, 0x46fd21f7UL, 0xd76c13b4UL, 0x6575fccaUL, 0x360d3319UL, 0xabf6d52cUL, 0x4a2933b6UL, 0xd189def1UL, 0x3cedc9c8UL, 0x50db582eUL, 0x3559b349UL, 0xee206188UL, 0x3f11b522UL},
    {0xce09f09bUL, 0xf0b55a90UL, 0x5c8176beUL, 0x15bd82ceUL, 0x2c44860UL, 0x194e396UL, 0xa169739bUL, 0xe994c13eUL, 0xcc88bb34UL, 0x9ab99db3UL, 0xf6a04ad3UL, 0xd423450dUL, 0x1e9bb9d9UL, 0xf1584fc1UL, 0xf7d67867UL, 0x515bfe4eUL, 0x84271bb2UL, 0xb1e77173UL, 0x82ea4f2fUL, 0x8518a5e4UL, 0x22ec40b1UL, 0x5d959677UL, 0x5e10105eUL, 0x4e0608faUL, 0x12f9eb49UL, 0x4ee45946UL, 0x50bb269UL, 0x6761e985UL, 0xdcdb3c7dUL, 0xd9d28c24UL, 0xc32fce0dUL, 0xd39c9b27UL, 0xffdd9b4aUL, 0xd3b07f84UL, 0x9aa29a2cUL, 0xf15d84b2UL, 0x142c9b8aUL, 0x84e9d941UL, 0xa829646aUL, 0xa5475390UL, 0x743b5b85UL, 0x65edf196UL, 0x19ae2005UL, 0xf4077e9cUL, 0xd9ddab04UL, 0x4d6e6994UL, 0xae735d1eUL, 0x89ac7802UL},
};

static signed char f6(unsigned char a0, unsigned short a1, unsigned short a2);

static signed char f6(unsigned char a0, unsigned short a1, unsigned short a2)
{
    short v2 = (short)0x8000U;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        a1 += (unsigned short)(1);
    }
    for (i1 = 0; i1 < 4; i1++) {
        if (1) {
            g_s32[0] = (long)((unsigned long)(a1) + 00);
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
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (unsigned short)fz_in[j][19], (unsigned short)fz_in[j][20]);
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
