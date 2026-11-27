; strtok.asm - char *strtok(char *s, const char *delim).
; Bibliothèque C NgpCraft, écrite de zéro : longueur de l'ensemble une fois, puis chaque
; caractère y est cherché par cpir (6 cycles par élément). XIX / XIY : libres (convention C
; du kit, seul XIZ est gardé).

        $MAXIMUM
        module  strtok_asm
        public  _strtok

f_area  section data large align=2,2
_stk_suite:
        dsb     4                       ; suite de la chaîne (NULL : finie)

f_code  section code large align=2,2

_strtok:
        ld      XDE,(XSP+0x4)
        cp      XDE,0
        j       nz,_stk_s
        ld      XDE,(_stk_suite)
        cp      XDE,0
        j       z,_stk_null
_stk_s:
        ld      XIX,(XSP+0x8)           ; ensemble
        ld      XHL,XIX
        ld      A,0
        ld      BC,0xFFFF
        cpir    A,(XHL+)
        ld      XBC,XHL
        sub     XBC,XIX
        dec     1,BC
        ld      IY,BC                   ; longueur de l'ensemble
        cp      BC,0
        j       z,_stk_tout             ; aucun séparateur
_stk_saute:                             ; sauter les séparateurs
        ld      A,(XDE)
        or      A,A
        j       z,_stk_finie
        ld      XHL,XIX
        ld      BC,IY
        cpir    A,(XHL+)
        j       nz,_stk_debut
        inc     1,XDE
        j       _stk_saute
_stk_debut:
        push    XDE                     ; début du mot
_stk_mot:
        inc     1,XDE
        ld      A,(XDE)
        or      A,A
        j       z,_stk_dernier
        ld      XHL,XIX
        ld      BC,IY
        cpir    A,(XHL+)
        j       nz,_stk_mot
        ld      A,0                     ; séparateur : fin du mot
        ld      (XDE+),A
        ld      (_stk_suite),XDE
        pop     XHL
        ret
_stk_dernier:
        ld      XHL,0
        ld      (_stk_suite),XHL
        pop     XHL
        ret
_stk_tout:
        ld      A,(XDE)
        or      A,A
        j       z,_stk_finie
        ld      XHL,0
        ld      (_stk_suite),XHL
        ld      XHL,XDE
        ret
_stk_finie:
        ld      XHL,0
        ld      (_stk_suite),XHL
_stk_null:
        ld      XHL,0
        ret

        end
