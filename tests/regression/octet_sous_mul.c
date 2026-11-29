/* Regression (packet 216 b/c): byte additive sub-expression under a 16-bit '*', '/' or '%'
   (y + 1) * gi, and any byte sub-expression under '+'/'*' inside an outer cast
   (short)((k & 7) + gi): thc1 -XO computes it IN A BYTE then widens (y = 255 -> 0). We widened
   first (256), and some paths produced a mixed byte/int form whose high byte was never set. */
#include "game.h"

unsigned long fz_res[64];
unsigned long fz_emp[64];
unsigned char fz_fait;

static int gi;
static unsigned short gw;
static unsigned char gb;
static signed char gc;
static short stab[4];
static unsigned short tab[8];
static unsigned char tb[4];

static int f_a2(unsigned char y) { return (y + 1) * 300; }
static int f_a5(unsigned char y) { return (y - 1) * gi; }
static int f_b3(unsigned char y) { return gi * (y + 1); }
static int f_b5(unsigned char y) { return gi / (y + 1); }
static int f_d1(unsigned char y) { return gi % (y + 1); }
static int f_b2(void) { return (gc + 1) * gi; }
static int f_d8(void) { return (gc + 200) * gi; }
static int f_d9(unsigned char y) { return (gc + y) * gi; }
static unsigned int f_e1(unsigned char y) { return (y + 1) * gw; }
static int f_e3(unsigned char x, unsigned char y) { return gi / (y - x); }
static int f_e4(unsigned char y) { return (y + 1) * (gi + 1); }
static int f_f3(unsigned char x) { return (tb[x & 3] + 1) * gi; }
static int f_l(unsigned char x, unsigned char y) { return x * 300 * (y + 1); }
static void f_r(unsigned char k)
{
    unsigned char i;
    for (i = 0; i < 4; i++) {
        tab[i] = 0xFFFF - i * 0x1357 * (k + 1);
        stab[i] = (short)(0x8000 + i * 0x2345 * (k + 3));
    }
}
static short f_s1(unsigned char k) { return (short)((k + 3) + gi); }
static short f_t2(unsigned char k) { return (short)((k & 7) + gi); }
static short f_t3(unsigned char k) { return (short)((k * gb) + gi); }
static short f_t6(unsigned char k) { return (short)((k | gb) + 300); }
static short f_t7(void) { return (short)(gi + (gc + 1)); }
static short f_t8(unsigned char k) { return (short)((k + 1u) + gi); }
static int f_u5(unsigned char k) { return (int)((k + 1) + gi); }
static short f_r6(unsigned char k, unsigned char i) { return (short)(i * 0x2345 * (k + 3)); }

static void fz_run(void)
{
    unsigned char j, y;
    for (j = 0; j < 64; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        y = (unsigned char)(255 - j * 3);
        gi = 1000 + j * 77;
        gw = (unsigned short)(0xFF00 + j);
        gb = (unsigned char)(200 + j * 10);
        gc = (signed char)(-1 - j * 40);
        tb[0] = 255; tb[1] = 254; tb[2] = (unsigned char)j; tb[3] = 128;
        fz_res[j * 16 + 0] = (unsigned short)f_a2(y) | ((unsigned long)(unsigned short)f_a5((unsigned char)(j)) << 16);
        fz_res[j * 16 + 1] = (unsigned short)f_b3(y) | ((unsigned long)(unsigned short)f_b5((unsigned char)(y - 1)) << 16);
        fz_res[j * 16 + 2] = (unsigned short)f_d1((unsigned char)(y - 2)) | ((unsigned long)(unsigned short)f_b2() << 16);
        fz_res[j * 16 + 3] = (unsigned short)f_d8() | ((unsigned long)(unsigned short)f_d9(y) << 16);
        fz_res[j * 16 + 4] = f_e1(y) | ((unsigned long)(unsigned short)f_e3((unsigned char)(j + 1), y) << 16);
        fz_res[j * 16 + 5] = (unsigned short)f_e4(y) | ((unsigned long)(unsigned short)f_f3(j) << 16);
        fz_res[j * 16 + 6] = (unsigned short)f_l((unsigned char)(j + 2), y);
        f_r(y);
        fz_res[j * 16 + 7] = tab[1] | ((unsigned long)tab[3] << 16);
        fz_res[j * 16 + 8] = (unsigned short)stab[2] | ((unsigned long)(unsigned short)stab[3] << 16);
        fz_res[j * 16 + 9] = (unsigned short)f_s1(y) | ((unsigned long)(unsigned short)f_t2(y) << 16);
        fz_res[j * 16 + 10] = (unsigned short)f_t3(y) | ((unsigned long)(unsigned short)f_t6(y) << 16);
        fz_res[j * 16 + 11] = (unsigned short)f_t7() | ((unsigned long)(unsigned short)f_t8(y) << 16);
        fz_res[j * 16 + 12] = (unsigned short)f_u5(y) | ((unsigned long)(unsigned short)f_r6(y, (unsigned char)(j + 5)) << 16);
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
