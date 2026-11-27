; system_call.asm - SYSTEM_CALL : appel système (BIOS) par sous-programme.
; Bibliothèque NgpCraft, écrite de zéro d'après SysCall.txt / SysLib.txt (SNK).
;
; Entrée : RW3 (registre W de la banque 3) = numéro de vecteur (VECT_xxx),
;          autres paramètres dans la banque 3 selon l'appel.
; Sortie : celle de l'appel système (banque 3).
; Les registres de la banque courante, XIX et la banque courante (RFP) sont
; rendus intacts ; seule la banque 3 sert à l'appel. Le BIOS range l'adresse de
; ses routines dans une table de pointeurs de 32 bits en 0xFFFE00.

        $MAXIMUM
        module  system_call
        public  SYSTEM_CALL

f_code  section code large align=2,2

SYSTEM_CALL:
        push    XIX
        push    SR
        ldf     3
        add     W,W
        add     W,W
        ld      XIX,0xFFFE00
        ld      XIX,(XIX+W)
        call    XIX
        pop     SR
        pop     XIX
        ret

        end