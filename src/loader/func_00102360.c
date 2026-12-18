/* Parked attempt: 6 words differ (was 7: 0x7F pinned to $5 for ChangeThreadPriority). The original schedules "move s0,v0" (the
   thread id) into the delay slot of the jal to LoaderSysExecuteRecoveryFirstProcess
   and the loop counter clear into ChangeThreadPriority's slot; gcc 2.96 moves the
   id copy above the $gp reload instead. The volatile "la $gp, _gp" form gives 17
   diffs; id copies, register pins and loop forms don't change the order. */
#ifdef NONMATCHING
struct RecoverReg { int lo; int hi; };
extern int GetThreadId(void);
extern void LoaderSysExecuteRecoveryFirstProcess(void);
extern int ChangeThreadPriority(int thread, int priority);
extern int EIntr(void);
extern int LoaderSysPrintf(const char *format, ...);
extern unsigned int iGetCop0(int reg);
extern void LoaderSysJumpRecoverPointNoStateSetting(const char *format, ...);
extern char D_001368A0[];
extern char D_001368E0[];
extern struct RecoverReg D_00131D80[64];

register char *gp asm("$28");

void func_00102360(unsigned int stat, unsigned int cause, unsigned int epc, unsigned int bva, unsigned int bpa, unsigned int *regs)
{
    int id;
    int i;
    id = GetThreadId();
    __asm__("la %0, _gp" : "=r"(gp));

    LoaderSysExecuteRecoveryFirstProcess();
    { register int pr asm("$5") = 0x7F; ChangeThreadPriority(id, pr); }
    EIntr();
    LoaderSysPrintf(D_001368A0, id);

    for (i = 0; i < 32; i++) {
        D_00131D80[i].lo = regs[i * 4];
        D_00131D80[i + 32].lo = iGetCop0(i);
    }
    D_00131D80[45].lo = cause;
    D_00131D80[46].lo = epc;
    LoaderSysJumpRecoverPointNoStateSetting(D_001368E0);
}
#endif
