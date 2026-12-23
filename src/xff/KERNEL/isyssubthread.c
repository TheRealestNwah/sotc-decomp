/* The KERNEL sub thread Source group (isysStartSubThread .. isysJumpSubThread). */

#include "port.h"
#include "kernel/isyssubthread.h"

extern void *D_00040FA0;
extern int B_000C28F8;
extern int B_000C28FC;
extern int B_000C2900;
extern int B_000C2904;
extern int B_000C2908;
extern char rootPtn[];
extern char subThreadGroup[];
extern int iosMallocAlign(int, int, int);
extern void iosFree(int);
extern int isysSearchModuleFuncNameByAddr(char *, char *, int);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern void isysInitGroup(void *);
extern unsigned char *_isysCreateObj(void *heap, int type, int a, int size, void *del, int b);
extern void isysSleepSubThread();
#ifdef TARGET_PC
/* The port runs subthreads on fibers (port/game/subthread.c). */
extern void port_subthread_reset(const void *owner, unsigned int arg);
extern void port_subthread_delete(const void *owner);
extern int port_subthread_wakeup(const void *owner, void (*entry)(unsigned int));
extern void port_subthread_sleep(void);
extern void port_subthread_jump(void (*fn)(unsigned int), unsigned int arg);
#endif

void InitSubThread(void)
{
    isysInitGroup(subThreadGroup);
}

static inline Env6 *subThreadEnv(unsigned char *o)
{
    Env6 *e;

    switch (o[8]) {
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 22:
    case 29:
    case 33:
        e = (Env6 *)(o + 0x20);
        break;
    case 7:
    case 8:
    case 10:
    case 15 ... 21:
    case 23 ... 28:
    case 30 ... 32:
        e = 0;
        break;
    default:
        e = 0;
        break;
    }
    return e;
}

void isysInitSubThreadExecEnv(unsigned char *o, int stack)
{
    Env6 *e = subThreadEnv(o);

    e->sp = stack;
    e->base = stack;
    e->end = e->start + e->size;
#ifdef TARGET_PC
    port_subthread_reset(o, 0);
#endif
}

/* The quadword stores go through a union so the Original's reload of e->end happens,
   with each value widened through a u64 first; sp is pinned to $a2 because sched1
   otherwise moves the 64-bit extension of arg above the e->end load. */
int isysStartSubThread(unsigned char *o, unsigned int arg) {
    Env8 *e;
    register int sp REGPIN("$6");
    switch (o[8]) {
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 22:
    case 29:
    case 33:
        e = (Env8 *)(o + 0x20);
        break;
    case 7:
    case 8:
    case 10:
    case 15 ... 21:
    case 23 ... 28:
    case 30 ... 32:
        e = 0;
        break;
    default:
        e = 0;
        break;
    }
#ifdef TARGET_PC
    /* No frame to build on the game's stack: the port keeps the context. */
    (void)sp;
    e->x1C = 0;
    port_subthread_reset(o, arg);
    return isysWakeupSubThread(o);
#endif
    sp = e->end;
    e->end = sp - 0x2C0;
    {
        u64 t = arg;
        ((Q *)(sp - 0x200))->q = t;
    }
    {
        u64 t = (unsigned int)e->base;
        ((Q *)(e->end + 0x270))->q = t;
    }
    e->x1C = 0;
    return isysWakeupSubThread(o);
}

void isysDeleteSubThread(unsigned char *o) {
    Env7 *e;
    switch (o[8]) {
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 22:
    case 29:
    case 33:
        e = (Env7 *)(o + 0x20);
        break;
    case 7:
    case 8:
    case 10:
    case 15 ... 21:
    case 23 ... 28:
    case 30 ... 32:
        e = 0;
        break;
    default:
        e = 0;
        break;
    }
#ifdef TARGET_PC
    port_subthread_delete(o);
#endif
    if (e->alloc != 0)
        iosFree(e->start);
}

void isysDumpSubThreadStatus(unsigned char *o) {
    Env6 *e;
    char *moduleName;
    char *functionName;
    switch (o[8]) {
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 22:
    case 29:
    case 33:
        e = (Env6 *)(o + 0x20);
        break;
    case 7:
    case 8:
    case 10:
    case 15 ... 21:
    case 23 ... 28:
    case 30 ... 32:
        e = 0;
        break;
    default:
        e = 0;
        break;
    }
    moduleName = (char *)iosMallocAlign((int)rootPtn, 0x100, 4);
    functionName = (char *)iosMallocAlign((int)rootPtn, 0x100, 4);
    isysSearchModuleFuncNameByAddr(moduleName, functionName, e->sp);
    iosFree((int)functionName);
    iosFree((int)moduleName);
}

/* The context switch (register save/restore, isysSleepSubThread,
 * SubThreadTerminateRestorePoint) is one inline asm block; old ee-as rejects ABI register
 * names on some EE instructions, so registers are numeric and mthi1/mtlo1 are .word.
 * The work area is read through int *w: with struct fields gcc assumes the scalar global
 * stores can't alias them. The two global addresses are pinned pointers used before and
 * after the asm. $3 is left out of the clobbers: the asm writes it only on the path that
 * jumps to SubThreadTerminateRestorePoint, and nothing after the asm reads it. */
#ifdef TARGET_PC
int isysWakeupSubThread(unsigned char *o)
{
    int *w = (int *)(o + 0x20);

    if (w[7] != 0)
        return 1;
    D_00040FA0 = o;
    w[7] = port_subthread_wakeup(o, (void (*)(unsigned int))w[1]);
    return w[7];
}
/* Defined inside the Original's asm. */
void isysSleepSubThread(void)
{
    port_subthread_sleep();
}
#else
int isysWakeupSubThread(unsigned char *o) {
    register int ra REGPIN("$31");
    int *w;

    switch (o[8]) {
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 22:
    case 29:
    case 33:
        w = (int *)(o + 0x20);
        break;
    default:
        w = 0;
        break;
    }
    __asm__ __volatile__("pref 0, 0(%0)" : : "r"(o));
    if (w[7] != 0) {
        return 1;
    }
    {
        register int *q2900 REGPIN("$6") = &B_000C2900;
        register int *q28FC REGPIN("$5") = &B_000C28FC;
        D_00040FA0 = o;
        B_000C28F8 = 0;
        *q2900 = 0;
        *q28FC = w[4];
        B_000C2908 = w[1];
        __asm__ __volatile__(".set noreorder\n"
                             "addiu $29, $29, -0x2C0\n"
                             "mfc1 $2, $f0\n"
                             "sw $2, 0x0($29)\n"
                             "mfc1 $2, $f1\n"
                             "sw $2, 0x4($29)\n"
                             "mfc1 $2, $f2\n"
                             "sw $2, 0x8($29)\n"
                             "mfc1 $2, $f3\n"
                             "sw $2, 0xC($29)\n"
                             "mfc1 $2, $f4\n"
                             "sw $2, 0x10($29)\n"
                             "mfc1 $2, $f5\n"
                             "sw $2, 0x14($29)\n"
                             "mfc1 $2, $f6\n"
                             "sw $2, 0x18($29)\n"
                             "mfc1 $2, $f7\n"
                             "sw $2, 0x1C($29)\n"
                             "mfc1 $2, $f8\n"
                             "sw $2, 0x20($29)\n"
                             "mfc1 $2, $f9\n"
                             "sw $2, 0x24($29)\n"
                             "mfc1 $2, $f10\n"
                             "sw $2, 0x28($29)\n"
                             "mfc1 $2, $f11\n"
                             "sw $2, 0x2C($29)\n"
                             "mfc1 $2, $f12\n"
                             "sw $2, 0x30($29)\n"
                             "mfc1 $2, $f13\n"
                             "sw $2, 0x34($29)\n"
                             "mfc1 $2, $f14\n"
                             "sw $2, 0x38($29)\n"
                             "mfc1 $2, $f15\n"
                             "sw $2, 0x3C($29)\n"
                             "mfc1 $2, $f16\n"
                             "sw $2, 0x40($29)\n"
                             "mfc1 $2, $f17\n"
                             "sw $2, 0x44($29)\n"
                             "mfc1 $2, $f18\n"
                             "sw $2, 0x48($29)\n"
                             "mfc1 $2, $f19\n"
                             "sw $2, 0x4C($29)\n"
                             "mfc1 $2, $f20\n"
                             "sw $2, 0x50($29)\n"
                             "mfc1 $2, $f21\n"
                             "sw $2, 0x54($29)\n"
                             "mfc1 $2, $f22\n"
                             "sw $2, 0x58($29)\n"
                             "mfc1 $2, $f23\n"
                             "sw $2, 0x5C($29)\n"
                             "mfc1 $2, $f24\n"
                             "sw $2, 0x60($29)\n"
                             "mfc1 $2, $f25\n"
                             "sw $2, 0x64($29)\n"
                             "mfc1 $2, $f26\n"
                             "sw $2, 0x68($29)\n"
                             "mfc1 $2, $f27\n"
                             "sw $2, 0x6C($29)\n"
                             "mfc1 $2, $f28\n"
                             "sw $2, 0x70($29)\n"
                             "mfc1 $2, $f29\n"
                             "sw $2, 0x74($29)\n"
                             "mfc1 $2, $f30\n"
                             "sw $2, 0x78($29)\n"
                             "mfc1 $2, $f31\n"
                             "sw $2, 0x7C($29)\n"
                             "sq $2, 0xA0($29)\n"
                             "sq $3, 0xB0($29)\n"
                             "sq $4, 0xC0($29)\n"
                             "sq $5, 0xD0($29)\n"
                             "sq $6, 0xE0($29)\n"
                             "sq $7, 0xF0($29)\n"
                             "sq $8, 0x100($29)\n"
                             "sq $9, 0x110($29)\n"
                             "sq $10, 0x120($29)\n"
                             "sq $11, 0x130($29)\n"
                             "sq $12, 0x140($29)\n"
                             "sq $13, 0x150($29)\n"
                             "sq $14, 0x160($29)\n"
                             "sq $15, 0x170($29)\n"
                             "sq $16, 0x180($29)\n"
                             "sq $17, 0x190($29)\n"
                             "sq $18, 0x1A0($29)\n"
                             "sq $19, 0x1B0($29)\n"
                             "sq $20, 0x1C0($29)\n"
                             "sq $21, 0x1D0($29)\n"
                             "sq $22, 0x1E0($29)\n"
                             "sq $23, 0x1F0($29)\n"
                             "sq $24, 0x200($29)\n"
                             "sq $25, 0x210($29)\n"
                             "sq $30, 0x260($29)\n"
                             "mfhi $2\n"
                             "sd $2, 0x280($29)\n"
                             "mflo $2\n"
                             "sd $2, 0x288($29)\n"
                             "mfsa $2\n"
                             "sd $2, 0x290($29)\n"
                             ".word 0x70001010\n"
                             "sd $2, 0x298($29)\n"
                             ".word 0x70001012\n"
                             "sd $2, 0x2A0($29)\n"
                             "lui $2, %%hi(B_000C28F8)\n"
                             "nop\n"
                             "addiu $2, $2, %%lo(B_000C28F8)\n"
                             "nop\n"
                             "sw $29, 0x0($2)\n"
                             "lui $2, %%hi(B_000C28FC)\n"
                             "nop\n"
                             "addiu $2, $2, %%lo(B_000C28FC)\n"
                             "nop\n"
                             "lw $29, 0x0($2)\n"
                             "lq $31, 0x270($29)\n"
                             "lw $2, 0x0($29)\n"
                             "mtc1 $2, $f0\n"
                             "lw $2, 0x4($29)\n"
                             "mtc1 $2, $f1\n"
                             "lw $2, 0x8($29)\n"
                             "mtc1 $2, $f2\n"
                             "lw $2, 0xC($29)\n"
                             "mtc1 $2, $f3\n"
                             "lw $2, 0x10($29)\n"
                             "mtc1 $2, $f4\n"
                             "mtc1 $2, $f5\n"
                             "mtc1 $2, $f6\n"
                             "mtc1 $2, $f7\n"
                             "mtc1 $2, $f8\n"
                             "lw $2, 0x24($29)\n"
                             "mtc1 $2, $f9\n"
                             "lw $2, 0x28($29)\n"
                             "mtc1 $2, $f10\n"
                             "lw $2, 0x2C($29)\n"
                             "mtc1 $2, $f11\n"
                             "lw $2, 0x30($29)\n"
                             "mtc1 $2, $f12\n"
                             "lw $2, 0x34($29)\n"
                             "mtc1 $2, $f13\n"
                             "lw $2, 0x38($29)\n"
                             "mtc1 $2, $f14\n"
                             "lw $2, 0x3C($29)\n"
                             "mtc1 $2, $f15\n"
                             "lw $2, 0x40($29)\n"
                             "mtc1 $2, $f16\n"
                             "lw $2, 0x44($29)\n"
                             "mtc1 $2, $f17\n"
                             "lw $2, 0x48($29)\n"
                             "mtc1 $2, $f18\n"
                             "lw $2, 0x4C($29)\n"
                             "mtc1 $2, $f19\n"
                             "lw $2, 0x50($29)\n"
                             "mtc1 $2, $f20\n"
                             "lw $2, 0x54($29)\n"
                             "mtc1 $2, $f21\n"
                             "lw $2, 0x58($29)\n"
                             "mtc1 $2, $f22\n"
                             "lw $2, 0x5C($29)\n"
                             "mtc1 $2, $f23\n"
                             "lw $2, 0x60($29)\n"
                             "mtc1 $2, $f24\n"
                             "lw $2, 0x64($29)\n"
                             "mtc1 $2, $f25\n"
                             "lw $2, 0x68($29)\n"
                             "mtc1 $2, $f26\n"
                             "lw $2, 0x6C($29)\n"
                             "mtc1 $2, $f27\n"
                             "lw $2, 0x70($29)\n"
                             "mtc1 $2, $f28\n"
                             "lw $2, 0x74($29)\n"
                             "mtc1 $2, $f29\n"
                             "lw $2, 0x78($29)\n"
                             "mtc1 $2, $f30\n"
                             "lw $2, 0x7C($29)\n"
                             "mtc1 $2, $f31\n"
                             "lq $0, 0x80($29)\n"
                             "lq $2, 0xA0($29)\n"
                             "lq $3, 0xB0($29)\n"
                             "lq $4, 0xC0($29)\n"
                             "lq $5, 0xD0($29)\n"
                             "lq $6, 0xE0($29)\n"
                             "lq $7, 0xF0($29)\n"
                             "lq $8, 0x100($29)\n"
                             "lq $9, 0x110($29)\n"
                             "lq $10, 0x120($29)\n"
                             "lq $11, 0x130($29)\n"
                             "lq $12, 0x140($29)\n"
                             "lq $13, 0x150($29)\n"
                             "lq $14, 0x160($29)\n"
                             "lq $15, 0x170($29)\n"
                             "lq $16, 0x180($29)\n"
                             "lq $17, 0x190($29)\n"
                             "lq $18, 0x1A0($29)\n"
                             "lq $19, 0x1B0($29)\n"
                             "lq $20, 0x1C0($29)\n"
                             "lq $21, 0x1D0($29)\n"
                             "lq $22, 0x1E0($29)\n"
                             "lq $23, 0x1F0($29)\n"
                             "lq $24, 0x200($29)\n"
                             "lq $25, 0x210($29)\n"
                             "lq $30, 0x260($29)\n"
                             "ld $2, 0x280($29)\n"
                             "mthi $2\n"
                             "ld $2, 0x288($29)\n"
                             "mtlo $2\n"
                             "ld $2, 0x290($29)\n"
                             "mtsa $2\n"
                             "ld $2, 0x298($29)\n"
                             ".word 0x70400011\n"
                             "ld $2, 0x2A0($29)\n"
                             ".word 0x70400013\n"
                             "addiu $29, $29, 0x2C0\n"
                             "lui $2, %%hi(B_000C2908)\n"
                             "nop\n"
                             "addiu $2, $2, %%lo(B_000C2908)\n"
                             "nop\n"
                             "lw $2, 0x0($2)\n"
                             "jalr $2\n"
                             "nop\n"
                             "nop\n"
                             "lui $2, %%hi(B_000C2900)\n"
                             "daddu $3, $0, $0\n"
                             "addiu $2, $2, %%lo(B_000C2900)\n"
                             "addiu $3, $3, 0x1\n"
                             "sw $3, 0x0($2)\n"
                             "nop\n"
                             "j SubThreadTerminateRestorePoint\n"
                             "nop\n"
                             ".globl isysSleepSubThread\n"
                             "isysSleepSubThread:\n"
                             "addiu $29, $29, -0x2C0\n"
                             "mfc1 $2, $f0\n"
                             "sw $2, 0x0($29)\n"
                             "mfc1 $2, $f1\n"
                             "sw $2, 0x4($29)\n"
                             "mfc1 $2, $f2\n"
                             "sw $2, 0x8($29)\n"
                             "mfc1 $2, $f3\n"
                             "sw $2, 0xC($29)\n"
                             "mfc1 $2, $f4\n"
                             "sw $2, 0x10($29)\n"
                             "mfc1 $2, $f5\n"
                             "sw $2, 0x14($29)\n"
                             "mfc1 $2, $f6\n"
                             "sw $2, 0x18($29)\n"
                             "mfc1 $2, $f7\n"
                             "sw $2, 0x1C($29)\n"
                             "mfc1 $2, $f8\n"
                             "sw $2, 0x20($29)\n"
                             "mfc1 $2, $f9\n"
                             "sw $2, 0x24($29)\n"
                             "mfc1 $2, $f10\n"
                             "sw $2, 0x28($29)\n"
                             "mfc1 $2, $f11\n"
                             "sw $2, 0x2C($29)\n"
                             "mfc1 $2, $f12\n"
                             "sw $2, 0x30($29)\n"
                             "mfc1 $2, $f13\n"
                             "sw $2, 0x34($29)\n"
                             "mfc1 $2, $f14\n"
                             "sw $2, 0x38($29)\n"
                             "mfc1 $2, $f15\n"
                             "sw $2, 0x3C($29)\n"
                             "mfc1 $2, $f16\n"
                             "sw $2, 0x40($29)\n"
                             "mfc1 $2, $f17\n"
                             "sw $2, 0x44($29)\n"
                             "mfc1 $2, $f18\n"
                             "sw $2, 0x48($29)\n"
                             "mfc1 $2, $f19\n"
                             "sw $2, 0x4C($29)\n"
                             "mfc1 $2, $f20\n"
                             "sw $2, 0x50($29)\n"
                             "mfc1 $2, $f21\n"
                             "sw $2, 0x54($29)\n"
                             "mfc1 $2, $f22\n"
                             "sw $2, 0x58($29)\n"
                             "mfc1 $2, $f23\n"
                             "sw $2, 0x5C($29)\n"
                             "mfc1 $2, $f24\n"
                             "sw $2, 0x60($29)\n"
                             "mfc1 $2, $f25\n"
                             "sw $2, 0x64($29)\n"
                             "mfc1 $2, $f26\n"
                             "sw $2, 0x68($29)\n"
                             "mfc1 $2, $f27\n"
                             "sw $2, 0x6C($29)\n"
                             "mfc1 $2, $f28\n"
                             "sw $2, 0x70($29)\n"
                             "mfc1 $2, $f29\n"
                             "sw $2, 0x74($29)\n"
                             "mfc1 $2, $f30\n"
                             "sw $2, 0x78($29)\n"
                             "mfc1 $2, $f31\n"
                             "sw $2, 0x7C($29)\n"
                             "sq $2, 0xA0($29)\n"
                             "sq $3, 0xB0($29)\n"
                             "sq $4, 0xC0($29)\n"
                             "sq $5, 0xD0($29)\n"
                             "sq $6, 0xE0($29)\n"
                             "sq $7, 0xF0($29)\n"
                             "sq $8, 0x100($29)\n"
                             "sq $9, 0x110($29)\n"
                             "sq $10, 0x120($29)\n"
                             "sq $11, 0x130($29)\n"
                             "sq $12, 0x140($29)\n"
                             "sq $13, 0x150($29)\n"
                             "sq $14, 0x160($29)\n"
                             "sq $15, 0x170($29)\n"
                             "sq $16, 0x180($29)\n"
                             "sq $17, 0x190($29)\n"
                             "sq $18, 0x1A0($29)\n"
                             "sq $19, 0x1B0($29)\n"
                             "sq $20, 0x1C0($29)\n"
                             "sq $21, 0x1D0($29)\n"
                             "sq $22, 0x1E0($29)\n"
                             "sq $23, 0x1F0($29)\n"
                             "sq $24, 0x200($29)\n"
                             "sq $25, 0x210($29)\n"
                             "sq $30, 0x260($29)\n"
                             "mfhi $2\n"
                             "sd $2, 0x280($29)\n"
                             "mflo $2\n"
                             "sd $2, 0x288($29)\n"
                             "mfsa $2\n"
                             "sd $2, 0x290($29)\n"
                             ".word 0x70001010\n"
                             "sd $2, 0x298($29)\n"
                             ".word 0x70001012\n"
                             "sd $2, 0x2A0($29)\n"
                             "lui $2, %%hi(B_000C28FC)\n"
                             "nop\n"
                             "addiu $2, $2, %%lo(B_000C28FC)\n"
                             "nop\n"
                             "sw $29, 0x0($2)\n"
                             ".globl SubThreadTerminateRestorePoint\n"
                             "SubThreadTerminateRestorePoint:\n"
                             "lui $2, %%hi(B_000C28F8)\n"
                             "nop\n"
                             "addiu $2, $2, %%lo(B_000C28F8)\n"
                             "nop\n"
                             "lw $29, 0x0($2)\n"
                             "lw $2, 0x0($29)\n"
                             "mtc1 $2, $f0\n"
                             "lw $2, 0x4($29)\n"
                             "mtc1 $2, $f1\n"
                             "lw $2, 0x8($29)\n"
                             "mtc1 $2, $f2\n"
                             "lw $2, 0xC($29)\n"
                             "mtc1 $2, $f3\n"
                             "lw $2, 0x10($29)\n"
                             "mtc1 $2, $f4\n"
                             "mtc1 $2, $f5\n"
                             "mtc1 $2, $f6\n"
                             "mtc1 $2, $f7\n"
                             "mtc1 $2, $f8\n"
                             "lw $2, 0x24($29)\n"
                             "mtc1 $2, $f9\n"
                             "lw $2, 0x28($29)\n"
                             "mtc1 $2, $f10\n"
                             "lw $2, 0x2C($29)\n"
                             "mtc1 $2, $f11\n"
                             "lw $2, 0x30($29)\n"
                             "mtc1 $2, $f12\n"
                             "lw $2, 0x34($29)\n"
                             "mtc1 $2, $f13\n"
                             "lw $2, 0x38($29)\n"
                             "mtc1 $2, $f14\n"
                             "lw $2, 0x3C($29)\n"
                             "mtc1 $2, $f15\n"
                             "lw $2, 0x40($29)\n"
                             "mtc1 $2, $f16\n"
                             "lw $2, 0x44($29)\n"
                             "mtc1 $2, $f17\n"
                             "lw $2, 0x48($29)\n"
                             "mtc1 $2, $f18\n"
                             "lw $2, 0x4C($29)\n"
                             "mtc1 $2, $f19\n"
                             "lw $2, 0x50($29)\n"
                             "mtc1 $2, $f20\n"
                             "lw $2, 0x54($29)\n"
                             "mtc1 $2, $f21\n"
                             "lw $2, 0x58($29)\n"
                             "mtc1 $2, $f22\n"
                             "lw $2, 0x5C($29)\n"
                             "mtc1 $2, $f23\n"
                             "lw $2, 0x60($29)\n"
                             "mtc1 $2, $f24\n"
                             "lw $2, 0x64($29)\n"
                             "mtc1 $2, $f25\n"
                             "lw $2, 0x68($29)\n"
                             "mtc1 $2, $f26\n"
                             "lw $2, 0x6C($29)\n"
                             "mtc1 $2, $f27\n"
                             "lw $2, 0x70($29)\n"
                             "mtc1 $2, $f28\n"
                             "lw $2, 0x74($29)\n"
                             "mtc1 $2, $f29\n"
                             "lw $2, 0x78($29)\n"
                             "mtc1 $2, $f30\n"
                             "lw $2, 0x7C($29)\n"
                             "mtc1 $2, $f31\n"
                             "lq $0, 0x80($29)\n"
                             "lq $2, 0xA0($29)\n"
                             "lq $3, 0xB0($29)\n"
                             "lq $4, 0xC0($29)\n"
                             "lq $5, 0xD0($29)\n"
                             "lq $6, 0xE0($29)\n"
                             "lq $7, 0xF0($29)\n"
                             "lq $8, 0x100($29)\n"
                             "lq $9, 0x110($29)\n"
                             "lq $10, 0x120($29)\n"
                             "lq $11, 0x130($29)\n"
                             "lq $12, 0x140($29)\n"
                             "lq $13, 0x150($29)\n"
                             "lq $14, 0x160($29)\n"
                             "lq $15, 0x170($29)\n"
                             "lq $16, 0x180($29)\n"
                             "lq $17, 0x190($29)\n"
                             "lq $18, 0x1A0($29)\n"
                             "lq $19, 0x1B0($29)\n"
                             "lq $20, 0x1C0($29)\n"
                             "lq $21, 0x1D0($29)\n"
                             "lq $22, 0x1E0($29)\n"
                             "lq $23, 0x1F0($29)\n"
                             "lq $24, 0x200($29)\n"
                             "lq $25, 0x210($29)\n"
                             "lq $30, 0x260($29)\n"
                             "ld $2, 0x280($29)\n"
                             "mthi $2\n"
                             "ld $2, 0x288($29)\n"
                             "mtlo $2\n"
                             "ld $2, 0x290($29)\n"
                             "mtsa $2\n"
                             "ld $2, 0x298($29)\n"
                             ".word 0x70400011\n"
                             "ld $2, 0x2A0($29)\n"
                             ".word 0x70400013\n"
                             "addiu $29, $29, 0x2C0\n"
                             ".set reorder\n"
                             :
                             :
                             : "$2", "memory");
        w[1] = ra;
        {
            int sp = *q28FC;

            w[4] = sp;
            *(int *)(sp + 0x270) = ra;
        }
        w[7] = *q2900;
        return w[7];
    }
}
#endif

void *isysGetThisSubThread(void) { return D_00040FA0; }

int isysInitSubThreadObj(unsigned char *o, int func, int arg, int size) {
    Env7 *e;
    int mem;

    switch (o[8]) {
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 22:
    case 29:
    case 33:
        e = (Env7 *)(o + 0x20);
        break;
    case 7:
    case 8:
    case 10:
    case 15 ... 21:
    case 23 ... 28:
    case 30 ... 32:
        e = 0;
        break;
    default:
        e = 0;
        break;
    }
    mem = iosMallocAlign(*(int *)o, size, 16);
    e->start = mem;
    if (mem == 0)
        return -1;
    e->alloc = 1;
    e->size = size;
    e->sp = func;
    e->base = func;
    e->end = mem + size;
    isysAddGroupWithLinkParam(o, subThreadGroup, 0, 0);
    return 0;
}

static inline int init_env(unsigned char *o, Env7 *e, int stack, int size) {
    int p = iosMallocAlign(*(int *)o, size, 16);
    e->start = p;
    if (p == 0) {
        return -1;
    }
    e->alloc = 1;
    e->size = size;
    e->sp = stack;
    e->base = stack;
    e->end = p + size;
    isysAddGroupWithLinkParam(o, subThreadGroup, 0, 0);
    return 0;
}

unsigned char *isysCreateSubThreadS(int stack, void *heap, int size) {
    unsigned char *o = _isysCreateObj(heap, 3, 0x40, size + 0x10, isysDeleteSubThread, 4);
    Env7 *e;
    int err;
    if (o == 0) {
        return 0;
    }
    switch (o[8]) {
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 22:
    case 29:
    case 33:
        e = (Env7 *)(o + 0x20);
        break;
    case 7:
    case 8:
    case 10:
    case 15 ... 21:
    case 23 ... 28:
    case 30 ... 32:
        e = 0;
        break;
    default:
        e = 0;
        break;
    }
    err = init_env(o, e, stack, size);
    return err ? 0 : o;
}

void isysSleepSubThreadM(int arg0) {
    int var_s0;

    if (arg0 > 0) {
        var_s0 = arg0;
        do {
            var_s0 -= 1;
            isysSleepSubThread();
        } while (var_s0 != 0);
    }
}

#ifdef TARGET_PC
void isysJumpSubThread(void *fn, int arg)
{
    port_subthread_jump((void (*)(unsigned int))fn, arg);
}
#else
void isysJumpSubThread(void *fn, int arg) {
    char *th = isysGetThisSubThread();
    SubWork *w;

    switch (*(unsigned char *)(th + 8)) {
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 22:
    case 29:
    case 33:
        w = (SubWork *)(th + 0x20);
        break;
    default:
        w = 0;
        break;
    }
    w->d4 = (int)fn;
    w->d0 = (int)fn;
    w->d10 = w->dC + w->d14;
    B_000C2904 = arg;
    B_000C28FC = w->d10;
    B_000C2908 = w->d4;
    __asm__ __volatile__(".set noreorder\n"
                         "lui $2, %hi(B_000C28FC)\n"
                         "nop\n"
                         "addiu $2, $2, %lo(B_000C28FC)\n"
                         "nop\n"
                         "lw $29, 0($2)\n"
                         "lui $2, %hi(B_000C2904)\n"
                         "nop\n"
                         "addiu $2, $2, %lo(B_000C2904)\n"
                         "nop\n"
                         "lw $4, 0($2)\n"
                         "j isysWakeupSubThread+0x3CC\n"
                         "nop\n"
                         ".set reorder\n");
}
#endif

int isysGetSubThreadWorkSize(int size)
{
    return size + 0x33;
}

/* Bytes of the stack that still hold the fill value. */
static inline int countUnusedStack(Env6 *e)
{
    int i;

    for (i = 0; i < e->size; i++) {
        if (((unsigned char *)e->start)[i] != 0xFE)
            return i;
    }
    return e->size;
}

float isysGetSubThreadStackUse(unsigned char *o)
{
    Env6 *e;
    int i;

    switch (o[8]) {
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 22:
    case 29:
    case 33:
        e = (Env6 *)(o + 0x20);
        break;
    case 7:
    case 8:
    case 10:
    case 15 ... 21:
    case 23 ... 28:
    case 30 ... 32:
        e = 0;
        break;
    default:
        e = 0;
        break;
    }
    i = countUnusedStack(e);
    return 1.0f - (float)i / (float)e->size;
}

int isysGetSubThreadStackSize(unsigned char *o)
{
    return subThreadEnv(o)->size;
}

void isysDumpSubThreadPC(void)
{
}
