/* sscanf() - NgpCraft C library, written from scratch (C89).
 * Conversions d i u o x X c s [ n % and e f g (float/double/long double via strtod).
 * Width, assignment suppression (*), lengths h l L. Returns the number of assignments,
 * or EOF if the input ends before the first conversion. */
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

/* double <- texte, sans prendre l'adresse d'une locale : résultat dans un tampon fourni */
int __ngpcraft_lire_double(const char *s, int largeur, unsigned char *dst8);
void __ngpcraft_dconv(unsigned int quoi, void *dst, const void *src);

void *memset(void *s, int c, unsigned int n);

/* blanc : espace, \t \n \v \f \r (macro : un appel par caractère coûte cher) */
static char ens[256];        /* ensemble de %[ (statique : pile courte) */

#define espace(c) ((c) == ' ' || (unsigned)((c) - 9) < 5u)

int sscanf(const char *s, const char *fmt, ...)
{
    va_list ap;
    const char *debut = s;
    int assignes = 0;
    int converti = 0;
    int suppr;
    int largeur;
    int lng;
    int base;
    int neg;
    int n;
    int ok;
    unsigned long v;
    char c;
    int inv;
    int i;
    unsigned char d8[8];

    va_start(ap, fmt);
    while (*fmt) {
        if (espace(*fmt)) {
            while (espace(*s))
                s++;
            fmt++;
            continue;
        }
        if (*fmt != '%') {
            if (*s != *fmt)
                break;
            s++;
            fmt++;
            continue;
        }
        fmt++;
        suppr = 0;
        if (*fmt == '*') {
            suppr = 1;
            fmt++;
        }
        largeur = 0;
        while ((unsigned)(*fmt - '0') < 10u) {
            largeur = largeur * 10 + (*fmt - '0');
            fmt++;
        }
        lng = 0;
        if (*fmt == 'h') {
            lng = -1;
            fmt++;
        } else if (*fmt == 'l') {
            lng = 1;
            fmt++;
        } else if (*fmt == 'L') {
            lng = 2;
            fmt++;
        }
        c = *fmt++;
        if (c == 0)
            break;
        if (c == '%') {
            while (espace(*s))
                s++;
            if (*s != '%')
                break;
            s++;
            continue;
        }
        if (c == 'n') {
            if (!suppr) {
                if (lng == 1)
                    *va_arg(ap, long *) = (long)(s - debut);
                else
                    *va_arg(ap, int *) = (int)(s - debut);
            }
            continue;
        }
        if (c != 'c' && c != '[')
            while (espace(*s))
                s++;
        if (*s == 0) {
            va_end(ap);
            return converti ? assignes : EOF;
        }
        if (largeur == 0)
            largeur = c == 'c' ? 1 : 0x7FFF;
        if (c == 'c') {
            char *d = suppr ? (char *)0 : va_arg(ap, char *);
            for (i = 0; i < largeur && *s; i++) {
                if (d)
                    *d++ = *s;
                s++;
            }
            converti = 1;
            if (!suppr)
                assignes++;
            continue;
        }
        if (c == 's' || c == '[') {
            char *d = suppr ? (char *)0 : va_arg(ap, char *);
            inv = 0;
            if (c == '[') {
                memset(ens, 0, 256);
                if (*fmt == '^') {
                    inv = 1;
                    fmt++;
                }
                if (*fmt == ']') {
                    ens[']'] = 1;
                    fmt++;
                }
                while (*fmt && *fmt != ']') {
                    if (fmt[1] == '-' && fmt[2] && fmt[2] != ']') {
                        i = (unsigned char)fmt[0];
                        if ((unsigned char)fmt[2] >= i)
                            memset(ens + i, 1, (unsigned char)fmt[2] - i + 1);
                        fmt += 3;
                    } else {
                        ens[(unsigned char)*fmt] = 1;
                        fmt++;
                    }
                }
                if (*fmt == ']')
                    fmt++;
            }
            n = 0;
            while (*s && n < largeur) {
                if (c == 's') {
                    if (espace(*s))
                        break;
                } else if ((ens[(unsigned char)*s] != 0) == inv) {
                    break;
                }
                if (d)
                    *d++ = *s;
                s++;
                n++;
            }
            if (n == 0)
                break;
            if (d)
                *d = 0;
            converti = 1;
            if (!suppr)
                assignes++;
            continue;
        }
        if (c == 'e' || c == 'f' || c == 'g' || c == 'E' || c == 'G') {
            n = __ngpcraft_lire_double(s, largeur, d8);
            if (n == 0)
                break;
            s += n;
            if (!suppr) {
                if (lng == 1)
                    __ngpcraft_dconv(0x0101, va_arg(ap, void *), d8);       /* double */
                else if (lng == 2)
                    __ngpcraft_dconv(0x0201, va_arg(ap, void *), d8);       /* long double */
                else
                    __ngpcraft_dconv(0x0001, va_arg(ap, void *), d8);       /* float */
                assignes++;
            }
            converti = 1;
            continue;
        }
        /* entiers */
        base = c == 'o' ? 8 : (c == 'x' || c == 'X') ? 16 : (c == 'i') ? 0 : 10;
        if (c != 'd' && c != 'i' && c != 'u' && c != 'o' && c != 'x' && c != 'X')
            break;
        n = 0;
        neg = 0;
        if (n < largeur && (*s == '-' || *s == '+')) {
            neg = *s == '-';
            s++;
            n++;
        }
        if (base == 0) {
            base = 10;
            if (n < largeur && *s == '0') {
                base = 8;
                if (n + 1 < largeur && (s[1] | 32) == 'x') {
                    base = 16;
                    s += 2;
                    n += 2;
                }
            }
        } else if (base == 16 && n + 1 < largeur && s[0] == '0' && (s[1] | 32) == 'x') {
            s += 2;
            n += 2;
        }
        v = 0;
        ok = 0;
        while (n < largeur) {
            int d;
            if ((unsigned)(*s - '0') < 10u)
                d = *s - '0';
            else if ((unsigned)((*s | 32) - 'a') < 6u)
                d = (*s | 32) - 'a' + 10;
            else
                break;
            if (d >= base)
                break;
            if (base == 16)
                v = (v << 4) | (unsigned long)d;
            else if (base == 8)
                v = (v << 3) | (unsigned long)d;
            else
                v = (v << 3) + (v << 1) + (unsigned long)d;
            ok = 1;
            s++;
            n++;
        }
        if (!ok) {
            /* comme le kit d'origine : la variable reçoit 0 */
            if (!suppr) {
                if (lng == 1)
                    *va_arg(ap, unsigned long *) = 0;
                else
                    *va_arg(ap, unsigned int *) = 0;
            }
            break;
        }
        if (neg)
            v = 0 - v;
        if (!suppr) {
            if (lng == 1)
                *va_arg(ap, unsigned long *) = v;
            else if (lng == -1)
                *va_arg(ap, unsigned short *) = (unsigned short)v;
            else
                *va_arg(ap, unsigned int *) = (unsigned int)v;
            assignes++;
        }
        converti = 1;
    }
    va_end(ap);
    return assignes;
}
