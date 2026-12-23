#include "game.h"

unsigned short zone[1024];
unsigned char tb[48];
unsigned long fz_res[4];
unsigned long fz_emp[4];
unsigned char fz_fait;

static const unsigned long fz_in[2][2] = {
    {0x00018000UL, 0x00000003UL},
    {0x0000B400UL, 0x00000011UL},
};

static void rend(unsigned char *t, unsigned long aX, unsigned long aY, unsigned long dX, unsigned long dY)
{
    unsigned short x;
    for (x = 0; x < 2; ++x, t += 16)
    {
        unsigned long acc;
        acc = *(const unsigned short *)((aY & ~0x3FFUL) | (unsigned short)((aX >> 16) << 1)); aX += dX; aY += dY;
        acc = (acc << 2) | *(const unsigned short *)((aY & ~0x3FFUL) | (unsigned short)((aX >> 16) << 1)); aX += dX; aY += dY;
        acc = (acc << 2) | *(const unsigned short *)((aY & ~0x3FFUL) | (unsigned short)((aX >> 16) << 1)); aX += dX; aY += dY;
        acc = (acc << 2) | *(const unsigned short *)((aY & ~0x3FFUL) | (unsigned short)((aX >> 16) << 1)); aX += dX; aY += dY;
        t[1] = (unsigned char)acc;
        t[17] = (unsigned char)(acc >> 8);
        acc = *(const unsigned short *)((aY & ~0x3FFUL) | (unsigned short)((aX >> 16) << 1)); aX += dX; aY += dY;
        acc = (acc << 2) | *(const unsigned short *)((aY & ~0x3FFUL) | (unsigned short)((aX >> 16) << 1)); aX += dX; aY += dY;
        acc = (acc << 2) | *(const unsigned short *)((aY & ~0x3FFUL) | (unsigned short)((aX >> 16) << 1)); aX += dX; aY += dY;
        acc = (acc << 2) | *(const unsigned short *)((aY & ~0x3FFUL) | (unsigned short)((aX >> 16) << 1)); aX += dX; aY += dY;
        t[0] = (unsigned char)acc;
        t[16] = (unsigned char)(acc >> 8);
    }
}

static unsigned long f0(unsigned long dX, unsigned long dY)
{
    unsigned long base = ((unsigned long)zone + 0x3FFUL) & ~0x3FFUL;
    rend(tb, 0x00050000UL, base, dX, dY);
    return ((unsigned long)tb[0] << 24) | ((unsigned long)tb[1] << 16) | ((unsigned long)tb[16] << 8) | tb[17];
}

static unsigned long fz_empreinte(void)
{
    unsigned long h = 0;
    unsigned short i;
    for (i = 0; i < 48; ++i)
        h = h * 31 + tb[i];
    return h;
}

static void fz_run(void)
{
    unsigned short i, j;
    for (i = 0; i < 1024; ++i)
        zone[i] = (unsigned short)((i * 7 + (i >> 3)) & 3);
    for (j = 0; j < 2; ++j)
    {
        for (i = 0; i < 48; ++i)
            tb[i] = 0;
        fz_res[j * 2 + 0] = (unsigned long)f0(fz_in[j][0], fz_in[j][1]);
        fz_emp[j * 2 + 0] = fz_empreinte();
        fz_res[j * 2 + 1] = (unsigned long)zone[j * 5];
        fz_emp[j * 2 + 1] = fz_empreinte();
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
