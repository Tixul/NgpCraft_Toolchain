unsigned long fz_res[56];
unsigned long fz_emp[56];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
static u8 t[24]; static u16 h;
static u32 f0(u8 j) { u16 m[3][4], *p; u8 a, b; u16 s = 0; for (a = 0; a < 3; a++) for (b = 0; b < 4; b++) m[a][b] = a * 10 + b + j; for (a = 0; a < 3; a++) { p = m[a]; s = s * 3 + p[1]; } return s; }
static u32 f1(u8 j) { u8 m[2][3][6]; u8 a, b, c; u32 r = 0; for (a = 0; a < 2; a++) for (b = 0; b < 3; b++) for (c = 0; c < 6; c++) m[a][b][c] = a * 40 + b * 7 + c + j; for (a = 0; a < 2; a++) for (b = 0; b < 3; b++) for (c = 0; c < 6; c++) r = r * 3 + m[a][b][c]; return r; }
static u32 f2(u8 j) { struct { u16 k, l; u8 m[2][3][6]; } s; u8 a, b, c; u32 r = 0; for (a = 0; a < 2; a++) for (b = 0; b < 3; b++) for (c = 0; c < 6; c++) s.m[a][b][c] = a * 40 + b * 7 + c + j; for (a = 0; a < 2; a++) for (b = 0; b < 3; b++) for (c = 0; c < 6; c++) r = r * 3 + s.m[a][b][c]; return r; }
static u16 som(const u16 *p) { return p[0] * 3 + p[1]; }
static u32 f3(u8 j) { u16 m[3][4]; u8 a, b; for (a = 0; a < 3; a++) for (b = 0; b < 4; b++) m[a][b] = a * 10 + b + j; h = som(m[j % 3]); return h + (u32)som(m[2 - j % 3]) * 65536; }
static u32 f4(u8 j) { u16 m[3][4]; const u16 *p; u8 a, b; for (a = 0; a < 3; a++) for (b = 0; b < 4; b++) m[a][b] = a * 10 + b + j; p = m[j % 3]; return p[2] + (u32)p[j & 1] * 65536; }
static u32 f5(u8 j) { u8 m[3][4]; u8 *p; u8 i; for (i = 0; i < 12; i++) m[i >> 2][i & 3] = i * 5; i = j & 1; p = m[i]; return p[0] + (u32)p[3] * 256; }
static u32 f6(u8 j) { u32 m[2][3]; const u32 *p; u8 a, b; u32 r = 0; for (a = 0; a < 2; a++) for (b = 0; b < 3; b++) m[a][b] = (u32)a * 100000 + b * j; for (a = 0; a < 2; a++) { p = m[a]; r += p[j % 3] * 2 + p[0]; } return r; }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 7 + 0] = f0((u8)j);
        fz_emp[j * 7 + 0] = 0;
        fz_res[j * 7 + 1] = f1((u8)j);
        fz_emp[j * 7 + 1] = 0;
        fz_res[j * 7 + 2] = f2((u8)j);
        fz_emp[j * 7 + 2] = 0;
        fz_res[j * 7 + 3] = f3((u8)j);
        fz_emp[j * 7 + 3] = 0;
        fz_res[j * 7 + 4] = f4((u8)j);
        fz_emp[j * 7 + 4] = 0;
        fz_res[j * 7 + 5] = f5((u8)j);
        fz_emp[j * 7 + 5] = 0;
        fz_res[j * 7 + 6] = f6((u8)j);
        fz_emp[j * 7 + 6] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
