/* Regression / speed (packet 216 a): (u32)x * (u32)y where x and y are 16-bit values READ
   THROUGH A POINTER (array element, struct field, *p). The 32-bit helper was called;
   the 16x16 hardware multiply gives the same 32-bit product. Large factors (0xFFFF, 0x8000)
   check that the high half of the product is kept; signed factors use muls. */
#include "game.h"

unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;

typedef struct { unsigned short x, y; short sx, sy; } Pt;

static unsigned short tab[8];
static short stab[8];
static Pt pts[4];
static unsigned short *gp;

static unsigned long m_tab(unsigned char i, unsigned char j) { return (unsigned long)tab[i] * (unsigned long)tab[j]; }
static unsigned long m_champ(Pt *p) { return (unsigned long)p->x * (unsigned long)p->y; }
static long m_signe(Pt *p) { return (long)p->sx * (long)p->sy; }
static long m_stab(unsigned char i, unsigned char j) { return (long)stab[i] * (long)stab[j]; }
static unsigned long m_ptr(unsigned short a) { return (unsigned long)*gp * (unsigned long)a; }
static unsigned long m_somme(unsigned short *p, unsigned char n)
{
    unsigned long s = 0UL;
    unsigned char i;
    for (i = 0; i < n; i++)
        s += (unsigned long)p[i] * (unsigned long)p[i];
    return s;
}
static unsigned long m_index(unsigned char i)
{
    return (unsigned long)pts[i & 3].x * (unsigned long)pts[(i + 1) & 3].y + tab[i & 7];
}
static unsigned long m_mixte(unsigned char i, unsigned short b)
{
    unsigned long r = (unsigned long)tab[i] * (unsigned long)b;
    return r ^ ((unsigned long)b * (unsigned long)tab[(i + 3) & 7]);
}
static unsigned long m_pression(unsigned char i)
{
    unsigned long a = (unsigned long)tab[i & 7];
    unsigned long b = (unsigned long)tab[(i + 1) & 7] * (unsigned long)tab[(i + 2) & 7];
    unsigned long c = (unsigned long)pts[i & 3].x * (unsigned long)tab[(i + 5) & 7];
    return a + (b >> 3) + (c << 1) + ((unsigned long)pts[(i + 2) & 3].y * (unsigned long)pts[(i + 3) & 3].x);
}

static void remplir(unsigned char k)
{
    unsigned char i;
    for (i = 0; i < 8; i++) {
        tab[i] = (unsigned short)(0xFFFF - i * 0x1357 * (k + 1));
        stab[i] = (short)(0x8000 + i * 0x2345 * (k + 3));
    }
    tab[(k + 2) & 7] = 0xFFFF;
    tab[(k + 5) & 7] = 0x8000;
    for (i = 0; i < 4; i++) {
        pts[i].x = tab[i * 2];
        pts[i].y = tab[i * 2 + 1];
        pts[i].sx = stab[i * 2];
        pts[i].sy = stab[(i * 2 + 3) & 7];
    }
    gp = &tab[(k + 1) & 7];
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 48; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        remplir(j);
        fz_res[j * 12 + 0] = m_tab(j, (j + 2) & 7);
        fz_res[j * 12 + 1] = m_champ(&pts[j]);
        fz_res[j * 12 + 2] = (unsigned long)m_signe(&pts[j]);
        fz_res[j * 12 + 3] = (unsigned long)m_stab(j, (j + 5) & 7);
        fz_res[j * 12 + 4] = m_ptr((unsigned short)(0xFFFF - j));
        fz_res[j * 12 + 5] = m_somme(tab, 8);
        fz_res[j * 12 + 6] = m_index(j);
        fz_res[j * 12 + 7] = m_mixte(j, (unsigned short)(0xF00D + j));
        fz_res[j * 12 + 8] = m_pression(j);
        fz_res[j * 12 + 9] = m_tab((j + 5) & 7, (j + 5) & 7);
        fz_res[j * 12 + 10] = m_somme(&tab[j], 4);
        fz_res[j * 12 + 11] = m_pression((unsigned char)(j + 4));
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
