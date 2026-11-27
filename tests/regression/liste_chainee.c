/* Regression: self-referencing structures (linked list, typedef, two structures pointing
   to each other): no infinite recursion, right sizes, `t += a + b` on 32 bits, field stored
   after a conditional expression. */
#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;

struct noeud { int v; struct noeud *suivant; };
typedef struct elem Elem;
struct elem { Elem *suiv; long poids; Elem *prec; };
struct b { struct a *pa; int x; };
struct a { struct b *pb; long y; };

static struct noeud n3, n2, n1;
static Elem tab[4];
static struct a ga;
static struct b gb;

static int somme(int k)
{
    struct noeud *p;
    int s = 0;
    n1.v = 1 + k; n1.suivant = &n2;
    n2.v = 20; n2.suivant = &n3;
    n3.v = 300; n3.suivant = 0;
    for (p = &n1; p; p = p->suivant)
        s += p->v;
    return s;
}

static long chaine(int k)
{
    Elem *e;
    long t = 0;
    int i;
    for (i = 0; i < 4; i++) {
        tab[i].poids = ((long)(i + 1) << 10) + k;
        tab[i].suiv = (i < 3) ? &tab[i + 1] : 0;
        tab[i].prec = (i > 0) ? &tab[i - 1] : 0;
    }
    e = &tab[0];
    e++;
    for (; e; e = e->suiv)
        t += e->poids + (e->prec ? e->prec->poids : 0);
    return t;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        ga.pb = &gb; gb.pa = &ga; gb.x = j;
        fz_res[j * 8 + 0] = (unsigned long)somme(j);
        fz_res[j * 8 + 1] = (unsigned long)chaine(j);
        fz_res[j * 8 + 2] = (unsigned long)(sizeof(struct noeud) + sizeof(Elem) * 16
                                            + sizeof(struct a) * 256 + ga.pb->pa->pb->x);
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
