#ifndef KERNEL_IOSTHREAD_H
#define KERNEL_IOSTHREAD_H

typedef struct {
    int status;
    void (*func)(void);
    void *stack;
    int stack_size;
    void *gp_reg;
    int initial_priority;
    char pad18[0x18];
} ThreadParam;

typedef struct Thread {
    int id;
    int tid;
    ThreadParam *info;
    void (*exit)(struct Thread *);
    char pad10[4];
    int prio;
    unsigned int flags;
    struct Thread *prev;
    struct Thread *next;
    char pad24[0x8];
} Thread;

Thread *iosCreateThread(void (*func)(void), char *stack, int size, int prio, int unused);
void iosInitThreadSystem(void);
Thread *iosGetThread(void);
Thread *iosCreateThreadS(void *entry, int unused, void *partition, int size, int priority, int flags);
int iosStartThread(Thread *t, void *arg);
int iosSleepThread(void);
void iosWakeupThread(Thread *t);
int iosiWakeupThread(Thread *t);
void iosChangeThreadPriority(Thread *thread, int priority);
int iosGetThreadPriority(Thread *t);
int iosDeleteThread(Thread *t);
int iosCallBackThreadMgr(void (*a)(int), int b);

#endif /* KERNEL_IOSTHREAD_H */
