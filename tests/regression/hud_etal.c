#include "game.h"
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
static u16 ge_etal[256];
static u16 d[8];
static void etal(void) { u16 i; for (i = 0; i < 256; i++) ge_etal[i] = (u16)(i * 7u + 3u); }
static void ligne(const u8 *s, u8 n)
{
    u8 k, lo, hi;
    for (k = 0; k < n; k++) {
        lo = s[k * 2]; hi = s[k * 2 + 1];
        d[k] = (u16)(ge_etal[lo] | (u16)(ge_etal[hi] << 1) | ge_etal[(u8)~(lo | hi)]);
    }
}
static void ligne2(const u8 *s, u8 n)
{
    u8 k, lo, hi;
    for (k = 0; k < n; k++) {
        lo = s[k * 2]; hi = s[k * 2 + 1];
        d[k] = (u16)(ge_etal[(u8)~hi] | (u16)(ge_etal[(u8)(lo & hi)] << 1) | (u16)(ge_etal[(u8)(hi & (u8)~lo)] * 3u));
    }
}
static u8 src[16];
static void fz_run(void)
{
    u8 j, k;
    etal();
    for (j = 0; j < 4; j++) {
        for (k = 0; k < 16; k++) src[k] = (u8)(k * 37u + j * 11u + 1u);
        ligne(src, 4);
        fz_res[j * 8 + 0] = d[0] | ((u32)d[1] << 16);
        fz_res[j * 8 + 1] = d[2] | ((u32)d[3] << 16);
        ligne2(src, 4);
        fz_res[j * 8 + 2] = d[0] | ((u32)d[1] << 16);
        fz_res[j * 8 + 3] = d[2] | ((u32)d[3] << 16);
        fz_res[j * 8 + 4] = 0; fz_res[j * 8 + 5] = 0; fz_res[j * 8 + 6] = 0; fz_res[j * 8 + 7] = 0;
        for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }
