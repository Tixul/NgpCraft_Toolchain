; rand.asm - int rand(void).
; Bibliothèque C NgpCraft, écrite de zéro. Même suite que le kit d'origine :
;   état = état * 1103515245 + 12345 (32 bits) ; résultat = état modulo 32767.
; Le modulo se fait sans division : 2^15 = 1 (mod 32767), donc
;   état = a * 2^30 + b * 2^15 + c  =>  état = a + b + c (mod 32767).
; Seuls XWA, XBC, XDE, XHL sont modifiés. État : __ngpcraft_rand_next (rand_etat.c).

        $MAXIMUM
        module  rand_asm
        public  _rand
        extern  large ___ngpcraft_rand_next

f_code  section code large align=2,2

_rand:
        ld      XBC,(___ngpcraft_rand_next)
        ld      DE,QBC
        ld      WA,BC
        ld      HL,BC
        mul     XDE,0x4E6D              ; sH * cL   (c = 0x41C64E6D)
        mul     XWA,0x41C6              ; sL * cH
        add     DE,WA                   ; somme croisée (16 bits bas suffisent)
        mul     XHL,0x4E6D              ; sL * cL
        ld      QWA,DE
        xor     WA,WA
        add     XHL,XWA
        add     XHL,12345
        ld      (___ngpcraft_rand_next),XHL
        ld      BC,HL
        and     BC,0x7FFF               ; c
        ld      XDE,XHL
        srl     15,XDE
        and     DE,0x7FFF               ; b
        add     BC,DE                   ; c + b <= 65534
        cp      BC,32767
        j       ult,_rnd_1
        sub     BC,32767
_rnd_1:
        ld      HL,QHL
        srl     14,HL                   ; a (0..3)
        add     HL,BC
        cp      HL,32767
        ret     ult
        sub     HL,32767
        ret

        end
