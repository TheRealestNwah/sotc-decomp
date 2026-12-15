/*
 * The rest of the EE kernel calls Game code makes, and the SDK names for
 * all of them (docs/sdk-adapters.md).
 *
 * Threads, semaphores, DelayThread and interrupts are in ee_kernel.h. This
 * adds the calls with nothing to model on the host (caches, the debug
 * exception handler, COP0) and the EE heap: malloc, memalign and free on
 * the PS2 are newlib's, over EE RAM, and the buffers they return end up in
 * game structures as 32-bit pointers, so the port allocates them in the
 * arena (ADR 0015) rather than from the host's heap.
 *
 * Game code compiled for the port includes this header to reach the ee_
 * functions under their SDK names (CreateThread and the rest, which would
 * collide with the host's own). Its own malloc calls are mapped by the
 * Game code build, not here, since the host C library needs the real ones.
 */
#ifndef SOTC_PORT_SDK_KERNEL_H
#define SOTC_PORT_SDK_KERNEL_H

#include <stddef.h>
#include <stdint.h>

#include "ee_kernel.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Caches: the host's memory is coherent. */
void ee_FlushCache(int operation);
void ee_iFlushCache(int operation);

/* The Loader's exception screen: no exceptions to catch, no COP0 to read. */
void *ee_SetDebugHandler(int cause, void (*handler)(void));
uint32_t ee_iGetCop0(int reg);

/* The EE heap, in the arena's host region. The arena must be initialized
 * first; ee_heap_init commits `size` bytes (0 for EE_HEAP_DEFAULT_SIZE). */
#define EE_HEAP_BASE 0x02000000u
#define EE_HEAP_DEFAULT_SIZE 0x04000000u
#define EE_HEAP_MAX_BLOCKS 4096
int ee_heap_init(uint32_t size);
void ee_heap_shutdown(void);
void *ee_malloc(size_t size);
void *ee_memalign(size_t align, size_t size);
void ee_free(void *p);
/* Bytes free in the heap (fragmented or not). */
uint32_t ee_heap_free_total(void);

#ifdef __cplusplus
}
#endif

/* SDK names, for Game code. */
#ifdef SOTC_SDK_NAMES
#define CreateThread ee_CreateThread
#define DeleteThread ee_DeleteThread
#define StartThread ee_StartThread
#define ExitThread ee_ExitThread
#define ExitDeleteThread ee_ExitDeleteThread
#define TerminateThread ee_TerminateThread
#define iTerminateThread ee_iTerminateThread
#define ChangeThreadPriority ee_ChangeThreadPriority
#define iChangeThreadPriority ee_iChangeThreadPriority
#define RotateThreadReadyQueue ee_RotateThreadReadyQueue
#define iRotateThreadReadyQueue ee_iRotateThreadReadyQueue
#define GetThreadId ee_GetThreadId
#define ReferThreadStatus ee_ReferThreadStatus
#define iReferThreadStatus ee_iReferThreadStatus
#define SleepThread ee_SleepThread
#define WakeupThread ee_WakeupThread
#define iWakeupThread ee_iWakeupThread
#define CancelWakeupThread ee_CancelWakeupThread
#define iCancelWakeupThread ee_iCancelWakeupThread
#define DelayThread ee_DelayThread
#define CreateSema ee_CreateSema
#define DeleteSema ee_DeleteSema
#define SignalSema ee_SignalSema
#define iSignalSema ee_iSignalSema
#define WaitSema ee_WaitSema
#define PollSema ee_PollSema
#define iPollSema ee_iPollSema
#define ReferSemaStatus ee_ReferSemaStatus
#define iReferSemaStatus ee_iReferSemaStatus
#define AddIntcHandler ee_AddIntcHandler
#define RemoveIntcHandler ee_RemoveIntcHandler
#define EnableIntc ee_EnableIntc
#define DisableIntc ee_DisableIntc
#define iEnableIntc ee_iEnableIntc
#define iDisableIntc ee_iDisableIntc
#define DIntr ee_DIntr
#define EIntr ee_EIntr
#define FlushCache ee_FlushCache
#define iFlushCache ee_iFlushCache
#define SetDebugHandler ee_SetDebugHandler
#define iGetCop0 ee_iGetCop0
#endif

#endif
