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
    {0x484cUL, 0x552eUL, 0x59f4UL, 0x357fUL, 0x38d3UL, 0x1349UL, 0x7fff5f4fUL, 0xddd1UL, 0xbd5cUL, 0x5798UL, 0x8c8cUL, 0xcb6fUL, 0x3423UL, 0xdc74UL, 0xa397UL, 0x3d14UL, 0x452cUL, 0x7fff45fcUL, 0xcc52UL, 0xb97fUL, 0x3812UL, 0x1891dUL, 0x642eUL, 0x4742UL},
    {0x7fffefabUL, 0xe4c2UL, 0xe051UL, 0x8000bb63UL, 0x14c5UL, 0xf7aeUL, 0x2f1aUL, 0x8000a53dUL, 0x97c5UL, 0x1ae3UL, 0x18e25UL, 0x7a63UL, 0x9121UL, 0xcdd7UL, 0xf8ebUL, 0x55acUL, 0x359dUL, 0x642eUL, 0x552eUL, 0x7497UL, 0x1b5dUL, 0xdeadae57UL, 0x13524UL, 0xa342UL},
    {0x2a8dUL, 0xa85dUL, 0x4906UL, 0xe4bcUL, 0xd778UL, 0xc58dUL, 0x26caUL, 0xe619UL, 0x1e9f0UL, 0xe3dUL, 0xdead6e0fUL, 0x38d5UL, 0x1af5aUL, 0x3a02UL, 0xd98bUL, 0x6890UL, 0x47f1UL, 0x5dd8UL, 0x587aUL, 0x18d06UL, 0xdeadcabeUL, 0xf18dUL, 0x33e6UL, 0x274fUL},
    {0x34b6UL, 0x8558UL, 0x2645UL, 0x10ad1UL, 0xcf47UL, 0x105fUL, 0xb3e7UL, 0xdeadc3c9UL, 0x80003271UL, 0xe4bUL, 0x3940UL, 0xb6b0UL, 0xda70UL, 0xc19dUL, 0x6e72UL, 0x4515UL, 0x3191UL, 0x80c6UL, 0x1d4cUL, 0x9679UL, 0xb47aUL, 0x7fff9dceUL, 0xc7cUL, 0x1513UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x37ae7b2bUL, 0x51213ef1UL, 0xe8df8b9aUL, 0x4bbbc0aeUL, 0xbdde7103UL, 0x31d667bdUL, 0x3ee4e0f1UL, 0xbbfde2afUL, 0xaa0f5c62UL, 0x94580413UL, 0xd50cb1a5UL, 0xf6dd9e4dUL, 0xecdf239aUL, 0xdf98ea27UL, 0x8d7c0b5fUL, 0xafddc129UL, 0xa289f433UL, 0x4e2506eUL, 0x77d87003UL, 0xda775e39UL, 0x3054da59UL, 0xa51a7fb7UL, 0x9d2f1240UL, 0xeefa6a4bUL, 0xebf08957UL, 0x763b3bb2UL, 0xf6ccd3c4UL, 0x24774a1bUL, 0xdb11e3bUL, 0xbc4f9803UL, 0x952d0f19UL, 0x62153d6dUL, 0x1d93cb36UL, 0xfde66b3bUL, 0x8f0b34edUL, 0xa2966d51UL, 0x2d4e83eUL, 0xb7aaa751UL, 0xecad710UL, 0xa60841feUL, 0x1bad9bbcUL, 0x5acc62ccUL, 0xd1cfdb09UL, 0xa3bbbabbUL, 0xde1ef93dUL, 0xc7a13f3aUL, 0x10c24768UL, 0xad904dafUL},
    {0x75d177a5UL, 0xfbfeadefUL, 0x77ddc212UL, 0x5523433aUL, 0x6bb9afd3UL, 0x337725e0UL, 0x140d392dUL, 0xfe341358UL, 0x39504f52UL, 0x7bf3c881UL, 0x635bb8a5UL, 0x91896ef1UL, 0x97468c61UL, 0xe2936047UL, 0x4ece4eacUL, 0x2ed25861UL, 0x65ea4761UL, 0x3eae350eUL, 0x7ce85ebdUL, 0x8c7e7accUL, 0xf8b2c6fUL, 0xce54ce82UL, 0xb949fa32UL, 0xd59fbe61UL, 0x29d5bbb6UL, 0x383409acUL, 0x38f3f906UL, 0xac1fc49cUL, 0x4c656e04UL, 0x2e3e90aUL, 0x1a0964f6UL, 0xaf4d8886UL, 0x7408f9d5UL, 0xc4d8da47UL, 0x282c16b0UL, 0xb91da1daUL, 0xd6b2db84UL, 0x1cafa14bUL, 0x753ea7eeUL, 0x63abcd58UL, 0xd2f2e53fUL, 0xe47f96d0UL, 0x5203aa58UL, 0x87b24ac6UL, 0xd456edccUL, 0x6c103141UL, 0xfebd39fdUL, 0xcb50733UL},
    {0x9ce1c7e6UL, 0x41cb2a77UL, 0x867b0540UL, 0x6c39e079UL, 0xcf579eb7UL, 0x10316e0dUL, 0xfc35025eUL, 0x5030eea7UL, 0x7248a756UL, 0x32f4d899UL, 0x80764923UL, 0xf429cc0aUL, 0x1448dfabUL, 0xa0359dbfUL, 0xb28dcfb0UL, 0x918dca77UL, 0xaeb4acd9UL, 0x73998a4bUL, 0x437c2403UL, 0xcad63efeUL, 0x96207192UL, 0xca381c44UL, 0x47d6a4c5UL, 0x6731f12fUL, 0x65f8b7d3UL, 0x66518229UL, 0x7a3c87a5UL, 0xe3fa6091UL, 0x3b5113abUL, 0x9119c8faUL, 0x1e94a04bUL, 0x8fc22847UL, 0x485c0074UL, 0x1ae89876UL, 0x4bc0ffffUL, 0x5d43a563UL, 0xfc2770b0UL, 0x49630e00UL, 0x14cd7696UL, 0x8388d0eeUL, 0xaa9d6da6UL, 0x3275615cUL, 0x43bd4a2aUL, 0xdd8648a2UL, 0x3bb0dac8UL, 0x811006bbUL, 0x52c91032UL, 0x9bbad9a0UL},
    {0x8eec35bfUL, 0xcda844f5UL, 0xad20bbefUL, 0x9122b2aaUL, 0x594e634eUL, 0xe81bc1fbUL, 0x8930ed44UL, 0xd37d1abfUL, 0x40d5981eUL, 0x23b7d887UL, 0x5bfeccfeUL, 0x13c0366UL, 0x1e8aead4UL, 0xa6e9c65dUL, 0x49cb9d1eUL, 0x1fb9ceb4UL, 0x49ed44e3UL, 0xe46b647bUL, 0x99140aa9UL, 0x6eb3d34dUL, 0x98250354UL, 0xff7c6fc4UL, 0x971ec3a5UL, 0xcfc8ec41UL, 0xc29cb40eUL, 0x585d6d9bUL, 0x1bc7bd2UL, 0x2ac8bf49UL, 0x7028fc89UL, 0x29ae695bUL, 0x50ed2092UL, 0x2718a78UL, 0xa955ce9bUL, 0xbf7889ceUL, 0x4354cc0fUL, 0x44c70f16UL, 0x5e48f72eUL, 0xba85d203UL, 0x58e8d1f9UL, 0xc23641c7UL, 0x822a7f07UL, 0xaa1a7cbcUL, 0xd03dee7dUL, 0x21814424UL, 0x27b57aecUL, 0x5d927e05UL, 0x9d08287eUL, 0xc4015b63UL},
};

static short f2(unsigned long a0, signed char a1, unsigned long a2);

static short f2(unsigned long a0, signed char a1, unsigned long a2)
{
    short v0 = (short)0x12345UL;
    unsigned short v1 = (unsigned short)0x8000U;
    unsigned char i1, i2, i3, i4;
    g_u16[2] -= (unsigned short)((unsigned long)(256) + 01);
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
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (signed char)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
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
