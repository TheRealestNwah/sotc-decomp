#include "sdk_sif.h"

#include "ee_kernel.h"
#include "sdk_iop.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

struct sdk_sif_server {
    int used;
    uint32_t sid;
    sdk_sif_rpc_func func;
    void (*reset)(void *user);
    void *user;
    uint8_t *recv;
    uint32_t recv_size;
};

typedef struct Block {
    uint32_t addr, size;
} Block;

static struct {
    struct sdk_sif_server servers[SDK_SIF_MAX_SERVERS];
    Block blocks[SDK_IOP_MAX_BLOCKS]; /* sorted by address */
    int block_count;
    struct {
        int id;
        char name[32];
    } modules[SDK_SIF_MAX_MODULES];
    int next_module_id;
    unsigned int next_dma_id;
} sif;

/* Servers */

int sdk_sif_register_server(uint32_t sid, sdk_sif_rpc_func func, void (*reset)(void *user), void *user,
                            uint32_t recv_size)
{
    struct sdk_sif_server *free_slot = NULL;

    if (!func)
        return -1;
    for (int i = 0; i < SDK_SIF_MAX_SERVERS; i++) {
        if (sif.servers[i].used && sif.servers[i].sid == sid)
            return -1;
        if (!sif.servers[i].used && !free_slot)
            free_slot = &sif.servers[i];
    }
    if (!free_slot)
        return -1;
    free_slot->recv = malloc(recv_size ? recv_size : 1);
    if (!free_slot->recv)
        return -1;
    free_slot->used = 1;
    free_slot->sid = sid;
    free_slot->func = func;
    free_slot->reset = reset;
    free_slot->user = user;
    free_slot->recv_size = recv_size;
    return 0;
}

static void reset_iop(void)
{
    sif.block_count = 0;
    memset(sif.modules, 0, sizeof(sif.modules));
    sdk_iop_clear();
}

void sdk_sif_shutdown(void)
{
    for (int i = 0; i < SDK_SIF_MAX_SERVERS; i++)
        free(sif.servers[i].recv);
    memset(&sif, 0, sizeof(sif));
    sdk_iop_clear();
}

/* SIF RPC */

void sceSifInitRpc(unsigned int mode)
{
    (void)mode;
}

int sceSifBindRpc(sceSifClientData *client, uint32_t sid, unsigned int mode)
{
    (void)mode;
    if (!client)
        return -1;
    client->hdr.rpc_id = sid;
    client->command = 0;
    client->serve = NULL;
    for (int i = 0; i < SDK_SIF_MAX_SERVERS; i++) {
        if (sif.servers[i].used && sif.servers[i].sid == sid) {
            client->serve = &sif.servers[i];
            break;
        }
    }
    return 0;
}

int sceSifCallRpc(sceSifClientData *client, int fno, unsigned int mode, void *send, int ssize, void *receive,
                  int rsize, sceSifEndFunc end_function, void *end_param)
{
    struct sdk_sif_server *s;
    void *reply;

    if (!client || !(s = client->serve) || !s->used)
        return -1;
    if (ssize < 0 || (uint32_t)ssize > s->recv_size || (ssize && !send))
        return -1;
    client->hdr.mode = mode;
    client->command = (uint32_t)fno;
    client->buf = receive;
    client->end_function = end_function;
    client->end_param = end_param;
    if (ssize)
        memcpy(s->recv, send, (size_t)ssize);
    reply = s->func(s->user, fno, s->recv, ssize);
    if (reply && receive && rsize > 0)
        memcpy(receive, reply, (size_t)rsize);
    /* On the PS2 the end function runs in the SIF interrupt. */
    if (end_function)
        ee_kernel_interrupt(end_function, end_param);
    return 0;
}

int sceSifCheckStatRpc(sceSifClientData *client)
{
    (void)client;
    return 0;
}

/* SIF DMA */

unsigned int sceSifSetDma(const sceSifDmaData *data, int count)
{
    int ok = 1;

    if (!data || count <= 0)
        return 0;
    for (int i = 0; i < count; i++) {
        uint8_t *dst = sdk_iop_ptr(data[i].addr, data[i].size);
        if (!dst || (!data[i].data && data[i].size)) {
            ok = 0;
            continue;
        }
        if (data[i].size)
            memmove(dst, data[i].data, data[i].size);
    }
    if (!ok)
        return 0;
    if (++sif.next_dma_id == 0)
        sif.next_dma_id = 1;
    return sif.next_dma_id;
}

int sceSifDmaStat(unsigned int id)
{
    (void)id;
    return -1;
}

void sceSifWriteBackDCache(const void *ptr, int size)
{
    (void)ptr;
    (void)size;
}

/* IOP heap */

static uint32_t round_size(int size)
{
    if (size <= 0 || (uint32_t)size > SDK_IOP_RAM_SIZE)
        return 0;
    return ((uint32_t)size + SDK_IOP_HEAP_ALIGN - 1) & ~(SDK_IOP_HEAP_ALIGN - 1);
}

static uint32_t insert_block(int at, uint32_t addr, uint32_t size)
{
    memmove(&sif.blocks[at + 1], &sif.blocks[at], (size_t)(sif.block_count - at) * sizeof(Block));
    sif.blocks[at].addr = addr;
    sif.blocks[at].size = size;
    sif.block_count++;
    return addr;
}

/* The gap before block i (i == block_count: the gap at the top). */
static void gap(int i, uint32_t *start, uint32_t *end)
{
    *start = i == 0 ? SDK_IOP_HEAP_BASE : sif.blocks[i - 1].addr + sif.blocks[i - 1].size;
    *end = i == sif.block_count ? SDK_IOP_RAM_SIZE : sif.blocks[i].addr;
}

static uint32_t alloc_block(int type, int size_in, uint32_t want)
{
    uint32_t size = round_size(size_in), start, end;

    if (!size || sif.block_count == SDK_IOP_MAX_BLOCKS)
        return 0;
    switch (type) {
    case 0:
        for (int i = 0; i <= sif.block_count; i++) {
            gap(i, &start, &end);
            if (end - start >= size)
                return insert_block(i, start, size);
        }
        return 0;
    case 1:
        for (int i = sif.block_count; i >= 0; i--) {
            gap(i, &start, &end);
            if (end - start >= size)
                return insert_block(i, end - size, size);
        }
        return 0;
    case 2:
        want &= 0x1FFFFFFFu;
        if (want % SDK_IOP_HEAP_ALIGN)
            return 0;
        for (int i = 0; i <= sif.block_count; i++) {
            gap(i, &start, &end);
            if (want >= start && want < end)
                return end - want >= size ? insert_block(i, want, size) : 0;
        }
        return 0;
    default:
        return 0;
    }
}

static int free_block(uint32_t addr)
{
    addr &= 0x1FFFFFFFu;
    for (int i = 0; i < sif.block_count; i++) {
        if (sif.blocks[i].addr == addr) {
            memmove(&sif.blocks[i], &sif.blocks[i + 1], (size_t)(sif.block_count - i - 1) * sizeof(Block));
            sif.block_count--;
            return 0;
        }
    }
    return -1;
}

int sceSifInitIopHeap(void)
{
    return 0;
}

uint32_t sceSifAllocIopHeap(int size)
{
    return alloc_block(0, size, 0);
}

int sceSifFreeIopHeap(uint32_t addr)
{
    return free_block(addr);
}

uint32_t sceSifAllocSysMemory(int type, int size, uint32_t addr)
{
    return alloc_block(type, size, addr);
}

int sceSifFreeSysMemory(uint32_t addr)
{
    return free_block(addr);
}

int sceSifQueryTotalFreeMemSize(void)
{
    uint32_t total = 0, start, end;

    for (int i = 0; i <= sif.block_count; i++) {
        gap(i, &start, &end);
        total += end - start;
    }
    return (int)total;
}

/* Modules */

static int add_module(const char *name, size_t length)
{
    for (int i = 0; i < SDK_SIF_MAX_MODULES; i++) {
        if (sif.modules[i].id == 0) {
            if (length > sizeof(sif.modules[i].name) - 1)
                length = sizeof(sif.modules[i].name) - 1;
            memcpy(sif.modules[i].name, name, length);
            sif.modules[i].name[length] = '\0';
            sif.modules[i].id = ++sif.next_module_id;
            return sif.modules[i].id;
        }
    }
    return -1;
}

int sceSifLoadModule(const char *path, int arglen, const char *args)
{
    const char *base, *end;

    (void)arglen;
    (void)args;
    if (!path)
        return -1;
    base = path;
    for (const char *p = path; *p; p++)
        if (*p == '\\' || *p == '/' || *p == ':')
            base = p + 1;
    end = base;
    while (*end && *end != '.' && *end != ';')
        end++;
    return add_module(base, (size_t)(end - base));
}

int sceSifLoadModuleBuffer(const void *buf, int arglen, const char *args)
{
    (void)arglen;
    (void)args;
    if (!buf)
        return -1;
    return add_module("", 0);
}

int sceSifLoadFileReset(void)
{
    return 0;
}

int sceSifRebootIop(const char *image)
{
    (void)image;
    reset_iop();
    for (int i = 0; i < SDK_SIF_MAX_SERVERS; i++)
        if (sif.servers[i].used && sif.servers[i].reset)
            sif.servers[i].reset(sif.servers[i].user);
    return 1;
}

int sceSifSyncIop(void)
{
    return 1;
}

static int same_name(const char *a, const char *b)
{
    for (; *a && *b; a++, b++)
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
    return *a == *b;
}

int sceSifSearchModuleByName(const char *name)
{
    if (!name || !*name)
        return -1;
    for (int i = 0; i < SDK_SIF_MAX_MODULES; i++)
        if (sif.modules[i].id && same_name(sif.modules[i].name, name))
            return sif.modules[i].id;
    return -1;
}

static int module_index(int id)
{
    for (int i = 0; i < SDK_SIF_MAX_MODULES; i++)
        if (id > 0 && sif.modules[i].id == id)
            return i;
    return -1;
}

int sceSifStopModule(int id, int arglen, const char *args, int *result)
{
    (void)arglen;
    (void)args;
    if (module_index(id) < 0)
        return -1;
    if (result)
        *result = 1; /* NO_RESIDENT_END: the module may be unloaded */
    return id;
}

int sceSifUnloadModule(int id)
{
    int i = module_index(id);

    if (i < 0)
        return -1;
    memset(&sif.modules[i], 0, sizeof(sif.modules[i]));
    return id;
}
