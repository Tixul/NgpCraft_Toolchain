/* malloc() - NgpCraft C library, written from scratch (C89). */
#include <stdlib.h>
#include <string.h>

/* First-fit allocator. The heap runs from the end of the program's RAM data (linker
 * symbols) up to 512 bytes below the stack pointer of the moment. Every block starts
 * with a 4-byte header: its total size (2 bytes, even) and a "free" flag. */
typedef struct {
    unsigned int taille;
    unsigned int libre;
} Bloc;

extern char Bss_END[];
extern char DataRAM_START[];
extern char DataROM_SIZE[];

char *__ngpcraft_tas_debut;
char *__ngpcraft_tas_fin;

/* pointeur de pile de l'appelant (asm : le compilateur v2 compile mal « return &locale; ») */
char *__ngpcraft_pile(void);
#define pile() __ngpcraft_pile()

void *malloc(unsigned long n)
{
    Bloc *b;
    Bloc *s;
    char *p;
    unsigned int t;
    if (n == 0 || n > 0x7FF0UL)
        return NULL;
    t = ((unsigned int)n + 4 + 1) & ~1u;
    if (__ngpcraft_tas_debut == NULL) {
        p = Bss_END;
        if (DataRAM_START + (unsigned long)DataROM_SIZE > p)
            p = DataRAM_START + (unsigned long)DataROM_SIZE;
        p = (char *)(((unsigned long)p + 1) & ~1UL);
        __ngpcraft_tas_debut = p;
        __ngpcraft_tas_fin = p;
    }
    for (p = __ngpcraft_tas_debut; p < __ngpcraft_tas_fin; p += b->taille) {
        b = (Bloc *)p;
        if (b->libre) {
            /* fusionner avec les blocs libres qui suivent */
            while (p + b->taille < __ngpcraft_tas_fin
                   && ((Bloc *)(p + b->taille))->libre)
                b->taille += ((Bloc *)(p + b->taille))->taille;
            if (b->taille >= t) {
                if (b->taille - t >= 8) {
                    s = (Bloc *)(p + t);
                    s->taille = b->taille - t;
                    s->libre = 1;
                    b->taille = t;
                }
                b->libre = 0;
                return p + 4;
            }
        }
    }
    p = __ngpcraft_tas_fin;
    if (p + t + 512 > pile())
        return NULL;
    b = (Bloc *)p;
    b->taille = t;
    b->libre = 0;
    __ngpcraft_tas_fin = p + t;
    return p + 4;
}
