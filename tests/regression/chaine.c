#include "game.h"

typedef unsigned char UBYTE; typedef unsigned short UWORD;
typedef struct SCRIPT_CTX {
    const UBYTE * PC; UBYTE bank; struct SCRIPT_CTX * next; void * update_fn; UBYTE update_fn_bank;
    UWORD * stack_ptr; UWORD * base_addr; UBYTE ID; UWORD * hthread; UBYTE terminated;
    UBYTE waitable; UBYTE lock_count; UBYTE flags;
} SCRIPT_CTX;

unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
static SCRIPT_CTX CTXS[4];
static SCRIPT_CTX * first_ctx, * free_ctxs;
static UWORD pile[16];
static const UBYTE code[8] = {1, 2, 3, 4, 5, 6, 7, 8};

static SCRIPT_CTX * script_execute(UBYTE bank, UBYTE * pc, UWORD * handle, UBYTE nargs) {
    SCRIPT_CTX * tmp;
    if (free_ctxs == 0) return 0;
    tmp = free_ctxs;
    free_ctxs = free_ctxs->next;
    tmp->PC = pc, tmp->bank = bank, tmp->stack_ptr = tmp->base_addr;
    tmp->hthread = handle;
    if (handle) *handle = tmp->ID;
    tmp->terminated = 0;
    tmp->lock_count = 0;
    tmp->flags = 0;
    tmp->update_fn = 0; tmp->update_fn_bank = 0;
    tmp->next = 0;
    if (first_ctx) {
         SCRIPT_CTX * idx = first_ctx;
         while (idx->next) idx = idx->next;
         idx->next = tmp;
    } else first_ctx = tmp;
    (void)nargs;
    return tmp;
}

static void init(void)
{
    UBYTE i;
    first_ctx = 0;
    free_ctxs = 0;
    for (i = 4; i != 0; i--) {
        CTXS[i - 1].next = free_ctxs;
        CTXS[i - 1].base_addr = pile + (i - 1) * 4;
        CTXS[i - 1].ID = i;
        free_ctxs = &CTXS[i - 1];
    }
}

static unsigned long compte(void)
{
    SCRIPT_CTX * c = first_ctx;
    unsigned long n = 0;
    while (c) { n = n * 16u + c->ID; c = c->next; }
    return n;
}

static void fz_run(void)
{
    unsigned char j, k;
    UWORD h;
    for (j = 0; j < 4; j++) {
        init();
        for (k = 0; k <= j; k++) (void)script_execute(k, (UBYTE *)code + k, &h, 0);
        fz_res[j * 4 + 0] = compte();
        fz_res[j * 4 + 1] = h;
        fz_res[j * 4 + 2] = (unsigned long)(free_ctxs != 0);
        fz_res[j * 4 + 3] = (unsigned long)(first_ctx->PC - code);
    }
    fz_fait = 0x5A;
}

void ngc_game_init(void)
{
    fz_fait = 0;
    fz_run();
}

void ngc_game_tick(void)
{
}
