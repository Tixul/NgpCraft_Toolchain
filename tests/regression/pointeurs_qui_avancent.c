unsigned long fz_res[168];
unsigned long fz_emp[168];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
static u8 t[3][4]; static u8 t1[28]; static u16 v[24]; static u8 *gp; static u16 *gw; static u8 h; typedef struct { u8 a; u16 b; } S; static S st[12]; static struct { S *p; u8 *q; u8 n; } gs; static const u8 *const *tt; static u32 g32;
static void av(void) { gp++; } static void av2(u8 **x) { *x += 2; }
static u32 f0(u8 j) { u8 *p = &t[j % 3][1]; *p++ = j; *p = (u8)(p[-1] - 5); --p; return (u32)p[0] + (u32)*(p + 1) + (u32)(p - &t[0][0]); }
static u32 f1(u8 j) { gp = &t1[j + 1]; gp[0] = j; gp[1] = (u8)(gp[-1] + 3); gp++; gp[1] = 4; gp += 2; gp[-3] += 7; return gp[-1] + (u32)gp[-2] + gp[-3]; }
static u32 f2(u8 j) { gw = &v[j + 1]; gw[0] = j; gw[1] = (u16)(gw[-1] + 300); gw++; gw[1] = 4; --gw; return gw[1] + (u32)gw[0] + gw[2]; }
static u32 f3(u8 j) { S *p = &st[j]; p->a = j; p->b = 9; p++; p->b = p[-1].b + 1; p->a = p[-1].a; p -= 1; return p->b + (u32)p[1].b * 7 + p[1].a; }
static u32 f4(u8 j) { const u16 *q = &v[2]; u32 r = 0; u8 i; for (i = 0; i < 9; i++) v[i] = i * j; for (i = 0; i < 4; i++) { r += q[-1] * 3 + q[0]; q++; r ^= q[-2]; } return r; }
static u32 f5(u8 j) { u8 *p = t1 + 14, *q = p; u8 i; for (i = 0; i < 24; i++) t1[i] = i * 3; while (j--) { *p++ ^= *--q; } return p[-1] + (u32)p[0] * 5 + q[0] + (p - q); }
static u32 f6(u8 j) { u8 i; for (i = 0; i < 12; i++) { st[i].a = i; st[i].b = i * 5; } gs.p = &st[j]; gs.p->a = 4; gs.p++; gs.p->b = 77; gs.p++; gs.p->a = 6; return gs.p[-1].b + (u32)gs.p[-2].a * 3 + gs.p->a; }
static u32 f7(u8 j) { u16 m[3][4], *p; u8 a = j % 3, b = j & 3; h = j + 5; m[a][b] = (u16)h; p = m[a]; p += b; m[(a + 1) % 3][b] = (u16)(*p + 1); return (u32)m[a][b] * 3 + (u32)m[(a + 1) % 3][b]; }
static u32 f8(u8 j) { u8 i; for (i = 0; i < 24; i++) t1[i] = i * 7; gp = t1 + j; i = gp[0]; av(); i += gp[0]; av2(&gp); return i + gp[0] + (u32)gp[1]; }
static u32 f9(u8 j) { u8 i; gp = t1 + j; i = gp[1]; gp = t1 + 3; i += gp[1]; gp = i & 1 ? t1 : t1 + 5; return i * 256u + gp[1] + gp[2]; }
static u32 f10(u8 j) { u8 *p = t1 + j; u8 i = p[1]; p = t1 + 3; i += p[1]; p = i & 1 ? t1 : t1 + 5; return i * 256u + p[1] + p[2]; }
static u32 f11(u8 j) { u8 *p = t1 + j, *e = p + 4; u16 s = 0; do { s += p[0] * p[1]; p += 2; } while (p < e); for (; p > t1; ) { p--; s ^= *p; if (p[0] == 21) break; } return s + (u32)(p - t1) * 65536; }
static u32 f12(u8 j) { u32 *p = &g32; u8 *b; *p = 0x12345678; b = (u8 *)p; b[1] = j; b++; b[1] += 3; (*p)++; return g32; }
static u32 f13(u8 j) { u16 x = 1000 + j; u8 *b = (u8 *)&x; b[1]++; b[0] ^= 5; x += b[1]; return x + (u32)b[0]; }
static u32 f14(u8 j) { static u8 *sp; u8 r; if (!j) sp = t1; r = sp[1]; sp++; r += sp[1] * 3; return r + (u32)(sp - t1) * 1000; }
static u32 f15(u8 j) { u8 k[4], *p = k; *p++ = j; *p++ = j + 1; *p = p[-1] + 1; p++; *p = p[-3]; return k[0] + k[1] * 8ul + k[2] * 64ul + k[3] * 512ul; }
static u8 idn(u8 a, u8 b) { h = a; return a + b; }
static u32 f16(u8 j) { u16 k[8]; u8 i; u32 r = 0; for (i = 0; i < 8; i++) v[i] = (u16)i * 100; for (i = 0; i < 8; i++) k[i] = v[idn(j, t1[i]) & 15 & 7]; for (i = 0; i < 8; i++) r = r * 3 + k[i]; return r; }
static u32 f17(u8 j) { S k[4], q[4]; u8 i; u32 r = 0; for (i = 0; i < 4; i++) { q[i].a = i + j; q[i].b = i * 300; } for (i = 0; i < 4; i++) { k[i].b = q[3 - i].b; k[3 - i].a = q[(i + j) & 3].a; } for (i = 0; i < 4; i++) r = r * 5 + k[i].b + k[i].a; return r; }
static u16 som(const u16 *p, u8 n) { u16 s = 0; while (n--) s = s * 3 + *p++; return s; }
static u32 f18(u8 j) { u16 m[3][4]; u8 a, b; for (a = 0; a < 3; a++) for (b = 0; b < 4; b++) m[a][b] = a * 10 + b + j; return som(m[j % 3], 4) + (u32)som(&m[1][j & 1], 3) * 65536; }
static u32 f19(u8 j) { u32 m[2][3]; u8 a, b; u32 r = 0; for (a = 0; a < 2; a++) for (b = 0; b < 3; b++) m[a][b] = (u32)a * 100000 + b * j; for (a = 0; a < 2; a++) { const u32 *p = m[a]; r += p[j % 3] * 2 + p[0]; } return r; }
static u32 f20(u8 j) { u8 m[3][5][2]; u8 a, b, c; u32 r = 0; for (a = 0; a < 3; a++) for (b = 0; b < 5; b++) for (c = 0; c < 2; c++) m[a][b][c] = a * 40 + b * 3 + c; for (b = 0; b < 5; b++) r = r * 3 + m[j % 3][b][j & 1] + m[2 - j % 3][4 - b][1]; return r; }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 21 + 0] = f0((u8)j);
        fz_emp[j * 21 + 0] = 0;
        fz_res[j * 21 + 1] = f1((u8)j);
        fz_emp[j * 21 + 1] = 0;
        fz_res[j * 21 + 2] = f2((u8)j);
        fz_emp[j * 21 + 2] = 0;
        fz_res[j * 21 + 3] = f3((u8)j);
        fz_emp[j * 21 + 3] = 0;
        fz_res[j * 21 + 4] = f4((u8)j);
        fz_emp[j * 21 + 4] = 0;
        fz_res[j * 21 + 5] = f5((u8)j);
        fz_emp[j * 21 + 5] = 0;
        fz_res[j * 21 + 6] = f6((u8)j);
        fz_emp[j * 21 + 6] = 0;
        fz_res[j * 21 + 7] = f7((u8)j);
        fz_emp[j * 21 + 7] = 0;
        fz_res[j * 21 + 8] = f8((u8)j);
        fz_emp[j * 21 + 8] = 0;
        fz_res[j * 21 + 9] = f9((u8)j);
        fz_emp[j * 21 + 9] = 0;
        fz_res[j * 21 + 10] = f10((u8)j);
        fz_emp[j * 21 + 10] = 0;
        fz_res[j * 21 + 11] = f11((u8)j);
        fz_emp[j * 21 + 11] = 0;
        fz_res[j * 21 + 12] = f12((u8)j);
        fz_emp[j * 21 + 12] = 0;
        fz_res[j * 21 + 13] = f13((u8)j);
        fz_emp[j * 21 + 13] = 0;
        fz_res[j * 21 + 14] = f14((u8)j);
        fz_emp[j * 21 + 14] = 0;
        fz_res[j * 21 + 15] = f15((u8)j);
        fz_emp[j * 21 + 15] = 0;
        fz_res[j * 21 + 16] = f16((u8)j);
        fz_emp[j * 21 + 16] = 0;
        fz_res[j * 21 + 17] = f17((u8)j);
        fz_emp[j * 21 + 17] = 0;
        fz_res[j * 21 + 18] = f18((u8)j);
        fz_emp[j * 21 + 18] = 0;
        fz_res[j * 21 + 19] = f19((u8)j);
        fz_emp[j * 21 + 19] = 0;
        fz_res[j * 21 + 20] = f20((u8)j);
        fz_emp[j * 21 + 20] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
