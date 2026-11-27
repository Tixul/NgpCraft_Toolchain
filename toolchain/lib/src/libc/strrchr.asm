; strrchr.asm - char *strrchr(const char *s, int c).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  strrchr_asm
        public  _strrchr

f_code  section code large align=2,2

_strrchr:                               ; fin par cpir, puis recherche à reculons par cpdr
        ld      XHL,(XSP+0x4)
        ld      A,(XHL)
        or      A,A
        j       z,_src_vide             ; chaîne vide : seul strrchr(s, 0) trouve
        ld      XDE,XHL
        ld      A,0
        ld      BC,0xFFFF
        cpir    A,(XHL+)                ; XHL juste après le zéro final
        ld      XBC,XHL
        sub     XBC,XDE                 ; BC = longueur + 1 (le zéro compte : strrchr(s, 0))
        dec     1,XHL
        ld      A,(XSP+0x8)
        cpdr    A,(XHL-)
        j       nz,_src_null
        inc     1,XHL                   ; cpdr est passé à l'octet d'avant
        ret
_src_vide:
        ld      A,(XSP+0x8)
        or      A,A
        ret     z
_src_null:
        ld      XHL,0
        ret

        end
