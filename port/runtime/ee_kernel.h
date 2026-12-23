/*
 * The EE kernel's threads and semaphores, run as fibers (ADR 0014).
 *
 * Every EE thread is a fiber on the calling OS thread, and switches happen
 * only where the EE kernel would switch: when a thread blocks, exits, or
 * readies a thread of higher priority. The same calls in the same order
 * therefore always give the same interleaving, which Reference runs
 * (ADR 0016) depend on.
 *
 * The host (the code that called ee_kernel_init, later the frame loop) is
 * not an EE thread. It creates and starts the first threads, then calls
 * ee_kernel_run, which runs threads until none is ready, and raises
 * interrupts such as vsync with ee_kernel_interrupt in between:
 *
 *     ee_kernel_init(0);
 *     ee_StartThread(ee_CreateThread(&main_param), NULL);
 *     for (;;) {
 *         ee_kernel_run();
 *         ee_kernel_interrupt(vsync_handler, NULL);
 *     }
 *
 * Calls made by the host or inside an interrupt handler never switch, like
 * the EE's i-prefixed calls; the threads they ready run at the next
 * ee_kernel_run. The SDK names (CreateThread and the rest) get the ee_
 * prefix here so they can't collide with the host OS's own; Game code will
 * reach them through its own declarations when it is compiled for the port.
 *
 * Priorities run from 0 (highest) to 127. Within one priority, threads run
 * in the order they became ready. Thread and semaphore ids start at 1;
 * thread id 0 means the calling thread where the EE allows it.
 * Errors return -1.
 */
#ifndef SOTC_PORT_EE_KERNEL_H
#define SOTC_PORT_EE_KERNEL_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct Fiber;

#define EE_MAX_THREADS 256
#define EE_MAX_SEMAS 256
#define EE_MAX_PRIORITY 127
#define EE_TH_SELF 0

/* Host stack per thread when ee_kernel_init gets 0. The EE stack in
 * EeThreadParam is recorded but not used: host frames are larger. */
#define EE_DEFAULT_HOST_STACK (1024 * 1024)

/* Thread status, as ReferThreadStatus reports it. */
#define EE_THS_RUN 0x01
#define EE_THS_READY 0x02
#define EE_THS_WAIT 0x04
#define EE_THS_DORMANT 0x10

/* Wait types. */
#define EE_TSW_SLEEP 1
#define EE_TSW_SEMA 2

/* Field order follows the EE kernel's thread parameter block. */
typedef struct EeThreadParam {
    int status;
    void (*entry)(void *arg);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
} EeThreadParam;

/* Field order follows the EE kernel's semaphore parameter block. */
typedef struct EeSemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
} EeSemaParam;

/* Makes the calling OS thread the host. host_stack_size is each thread's
 * stack (0 for EE_DEFAULT_HOST_STACK). Returns 0, or -1 on failure. */
int ee_kernel_init(size_t host_stack_size);

/* Deletes every thread and semaphore. Call from the host. */
void ee_kernel_shutdown(void);

/* Runs ready threads until none is ready, or one calls
 * ee_kernel_interrupt_point. Call from the host. Returns 1 if a thread is
 * still ready (it stopped at an interrupt point), else 0. */
int ee_kernel_run(void);

/* Runs handler(arg) as an interrupt handler: kernel calls inside it never
 * switch. From the host the readied threads run at the next ee_kernel_run;
 * from a thread, the switch happens when the handler returns, as it would
 * when the EE leaves an interrupt. */
void ee_kernel_interrupt(void (*handler)(void *arg), void *arg);

/* From a thread: return to the host as if an interrupt had arrived here,
 * leaving the thread ready. For Platform layer code that waits on
 * hardware the EE would spin on. From the host it does nothing. */
void ee_kernel_interrupt_point(void);

/* Threads */
int ee_CreateThread(const EeThreadParam *param);
int ee_DeleteThread(int id);
int ee_StartThread(int id, void *arg);
void ee_ExitThread(void);
void ee_ExitDeleteThread(void);
int ee_TerminateThread(int id);
int ee_iTerminateThread(int id);
int ee_ChangeThreadPriority(int id, int priority);
int ee_iChangeThreadPriority(int id, int priority);
int ee_RotateThreadReadyQueue(int priority);
int ee_iRotateThreadReadyQueue(int priority);
int ee_GetThreadId(void);
int ee_ReferThreadStatus(int id, EeThreadParam *info);
int ee_iReferThreadStatus(int id, EeThreadParam *info);
int ee_SleepThread(void);
int ee_WakeupThread(int id);
int ee_iWakeupThread(int id);
int ee_CancelWakeupThread(int id);
int ee_iCancelWakeupThread(int id);

/* Semaphores. Waiters are woken in the order they started waiting. */
int ee_CreateSema(const EeSemaParam *param);
int ee_DeleteSema(int id);
int ee_SignalSema(int id);
int ee_iSignalSema(int id);
int ee_WaitSema(int id);
int ee_PollSema(int id);
int ee_iPollSema(int id);
int ee_ReferSemaStatus(int id, EeSemaParam *info);
int ee_iReferSemaStatus(int id, EeSemaParam *info);

/* Time. The kernel keeps a virtual clock in microseconds that only the host
 * advances (one NTSC field per vsync in the frame loop), so timed waits end
 * at the same point in every run. */
uint64_t ee_kernel_time(void);

/* Advances the clock and readies every delayed thread whose time has come,
 * earliest first (ties in the order they started waiting). Readied threads
 * run at the next ee_kernel_run. */
void ee_kernel_advance_time(uint64_t usec);

/* Blocks the calling thread until the clock has advanced `usec`
 * microseconds (0 returns at once). Shown as a sleep by ReferThreadStatus;
 * WakeupThread does not end it early but counts a wakeup. Returns 0, or -1
 * outside a thread. */
int ee_DelayThread(unsigned int usec);

/* Interrupts. Causes are the INTC's (0 GS, 2 vblank start, 3 vblank end
 * and so on); handlers run as interrupt handlers (ee_kernel_interrupt) in
 * the order they were added. The game installs one per cause. */
#define EE_INTC_CAUSES 16
#define EE_MAX_INTC_HANDLERS 8
#define EE_INTC_GS 0
#define EE_INTC_VBLANK_START 2
#define EE_INTC_VBLANK_END 3

/* Returns a handler id (1 or more), or -1. `next` is accepted and ignored. */
int ee_AddIntcHandler(int cause, int (*handler)(int cause), int next);
int ee_RemoveIntcHandler(int cause, int id);

/* Unmask and mask a cause. Return 1 if the mask changed, 0 if not, -1 for
 * a bad cause. A cause raised while masked is dropped. */
int ee_EnableIntc(int cause);
int ee_DisableIntc(int cause);
int ee_iEnableIntc(int cause);
int ee_iDisableIntc(int cause);

/* The interrupt-enable flag, kept per thread as the EE restores it with
 * each thread's context (the host has its own). Both return 1 if
 * interrupts were enabled before the call. A cause raised while the running
 * context has them disabled is held and delivered when EIntr enables them
 * again (outside an interrupt handler). */
int ee_DIntr(void);
int ee_EIntr(void);

/* Raises an interrupt cause from the host or Platform layer code: runs its
 * handlers now, or holds it while interrupts are disabled. */
void ee_kernel_raise_intc(int cause);

/* Coroutines on a thread (KERNEL's subthreads): the calling thread runs `to`
 * in its place until something switches back to the fiber that was current.
 * Kernel calls made on `to` block the thread as usual. */
struct Fiber *ee_kernel_current_fiber(void);
void ee_kernel_switch_fiber(struct Fiber *to);

#ifdef __cplusplus
}
#endif

#endif
