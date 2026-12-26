unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
static u8 h; static u16 tb[8]; static u16 aide(u16 a, u16 b, u16 c) { h++; tb[a & 7] = (u16)(b * 3 + c); return (u16)(tb[b & 7] + a); }
static u16 aide2(u8 n) { u8 i; u16 s = 0; for (i = 0; i < n; i++) s += aide(i, s, n); return s; }
static u32 f0(u8 j) { u16 w = 5, x = j * 7, y = j + 100; switch (j) { case 0: x += aide(j, x, 1); break; case 1: x = aide2(j); break; case 2: x ^= 9; break; case 3: x += aide(x, y, 2); break; case 4: y -= aide2(3); break; case 5: x += 2; y += aide2(2); break; default: w = aide2(j); break; } return w + (u32)x * 7 + (u32)y * 65536; }
static u32 f1(u8 j) { u16 w = 5, z = 77, i, r = 0; for (i = 0; i < 9; i++) { switch (i) { case 0: r += aide2(j); break; case 1: w += 3; break; case 2: r += aide(j, i, 3); break; case 3: z = aide2(2); break; case 4: w += aide(i, i, i); break; case 5: r ^= z; break; default: w = i; r += aide2(1); break; } r += w; } return r + (u32)z * 65536; }
static u32 f2(u8 j) { u8 *p = (u8 *)tb; u16 k = 300 + j; switch (j & 7) { case 0: k += aide2(4); p++; break; case 1: p += 3; aide2(1); break; case 2: aide2(2); break; case 3: k = 9; aide2(5); break; case 4: p = &h; break; case 5: aide(k, k, k); break; case 6: return aide2(j) + (u32)k; default: k = 1; p = &h; } return *p + (u32)k * 256; }
static u32 f3(u8 j) { s: { u16 a = j, b = 3, c = 11; switch (j) { case 0: case 1: a = aide(a, b, c); break; case 2: b = aide(a, b, c); break; case 3: c = aide(a, b, c); break; case 4: a += 4; case 5: b += aide(a, b, c); break; case 6: j = 2; goto s; default: a = b = c = aide2(4); } return a + (u32)b * 1000 + (u32)c * 100000; } }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 4 + 0] = f0((u8)j);
        fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = f1((u8)j);
        fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = f2((u8)j);
        fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = f3((u8)j);
        fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}
