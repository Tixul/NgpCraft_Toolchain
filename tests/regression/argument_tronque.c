#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
struct menu { unsigned long rien; unsigned char n; };
static const char g_blancs[] = "                              ";
unsigned long g_s;

static void ecris(unsigned char a, unsigned char b, unsigned char c, unsigned char d)
{
    g_s = g_s * 3 + a + b + c + (unsigned char)(d - d);
}

static void efface(const struct menu *m, unsigned char p, unsigned char x, unsigned char y, unsigned char l)
{
    unsigned char i;
    if (l > 20) l = 20;
    for (i = 0; i < m->n; i++)
        ecris(p, x, (unsigned char)(y + i), (unsigned char)(unsigned long)(g_blancs + (20 - l)));
}

static void fz_run(void)
{
    unsigned char j;
    struct menu m;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    m.rien = 0;
    for (j = 0; j < 6; j++) {
        m.n = (unsigned char)(j * 3);
        g_s = j;
        efface(&m, 1, 2, j, (unsigned char)(j * 5));
        fz_res[j * 1 + 0] = g_s;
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
