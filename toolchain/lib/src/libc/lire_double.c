/* lire_double.c - decimal text -> double for strtod, atof and sscanf. NgpCraft C library,
 * written from scratch (C89).
 *
 * CORRECTLY ROUNDED (to nearest, ties away from zero, like the library's double
 * arithmetic), with the library's floating point rules: too large = +/- largest double,
 * too small = +0.
 *   - Fast path (most inputs): at most 15 or 16 significant digits and a decimal exponent
 *     within +/-22. The digits and the power of ten are then both exact doubles, so a single
 *     multiplication or division (correctly rounded) gives the result.
 *   - Otherwise, exact big-number arithmetic (16-bit limbs, assembly kernels in
 *     grand_nombre.asm): D * 10^E, or D * 2^k / 10^m by long division.
 * Up to 40 significant digits are kept; if more non-zero digits follow, a final '1' digit
 * stands for them (enough to round correctly).
 * The work lives in static variables and small functions (written for the NgpCraft
 * compiler): not reentrant. */

typedef struct {
    unsigned long lo;
    unsigned long hi;
} dbl;

void __ngpcraft_dop(unsigned int op, dbl *dst, const dbl *a, const dbl *b);
void __ngpcraft_dconv(unsigned int quoi, void *dst, const void *src);
unsigned int __ngpcraft_gn_mul(unsigned short *p, int n, unsigned int m);
int __ngpcraft_gn_cmp(const unsigned short *a, const unsigned short *b, int n);
void __ngpcraft_gn_sub(unsigned short *a, const unsigned short *b, int n);
void __ngpcraft_gn_shr1(unsigned short *a, int n);
unsigned int __ngpcraft_gn_qhat(unsigned int hi, unsigned int lo, unsigned int d);
void *memset(void *s, int c, unsigned int n);
void *memcpy(void *d, const void *s, unsigned int n);
void *memmove(void *d, const void *s, unsigned int n);

extern unsigned short __ngpcraft_gn_a[84];
extern unsigned short __ngpcraft_gn_b[84];
#define GA __ngpcraft_gn_a
#define GB __ngpcraft_gn_b
#define MAXL 84
#define MAXCHIF 40

/* 10^0 .. 10^22 : tous exacts en double */
static const dbl p10[23] = {
    { 0x00000000UL, 0x3FF00000UL }, { 0x00000000UL, 0x40240000UL },
    { 0x00000000UL, 0x40590000UL }, { 0x00000000UL, 0x408F4000UL },
    { 0x00000000UL, 0x40C38800UL }, { 0x00000000UL, 0x40F86A00UL },
    { 0x00000000UL, 0x412E8480UL }, { 0x00000000UL, 0x416312D0UL },
    { 0x00000000UL, 0x4197D784UL }, { 0x00000000UL, 0x41CDCD65UL },
    { 0x20000000UL, 0x4202A05FUL }, { 0xE8000000UL, 0x42374876UL },
    { 0xA2000000UL, 0x426D1A94UL }, { 0xE5400000UL, 0x42A2309CUL },
    { 0x1E900000UL, 0x42D6BCC4UL }, { 0x26340000UL, 0x430C6BF5UL },
    { 0x37E08000UL, 0x4341C379UL }, { 0x85D8A000UL, 0x43763457UL },
    { 0x674EC800UL, 0x43ABC16DUL }, { 0x60913D00UL, 0x43E158E4UL },
    { 0x78B58C40UL, 0x4415AF1DUL }, { 0xD6E2EF50UL, 0x444B1AE4UL },
    { 0x064DD592UL, 0x4480F0CFUL }
};
static const char lim53[17] = "9007199254740992";   /* 2^53 */

static char chif[MAXCHIF + 2];   /* chiffres significatifs (sans zéros de tête) */
static int nchif;
static int dexp;                 /* valeur = (entier des chiffres) * 10^dexp */
static int collant;              /* chiffres non nuls tronqués */
static const char *p;            /* position de lecture */
static int reste;                /* caractères encore permis */
static dbl acc;
static dbl tmp;
static unsigned long entier;
static int na;                   /* membres utiles de GA */
static int nb;                   /* membres utiles de GB */
static unsigned long qh;         /* quotient / mantisse : haut (21 à 24 bits) */
static unsigned long ql;         /* bas (32 bits) */

static unsigned int puissance2(int r)
{
    unsigned int m = 1;
    while (r-- > 0)
        m = m + m;
    return m;
}

static void chiffre(int c, int apres_virgule)
{
    if (nchif == 0 && c == '0') {
        if (apres_virgule)
            dexp--;
    } else if (nchif < MAXCHIF) {
        chif[nchif++] = (char)c;
        if (apres_virgule)
            dexp--;
    } else {
        if (c != '0')
            collant = 1;
        if (!apres_virgule)
            dexp++;
    }
}

static int exposant_lu;

/* [signe] chiffres d'un exposant (au plus `n` caractères) : rend le nombre de caractères
 * lus (0 si aucun chiffre) et laisse la valeur dans exposant_lu. */
static int lire_exposant(const char *q, int n)
{
    int i = 0;
    int neg = 0;
    int e = 0;
    if (n > 0 && (q[0] == '-' || q[0] == '+')) {
        neg = q[0] == '-';
        i = 1;
    }
    if (i >= n || (unsigned)(q[i] - '0') >= 10u)
        return 0;
    while (i < n && (unsigned)(q[i] - '0') < 10u) {
        if (e < 10000)
            e = e * 10 + (q[i] - '0');
        i++;
    }
    exposant_lu = neg ? -e : e;
    return i;
}

/* entier des chiffres chif[a..b-1] (au plus 9) */
static unsigned long valeur(int a, int b)
{
    unsigned long v = 0;
    int i;
    for (i = a; i < b; i++) {
        v = v * 10UL;
        v = v + (unsigned long)(chif[i] - '0');
    }
    return v;
}

/* chemin rapide possible : les chiffres tiennent exactement dans un double */
static int petit_entier(void)
{
    int i;
    if (nchif <= 15)
        return 1;
    if (nchif > 16)
        return 0;
    for (i = 0; i < 16; i++)
        if (chif[i] != lim53[i])
            return chif[i] < lim53[i];
    return 1;
}

static void rapide(void)
{
    entier = valeur(0, nchif < 9 ? nchif : 9);
    __ngpcraft_dconv(0x0104, &acc, &entier);
    if (nchif > 9) {
        __ngpcraft_dop(2, &acc, &acc, &p10[nchif - 9]);
        entier = valeur(9, nchif);
        __ngpcraft_dconv(0x0104, &tmp, &entier);
        __ngpcraft_dop(0, &acc, &acc, &tmp);
    }
    if (dexp > 0)
        __ngpcraft_dop(2, &acc, &acc, &p10[dexp]);
    else if (dexp < 0)
        __ngpcraft_dop(3, &acc, &acc, &p10[-dexp]);
}

/* GA (na membres) *= m, m <= 65535 */
static void a_fois(unsigned int m)
{
    unsigned int r = __ngpcraft_gn_mul(GA, na, m);
    if (r)
        GA[na++] = (unsigned short)r;
}

/* GB (nb membres) *= m */
static void b_fois(unsigned int m)
{
    unsigned int r = __ngpcraft_gn_mul(GB, nb, m);
    if (r)
        GB[nb++] = (unsigned short)r;
}

/* GA = entier de tous les chiffres */
static void charger_chiffres(void)
{
    int i;
    unsigned long v;
    memset(GA, 0, sizeof GA);
    na = 1;
    for (i = 0; i < nchif; i++) {
        a_fois(10);
        v = (unsigned long)GA[0] + (unsigned long)(chif[i] - '0');
        GA[0] = (unsigned short)v;
        if (v > 0xFFFFUL) {          /* retenue (rare) */
            int j = 1;
            while (++GA[j] == 0)
                j++;
            if (j >= na)
                na = j + 1;
        }
    }
}

/* nombre de bits d'un membre non nul */
static int bits16(unsigned int x)
{
    int n = 0;
    while (x) {
        x = x >> 1;
        n++;
    }
    return n;
}

static int longueur_bits(const unsigned short *x, int n)
{
    while (n > 1 && x[n - 1] == 0)
        n--;
    return (n - 1) * 16 + bits16(x[n - 1]);
}

/* les 54 bits de tête de X (L bits) dans qh:ql.
 * (copies par memcpy / memmove : le compilateur v2 calcule mal x[q + i], voir
 * DEFAUTS_TROUVES.md) */
static unsigned short w6[6];

static void tete54(const unsigned short *x, int L)
{
    int s;
    int q;
    int r;
    const unsigned short *src;
    memset(w6, 0, sizeof w6);
    s = L - 54;
    if (s <= 0) {
        memcpy(w6, x, 8);
        r = -s;
        while (r >= 16) {             /* décalage à gauche d'un membre entier */
            memmove(w6 + 1, w6, 8);
            w6[0] = 0;
            r -= 16;
        }
        if (r)
            __ngpcraft_gn_mul(w6, 5, puissance2(r));
    } else {
        q = s / 16;
        r = s - q * 16;
        src = x + q;
        memcpy(w6, src, (q + 5 <= MAXL) ? 10 : (MAXL - q) * 2);
        if (r) {                       /* à droite de r = à gauche de 16 - r, puis un membre */
            __ngpcraft_gn_mul(w6, 6, puissance2(16 - r));
            memmove(w6, w6 + 1, 10);
        }
    }
    ql = (unsigned long)w6[1];
    ql = (ql << 16) | (unsigned long)w6[0];
    qh = (unsigned long)w6[3];
    qh = (qh << 16) | (unsigned long)w6[2];
}

/* 54 bits de tête (qh:ql), valeur = qh:ql * 2^e2 -> double arrondi (moitié loin de zéro) */
static void ranger(int e2)
{
    int be;
    int garde = (int)(ql & 1UL);
    ql = (ql >> 1) | (qh << 31);
    qh = qh >> 1;
    e2++;
    if (garde) {
        ql++;
        if (ql == 0)
            qh++;
        if (qh & 0x200000UL) {          /* 2^53 */
            qh = 0x100000UL;
            e2++;
        }
    }
    be = e2 + 52 + 1023;                /* mantisse 1.f * 2^52 */
    if (be > 2046) {
        acc.lo = 0xFFFFFFFFUL;
        acc.hi = 0x7FEFFFFFUL;
        return;
    }
    if (be < 1) {
        acc.lo = 0;
        acc.hi = 0;
        return;
    }
    acc.lo = ql;
    acc.hi = (qh & 0xFFFFFUL) | ((unsigned long)be << 20);
}

/* D * 10^dexp, dexp >= 0 */
static void exact_grand(void)
{
    int e = dexp;
    int L;
    charger_chiffres();
    while (e >= 4) {
        a_fois(10000);
        e -= 4;
    }
    while (e--)
        a_fois(10);
    L = longueur_bits(GA, na);
    tete54(GA, L);
    ranger(L - 54);
}

/* GA <<= k */
static void decaler_a(int k)
{
    int s = k / 16;
    if (s) {
        memmove(GA + s, GA, na * 2);
        memset(GA, 0, s * 2);
        na += s;
    }
    if (k - s * 16)
        a_fois(puissance2(k - s * 16));
}

/* GB <<= k */
static void decaler_b(int k)
{
    int s = k / 16;
    if (s) {
        memmove(GB + s, GB, nb * 2);
        memset(GB, 0, s * 2);
        nb += s;
    }
    if (k - s * 16)
        b_fois(puissance2(k - s * 16));
}

static unsigned short gt[MAXL + 2];   /* produit diviseur x chiffre du quotient */
static unsigned short gq[6];          /* quotient (membres de 16 bits) */

/* D / 10^m = q * 2^-k avec q = (D * 2^k) / 10^m sur 55 à 70 bits : division longue par
 * chiffres de 16 bits (diviseur normalisé, bit fort à 1 : estimation par une division
 * matérielle 32/16, corrigée au plus deux fois). Seul le bit de garde décide de
 * l'arrondi (moitié loin de zéro) : le reste n'est pas utile. */
static void exact_petit(void)
{
    int m = -dexp;
    int k;
    int j;
    int L;
    unsigned int qc;
    unsigned short *fen;
    charger_chiffres();
    memset(GB, 0, sizeof GB);
    nb = 1;
    GB[0] = 1;
    while (m >= 4) {
        b_fois(10000);
        m -= 4;
    }
    while (m > 0) {
        b_fois(10);
        m--;
    }
    /* q sur 55 bits : D décalé de k (ou, si D est déjà trop grand, 10^m de -k) */
    k = longueur_bits(GB, nb) - longueur_bits(GA, na) + 55;
    if (k < 0)
        decaler_b(-k);
    /* diviseur normalisé (bit fort de son membre haut à 1), dividende autant */
    j = 16 - bits16(GB[nb - 1]);
    if (j)
        b_fois(puissance2(j));
    while (nb > 1 && GB[nb - 1] == 0)
        nb--;
    decaler_a((k > 0 ? k : 0) + j);
    while (na > 1 && GA[na - 1] == 0)
        na--;
    if (na <= nb)
        na = nb + 1;
    memset(gq, 0, sizeof gq);
    for (j = na - nb - 1; j >= 0; j--) {
        fen = GA + j;
        qc = __ngpcraft_gn_qhat(fen[nb], fen[nb - 1], GB[nb - 1]);
        memcpy(gt, GB, nb * 2);
        gt[nb] = 0;
        __ngpcraft_gn_mul(gt, nb + 1, qc);
        while (__ngpcraft_gn_cmp(gt, fen, nb + 1) > 0) {
            qc--;
            __ngpcraft_gn_sub(gt, GB, nb + 1);
        }
        __ngpcraft_gn_sub(fen, gt, nb + 1);
        if (j < 6)
            gq[j] = (unsigned short)qc;
    }
    L = longueur_bits(gq, 6);
    tete54(gq, L);
    ranger(L - 54 - k);
}

/* Lit au plus `largeur` caractères de s ; rend le nombre de caractères lus (0 : pas de
 * nombre) et range le double dans dst8. */
int __ngpcraft_lire_double(const char *s, int largeur, unsigned char *dst8)
{
    int vu = 0;
    int neg = 0;
    int i;

    p = s;
    reste = largeur;
    nchif = 0;
    dexp = 0;
    collant = 0;
    if (reste > 0 && (*p == '-' || *p == '+')) {
        neg = *p == '-';
        p++;
        reste--;
    }
    while (reste > 0 && (unsigned)(*p - '0') < 10u) {
        vu = 1;
        chiffre(*p, 0);
        p++;
        reste--;
    }
    if (reste > 0 && *p == '.') {
        p++;
        reste--;
        while (reste > 0 && (unsigned)(*p - '0') < 10u) {
            vu = 1;
            chiffre(*p, 1);
            p++;
            reste--;
        }
    }
    if (!vu)
        return 0;
    if (reste > 1 && (*p | 32) == 'e') {
        i = lire_exposant(p + 1, reste - 1);
        if (i) {
            p += i + 1;
            dexp += exposant_lu;
        }
    }
    if (collant) {
        chif[nchif++] = '1';
        dexp--;
    }
    if (nchif == 0) {
        acc.lo = 0;
        acc.hi = 0;
    } else if (nchif + dexp > 310) {           /* >= 10^309 : trop grand */
        acc.lo = 0xFFFFFFFFUL;
        acc.hi = 0x7FEFFFFFUL;
    } else if (nchif + dexp < -330) {          /* < 10^-330 : trop petit */
        acc.lo = 0;
        acc.hi = 0;
    } else if (dexp >= -22 && dexp <= 22 && petit_entier()) {
        rapide();
    } else if (dexp >= 0) {
        exact_grand();
    } else {
        exact_petit();
    }
    if (neg && (acc.lo || acc.hi))
        acc.hi ^= 0x80000000UL;
    for (i = 0; i < 4; i++) {
        dst8[i] = (unsigned char)(acc.lo >> (8 * i));
        dst8[i + 4] = (unsigned char)(acc.hi >> (8 * i));
    }
    return (int)(p - s);
}
