#include "sdl_gs_thread.h"

#include "gs_translate.h"

#include <SDL3/SDL.h>

#include <stdlib.h>
#include <string.h>

/* GIF data is handed over in chunks, a record after a record: a header, then
 * the bytes, padded to the header's size. */
#define CHUNKS 64
#define CHUNK_SIZE 0x10000u

struct record {
    uint32_t path, size, pad[2];
};

struct chunk {
    uint32_t used;
    _Alignas(16) uint8_t data[CHUNK_SIZE];
};

static struct {
    struct gs_translator *t;
    SDL_Thread *thread;
    SDL_Semaphore *free, *full;
    struct chunk *chunks; /* on the heap: the image's own space holds game RAM */
    int write;            /* the producer's chunk */
    struct record *last;  /* its last record, to extend */
    int quit;
} q;

static int SDLCALL run(void *user)
{
    (void)user;
    for (int read = 0;; read = (read + 1) % CHUNKS) {
        SDL_WaitSemaphore(q.full);
        if (q.quit)
            return 0;
        const struct chunk *c = &q.chunks[read];
        for (uint32_t at = 0; at < c->used;) {
            const struct record *r = (const struct record *)(c->data + at);
            gs_translator_gif_run(q.t, (int)r->path, c->data + at + sizeof(*r), r->size);
            at += sizeof(*r) + ((r->size + 15u) & ~15u);
        }
        SDL_SignalSemaphore(q.free);
    }
}

/* Hands the producer's chunk over and takes the next one. */
static void submit(void)
{
    SDL_SignalSemaphore(q.full);
    SDL_WaitSemaphore(q.free);
    q.write = (q.write + 1) % CHUNKS;
    q.chunks[q.write].used = 0;
    q.last = NULL;
}

static void feed(int path, const uint8_t *data, size_t size)
{
    while (size) {
        struct chunk *c = &q.chunks[q.write];
        /* VIF1's DIRECT arrives a qword at a time: extend its record. */
        int extend = q.last && q.last->path == (uint32_t)path && !(q.last->size & 15);
        uint32_t head = extend ? 0 : (uint32_t)sizeof(struct record);
        if (c->used + head + 16 > CHUNK_SIZE) {
            submit();
            continue;
        }
        uint32_t room = CHUNK_SIZE - c->used - head;
        uint32_t n = size < room ? (uint32_t)size : room;
        if (!extend) {
            q.last = (struct record *)(c->data + c->used);
            *q.last = (struct record){ (uint32_t)path, 0, { 0, 0 } };
            c->used += head;
        }
        memcpy(c->data + c->used, data, n);
        q.last->size += n;
        c->used += (n + 15u) & ~15u;
        data += n;
        size -= n;
    }
}

void gs_thread_sync(void)
{
    if (!q.thread)
        return;
    if (q.chunks[q.write].used)
        submit();
    /* Every other chunk is free once the thread has run them all. */
    for (int i = 0; i < CHUNKS - 1; i++)
        SDL_WaitSemaphore(q.free);
    for (int i = 0; i < CHUNKS - 1; i++)
        SDL_SignalSemaphore(q.free);
}

int gs_thread_start(struct gs_translator *t)
{
    memset(&q, 0, sizeof(q));
    q.t = t;
    q.free = SDL_CreateSemaphore(CHUNKS - 1);
    q.full = SDL_CreateSemaphore(0);
    q.chunks = calloc(CHUNKS, sizeof(*q.chunks));
    if (q.free && q.full && q.chunks)
        q.thread = SDL_CreateThread(run, "gs", NULL);
    if (!q.thread) {
        SDL_DestroySemaphore(q.free);
        SDL_DestroySemaphore(q.full);
        free(q.chunks);
        return -1;
    }
    t->feed = feed;
    t->sync = gs_thread_sync;
    return 0;
}

void gs_thread_stop(void)
{
    if (!q.thread)
        return;
    gs_thread_sync();
    q.quit = 1;
    SDL_SignalSemaphore(q.full);
    SDL_WaitThread(q.thread, NULL);
    SDL_DestroySemaphore(q.free);
    SDL_DestroySemaphore(q.full);
    free(q.chunks);
    q.thread = NULL;
    q.t->feed = NULL;
    q.t->sync = NULL;
}
