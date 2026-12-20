#include "game.h"

typedef struct { short x, y; signed char vx, vy; unsigned char tile, pal, life, kind, w, h; } BUL;
typedef struct { unsigned char count, cap; unsigned short pad; } HDR;
typedef struct { HDR hdr; BUL items[8]; } POOL;

unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
static POOL pool;

static unsigned char pool_alloc(HDR * h)
{
    if (h->count >= h->cap) return 0xFF;
    h->pad |= (unsigned short)(1u << h->count);
    return h->count++;
}

static unsigned char spawn(POOL * p, short x, short y, signed char vx, signed char vy,
                           unsigned char life, unsigned char kind, unsigned char tile,
                           unsigned char pal, unsigned char w, unsigned char h)
{
    BUL * b;
    unsigned char idx = pool_alloc(&p->hdr);
    if (idx == 0xFF) return 0xFF;
    b = &p->items[idx];
    b->x = x; b->y = y; b->vx = vx; b->vy = vy; b->life = life; b->kind = kind;
    b->tile = tile; b->pal = pal; b->w = w; b->h = h;
    return idx;
}

static void fz_run(void)
{
    unsigned char j, k;
    pool.hdr.count = 1; pool.hdr.cap = 5; pool.hdr.pad = 0x100;
    for (j = 0; j < 4; j++) {
        k = spawn(&pool, (short)(100 * j - 7), (short)(-3 * j), (signed char)(j - 3), (signed char)(3 - j),
                  (unsigned char)(10 + j), (unsigned char)(20 + j), (unsigned char)(30 + j),
                  (unsigned char)(40 + j), (unsigned char)(50 + j), (unsigned char)(60 + j));
        fz_res[j * 4 + 0] = k;
        if (k != 0xFF) {
            BUL * b = &pool.items[k];
            fz_res[j * 4 + 1] = (unsigned long)(unsigned short)b->x + b->y * 3u + b->vx * 5u + b->vy * 7u;
            fz_res[j * 4 + 2] = b->tile + b->pal * 11u + b->life * 13u + b->kind * 17u + b->w * 19u + b->h * 23u;
        }
        fz_res[j * 4 + 3] = pool.hdr.count + pool.hdr.cap * 256u + pool.hdr.pad * 65536u;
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
