/* The GS thread draws the same batches, in the same order, as no thread. */
#include "sdl_gs_thread.h"
#include "gs_translate.h"

#include "check.h"
#include "gif.h"

#include <stdlib.h>
#include <string.h>

enum { FLG_PACKED = 0 };

/* Every batch's state, size and vertices, hashed in order. */
static uint64_t seen;

static void mix(const void *data, size_t size)
{
    for (size_t i = 0; i < size; i++)
        seen = (seen ^ ((const uint8_t *)data)[i]) * 0x100000001B3ull;
}

static void draw(void *user, const struct gs_batch *b)
{
    (void)user;
    mix(b->pipe, sizeof(*b->pipe));
    mix(&b->count, sizeof(b->count));
    mix(b->vertices, b->count * sizeof(*b->vertices));
}

/* Many chunks' worth of sprites, fed in pieces of every size up to 100 bytes,
 * with a flush now and then. */
static uint64_t drawn(int threaded)
{
    static struct gs_translator t;
    static struct gif g;
    struct gs_sink sink = { NULL, draw, NULL, NULL };
    unsigned piece = 1;

    seen = 0xCBF29CE484222325ull;
    CHECK_EQ(gs_translator_init(&t, &sink), 0);
    if (threaded)
        CHECK_EQ(gs_thread_start(&t), 0);
    for (unsigned n = 0; n < 40000; n++) {
        g.size = 0;
        gif_tag(&g, 2, 1, 1, (unsigned)gs_prim(GS_PRIM_SPRITE, 0, 0, 0, 0, 0, 0), FLG_PACKED, 2, 0x51);
        for (unsigned v = 0; v < 2; v++) {
            gif_rgbaq(&g, n & 255, v, 0, 0x80);
            gif_xyz2(&g, (n % 640 + v) * 16, (n % 448 + v) * 16, 0, 0);
        }
        for (size_t at = 0; at < g.size; at += piece, piece = piece % 100 + 1)
            gs_translator_gif(&t, 3, g.data + at, g.size - at < piece ? g.size - at : piece);
        if (n % 9999 == 0) {
            gs_thread_sync();
            gs_translator_flush(&t);
        }
    }
    gs_thread_sync();
    gs_translator_flush(&t);
    CHECK_EQ(t.stats.primitives[GS_PRIM_SPRITE], 40000u);
    gs_thread_stop();
    gs_translator_free(&t);
    return seen;
}

int main(void)
{
    uint64_t direct = drawn(0);
    CHECK(drawn(1) == direct);
    return check_finish("test_gs_thread");
}
