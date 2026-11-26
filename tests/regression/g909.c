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
    {0xa74eUL, 0x11eaUL, 0xabacUL, 0x68afUL, 0xfd6dUL, 0x22c1UL, 0x5019UL, 0x427cUL, 0xa41bUL, 0xdb65UL, 0xffff7866UL, 0x5e35UL, 0x8000749aUL, 0x7fffb57eUL, 0x1483cUL, 0x7fff7da7UL, 0x1635UL, 0xdead1584UL, 0xa621UL, 0x492fUL, 0xd8cbUL, 0xa630UL, 0xda8cUL, 0x8000e8ebUL},
    {0xad9aUL, 0x4c53UL, 0x1014eUL, 0x4e25UL, 0x886fUL, 0xa068UL, 0xda1dUL, 0x30afUL, 0x437eUL, 0x4ba1UL, 0x1824UL, 0x6dd8UL, 0x8000bc36UL, 0x9653UL, 0xf607UL, 0x6051UL, 0x1c452UL, 0x6515UL, 0xe0bcUL, 0x1aa3UL, 0x7d02UL, 0xb42fUL, 0xb1efUL, 0x4fd7UL},
    {0x80001a7bUL, 0x9fb8UL, 0x9fdeUL, 0xb43aUL, 0x7fff182fUL, 0xffff9cd7UL, 0x5bf1UL, 0x118bfUL, 0xdcc0UL, 0xe369UL, 0xdd07UL, 0x39b7UL, 0x92b0UL, 0x7fff4ee6UL, 0x1935cUL, 0x5b31UL, 0xf251UL, 0x14b5UL, 0x5c26UL, 0x96beUL, 0x7fffde07UL, 0xfb1eUL, 0x5cb7UL, 0x16f9UL},
    {0x257dUL, 0x5d6bUL, 0xb505UL, 0xa926UL, 0x122bUL, 0x6d68UL, 0xdeadcf6dUL, 0xc5a3UL, 0x1a5eUL, 0xda09UL, 0xe614UL, 0x154aUL, 0xc5fcUL, 0xb3acUL, 0x440dUL, 0x4c97UL, 0xffffcbcaUL, 0x733bUL, 0xf7bcUL, 0x485aUL, 0xb2ceUL, 0x7652UL, 0x1e4fUL, 0xdead252cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x1e99997fUL, 0x645a2725UL, 0x95570959UL, 0x4eb7f84UL, 0x33f0e145UL, 0xd6de73d2UL, 0x9d0b7816UL, 0x94215c2cUL, 0xb9ca3948UL, 0x929778c3UL, 0xd44d5d81UL, 0xaa5ef768UL, 0x6266c81dUL, 0x4f2f1bfaUL, 0xbfa73568UL, 0x9ede0244UL, 0x54cc6a04UL, 0x646ebd9aUL, 0xa1e5f044UL, 0xfb7aada5UL, 0x2bddc48fUL, 0x90b3a3f5UL, 0x79b32ee6UL, 0x92a68937UL, 0x8d366e69UL, 0x90644e80UL, 0x1449834cUL, 0x52f7b31fUL, 0x3d2077bfUL, 0x7eebe0f4UL, 0x208cae9UL, 0xef68a23UL, 0xa944a76dUL, 0xc30edbdbUL, 0x246552d8UL, 0x13e82ddaUL, 0x53ea6098UL, 0x15925adcUL, 0x18562edbUL, 0x3100c203UL, 0xe70a6eb4UL, 0xf44d2697UL, 0xfdda7a35UL, 0xbe9feabcUL, 0x20ebc508UL, 0x18189c3cUL, 0x901af4c0UL, 0x2af05871UL},
    {0xd0e00397UL, 0x9aa62878UL, 0xbb90bbfaUL, 0xca1b7e29UL, 0x2081b623UL, 0x125e0f04UL, 0xf7364610UL, 0xd1817de5UL, 0xb6898291UL, 0x473750a2UL, 0x7c1558d9UL, 0x916e70fdUL, 0x6c58380bUL, 0xcf490ecbUL, 0x19a7a41bUL, 0x4550962bUL, 0xfa4837f4UL, 0x30bc0a8aUL, 0xa1d928e9UL, 0x3dde65e4UL, 0x42a6c089UL, 0x18c55713UL, 0x2e45f57cUL, 0x72379ca6UL, 0xed35e164UL, 0xe42d9330UL, 0x684ad02aUL, 0x22a306bbUL, 0xb61e1de6UL, 0x26366558UL, 0xcfd7bec9UL, 0x69610972UL, 0xbc16d9eeUL, 0xcfdc5e29UL, 0xc9ad5766UL, 0x8e4199c2UL, 0x9d937a95UL, 0x86d7b46cUL, 0x57269c2aUL, 0xb8c0531aUL, 0x5be58a1eUL, 0xb6072f02UL, 0x23a07d26UL, 0xcc774b97UL, 0x6dc781b8UL, 0x3886f300UL, 0x37c9f068UL, 0x53b67b51UL},
    {0x17444880UL, 0x8ca5b6b4UL, 0x635e8026UL, 0x9fe311c4UL, 0x6e24217bUL, 0x1d02e52UL, 0x5104d9d9UL, 0xce7486dcUL, 0x98408d1fUL, 0x305dcf2bUL, 0xbf23ea98UL, 0xb8959f0eUL, 0x923b0da2UL, 0x10ba0540UL, 0x63741397UL, 0x2ead2a43UL, 0x6dd742a8UL, 0xbe0b62ceUL, 0xa2ae18a1UL, 0x51e91d2eUL, 0x7d8501e5UL, 0xf968c262UL, 0x6f49a8d8UL, 0x813c9584UL, 0xd1dda3d6UL, 0x84ba456UL, 0xf7fdf025UL, 0x96eab8bfUL, 0xb6c6415cUL, 0xe74fa439UL, 0xf85963bbUL, 0xeda15345UL, 0x266bbc18UL, 0xbe7f3bdaUL, 0x7efeeb0dUL, 0x6e393f6UL, 0x586b7855UL, 0xe496ab93UL, 0x9b019993UL, 0x21823e67UL, 0xb9aee362UL, 0x3f56ef2bUL, 0x4d9a42b8UL, 0xb761a5c5UL, 0x5887e814UL, 0xec42579eUL, 0x65e189b3UL, 0x112d4e79UL},
    {0x6ddaf763UL, 0x7e62b12eUL, 0x1bcee358UL, 0x26bd6fd5UL, 0x57e0acb1UL, 0x1e14fb5fUL, 0x5f3558a9UL, 0xf665d912UL, 0x893446d7UL, 0xffc55b66UL, 0xf489dde3UL, 0x4ddfe5f9UL, 0xff3fb695UL, 0x50f70c87UL, 0x9962b23cUL, 0x58e2a610UL, 0x2e22540dUL, 0x9b3541cbUL, 0xcf779db8UL, 0xb6c9cf70UL, 0x7f509ad5UL, 0x22dbda6dUL, 0xa3d8082aUL, 0xb7b546d4UL, 0x6d51bf7cUL, 0x3e9b5d2bUL, 0x28016ac7UL, 0x13970296UL, 0x5cfccf82UL, 0xa7267f5dUL, 0xfaaf0204UL, 0x9619f7ceUL, 0x5af0b154UL, 0x3af63b27UL, 0xd40cf4c0UL, 0xdd2a0095UL, 0xac5e79eeUL, 0xe1637f75UL, 0xa7344ff7UL, 0xed4a9a99UL, 0x90d13a25UL, 0x80cade29UL, 0x98010cceUL, 0x4fa3fb09UL, 0xbad44c42UL, 0x43220d47UL, 0xcc59186fUL, 0x59b07bcdUL},
};

static unsigned char f2(signed char a0, short a1, unsigned char a2);

static unsigned char f2(signed char a0, short a1, unsigned char a2)
{
    unsigned char i1, i2, i3, i4;
    return (unsigned char)((signed char)(0) >= (long)(g_s32[3]));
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
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (short)fz_in[j][7], (unsigned char)fz_in[j][8]);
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
