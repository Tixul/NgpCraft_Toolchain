; write_flash_ram.asm - WRITE_FLASH_RAM : écrit dans la flash d'une cartouche.
; Bibliothèque NgpCraft, écrite de zéro d'après SysLib.txt / SysCall.txt (SNK) :
; « même fonction que l'appel système VECT_FLASHWRITE », qu'elle appelle, avec les
; interruptions masquées (SysCall.txt) et le chien de garde rafraîchi avant/après.
;
; Entrée : RA3 = puce (0 : 0x200000, 1 : 0x800000), RBC3 = nombre de pages de
;          256 octets, XHL3 = source, XDE3 = destination (décalage DANS la puce).
; Sortie : RA3 = SYS_SUCCESS (0) ou code d'erreur du programme système.
; RBC3, XHL3, XDE3, RW3 et les registres de la banque courante rendus intacts.

        $MAXIMUM
        module  write_flash_ram
        public  WRITE_FLASH_RAM

f_code  section code large align=2,2

WRITE_FLASH_RAM:
        push    XWA
        push    XBC
        push    XIX
        ld      XWA,XWA3
        push    XWA
        ld      XWA,XBC3
        push    XWA
        ld      XWA,XDE3
        push    XWA
        ld      XWA,XHL3
        push    XWA
        ld      A,0x4E
        ld      (0x6F),A
        push    SR
        di
        ld      RW3,0x06                ; VECT_FLASHWRITE
        ld      XIX,0xFFFE00
        ld      XIX,(XIX+0x18)
        ldf     3
        call    XIX
        pop     SR
        ld      A,0x4E
        ld      (0x6F),A
        pop     XWA
        ld      XHL3,XWA
        pop     XWA
        ld      XDE3,XWA
        pop     XWA
        ld      XBC3,XWA
        ld      B,RA3                   ; résultat
        pop     XWA
        ld      XWA3,XWA
        ld      RA3,B
        pop     XIX
        pop     XBC
        pop     XWA
        ret

        end