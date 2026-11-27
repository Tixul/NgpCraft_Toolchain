; c9h_mulls - C9H_mulls : produit 32 x 32 -> 32 bits bas (signé : les 32 bits bas sont ceux du produit non signé).
; Convention Toshiba : entrée XWA = a, XBC = b ; sortie XHL.
; XBC, XIX, XIY, XIZ intacts (l'officielle garde XBC : le code compilé peut y compter).
; Bibliothèque NgpCraft, écrite de zéro :  aL*bL + ((aH*bL + aL*bH) << 16).

        $MAXIMUM
        module  c9h_mulls
        public  C9H_mulls

f_code  section code large align=2,2

C9H_mulls:
        ld      DE,QWA
        ld      HL,WA
        mul     XDE,BC                  ; aH * bL
        mul     XWA,QBC                 ; aL * bH
        add     DE,WA                   ; somme croisée (16 bits bas suffisent)
        mul     XHL,BC                  ; aL * bL
        ld      QWA,DE                  ; (ordre choisi au banc : les instructions courtes
        xor     WA,WA                   ;  se préchargent pendant les multiplications)
        add     XHL,XWA                 ; + croisée << 16
        ret

        end
