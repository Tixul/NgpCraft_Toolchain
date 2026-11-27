; memcmp.asm - int memcmp(const void *a, const void *b, size_t n) ; écart du 1er octet différent
; (non signés).
; Bibliothèque C NgpCraft, écrite de zéro. Convention C du compilateur : arguments sur
; la pile à partir de (XSP+4), résultat dans HL (int) ou XHL (long, pointeur).
; Seuls XWA, XBC, XDE, XHL sont modifiés.

        $MAXIMUM
        module  memcmp_asm
        public  _memcmp

f_code  section code large align=2,2

_memcmp:                                ; 4 octets à la fois, reste par mot puis octet
        ld BC,(XSP+0xC)
        ld HL,0
        or BC,BC
        ret z
        ld XDE,(XSP+0x4)
        ld XHL,(XSP+0x8)
        srl 2,BC
        j z,_mcm_r
_mcm_l:
        ld XWA,(XDE+)
        cp XWA,(XHL+)
        j nz,_mcm_dq
        djnz BC,_mcm_l
_mcm_r:
        bit 1,(XSP+0xC)
        j z,_mcm_r1
        ld WA,(XDE+)
        cp WA,(XHL+)
        j nz,_mcm_dw
_mcm_r1:
        bit 0,(XSP+0xC)
        j z,_mcm_egal
        ld A,(XDE)
        ld C,(XHL)
        cp A,C
        j nz,_mcm_res
_mcm_egal:
        ld HL,0
        ret
_mcm_dq:
        ld XBC,(XHL-0x4)
        cp A,C
        j nz,_mcm_res
        cp W,B
        j nz,_mcm_hw
        ld WA,QWA
        ld BC,QBC
        cp A,C
        j nz,_mcm_res
        j _mcm_hw
_mcm_dw:
        ld BC,(XHL-0x2)
        cp A,C
        j nz,_mcm_res
_mcm_hw:
        ld A,W
        ld C,B
_mcm_res:
        ld B,0
        ld L,A
        ld H,0
        sub HL,BC
        ret

        end
