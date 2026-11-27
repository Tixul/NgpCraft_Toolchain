; strncat.asm - char *strncat(char *dst, const char *src, unsigned long n) ; compte de 32 bits
; comme le kit d'origine.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  strncat_asm
        public  _strncat

f_code  section code large align=2,2

_strncat:
        ld      XHL,(XSP+0x4)           ; résultat, gardé dans XHL
        ld      XDE,XHL
        ld      A,(XDE)
        or      A,A
        j       z,_snt_src
        inc     1,XDE
        ld      A,(XDE)
        or      A,A
        j       z,_snt_src
        inc     1,XDE
        ld      A,(XDE)
        or      A,A
        j       z,_snt_src
        inc     1,XDE
        ld      A,(XDE)
        or      A,A
        j       z,_snt_src
        inc     1,XDE
        ld      A,0
        ld      BC,0
        cpir    A,(XDE+)
        dec     1,XDE                   ; fin de la destination
_snt_src:
        ld      XIX,(XSP+0x8)           ; source (XIX libre : convention C du kit)
        ld      A,(XIX)
        or      A,A
        j       z,_snt_fin              ; source vide
        ld      BC,(XSP+0xC)            ; n : mot bas
        cpw     (XSP+0xE),0
        j       z,_snt_n
        ld      BC,0xFFFF               ; n >= 64 Ko (une chaîne tient toujours en 64 Ko)
_snt_n:
        or      BC,BC
        j       z,_snt_fin
_snt_copie:
        ld      A,(XIX+)
        or      A,A
        j       z,_snt_fin
        ld      (XDE+),A
        djnz    BC,_snt_copie
_snt_fin:
        ld      A,0
        ld      (XDE),A
        ret

        end
