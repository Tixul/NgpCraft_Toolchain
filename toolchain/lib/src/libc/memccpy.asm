; memccpy.asm - void *memccpy(void *dst, const void *src, int c, size_t n) ; copie jusqu'au 1er
; octet égal à c inclus. Comme le kit d'origine, le pointeur rendu est l'octet de la
; SOURCE qui suit (NULL si c absent).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  memccpy_asm
        public  _memccpy

f_code  section code large align=2,2

_memccpy:                               ; recherche en bloc (cpir) puis copie par mots
        ld      BC,(XSP+0xE)
        cp      BC,0
        j       z,_mcc_null
        ld      XHL,(XSP+0x8)
        ld      XDE,XHL                 ; début de la source
        ld      A,(XSP+0xC)
        cpir    A,(XHL+)
        ld      XWA,XHL                 ; fin de la copie (juste après l'octet trouvé)
        j       z,_mcc_trouve
        ld      XHL,0
_mcc_trouve:
        push    XHL                     ; résultat : pointeur dans la SOURCE, ou 0
        ld      XBC,XWA
        sub     XBC,XDE                 ; longueur à copier
        ld      XHL,XDE
        ld      XDE,(XSP+0x8)           ; destination
        ld      WA,BC
        srl     1,BC
        j       z,_mcc_reste
        ldirw   (XDE+),(XHL+)
_mcc_reste:
        bit     0,A
        j       z,_mcc_fin
        ld      A,(XHL)
        ld      (XDE),A
_mcc_fin:
        pop     XHL
        ret
_mcc_null:
        ld      XHL,0
        ret

        end
