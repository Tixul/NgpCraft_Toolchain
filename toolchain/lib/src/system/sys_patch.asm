; sys_patch.asm - SYS_PATCH : correctif des premières versions du programme système
; (arrêt impossible après une coupure d'alimentation brutale, SysLib.txt).
; Bibliothèque NgpCraft, écrite de zéro d'après le COMPORTEMENT observé :
;   si OS_Version (0x6F91) vaut 0 : bit 3 de 0x6F83 à 0, et 0x6DA0 = 0 ;
;   sinon (toutes les consoles du commerce) : rien.
; Tous les registres sont rendus intacts.

        $MAXIMUM
        module  sys_patch
        public  SYS_PATCH

f_code  section code large align=2,2

SYS_PATCH:
        push    XWA
        ld      A,(0x6F91)
        cp      A,0
        j       nz,fin
        res     3,(0x6F83)
        ld      A,0
        ld      (0x6DA0),A
fin:
        pop     XWA
        ret

        end