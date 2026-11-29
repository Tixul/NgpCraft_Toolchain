/* Regression (packet 216 d): u8 * u8 product stored through a pointer / array / field into an
   UNSIGNED 16-bit destination. thc2 keeps the whole 16-bit product of the 8x8 mul; we truncated
   it to a byte (extz). Signed destination (short): thc2 truncates, kept as is. */
#include "game.h"

unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;

typedef struct { unsigned char a; unsigned short w; short s; } Rec;

static unsigned short tab[8];
static short ts[8];
static int ti[8];
static unsigned short *pw;
static Rec rec[2];
static unsigned char gb, gb2;

static void p_boucle(unsigned char k) { unsigned char i; for (i = 0; i < 8; i++) tab[i] = i * (k + 1); }
static void p_si(unsigned char k, unsigned char j) { if (k) tab[j & 7] = j * k; }
static void p_ptr(unsigned char k, unsigned char j) { *pw = j * k; }
static void p_champ(unsigned char k, unsigned char j) { rec[j & 1].w = j * k; }
static void p_signe(unsigned char k, unsigned char j) { if (k) ts[j & 7] = j * k; }
static void p_int(unsigned char k, unsigned char j) { if (k) ti[j & 7] = j * k; }
static void p_glob(void) { unsigned char i = gb; tab[i & 7] = gb * gb2; }
static void p_champ_signe(unsigned char k, unsigned char j) { rec[j & 1].s = j * k; }

static void fz_run(void)
{
    unsigned char j, k;
    for (j = 0; j < 48; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        k = (unsigned char)(250 - j * 37);
        gb = (unsigned char)(200 + j); gb2 = (unsigned char)(255 - j * 9);
        pw = &tab[(j + 3) & 7];
        p_boucle(k);
        fz_res[j * 12 + 0] = tab[7] | ((unsigned long)tab[5] << 16);
        p_si(k, (unsigned char)(j + 200));
        fz_res[j * 12 + 1] = tab[(j + 200) & 7];
        p_ptr(k, (unsigned char)(j * 50 + 3));
        fz_res[j * 12 + 2] = *pw;
        p_champ(k, (unsigned char)(j + 129));
        fz_res[j * 12 + 3] = rec[(j + 129) & 1].w;
        p_signe(k, (unsigned char)(j + 180));
        fz_res[j * 12 + 4] = (unsigned short)ts[(j + 180) & 7];
        p_int(k, (unsigned char)(j + 99));
        fz_res[j * 12 + 5] = (unsigned short)ti[(j + 99) & 7];
        p_glob();
        fz_res[j * 12 + 6] = tab[gb & 7];
        p_champ_signe(k, (unsigned char)(j + 77));
        fz_res[j * 12 + 7] = (unsigned short)rec[(j + 77) & 1].s;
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
