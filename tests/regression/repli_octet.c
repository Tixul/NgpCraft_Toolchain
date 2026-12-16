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
    {0x15597UL, 0xb967UL, 0xa64bUL, 0x4349UL, 0x742dUL, 0xffff4ee5UL, 0x2f91UL, 0x7fff1341UL, 0xbc60UL, 0x58bdUL, 0xc67fUL, 0xdead154fUL, 0xffff2100UL, 0x80001afdUL, 0x8877UL, 0x7fff2013UL, 0x5c7UL, 0x74edUL, 0x7b9cUL, 0xd7deUL, 0x7fff67f5UL, 0x6911UL, 0xe350UL, 0x4b99UL},
    {0xdead474aUL, 0x47cdUL, 0x51d6UL, 0x77f1UL, 0x19a7bUL, 0x9b4aUL, 0xf39eUL, 0x32a2UL, 0x36fcUL, 0x7fff7fb2UL, 0x2068UL, 0xab53UL, 0x7620UL, 0xc1c6UL, 0xae12UL, 0x7fc5UL, 0x8e06UL, 0x8b9UL, 0x18128UL, 0x57ddUL, 0x2bb2UL, 0x7fff681fUL, 0x2bccUL, 0x10ee2UL},
    {0x5d9fUL, 0x19521UL, 0xe157UL, 0xe1c0UL, 0x9e81UL, 0x86d2UL, 0xd3bdUL, 0x7fff04b5UL, 0x80003a4fUL, 0x7fff363eUL, 0x1feccUL, 0xb996UL, 0xbffUL, 0x3aa7UL, 0x80004232UL, 0x80daUL, 0xd7c3UL, 0xcf03UL, 0x1503UL, 0x800092e4UL, 0xfd44UL, 0xaa18UL, 0x2cbbUL, 0xd49dUL},
    {0x2825UL, 0xc4a6UL, 0xccd4UL, 0x1720bUL, 0x4dbbUL, 0x5627UL, 0x979aUL, 0x97e0UL, 0xa9b7UL, 0x1c61UL, 0x9410UL, 0xf4b8UL, 0x7fffb75bUL, 0xf726UL, 0x4f4dUL, 0xffff5ce7UL, 0x7fffb099UL, 0xec6dUL, 0x72afUL, 0x800032feUL, 0x800021d3UL, 0x7fffda51UL, 0x15fcUL, 0x221eUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xf35b4176UL, 0xcf4e25e5UL, 0x8dcb6282UL, 0xa3f86b2fUL, 0xb15567c0UL, 0x406d047fUL, 0xfdddde28UL, 0x7f52e75dUL, 0x7a2a0056UL, 0xb28f26abUL, 0xb8e1a334UL, 0x880c5a8UL, 0x1a034136UL, 0x1e8c0b78UL, 0xa7e792e2UL, 0x581618d8UL, 0xa354339UL, 0x4f5c01a2UL, 0x401808ccUL, 0xc63f3ce1UL, 0x188f112eUL, 0x62f3e69UL, 0x3917679aUL, 0x2cf27f6eUL, 0x53de8cbeUL, 0xf7d31b98UL, 0x97621720UL, 0xf4e15054UL, 0x385dba2fUL, 0xd1c40ed1UL, 0x79e021a7UL, 0x2ecee4b7UL, 0xb79defbbUL, 0xf5496d7dUL, 0x566f647dUL, 0xab61aa68UL, 0x5f5f6d49UL, 0xfb42291cUL, 0x314a7781UL, 0x8125d486UL, 0xb22b5b11UL, 0x52943432UL, 0xfb16006aUL, 0x63dc6166UL, 0x8c9ab21aUL, 0x684e0405UL, 0x4d355867UL, 0x72ab798cUL},
    {0x6e40527cUL, 0x32a91160UL, 0xeeef496bUL, 0x8230a89fUL, 0x3c739769UL, 0xa7136d60UL, 0xc1347dfUL, 0xdf2c1d9fUL, 0x59ac7277UL, 0x3d807bc8UL, 0x20df79cdUL, 0x8e76f8a8UL, 0x2779d0e2UL, 0x17368454UL, 0xc2a1118dUL, 0xa53ec52eUL, 0xe488af14UL, 0x91dada1cUL, 0x2075b040UL, 0x2e84b962UL, 0xb5114751UL, 0xbbd42376UL, 0x5b4887d6UL, 0x99394c04UL, 0x184a3da9UL, 0x561d5430UL, 0xf1393517UL, 0x318a2101UL, 0xc5ea6762UL, 0x1ef81700UL, 0x2daf9075UL, 0xcf019620UL, 0x3aef763bUL, 0xb47a25c6UL, 0x60ec84f8UL, 0x9acaadb8UL, 0x298474c4UL, 0x642d7714UL, 0x62a3f7ddUL, 0xd1cda422UL, 0x9cf9ea09UL, 0x569a1967UL, 0x17290e7cUL, 0x722b49edUL, 0x9de710f0UL, 0x3c835acdUL, 0xf0f3db5dUL, 0x7225ca33UL},
    {0xf7ad135fUL, 0x41d74376UL, 0xc79821baUL, 0x86295b9eUL, 0xcfd91844UL, 0x3691d49fUL, 0x8607b4dUL, 0xcf68f8edUL, 0x5c2adce8UL, 0x1c7ad51UL, 0xdcb1ec58UL, 0xed738c7bUL, 0x6e227b2eUL, 0x8c3d49c9UL, 0x34bd910fUL, 0x65fb8d39UL, 0x64f45d9eUL, 0xb0063496UL, 0x276d4ab4UL, 0xb5cca51cUL, 0x9519f633UL, 0xdff1a6f1UL, 0x1626b55cUL, 0xc765e9beUL, 0x8cdf4bdfUL, 0x3a0b03faUL, 0xa3cfb963UL, 0x312c98b5UL, 0x233cf9f9UL, 0x149c3ce1UL, 0xec761138UL, 0x2766e0b7UL, 0x244d94b2UL, 0xe8696f99UL, 0xa2f7209aUL, 0x696c56fUL, 0xcb87f342UL, 0x75225feaUL, 0x42b34788UL, 0x62f93caUL, 0x72b0de2aUL, 0x6ac4b775UL, 0x3632e3aeUL, 0x3f409a69UL, 0x7173e428UL, 0xeaf73c4cUL, 0x24eb7470UL, 0x53533242UL},
    {0x5513cbe9UL, 0xe32a1397UL, 0xf0f25ce8UL, 0xe421053fUL, 0x79e86acUL, 0x58742227UL, 0x22438df2UL, 0x5e7ea918UL, 0xc2c99d4aUL, 0x2aeac75UL, 0x860b1c5fUL, 0xb5bdc27aUL, 0x8ebecd93UL, 0x9bdef5faUL, 0x258ef72aUL, 0xa8a23a27UL, 0x3e1b2f34UL, 0xa85fa10cUL, 0x27494fc6UL, 0x9cbc863fUL, 0x928aa084UL, 0xb5b24824UL, 0x62a7801bUL, 0x2501905bUL, 0xdf4e31aUL, 0xdda03e8aUL, 0x4eeb4b64UL, 0x950091a5UL, 0x9d536577UL, 0xec7376a8UL, 0xe57b528cUL, 0x8892fe8fUL, 0x900478c9UL, 0x4243c0fUL, 0x1febb581UL, 0x9151de53UL, 0xd0f817bUL, 0x2a77a7cdUL, 0x8ec60UL, 0x6dd89202UL, 0xf0b44c38UL, 0xb69c19aUL, 0xff553a38UL, 0x71a3bc87UL, 0x5ccbcb1aUL, 0x1ba83586UL, 0xc9eafd71UL, 0x5ae92237UL},
};

static signed char f7(signed char a0, short a1, short a2);

static signed char f7(signed char a0, short a1, short a2)
{
    unsigned char v1 = (unsigned char)0xffffffffUL;
    long v2 = (long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    v2 = (long)((unsigned long)(128) < (signed char)((g_u16[1]) ? (a1) : 0));
    t_u32[(v2) & 3] = 00;
    return (signed char)(t_u32[0 & 3]);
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
        fz_res[j * 8 + 7] = (unsigned long)f7((signed char)fz_in[j][21], (short)fz_in[j][22], (short)fz_in[j][23]);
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
