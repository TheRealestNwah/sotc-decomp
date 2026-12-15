/*
 * SIF, SIF RPC and the IOP services for the Native port (ADR 0011;
 * contracts in docs/sdk-adapters.md).
 *
 * There is no IOP. Its memory is sdk_iop.h's 2 MB; the IOP heap and system
 * memory calls allocate from it; SIF DMA copies into it at once; and the RPC
 * servers the game binds to are C functions registered by the host (the
 * Sound driver's is in sdk_sg2.h). A call runs the server function before
 * sceSifCallRpc returns, so a no-wait call has already completed and
 * sceSifCheckStatRpc reports it idle.
 *
 * Loading IOP modules is bookkeeping only: the services they provided are
 * the registered servers, which stay registered across an IOP reboot (their
 * reset callback runs instead).
 *
 * IOP addresses are uint32_t here, where the SDK's prototypes say void *:
 * they are numbers in IOP memory, never host pointers.
 */
#ifndef SOTC_PORT_SDK_SIF_H
#define SOTC_PORT_SDK_SIF_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* sceSifCallRpc modes. */
#define SIF_RPCM_NOWAIT 0x01
#define SIF_RPCM_NOWBDC 0x02

/* The IOP heap lies above the memory the IOP's own modules would use. */
#define SDK_IOP_HEAP_BASE 0x00080000u
#define SDK_IOP_HEAP_ALIGN 0x100u
#define SDK_IOP_MAX_BLOCKS 256

#define SDK_SIF_MAX_SERVERS 16
#define SDK_SIF_MAX_MODULES 32

struct sdk_sif_server;

typedef void (*sceSifEndFunc)(void *param);

typedef struct sceSifRpcHeader {
    void *pkt_addr;
    uint32_t rpc_id;
    int sema_id;
    uint32_t mode;
} sceSifRpcHeader;

/* The client structure, in the SDK's field order. Game code reads only
 * `serve`, nonzero once bound. */
typedef struct sceSifClientData {
    sceSifRpcHeader hdr;
    uint32_t command;
    void *buf;
    void *cbuf;
    sceSifEndFunc end_function;
    void *end_param;
    struct sdk_sif_server *serve;
} sceSifClientData;

/* One SIF DMA transfer: `size` bytes from EE memory to IOP memory. */
typedef struct sceSifDmaData {
    const void *data;
    uint32_t addr;
    uint32_t size;
    uint32_t mode;
} sceSifDmaData;

/* Host side. */

/* A server function: `data` holds the `size` bytes the client sent (in the
 * server's receive buffer). Returns the reply, of which the client takes as
 * many bytes as it asked for, or NULL for none. */
typedef void *(*sdk_sif_rpc_func)(void *user, int fno, void *data, int size);

/* Registers RPC server `sid` with a receive buffer of `recv_size` bytes
 * (sends larger than that fail). `reset`, if not NULL, runs on an IOP
 * reboot. Returns 0, or -1 if the id is taken or the table is full. */
int sdk_sif_register_server(uint32_t sid, sdk_sif_rpc_func func, void (*reset)(void *user), void *user,
                            uint32_t recv_size);

/* Removes every server, module and IOP heap block, and clears IOP memory. */
void sdk_sif_shutdown(void);

/* SIF RPC */

void sceSifInitRpc(unsigned int mode);
/* Returns 0; `serve` is set if a server with that id is registered and
 * left NULL otherwise. Negative only for a NULL client. */
int sceSifBindRpc(sceSifClientData *client, uint32_t sid, unsigned int mode);
/* Returns 0, or -1 for an unbound client or a send larger than the
 * server's buffer (nothing is run then). */
int sceSifCallRpc(sceSifClientData *client, int fno, unsigned int mode, void *send, int ssize, void *receive,
                  int rsize, sceSifEndFunc end_function, void *end_param);
int sceSifCheckStatRpc(sceSifClientData *client);

/* SIF DMA */

/* Copies each transfer at once. Returns a nonzero id, or 0 if any transfer
 * lies outside IOP memory (those are skipped). */
unsigned int sceSifSetDma(const sceSifDmaData *data, int count);
/* Always negative: every transfer has finished. */
int sceSifDmaStat(unsigned int id);
void sceSifWriteBackDCache(const void *ptr, int size);

/* IOP heap and system memory */

int sceSifInitIopHeap(void);
/* An IOP address, or 0 if there is no room. */
uint32_t sceSifAllocIopHeap(int size);
/* 0, or -1 if `addr` starts no block. */
int sceSifFreeIopHeap(uint32_t addr);
/* type 0: lowest free address, 1: highest, 2: exactly at `addr`. */
uint32_t sceSifAllocSysMemory(int type, int size, uint32_t addr);
int sceSifFreeSysMemory(uint32_t addr);
int sceSifQueryTotalFreeMemSize(void);

/* IOP modules */

/* Returns a module id (1 or more). The name is the path's file name, less
 * its extension and version: "cdrom0:\MODULES\SIO2MAN.IRX;1" is SIO2MAN. */
int sceSifLoadModule(const char *path, int arglen, const char *args);
/* A module from EE memory; it has no name. */
int sceSifLoadModuleBuffer(const void *buf, int arglen, const char *args);
int sceSifLoadFileReset(void);
/* Unloads every module, frees the IOP heap, clears IOP memory and resets the
 * servers. Returns 1. */
int sceSifRebootIop(const char *image);
int sceSifSyncIop(void);
/* The id of a loaded module with this name (case-insensitive), or -1. */
int sceSifSearchModuleByName(const char *name);
int sceSifStopModule(int id, int arglen, const char *args, int *result);
int sceSifUnloadModule(int id);

#ifdef __cplusplus
}
#endif

#endif
