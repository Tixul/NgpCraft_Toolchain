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
unsigned char m_u8[3][4];
unsigned short m_u16[3][4];
unsigned long m_u32[3][4];
typedef struct { unsigned char a; unsigned short b; signed char c; long d; unsigned char e[2]; short f; } S;
S s_t[4];
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;


typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
typedef struct { u8 a; u16 b; const char *n; } R;
static R r1, r2, r3;
static volatile u16 mode, k; static const char *g, *h; static char buf[8]; static const u16 w1[4] = {0x101,0x202,0x303,0x404}; static const u16 w2[4] = {0x505,0x606,0x707,0x808}; static u16 w3[4];
static const u8 OCT[16] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
static u16 vu;
static void text(const char *s){ while (*s) vu = (u16)(vu * 33 + (u8)*s++); }
static int fa(int x){ return x + 1; } static int fb(int x){ return x * 3; } static int fc(int x){ return x - 7; }
static void t0(void){ text(mode == 3 ? "AAx" : mode == 2 ? "BBy" : mode ? "CC" : "D"); }
static void t1(void){ text(mode ? (k ? "A1" : "D2") : (k ? "B3" : "C4")); }
static void t2(void){ text(mode ? "nonzero" : g); text(mode ? g : "zero"); text(mode ? g : k ? h : buf); }
static u16 t3(void){ return (u8)"0123456789ABCDEF"[k & 15] + ((u8)(mode ? "ABCD" : "EFGH")[k & 3] << 8); }
static u16 t4(void){ return (mode ? &r1 : k ? &r2 : &r3)->b; }
static u16 t5(void){ const u16 *p = mode ? w1 : k == 2 ? w2 : 0; return p ? p[2] : 0x77; }
static u16 t6(void){ return (mode ? w1 : k ? w2 : w3)[k & 3]; }
static u16 t7(int x){ return (u16)(mode ? fa : k ? fb : fc)(x); }
static void t8(void){ r1.n = mode ? "AA" : k ? "BB" : "CC"; text(r1.n); text("abcdef" + (k & 3)); text((mode ? "xyz" : "uvw") + 1); }
static u16 t9(void){ return *(const u16 *)(OCT + (k & 3) * 2); }
static u32 t10(u8 i){ return ((u32)i["wxyz"] << 16) | (u16)(i[w2]); }
static u16 t11(void){ return (u16)(sizeof("ABCDE") + ("AB"[0] << 8)); }
static u16 t12(u8 w){ text("          " + (8 - w)); return (u16)((const u16 *)(OCT + (12 - w * 2)))[0]; }
static unsigned long fz_empreinte(void){ return vu; }
#define P(i, e) vu = 1; fz_res[i] = (e); fz_emp[i] = vu
static void fz_run(void)
{
    u16 j;
    g = "gee"; h = "hache"; r1.b = 0x1111; r2.b = 0x2222; r3.b = 0x3333; buf[0] = 98; buf[1] = 117; buf[2] = 0; vu = 0;
    for (j = 0; j < 4; ++j) w3[j] = (u16)(0x909 + j * 0x101);
    for (j = 0; j < 4; ++j) {
        u32 a = 0; mode = j; k = (u16)(j * 5 + 2);
        if (j == 0) k = 0;
        vu = 1; t0(); a = vu; t1(); t2(); t8(); fz_res[j * 8] = a; fz_emp[j * 8] = vu;
        mode = (u16)(j & 1);
        fz_res[j * 8 + 1] = ((u32)t3() << 16) | t4();
        fz_res[j * 8 + 2] = ((u32)t5() << 16) | t6();
        fz_res[j * 8 + 3] = ((u32)t7(j) << 16) | t9();
        fz_res[j * 8 + 4] = t10((u8)j);
        fz_res[j * 8 + 5] = ((u32)t11() << 16) | t12((u8)j);
        vu = 1; t2(); t8(); fz_emp[j * 8 + 5] = vu;
        k = 2; mode = 0; fz_res[j * 8 + 6] = ((u32)t5() << 16) | t6(); k = 0; fz_res[j * 8 + 7] = ((u32)t4() << 16) | (u16)t7(j);
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void){ fz_fait = 0; fz_run(); }
void ngc_game_tick(void){}
