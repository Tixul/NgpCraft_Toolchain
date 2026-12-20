#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned long u32; typedef unsigned short u16; typedef unsigned char u8;
typedef signed short s16; typedef signed char s8;
/* 291 ar (adresse d'élément commune) et as (lucarnes base copiée même banc / chargement tronqué) :
   chaque fonction relit `tab[i]` plusieurs fois avec, entre deux lectures, ce qui DOIT invalider l'adresse
   (index réécrit, adresse de l'index prise) ou ne le doit PAS (appel, écriture dans le tableau). */
typedef struct { s16 x, y; u8 k, d; } E_t;
static u8 s_don[6];
static u16 s_dx[6];
static s16 s_dy[6];
static s8 s_dv[6];
static E_t s_e[4];
static const u16 s_w[4] = { 0x1234u, 0xA5F0u, 0x00FFu, 0x8001u };
static volatile u8 cpt;
static void touche(u8 j) { s_don[j % 6u] = (u8)(s_don[j % 6u] + 3u); s_dx[(j + 1u) % 6u] += 7u; cpt++; }
static void bouge(u8 *p) { *p = (u8)((*p + 1u) % 6u); }
static void prend(u16 a, u16 b) { cpt = (u8)(cpt + a + (b << 1)); }

/* lectures répétées, jonctions, écriture par l'élément, appel au milieu */
static u32 boucle(u8 n)
{
    u8 i; u32 r = 0;
    for (i = 0; i < 6u; i++) {
        if (!s_don[i] || s_don[i] == 3u) continue;
        if (s_dx[i] + 32u < n || s_dx[i] > n + 192u || s_dy[i] > 40) { s_don[i] = 0; continue; }
        if (s_don[i] == 1u) {
            if ((n & 1u) && s_dv[i] < 3) s_dv[i]++;
            if (s_dv[i] > 0) { touche(i); s_dy[i] = (s16)(s_dy[i] + s_dv[i]); }
            else s_dy[i] = (s16)(s_dy[i] - 1);
        }
        r += (u32)s_dx[i] * 3u + (u16)s_dy[i] + s_don[i];
    }
    return r;
}

/* index réécrit entre deux lectures (++, +=, affectation), et par une jonction */
static u32 reecrit(u8 i, u8 c)
{
    u32 r = s_dx[i] + s_don[i];
    r += s_dx[i];
    i++;
    r += s_dx[i] + s_dx[i];
    i += 2u;
    r = r * 5u + s_dx[i] + s_don[i];
    if (c) i = 1; else r += s_dx[i];
    r += s_dx[i] + s_don[i];
    i = (u8)(i - 1u);
    r += s_dx[i] + s_don[i] + s_dx[i];
    return r;
}

/* adresse de l'index prise : bouge() le change derrière notre dos */
static u32 adresse_prise(u8 j)
{
    u8 i = j; u32 r = s_dx[i];
    bouge(&i);
    r = r * 7u + s_dx[i];
    bouge(&i);
    r = r * 7u + s_dx[i] + s_don[i];
    return r;
}

/* paramètre comme index, tableau de structures, élément réécrit puis relu */
static s16 champs(u8 i, s16 v)
{
    s_e[i & 3u].x = (s16)(s_e[i & 3u].x + v);
    s_e[i & 3u].y = (s16)(s_e[i & 3u].x - s_e[i & 3u].y);
    s_e[i & 3u].k++;
    if (s_e[i & 3u].k > 2u) s_e[i & 3u].d = s_e[i & 3u].k;
    return (s16)(s_e[i & 3u].x + s_e[i & 3u].y + s_e[i & 3u].k + s_e[i & 3u].d);
}

/* chargements tronqués : (u8) d'un mot relu par pointeur, en argument et en local */
static u32 tronque(const u16 *p, u8 k)
{
    u8 a = (u8)p[k & 3u];
    u8 b = (u8)p[(k + 1u) & 3u];
    prend((u8)p[0], p[1]);
    prend((u8)p[2], (u8)p[3]);
    return ((u32)a << 8) | b | ((u32)cpt << 16);
}

static void fz_run(void)
{
    u8 j, k;
    for (j = 0; j < 4; j++) {
        for (k = 0; k < 6u; k++) {
            s_don[k] = (u8)((k + j) % 4u);
            s_dx[k] = (u16)((u16)k * 40u + (u16)j * 9u);
            s_dy[k] = (s16)((s16)k * 7 - 12 + (s16)j);   /* 16 bits explicites (largeur Toshiba des octets hors sujet) */
            s_dv[k] = (s8)((s16)k - 2);
        }
        for (k = 0; k < 4u; k++) { s_e[k].x = (s16)((s16)k * 3 + (s16)j); s_e[k].y = (s16)(-(s16)k); s_e[k].k = k; s_e[k].d = 0; }
        fz_res[j * 8 + 0] = boucle((u8)(j * 37u + 1u));
        fz_res[j * 8 + 1] = boucle((u8)(j * 11u));
        fz_res[j * 8 + 2] = reecrit((u8)(j % 3u), (u8)(j & 1u)) + reecrit(1, 0);
        fz_res[j * 8 + 3] = adresse_prise(j);
        fz_res[j * 8 + 4] = (u32)(u16)champs(j, (s16)(j * 5 - 7)) | ((u32)(u16)champs((u8)(j + 1u), 3) << 16);
        fz_res[j * 8 + 5] = tronque(s_w, j);
        fz_res[j * 8 + 6] = (u32)s_dx[0] + s_dx[5] + ((u32)s_don[2] << 20) + ((u32)(u16)s_dy[3] << 8);
        fz_res[j * 8 + 7] = cpt;
        for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
    }
    fz_fait = 0x5A;
}

void ngc_game_init(void)
{
    fz_fait = 0;
    cpt = 0;
    fz_run();
}

void ngc_game_tick(void)
{
}
