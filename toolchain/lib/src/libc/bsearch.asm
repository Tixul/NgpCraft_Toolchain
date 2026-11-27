; bsearch.asm - void *bsearch(const void *key, const void *base, unsigned long count,
;                             unsigned long size, int (*cmp)(const void *, const void *))
; Bibliothèque C NgpCraft, écrite de zéro. Comme dans le kit, count et size sont des
; unsigned long.
; Le kit d'origine avance de deux en deux depuis le début (éléments 1, 3, 5... puis celui
; d'avant) : imbattable si la clé est tout au début, lent sinon. Ici : L essais de la même
; façon (pas de multiplication, essais moins chers), puis une dichotomie sur le reste.
; L ~ 2,6 x bits(count) - 3,4 (table) : réglé au banc pour ne jamais faire plus de cycles que
; l'officielle avec un comparateur ordinaire, quelle que soit la place de la clé.
; XIZ = premier candidat (seul XIZ survit à l'appel de cmp) ; cadre : +0 n (candidats),
; +4 essais restants (1re phase) puis moitié (dichotomie), +8 élément essayé. L'appel de cmp
; est écrit sur place (pas de sous-appel) : 28 octets de pile comme l'officielle.

        $MAXIMUM
        module  bsearch_asm
        public  _bsearch
        extern  large C9H_mullu

f_const section romdata large align=2,2
_bs_tabL:                               ; L selon le bit fort de count (2,6 x bits - 5,4, + 2)
        db      1,2,4,7,10,12,15,17,20,23,25,28,30,33,36,38

f_code  section code large align=2,2

_bsearch:
        ld      XWA,(XSP+0xC)           ; count
        ld      XHL,0
        cp      XWA,0
        ret     z                       ; aucun élément
        push    XIZ
        lda     XSP,XSP-0xC
        ld      XIZ,(XSP+0x18)          ; base
        ld      (XSP),XWA
        ld      BC,40                   ; count >= 64 Ko : L grand
        cp      QWA,0
        j       nz,_bs_L
        bs1b    A,WA                    ; bit fort (0..15)
        ld      XDE,_bs_tabL
        ld      C,(XDE+A)
        ld      B,0
_bs_L:
        ld      (XSP+0x4),BC
_bs_pas:                                ; 1re phase : l'élément qui suit le premier candidat
        ld      BC,(XSP+0x4)
        cp      BC,0
        j       z,_bs_l
        dec     1,BC
        ld      (XSP+0x4),BC
        ld      XWA,(XSP)
        cp      XWA,2
        j       uge,_bs_p2
        cp      XWA,0
        j       z,_bs_null
        j       _bs_avant               ; un seul candidat
_bs_p2:
        ld      XHL,XIZ
        add     XHL,(XSP+0x20)          ; candidat + 1
        ld      (XSP+0x8),XHL           ; élément essayé
        ld      XBC,(XSP+0x24)          ; cmp
        ld      XDE,(XSP+0x14)          ; key
        push    XHL
        push    XDE
        call    XBC
        lda     XSP,XSP+0x8
        ld      XDE,(XSP+0x8)
        cp      HL,0
        j       z,_bs_trouve
        j       lt,_bs_avant
        ld      XIZ,XDE                 ; plus grande : deux éléments plus loin
        add     XIZ,(XSP+0x20)
        ld      XWA,(XSP)
        sub     XWA,2
        ld      (XSP),XWA
        j       _bs_pas
_bs_avant:                              ; plus petite : seul le candidat reste
        ld      XHL,XIZ
        ld      (XSP+0x8),XHL           ; élément essayé
        ld      XBC,(XSP+0x24)          ; cmp
        ld      XDE,(XSP+0x14)          ; key
        push    XHL
        push    XDE
        call    XBC
        lda     XSP,XSP+0x8
        ld      XDE,(XSP+0x8)
        cp      HL,0
        j       z,_bs_trouve
        j       _bs_null
_bs_l:                                  ; 2e phase : dichotomie
        ld      XWA,(XSP)
        cp      XWA,0
        j       z,_bs_null
        srl     1,XWA                   ; moitié
        ld      (XSP+0x4),XWA
        ld      XBC,(XSP+0x20)          ; size
        ld      HL,QWA
        or      HL,QBC
        j       nz,_bs_grand            ; moitié ou size >= 64 Ko
        ld      HL,WA
        mul     XHL,BC                  ; moitié * size (16 x 16)
        j       _bs_p
_bs_grand:
        cal     C9H_mullu               ; XWA * XBC -> XHL
_bs_p:
        add     XHL,XIZ                 ; élément essayé
        ld      (XSP+0x8),XHL           ; élément essayé
        ld      XBC,(XSP+0x24)          ; cmp
        ld      XDE,(XSP+0x14)          ; key
        push    XHL
        push    XDE
        call    XBC
        lda     XSP,XSP+0x8
        ld      XDE,(XSP+0x8)
        cp      HL,0
        j       z,_bs_trouve
        j       lt,_bs_bas
        ld      XIZ,XDE                 ; plus grande : au-dessus de l'élément
        add     XIZ,(XSP+0x20)
        ld      XWA,(XSP)
        sub     XWA,(XSP+0x4)
        dec     1,XWA
        ld      (XSP),XWA
        j       _bs_l
_bs_bas:                                ; plus petite : la moitié du bas
        ld      XWA,(XSP+0x4)
        ld      (XSP),XWA
        j       _bs_l
_bs_trouve:
        ld      XHL,XDE
        j       _bs_fin
_bs_null:
        ld      XHL,0
_bs_fin:
        lda     XSP,XSP+0xC
        pop     XIZ
        ret

        end
