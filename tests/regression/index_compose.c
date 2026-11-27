/* Regression: w[i] = x[q + i] with w a local array and x a pointer parameter
   (the address of x[q+i] was computed in one register and read from another). */
#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;

static const unsigned short src_tab[16] = {
    0x1111, 0x2222, 0x3333, 0x4444, 0x5555, 0x6666, 0x7777, 0x8888,
    0x9999, 0xaaaa, 0xbbbb, 0xcccc, 0xdddd, 0xeeee, 0xf0f0, 0x0f0f
};

static void mulw(unsigned short *x, int n, unsigned int m)
{
    unsigned long c = 0UL;
    int i;
    for (i = 0; i < n; i++) {
        unsigned long v = (unsigned long)x[i];
        unsigned int k;
        for (k = m; k > 1; k = k >> 1)
            v = v + v;
        c = v + c;
        x[i] = (unsigned short)c;
        c = c >> 16;
    }
}

static unsigned long ql, qh;

static unsigned long tete(const unsigned short *x, int L)
{
    unsigned short w[6];
    int s;
    int q;
    int r;
    int i;
    for (i = 0; i < 6; i++)
        w[i] = 0;
    s = L - 54;
    if (s <= 0) {
        for (i = 0; i < 4; i++)
            w[i] = x[i];
        r = -s;
        while (r >= 16) {
            for (i = 4; i > 0; i--)
                w[i] = w[i - 1];
            w[0] = 0;
            r -= 16;
        }
        if (r) {
            q = 1;
            while (r--)
                q = q + q;
            mulw(w, 5, (unsigned int)q);
        }
    } else {
        q = s / 16;
        r = s % 16;
        for (i = 0; i < 5 && q + i < 16; i++)
            w[i] = x[q + i];
        if (r) {
            int m = 1;
            int k = 16 - r;
            while (k--)
                m = m + m;
            mulw(w, 6, (unsigned int)m);
            for (i = 0; i < 5; i++)
                w[i] = w[i + 1];
        }
    }
    ql = (unsigned long)w[0] | ((unsigned long)w[1] << 16);
    qh = (unsigned long)w[2] | ((unsigned long)w[3] << 16);
    return ql ^ (qh << 3);
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        fz_res[j * 8 + 0] = tete(src_tab, 60 + j * 37);
        fz_res[j * 8 + 1] = tete(src_tab, 40 + j);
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
