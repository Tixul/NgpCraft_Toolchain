; fmemswap.asm - _fmemswap : version « far » de memswap (déclarée par les en-têtes du kit d'origine).
; Sur NGPC tous les pointeurs font 32 bits : c'est la même fonction.
; Bibliothèque C NgpCraft, écrite de zéro.

        $MAXIMUM
        module  fmemswap_alias
        public  ___fmemswap
        extern  large _memswap

f_code  section code large align=2,2

___fmemswap:
        jp      _memswap

        end
