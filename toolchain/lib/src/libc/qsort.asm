; qsort.asm - void qsort(void *base, unsigned long count, unsigned long size,
;                int (*cmp)(const void *, const void *)) ; tri de Shell (écarts de Ciura),
; sans récursion ni allocation ; compte et taille de 32 bits comme le kit d'origine.
; Bibliothèque C NgpCraft, écrite de zéro. Moins de 2 éléments : rien. Premier écart trouvé
; depuis le plus petit (table croissante). Échange direct pour les éléments de 2 et 4 octets.
; XIZ sauvé (seul registre gardé par la convention C du kit).

        $MAXIMUM
        module  qsort_asm
        public  _qsort
        extern  large C9H_mullu

f_const section romdata large align=2,2
_qs_ecarts:
        dw      1,4,10,23,57,132,301,701,1750,0xFFFF

f_code  section code large align=2,2

_qsort:
        ld      XWA,(XSP+0x8)           ; count
        cp      XWA,2
        ret     ult                     ; 0 ou 1 élément : déjà trié
        push    XIZ
        lda     XSP,XSP-0x10            ; (0) écart en octets, (4) a[i], (8) fin, (C) écart suivant
        ; arguments : base (0x18), count (0x1C), size (0x20), cmp (0x24)
        ld      XBC,(XSP+0x20)
        cal     C9H_mullu
        ld      XWA,(XSP+0x18)
        add     XHL,XWA
        ld      (XSP+0x8),XHL           ; fin = base + count * size
        ld      XHL,_qs_ecarts
_qs_cherche:                            ; premier écart >= count
        ld      WA,(XHL+)
        extz    XWA
        cp      XWA,(XSP+0x1C)
        j       ult,_qs_cherche
        lda     XHL,XHL-0x4             ; le plus grand écart < count
        ld      (XSP+0xC),XHL
_qs_ecart:
        ld      XHL,(XSP+0xC)
        cp      XHL,_qs_ecarts
        j       ult,_qs_fin
        ld      WA,(XHL)
        lda     XHL,XHL-0x2
        ld      (XSP+0xC),XHL
        extz    XWA
        ld      XBC,(XSP+0x20)
        cal     C9H_mullu
        ld      (XSP),XHL               ; écart en octets
        ld      XWA,(XSP+0x18)
        add     XHL,XWA
        ld      (XSP+0x4),XHL           ; a[i] = base + écart
_qs_i:
        ld      XIZ,(XSP+0x4)
        cp      XIZ,(XSP+0x8)
        j       uge,_qs_ecart
_qs_j:
        ld      XWA,XIZ
        sub     XWA,(XSP)               ; a[j - écart]
        cp      XWA,(XSP+0x18)
        j       ult,_qs_isuiv
        push    XIZ
        push    XWA
        ld      XWA,(XSP+0x2C)
        call    XWA                     ; cmp(a[j - écart], a[j])
        inc     0x8,XSP
        cp      HL,0
        j       le,_qs_isuiv
        ld      XHL,XIZ
        ld      XDE,XIZ
        sub     XDE,(XSP)
        ld      XBC,(XSP+0x20)
        cp      XBC,2
        j       z,_qs_e2
        cp      XBC,4
        j       z,_qs_e4
_qs_echange:
        ld      A,(XDE)
        ex      (XHL),A
        ld      (XDE+),A
        inc     1,XHL
        djnz    BC,_qs_echange
        j       _qs_echf
_qs_e2:
        ld      WA,(XDE)
        ld      BC,(XHL)
        ld      (XHL),WA
        ld      (XDE),BC
        j       _qs_echf
_qs_e4:
        ld      XWA,(XDE)
        ld      XBC,(XHL)
        ld      (XHL),XWA
        ld      (XDE),XBC
_qs_echf:
        ld      XWA,(XSP)
        sub     XIZ,XWA
        j       _qs_j
_qs_isuiv:
        ld      XHL,(XSP+0x4)
        ld      XWA,(XSP+0x20)
        add     XHL,XWA
        ld      (XSP+0x4),XHL
        j       _qs_i
_qs_fin:
        lda     XSP,XSP+0x10
        pop     XIZ
        ret

        end
