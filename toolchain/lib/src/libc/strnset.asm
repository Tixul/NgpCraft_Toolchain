; strnset.asm - char *strnset(char *s, int c, unsigned long n) ; compte de 32 bits comme le kit
; d'origine.
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  strnset_asm
        public  _strnset

f_code  section code large align=2,2

_strnset:                               ; 6 octets un à un, puis longueur (au plus n) par cpir et remplissage
        ld      XHL,(XSP+0x4)           ; résultat, gardé dans XHL
        ld      XBC,(XSP+0xA)
        cp      XBC,0
        ret     z                       ; n = 0
        ld      A,(XHL)
        or      A,A
        ret     z                       ; chaîne vide
        ld      XIX,XHL                 ; pointeur (XIX, XIY libres : convention C du kit)
        ld      W,(XSP+0x8)
        ld      (XIX+),W
        djnz    BC,_snn_1
        cp      QBC,0
        ret     z                       ; n atteint
        ld      BC,0xFFFF               ; n >= 64 Ko : une chaîne tient toujours en 64 Ko
_snn_1:
        ld      A,(XIX)
        or      A,A
        ret     z
        ld      (XIX+),W
        djnz    BC,_snn_2
        cp      QBC,0
        ret     z                       ; n atteint
        ld      BC,0xFFFF               ; n >= 64 Ko : une chaîne tient toujours en 64 Ko
_snn_2:
        ld      A,(XIX)
        or      A,A
        ret     z
        ld      (XIX+),W
        djnz    BC,_snn_3
        cp      QBC,0
        ret     z                       ; n atteint
        ld      BC,0xFFFF               ; n >= 64 Ko : une chaîne tient toujours en 64 Ko
_snn_3:
        ld      A,(XIX)
        or      A,A
        ret     z
        ld      (XIX+),W
        djnz    BC,_snn_4
        cp      QBC,0
        ret     z                       ; n atteint
        ld      BC,0xFFFF               ; n >= 64 Ko : une chaîne tient toujours en 64 Ko
_snn_4:
        ld      A,(XIX)
        or      A,A
        ret     z
        ld      (XIX+),W
        djnz    BC,_snn_5
        cp      QBC,0
        ret     z                       ; n atteint
        ld      BC,0xFFFF               ; n >= 64 Ko : une chaîne tient toujours en 64 Ko
_snn_5:
        ld      A,(XIX)
        or      A,A
        ret     z
        ld      (XIX+),W
        djnz    BC,_snn_6
        cp      QBC,0
        ret     z                       ; n atteint
        ld      BC,0xFFFF               ; n >= 64 Ko : une chaîne tient toujours en 64 Ko
_snn_6:
        ld      A,(XIX)
        or      A,A
        ret     z
        cp      QBC,0
        j       z,_snn_b
        ld      BC,0xFFFF
_snn_b:
        cp      BC,1
        j       z,_snn_un               ; un seul octet restant (non nul) : direct
        ld      XIY,XIX
        ld      A,0
        cpir    A,(XIX+)                ; arrêt sur le zéro ou après n octets
        j       nz,_snn_l
        dec     1,XIX                   ; zéro trouvé : il n'est pas remplacé
_snn_l:
        ld      XBC,XIX
        sub     XBC,XIY
        ret     z
        ; XIY = début, BC = nombre d'octets (>= 1) : remplissage par c (comme memset)
        ld      XDE,XIY
        ld      A,(XSP+0x8)
        ld      W,A
        srl     1,BC
        j       nc,_snn_mots
        ld      (XDE+),A
        ret     z
_snn_mots:
        ld      (XDE),WA
        dec     1,BC
        cp      BC,0
        ret     z
        ld      XIX,XDE
        inc     2,XDE
        ld      XIY,XHL
        ld      XHL,XIX
        ldirw   (XDE+),(XHL+)
        ld      XHL,XIY
        ret
_snn_un:
        ld      (XIX),W
        ret

        end
