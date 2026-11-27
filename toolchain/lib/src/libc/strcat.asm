; strcat.asm - char *strcat(char *dst, const char *src).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  strcat_asm
        public  _strcat

f_code  section code large align=2,2

_strcat:                                ; fin : 4 octets un à un puis cpir ; copie : 8 octets puis cpir + mots
        ld      XHL,(XSP+0x4)           ; résultat, gardé dans XHL
        ld      XDE,XHL
        ld      A,(XDE)
        or      A,A
        j       z,_sct_src
        inc     1,XDE
        ld      A,(XDE)
        or      A,A
        j       z,_sct_src
        inc     1,XDE
        ld      A,(XDE)
        or      A,A
        j       z,_sct_src
        inc     1,XDE
        ld      A,(XDE)
        or      A,A
        j       z,_sct_src
        inc     1,XDE
        ld      A,0
        ld      BC,0
        cpir    A,(XDE+)
        dec     1,XDE                   ; fin de la destination
_sct_src:
        ld      XIX,(XSP+0x8)           ; source (XIX, XIY libres : convention C du kit)
        ld      A,(XIX+)
        ld      (XDE+),A
        or      A,A
        ret     z
        ld      A,(XIX+)
        ld      (XDE+),A
        or      A,A
        ret     z
        ld      A,(XIX+)
        ld      (XDE+),A
        or      A,A
        ret     z
        ld      A,(XIX+)
        ld      (XDE+),A
        or      A,A
        ret     z
        ld      A,(XIX+)
        ld      (XDE+),A
        or      A,A
        ret     z
        ld      A,(XIX+)
        ld      (XDE+),A
        or      A,A
        ret     z
        ld      A,(XIX+)
        ld      (XDE+),A
        or      A,A
        ret     z
        ld      A,(XIX+)
        ld      (XDE+),A
        or      A,A
        ret     z
        ld      XIY,XIX                 ; chaîne longue : longueur du reste par cpir
        ld      A,0
        ld      BC,0xFFFF
        cpir    A,(XIX+)
        ld      XBC,XIX
        sub     XBC,XIY
        ld      XHL,XIY
        bit     0,C
        j       z,_sct_mots
        ldi     (XDE+),(XHL+)
        j       nov,_sct_fin
_sct_mots:
        srl     1,BC
        ldirw   (XDE+),(XHL+)
_sct_fin:
        ld      XHL,(XSP+0x4)
        ret

        end
