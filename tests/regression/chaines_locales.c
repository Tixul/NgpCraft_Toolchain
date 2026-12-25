#include "game.h"
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
unsigned long fz_res[60];
unsigned long fz_emp[60];
unsigned char fz_fait;
static u32 emp(const char *s, u8 n) { u32 h = 5; u8 i; for (i = 0; i < n; i++) h = (h << 5) ^ (h >> 27) ^ (u8)s[i]; return h; }
static u8 lon(const char *s) { u8 n = 0; while (s[n]) n++; return n; }
static u32 f0(u8 j) { const char *p; p = "deux\n"; if (j & 1) p = "\nun"; return emp(p, lon(p)) + lon(p); }
static u32 f1(u8 j) { const char *p = "x\by\rz"; return emp(p, (u8)(j % 6)) + lon(p); }
static u32 f2(u8 j) { const char *p = "a\"b\\c, d;e'f"; return emp(p, (u8)(j % 13)) + lon(p); }
static u32 f3(u8 j) { static const char s[] = "st\n"; char t[4] = "q\n"; t[2] = (char)j; return emp(s, 4) ^ emp(t, 4) ^ ((u32)sizeof(s) << 8); }
static u32 f4(u8 j) { static const char s[9] = "\x7F\x80\xFFz"; const char *p = ""; return emp(s, (u8)(j % 9)) + lon(p) + lon("%d\n\n") + emp("12,13", 5) + emp("\r", 2); }
static const char *const t[3] = { "un\n", "\"", "sans" };
static u32 f5(u8 j) { return emp(t[j % 3], lon(t[j % 3])) + lon("plain text"); }
static void fz_run(void)
{
    u8 j;
    for (j = 0; j < 10; j++) {
        fz_res[j * 6 + 0] = f0(j); fz_emp[j * 6 + 0] = j;
        fz_res[j * 6 + 1] = f1(j); fz_emp[j * 6 + 1] = j;
        fz_res[j * 6 + 2] = f2(j); fz_emp[j * 6 + 2] = j;
        fz_res[j * 6 + 3] = f3(j); fz_emp[j * 6 + 3] = j;
        fz_res[j * 6 + 4] = f4(j); fz_emp[j * 6 + 4] = j;
        fz_res[j * 6 + 5] = f5(j); fz_emp[j * 6 + 5] = j;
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
