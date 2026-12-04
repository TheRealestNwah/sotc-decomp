extern char executableModuleGroup[];
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern void LoaderSysPrintf(const char *, ...);
extern void iosJumpRecoverPoint(const char *, ...);
extern int func_0000AC30(char *, char *, int, void *);
extern char RO_00042B58[];
extern char RO_00042BA8[];
extern char RO_00042C08[];
extern char RO_00042C58[];
extern char RO_00042CB0[];
extern char RO_00042CF0[];
extern char RO_00042D70[];

static void func_0000AE38(void *addr)
{
    char module[0x100];
    char symbol[0x100];
    char *name = module;
    int *p;
    int found = 0;
    int handle = 0;
    int r;

    for (p = isysGroupForFirst(executableModuleGroup, 0); p != 0; p = isysGroupForNext(p, 0)) {
        handle = *p;
        r = func_0000AC30(name, symbol, handle, addr);
        if (r) {
            found = r;
            break;
        }
    }
    if (handle)
        isysGroupForExit(handle, 0);
    if (found) {
        if (found == 2) {
            LoaderSysPrintf(RO_00042B58, addr);
            LoaderSysPrintf(RO_00042BA8);
            LoaderSysPrintf(RO_00042C08);
            LoaderSysPrintf(RO_00042C58, addr);
            LoaderSysPrintf(RO_00042CB0, addr, addr);
        }
        iosJumpRecoverPoint(RO_00042CF0, addr, module, symbol);
    } else {
        iosJumpRecoverPoint(RO_00042D70, addr);
    }
}

static void func_0000B200(void)
{
    register char *ra __asm__("$31");

    func_0000AE38(ra - 8);
}
