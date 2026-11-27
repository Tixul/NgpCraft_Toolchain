/* printf_flottant.c - %e %E %f %g %G of vsprintf(), NgpCraft C library, written from
 * scratch (C89). EXACT decimal conversion: the double is M * 2^e2 (M < 2^53); the integer
 * part is a big number converted in base 10000, the fraction a big binary number (aligned
 * on 16-bit limbs) turned into digits by repeated multiplication by 10. The loops over the
 * limbs are in assembly (grand_nombre.asm). A long double is first rounded to a double.
 * As the rest of the library: no special values (exponent field 0 = zero, all-ones =
 * ordinary exponent). Precision is limited to 40 digits after the point. */

#define LIMBS   72              /* 16-bit limbs: 1152 bits, enough for 2^1024 and 2^-1074 */
#define PREC_MAX 40

int __ngpcraft_flottant_neg;

/* integer part / fraction (value = fra / 2^(16 * nfra)), little-endian 16-bit limbs: the
 * big-number buffers shared with lire_double.c (grand_tampons.c) */
extern unsigned short __ngpcraft_gn_a[84];
extern unsigned short __ngpcraft_gn_b[84];
#define ent __ngpcraft_gn_a
#define fra __ngpcraft_gn_b
static int nent;
static int nfra;                    /* limbs of the fraction */
static int bas;                     /* lowest non-zero limb of the fraction */

unsigned int __ngpcraft_gn_div10000(unsigned short *p, int n);
unsigned int __ngpcraft_gn_mul(unsigned short *p, int n, unsigned int m);
void *memset(void *s, int c, unsigned int n);
static char chiffres[400];          /* decimal digits of the integer part */
static int nchif;
static char sig[PREC_MAX + 8];       /* chiffres significatifs (statiques : pile courte) */
static char frac[PREC_MAX + 8];      /* chiffres après la virgule */

/* 1 << k (k = 0..15), sans décalage d'une constante par une variable */
static unsigned int bit(int k)
{
    unsigned int m = 1;
    while (k-- > 0)
        m = m + m;
    return m;
}

/* fra *= 10 ; rend le chiffre sorti du membre de poids fort */
static int fraction_chiffre(void)
{
    if (bas >= nfra)
        return 0;
    return (int)__ngpcraft_gn_mul(fra + bas, nfra - bas, 10);
}

/* comparaison du reste avec 1/2 : -1, 0, 1 */
static int fraction_moitie(void)
{
    int i;
    if (nfra == 0)
        return -1;
    if (fra[nfra - 1] != 0x8000)
        return fra[nfra - 1] > 0x8000 ? 1 : -1;
    for (i = 0; i < nfra - 1; i++)
        if (fra[i])
            return 1;
    return 0;
}

static int fraction_nulle(void)
{
    int i;
    for (i = bas; i < nfra; i++)
        if (fra[i])
            return 0;
    return 1;
}

/* chiffres décimaux de la partie entière (dans chiffres[], poids fort d'abord) */
static void entier_en_chiffres(void)
{
    /* chiffres écrits à l'envers directement dans chiffres[], puis retournés en place
     * (pas de tableau local : la pile d'un jeu NGPC est petite) */
    int n = 0;
    int i;
    int j;
    char c;
    unsigned int r;
    int nl = nent;
    while (nl > 0 && ent[nl - 1] == 0)
        nl--;
    while (nl > 0) {
        r = __ngpcraft_gn_div10000(ent, nl);
        for (i = 0; i < 4; i++) {
            chiffres[n++] = (char)(r % 10 + '0');
            r = r / 10;
        }
        while (nl > 0 && ent[nl - 1] == 0)
            nl--;
    }
    while (n > 1 && chiffres[n - 1] == '0')
        n--;
    if (n == 0)
        chiffres[n++] = '0';
    nchif = n;
    for (i = 0, j = n - 1; i < j; i++, j--) {
        c = chiffres[i];
        chiffres[i] = chiffres[j];
        chiffres[j] = c;
    }
}

/* M (64 bits : mh:ml) * 2^e2 -> ent / fra */
static void decomposer(unsigned long mh, unsigned long ml, int e2)
{
    int i;
    int k;
    int q;
    int r;
    int kbits;
    unsigned short m4[6];
    memset(ent, 0, sizeof ent);
    memset(fra, 0, sizeof fra);
    nent = LIMBS;
    if (e2 >= 0) {
        nfra = 0;
        bas = 0;
        /* ent = M << e2 : M posé aux membres q..q+3, puis décalé de r bits (retenue en q+4) */
        q = e2 / 16;
        r = e2 % 16;
        ent[q] = (unsigned short)ml;
        ent[q + 1] = (unsigned short)(ml >> 16);
        ent[q + 2] = (unsigned short)mh;
        ent[q + 3] = (unsigned short)(mh >> 16);
        if (r)
            __ngpcraft_gn_mul(ent + q, (q + 5 <= LIMBS) ? 5 : LIMBS - q, bit(r));
        return;
    }
    kbits = -e2;
    nfra = (kbits + 15) / 16;
    /* fraction = M mod 2^kbits (mêmes positions de bits), puis alignée sur 16 nfra bits */
    fra[0] = (unsigned short)ml;
    fra[1] = (unsigned short)(ml >> 16);
    fra[2] = (unsigned short)mh;
    fra[3] = (unsigned short)(mh >> 16);
    if (kbits < 64) {
        /* partie entière = M >> kbits : membres q..3 de M, décalés à droite de r bits
         * (= à gauche de 16 - r, en laissant tomber le membre du bas) */
        q = kbits / 16;
        r = kbits % 16;
        for (i = 0; i < 6; i++)
            m4[i] = 0;
        for (i = q; i < 4; i++)
            m4[i - q] = fra[i];
        if (r) {
            __ngpcraft_gn_mul(m4, 5, bit(16 - r));
            for (i = 0; i < 4; i++)
                ent[i] = m4[i + 1];
        } else {
            for (i = 0; i < 4; i++)
                ent[i] = m4[i];
        }
        k = q;
        fra[k] = (unsigned short)((unsigned int)fra[k] & (bit(r) - 1));
        for (i = k + 1; i < 4; i++)
            fra[i] = 0;
    }
    r = nfra * 16 - kbits;
    if (r)
        __ngpcraft_gn_mul(fra, nfra < 5 ? nfra : 5, bit(r));
    bas = 0;
    while (bas < nfra && fra[bas] == 0)
        bas++;
}

/* incrémente une chaîne de chiffres ; rend 1 si elle a débordé (999 -> 000) */
static int incrementer(char *d, int n)
{
    while (n > 0) {
        n--;
        if (d[n] != '9') {
            d[n]++;
            return 0;
        }
        d[n] = '0';
    }
    return 1;
}

/* arrondir après avoir pris les chiffres : au plus proche, égalité au chiffre pair
 * (`dernier` = dernier chiffre gardé) */
static int arrondir_haut(char dernier)
{
    int c = fraction_moitie();
    return c > 0 || (c == 0 && ((dernier - '0') & 1));
}

int __ngpcraft_flottant(char *out, const unsigned char *b, int x, char conv, int prec,
                        int alt)
{
    unsigned long mh;
    unsigned long ml;
    int e2;
    int ex;
    int i;
    int n = 0;
    int nul;
    int nsig;
    int xdec;
    char conv2;
    int g = 0;
    char maj = (char)(conv == 'E' || conv == 'G');

    if (prec > PREC_MAX)
        prec = PREC_MAX;
    if (x) {
        __ngpcraft_flottant_neg = (b[9] & 0x80) != 0;
        ex = ((int)(b[9] & 0x7F) << 8) | b[8];
        ml = (unsigned long)b[0] | ((unsigned long)b[1] << 8) | ((unsigned long)b[2] << 16)
             | ((unsigned long)b[3] << 24);
        mh = (unsigned long)b[4] | ((unsigned long)b[5] << 8) | ((unsigned long)b[6] << 16)
             | ((unsigned long)b[7] << 24);
        nul = ex == 0 || (mh == 0 && ml == 0);
        e2 = ex - 16383 - 63;
        /* ramener à 53 bits (arrondi moitié loin de zéro), et dans l'étendue du double */
        if (!nul) {
            while (!(mh & 0x80000000UL)) {
                mh = (mh << 1) | (ml >> 31);
                ml <<= 1;
                e2--;
            }
            ml += 0x400UL;
            if (ml < 0x400UL) {
                mh++;
                if (mh == 0) {
                    mh = 0x80000000UL;
                    e2++;
                }
            }
            ml &= ~0x7FFUL;
            if (e2 + 63 > 1023) {
                mh = 0xFFFFFFFFUL;
                ml = 0xFFFFF800UL;
                e2 = 1023 - 63;
            } else if (e2 + 63 < -1022) {
                nul = 1;
            }
        }
    } else {
        __ngpcraft_flottant_neg = (b[7] & 0x80) != 0;
        ex = ((int)(b[7] & 0x7F) << 4) | (b[6] >> 4);
        ml = (unsigned long)b[0] | ((unsigned long)b[1] << 8) | ((unsigned long)b[2] << 16)
             | ((unsigned long)b[3] << 24);
        mh = (unsigned long)b[4] | ((unsigned long)b[5] << 8) | ((unsigned long)(b[6] & 0x0F) << 16)
             | 0x100000UL;
        nul = ex == 0;
        e2 = ex - 1075;
    }
    if (nul) {
        mh = 0;
        ml = 0;
        e2 = 0;
    }
    decomposer(mh, ml, e2);
    entier_en_chiffres();

    if (conv == 'g' || conv == 'G') {
        g = 1;
        if (prec == 0)
            prec = 1;
    }
    /* exposant décimal et premiers chiffres significatifs (pour e et g) */
    xdec = 0;
    nsig = 0;
    if (conv != 'f') {
        int besoin = g ? prec : prec + 1;
        if (nul) {
            xdec = 0;
            for (i = 0; i < besoin; i++)
                sig[nsig++] = '0';
        } else if (!(nchif == 1 && chiffres[0] == '0')) {
            xdec = nchif - 1;
            for (i = 0; i < nchif && nsig < besoin; i++)
                sig[nsig++] = chiffres[i];
            /* reste des chiffres entiers : décide l'arrondi */
            if (i < nchif) {
                int haut = chiffres[i] > '5';
                int egal = chiffres[i] == '5';
                int j;
                if (egal) {
                    for (j = i + 1; j < nchif; j++)
                        if (chiffres[j] != '0')
                            haut = 1;
                    if (!fraction_nulle())
                        haut = 1;
                    if (!haut)
                        haut = (sig[nsig - 1] - '0') & 1;   /* égalité : au pair */
                }
                if (haut && incrementer(sig, nsig)) {
                    xdec++;
                    sig[0] = '1';
                }
                goto exposant_pret;
            }
            while (nsig < besoin)
                sig[nsig++] = (char)('0' + fraction_chiffre());
            if (arrondir_haut(sig[nsig - 1]) && incrementer(sig, nsig)) {
                xdec++;
                sig[0] = '1';
            }
        } else {
            int d;
            xdec = -1;
            /* quatre zéros d'un coup tant que fra * 10000 ne dépasse pas */
            while (fra[nfra - 1] <= 5 && !fraction_nulle()) {
                __ngpcraft_gn_mul(fra + bas, nfra - bas, 10000);
                xdec -= 4;
            }
            for (i = 0; i < 400; i++) {
                d = fraction_chiffre();
                if (d)
                    break;
                xdec--;
            }
            sig[nsig++] = (char)('0' + d);
            while (nsig < besoin)
                sig[nsig++] = (char)('0' + fraction_chiffre());
            if (arrondir_haut(sig[nsig - 1]) && incrementer(sig, nsig)) {
                xdec++;
                sig[0] = '1';
            }
        }
exposant_pret:
        if (g) {
            if (xdec < -4 || xdec >= prec) {
                conv2 = maj ? 'E' : 'e';
                prec = prec - 1;
            } else {
                /* style %f : ses chiffres sont exactement les p chiffres significatifs déjà
                 * arrondis (même si l'arrondi a fait 9.99 -> 10.0 : l'arrondi plus grossier
                 * donne aussi 10^xdec), placés autour de la virgule */
                int dep = 0;
                if (xdec >= 0) {
                    for (i = 0; i <= xdec; i++)
                        out[n++] = sig[i];
                    for (i = xdec + 1; i < prec; i++)
                        frac[dep++] = sig[i];
                } else {
                    out[n++] = '0';
                    for (i = 0; i < -xdec - 1; i++)
                        frac[dep++] = '0';
                    for (i = 0; i < prec; i++)
                        frac[dep++] = sig[i];
                }
                if (!alt)
                    while (dep > 0 && frac[dep - 1] == '0')
                        dep--;
                if (dep > 0 || alt)
                    out[n++] = '.';
                for (i = 0; i < dep; i++)
                    out[n++] = frac[i];
                out[n] = 0;
                return n;
            }
        } else {
            conv2 = conv;
        }
    } else {
        conv2 = 'f';
    }

    if (conv2 == 'f') {
        int dep;
        for (i = 0; i < prec; i++)
            frac[i] = (char)('0' + fraction_chiffre());
        if (arrondir_haut(prec ? frac[prec - 1] : chiffres[nchif - 1])) {
            if (incrementer(frac, prec)) {
                if (incrementer(chiffres, nchif)) {
                    for (i = nchif; i > 0; i--)
                        chiffres[i] = chiffres[i - 1];
                    chiffres[0] = '1';
                    nchif++;
                }
            }
        }
        for (i = 0; i < nchif; i++)
            out[n++] = chiffres[i];
        dep = prec;
        if (g && !alt)
            while (dep > 0 && frac[dep - 1] == '0')
                dep--;
        if (dep > 0 || alt)
            out[n++] = '.';
        for (i = 0; i < dep; i++)
            out[n++] = frac[i];
    } else {
        int dep = prec;
        out[n++] = sig[0];
        if (g && !alt)
            while (dep > 0 && sig[dep] == '0')
                dep--;
        if (dep > 0 || alt)
            out[n++] = '.';
        for (i = 1; i <= dep; i++)
            out[n++] = sig[i];
        out[n++] = conv2 == 'E' ? 'E' : 'e';
        if (xdec < 0) {
            out[n++] = '-';
            xdec = -xdec;
        } else {
            out[n++] = '+';
        }
        if (xdec >= 100)
            out[n++] = (char)('0' + xdec / 100);
        out[n++] = (char)('0' + xdec / 10 % 10);
        out[n++] = (char)('0' + xdec % 10);
    }
    out[n] = 0;
    return n;
}
