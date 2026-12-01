/* Parked attempt: 4 words differ. The original schedules "move s0,v0" (the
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

extern void PutString(int attr, const char *format, ...);
extern void func_00101EC0(int cause, int epc, int badvaddr, int a3, int t0, int *regs, unsigned int mode);
extern char D_001367E0[];
extern char D_00136818[];
extern char D_00136850[];
extern char D_00136880[];
extern char D_00139FF0[];

register char *gp asm("$28");

void func_001021E0(unsigned int stat, unsigned int cause, unsigned int epc, unsigned int bva, unsigned int bpa, unsigned int *regs)
{
    unsigned int code = (cause >> 2) & 0xF;
    int id;
    int i;

    id = GetThreadId();
    __asm__("la %0, _gp" : "=r"(gp));
    LoaderSysExecuteRecoveryFirstProcess();
    ChangeThreadPriority(id, 0x7F);
    EIntr();
    LoaderSysPrintf(D_001367E0, id);
    for (i = 0; i < 32; i++) {
        D_00131D80[i].lo = regs[i * 4];
        D_00131D80[i + 32].lo = iGetCop0(i);
    }
    D_00131D80[45].lo = cause;
    D_00131D80[46].lo = epc;
    PutString(-0x100, D_00139FF0);
    PutString(0xFF802000, D_00136818);
    PutString(0xFF802000, D_00136850);
    PutString(0xFF802000, D_00136818);
    PutString(0xFF603000, D_00139FF0);
    func_00101EC0(code, cause, epc, bva, bpa, (int *)D_00131D80, 0);
    LoaderSysJumpRecoverPointNoStateSetting(D_00136880);
}
#endif
