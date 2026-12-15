/* SIF RPC, SIF DMA, the IOP heap and modules, and the Sound driver's server. */
#include "check.h"
#include "ee_kernel.h"
#include "sd_record.h"
#include "sdk_iop.h"
#include "sdk_sg2.h"
#include "sdk_sif.h"

#include <string.h>

static void test_heap(void)
{
    uint32_t a, b, c, d, total = SDK_IOP_RAM_SIZE - SDK_IOP_HEAP_BASE;

    sdk_sif_shutdown();
    CHECK_EQ(sceSifInitIopHeap(), 0);
    CHECK_EQ(sceSifQueryTotalFreeMemSize(), (int)total);

    /* Low allocations go up from the base, rounded to 256 bytes. */
    a = sceSifAllocIopHeap(100);
    b = sceSifAllocIopHeap(0x1000);
    CHECK_EQ(a, SDK_IOP_HEAP_BASE);
    CHECK_EQ(b, SDK_IOP_HEAP_BASE + 0x100);
    CHECK_EQ(sceSifQueryTotalFreeMemSize(), (int)(total - 0x1100));

    /* Type 1 takes from the top, type 2 at an address. */
    c = sceSifAllocSysMemory(1, 0x2000, 0);
    CHECK_EQ(c, SDK_IOP_RAM_SIZE - 0x2000);
    d = sceSifAllocSysMemory(2, 0x100, 0x100000);
    CHECK_EQ(d, 0x100000u);
    CHECK_EQ(sceSifAllocSysMemory(2, 0x100, 0x100080), 0u); /* unaligned */
    CHECK_EQ(sceSifAllocSysMemory(2, 0x100, 0x100000), 0u); /* taken */
    CHECK_EQ(sceSifAllocSysMemory(2, 0x3000, SDK_IOP_RAM_SIZE - 0x2100), 0u); /* runs into c */
    CHECK_EQ(sceSifAllocSysMemory(2, 0x100, 0x1000), 0u);                     /* below the heap */
    CHECK_EQ(sceSifAllocSysMemory(7, 0x100, 0), 0u);

    /* A freed gap is reused first-fit. */
    CHECK_EQ(sceSifFreeIopHeap(a), 0);
    CHECK_EQ(sceSifFreeIopHeap(a), -1);
    CHECK_EQ(sceSifAllocSysMemory(0, 0x80, 0), SDK_IOP_HEAP_BASE);
    CHECK_EQ(sceSifAllocIopHeap(0x200), b + 0x1000); /* too big for the 0x100 gap */
    CHECK_EQ(sceSifFreeSysMemory(0xA0000000u | d), 0); /* kseg mirror */

    /* Sizes the heap can't give. */
    CHECK_EQ(sceSifAllocIopHeap(0), 0u);
    CHECK_EQ(sceSifAllocIopHeap(-5), 0u);
    CHECK_EQ(sceSifAllocIopHeap((int)SDK_IOP_RAM_SIZE), 0u);
    CHECK_EQ(sceSifAllocIopHeap(sceSifQueryTotalFreeMemSize() + 1), 0u);

    /* Every allocation lies inside IOP memory. */
    CHECK(sdk_iop_ptr(c, 0x2000) != NULL);

    /* The block table fills up. */
    sdk_sif_shutdown();
    for (int i = 0; i < SDK_IOP_MAX_BLOCKS; i++)
        CHECK(sceSifAllocIopHeap(1) != 0);
    CHECK_EQ(sceSifAllocIopHeap(1), 0u);
    sdk_sif_shutdown();
}

static void test_dma(void)
{
    static const char hello[] = "hello, IOP";
    uint8_t big[600];
    sceSifDmaData d[2];
    unsigned int id;

    sdk_sif_shutdown();
    for (int i = 0; i < 600; i++)
        big[i] = (uint8_t)i;
    d[0] = (sceSifDmaData){hello, 0x1000, sizeof hello, 0};
    d[1] = (sceSifDmaData){big, 0xA0002000u, sizeof big, 0};
    id = sceSifSetDma(d, 2);
    CHECK(id != 0);
    CHECK(sceSifDmaStat(id) < 0);
    CHECK(memcmp(sdk_iop_ram() + 0x1000, hello, sizeof hello) == 0);
    CHECK(memcmp(sdk_iop_ram() + 0x2000, big, sizeof big) == 0);
    CHECK(sceSifSetDma(d, 1) != id);

    /* Out of IOP memory: skipped, and the call reports 0. */
    d[0] = (sceSifDmaData){big, SDK_IOP_RAM_SIZE - 100, sizeof big, 0};
    CHECK_EQ(sceSifSetDma(d, 1), 0u);
    CHECK_EQ(sceSifSetDma(NULL, 1), 0u);
    CHECK_EQ(sceSifSetDma(d, 0), 0u);
    sceSifWriteBackDCache(big, sizeof big);
}

/* A server that answers with the sum of the words it got, and its fno. */
static int resets;
static void *sum_server(void *user, int fno, void *data, int size)
{
    static uint32_t reply[2];
    uint32_t w;

    (void)user;
    reply[0] = 0;
    for (int i = 0; i + 4 <= size; i += 4) {
        memcpy(&w, (uint8_t *)data + i, 4);
        reply[0] += w;
    }
    reply[1] = (uint32_t)fno;
    return fno == 99 ? NULL : reply;
}

static void count_reset(void *user)
{
    resets += *(int *)user;
}

static int end_calls;
static void on_end(void *param)
{
    end_calls += *(int *)param;
}

static void test_rpc(void)
{
    sceSifClientData client, other;
    uint32_t send[4] = {1, 2, 3, 4}, reply[2] = {0, 0};
    int weight = 5, one = 1;

    sdk_sif_shutdown();
    sceSifInitRpc(0);
    CHECK_EQ(sdk_sif_register_server(0x1234, sum_server, count_reset, &one, 16), 0);
    CHECK_EQ(sdk_sif_register_server(0x1234, sum_server, NULL, NULL, 16), -1);
    CHECK_EQ(sdk_sif_register_server(0x9999, NULL, NULL, NULL, 16), -1);

    /* Binding: no server leaves serve null, as the game's spin loops see. */
    memset(&other, 0xFF, sizeof other);
    CHECK_EQ(sceSifBindRpc(&other, 0x7FFFFFFE, 0), 0);
    CHECK(other.serve == NULL);
    CHECK_EQ(sceSifCallRpc(&other, 0, 0, send, 16, reply, 8, NULL, NULL), -1);
    CHECK_EQ(sceSifBindRpc(NULL, 0x1234, 0), -1);
    memset(&client, 0, sizeof client);
    CHECK_EQ(sceSifBindRpc(&client, 0x1234, 0), 0);
    CHECK(client.serve != NULL);

    /* A no-wait call has finished when it returns, end function included. */
    CHECK_EQ(sceSifCallRpc(&client, 7, SIF_RPCM_NOWAIT, send, 16, reply, 8, on_end, &weight), 0);
    CHECK_EQ(reply[0], 10u);
    CHECK_EQ(reply[1], 7u);
    CHECK_EQ(end_calls, 5);
    CHECK_EQ(sceSifCheckStatRpc(&client), 0);
    /* Sync, without an end function; the reply size limits the copy. */
    reply[0] = reply[1] = 0xEEEEEEEE;
    CHECK_EQ(sceSifCallRpc(&client, 3, 0, send, 8, reply, 4, NULL, NULL), 0);
    CHECK_EQ(reply[0], 3u);
    CHECK_EQ(reply[1], 0xEEEEEEEEu);
    /* No reply from the server, or none wanted. */
    CHECK_EQ(sceSifCallRpc(&client, 99, 0, send, 8, reply, 8, NULL, NULL), 0);
    CHECK_EQ(reply[0], 3u);
    CHECK_EQ(sceSifCallRpc(&client, 1, 0, NULL, 0, NULL, 0, NULL, NULL), 0);
    /* Too big for the server's receive buffer. */
    CHECK_EQ(sceSifCallRpc(&client, 1, 0, send, 20, reply, 8, NULL, NULL), -1);
    CHECK_EQ(sceSifCallRpc(&client, 1, 0, send, -1, reply, 8, NULL, NULL), -1);

    /* A reboot resets servers but keeps them registered. */
    CHECK_EQ(sceSifRebootIop("cdrom0:\\IOPRP300.IMG;1"), 1);
    CHECK_EQ(sceSifSyncIop(), 1);
    CHECK_EQ(resets, 1);
    CHECK_EQ(sceSifBindRpc(&client, 0x1234, 0), 0);
    CHECK(client.serve != NULL);
    sdk_sif_shutdown();
    CHECK_EQ(sceSifBindRpc(&client, 0x1234, 0), 0);
    CHECK(client.serve == NULL);
}

/* The keyboard client's pattern: a no-wait call whose end function signals
 * the semaphore the caller then waits on. */
static int sema;
static sceSifClientData kb_client;
static int thread_result;

static void signal_end(void *param)
{
    (void)param;
    ee_iSignalSema(sema);
}

static void rpc_thread(void *arg)
{
    uint32_t send = 5, reply[2];

    (void)arg;
    ee_WaitSema(sema);
    sceSifCallRpc(&kb_client, 1, SIF_RPCM_NOWAIT, &send, 4, reply, 8, signal_end, NULL);
    ee_WaitSema(sema); /* already signalled: returns without blocking */
    thread_result = (int)reply[0];
}

static void test_rpc_in_thread(void)
{
    EeSemaParam sp = {0, 1, 1, 0, 0, 0};
    EeThreadParam tp;

    sdk_sif_shutdown();
    CHECK_EQ(sdk_sif_register_server(0x5555, sum_server, NULL, NULL, 64), 0);
    CHECK_EQ(sceSifBindRpc(&kb_client, 0x5555, 0), 0);
    CHECK_EQ(ee_kernel_init(0), 0);
    sema = ee_CreateSema(&sp);
    memset(&tp, 0, sizeof tp);
    tp.entry = rpc_thread;
    tp.initPriority = 10;
    CHECK(ee_StartThread(ee_CreateThread(&tp), NULL) > 0);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_EQ(thread_result, 5);
    ee_kernel_shutdown();
    sdk_sif_shutdown();
}

static void test_modules(void)
{
    int a, b, c, result = 0;

    sdk_sif_shutdown();
    CHECK_EQ(sceSifLoadFileReset(), 0);
    a = sceSifLoadModule("cdrom0:\\MODULES\\SIO2MAN.IRX;1", 0, NULL);
    b = sceSifLoadModule("cdrom0:\\MODULES\\DBCMAN.IRX;1", 0, NULL);
    c = sceSifLoadModuleBuffer(&result, 0, NULL);
    CHECK(a > 0 && b > 0 && c > 0 && a != b && b != c);
    CHECK_EQ(sceSifLoadModule(NULL, 0, NULL), -1);
    CHECK_EQ(sceSifLoadModuleBuffer(NULL, 0, NULL), -1);
    CHECK_EQ(sceSifSearchModuleByName("SIO2MAN"), a);
    CHECK_EQ(sceSifSearchModuleByName("dbcman"), b);
    CHECK_EQ(sceSifSearchModuleByName("SIO2"), -1);
    CHECK_EQ(sceSifSearchModuleByName(""), -1);
    CHECK_EQ(sceSifStopModule(b, 0, NULL, &result), b);
    CHECK_EQ(result, 1);
    CHECK_EQ(sceSifUnloadModule(b), b);
    CHECK_EQ(sceSifUnloadModule(b), -1);
    CHECK_EQ(sceSifStopModule(b, 0, NULL, &result), -1);
    CHECK_EQ(sceSifSearchModuleByName("DBCMAN"), -1);
    CHECK_EQ(sceSifRebootIop(NULL), 1);
    CHECK_EQ(sceSifSearchModuleByName("SIO2MAN"), -1);
    sdk_sif_shutdown();
}

/* The Sound driver over RPC gives the same libsd calls and status blocks as
 * the driver called directly on an identical IOP memory. */
static struct sdk_sg2 sg2;
static struct sg2drv direct;
static uint8_t direct_iop[SDK_IOP_RAM_SIZE];
static int locks;
static void lock(void *u)
{
    *(int *)u += 1;
}
static void unlock(void *u)
{
    *(int *)u += 100;
}

static void test_sg2(void)
{
    static struct sd_record rec_rpc, rec_direct;
    sceSifClientData client;
    uint8_t bank[512], reply_rpc[SG2_REPLY_SIZE], reply_direct[SG2_REPLY_SIZE];
    sceSifDmaData dma;
    uint32_t heap;
    const struct sg2_cmd batches[3][4] = {
        {{SG2_CHIP_INIT, 0, 0, 0}, {SG2_MASTER_VOLUME, 0, 0x3FFF, 0x3FFF}, {SG2_MASTER_VOLUME, 1, 0x3FFF, 0x3FFF}},
        {{SG2_VOICE_TRANS_WRITE, 0, 0x5000, sizeof bank}, {SG2_VOICE_VOLUME, 3, 0x1000, (uint32_t)-0x800},
         {SG2_VOICE_SSA, 3, 0x5000, 0}, {SG2_KEY_ON, 0, 1u << 3, 0}},
        {{SG2_KEY_OFF, 0, 1u << 3, 0}},
    };
    const int counts[3] = {3, 4, 1};

    sdk_sif_shutdown();
    sd_record_init(&rec_rpc, sdk_iop_ram(), SDK_IOP_RAM_SIZE, 11);
    sd_record_init(&rec_direct, direct_iop, SDK_IOP_RAM_SIZE, 11);
    CHECK_EQ(sdk_sg2_start(&sg2, &sd_record_ops, &rec_rpc, lock, unlock, &locks), 0);
    sg2drv_init(&direct, direct_iop, &sd_record_ops, &rec_direct);

    /* What Sg2RemoteInit and sndBDOpen do: bind, then copy a bank to IOP
     * heap memory over SIF DMA. */
    CHECK_EQ(sceSifBindRpc(&client, SG2_RPC_SERVER, 0), 0);
    CHECK(client.serve != NULL);
    heap = sceSifAllocIopHeap(sizeof bank);
    CHECK(heap != 0);
    for (int i = 0; i < (int)sizeof bank; i++)
        bank[i] = (uint8_t)(i * 3);
    dma = (sceSifDmaData){bank, heap, sizeof bank, 0};
    CHECK(sceSifSetDma(&dma, 1) != 0);
    memcpy(direct_iop + heap, bank, sizeof bank);

    for (int b = 0; b < 3; b++) {
        struct sg2_cmd cmds[4];
        memcpy(cmds, batches[b], sizeof cmds);
        if (b == 1)
            cmds[0].arg1 = heap;
        CHECK_EQ(sceSifCallRpc(&client, 0, SIF_RPCM_NOWAIT, cmds, counts[b] * 16, reply_rpc, SG2_REPLY_SIZE, NULL,
                               NULL),
                 0);
        sg2drv_rpc(&direct, cmds, counts[b], reply_direct);
        CHECK(memcmp(reply_rpc, reply_direct, SG2_REPLY_SIZE) == 0);
    }
    CHECK_EQ(locks, 3 * 101);
    CHECK(rec_rpc.count > 10);
    CHECK_EQ(rec_rpc.count, rec_direct.count);
    CHECK(memcmp(rec_rpc.calls, rec_direct.calls, (size_t)rec_rpc.count * sizeof(struct sd_call)) == 0);

    /* A reboot restarts the driver. */
    CHECK_EQ(sceSifRebootIop(NULL), 1);
    CHECK_EQ(locks, 4 * 101);
    CHECK_EQ(sg2.drv.ring_read, 0);
    CHECK_EQ(sg2.drv.ring_write, 0);

    sd_record_free(&rec_rpc);
    sd_record_free(&rec_direct);
    sdk_sif_shutdown();
}

int main(void)
{
    test_heap();
    test_dma();
    test_rpc();
    test_rpc_in_thread();
    test_modules();
    test_sg2();
    return check_finish("test_sdk_sif");
}
