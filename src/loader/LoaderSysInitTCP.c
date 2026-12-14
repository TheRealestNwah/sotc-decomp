struct NetIf {
    int unk0;
    int id;
};

extern void PutStringS(int attr, const char *format, ...);
extern int printf(const char *format, ...);
extern void *memalign(unsigned int align, unsigned int size);
extern void free(void *p);
extern int func_00104428(void *cd, void *net_buf, void *e, const char *fname, const char *usr_name, int flags);
extern int sceLibnetWaitGetInterfaceID(void *cd, void *net_buf, int *if_id, int n);
extern int sceInetCtlUpInterface(void *cd, void *net_buf, int id);
extern int sceLibnetWaitGetAddress(void *cd, void *net_buf, int *if_id, int n, void *addr, int flags);
extern char D_00137080[];
extern char D_001370A0[];
extern char D_001370B8[];
extern char D_001370D0[];
extern char D_001370E8[];
extern char D_00137108[];
extern char D_00137128[];
extern char D_00137140[];
extern const char *D_00131FA0[];
extern const char *D_00131FB8[];
extern char D_00131FC0[];
extern char D_0013D000[];
extern struct NetIf D_0013A180;
extern int D_0013A184;

int func_00104668(int mode, int index) {
    const char *usr_name;
    const char *fname;
    int flags = 0;
    void *e;
    int ret;

    if (mode == 0) {
        usr_name = D_00131FA0[index];
        fname = D_00137080;
        PutStringS(0x80FF8000, D_001370A0);
    } else {
        PutStringS(0x8080FF00, D_001370B8);
        fname = D_001370D0;
        usr_name = D_00131FB8[index];
        flags = 1;
    }
    printf(D_001370E8);
    {
        char *cd = D_0013D000;
        char *net_buf = cd + 0x40;

        e = memalign(0x40, 0x1340);
        if (e == 0) {
            ret = -0x21F;
        } else {
            int r = func_00104428(cd, net_buf, e, fname, usr_name, flags);
            free(e);
            ret = r;
        }
    }
    if (ret < 0) {
        printf(D_00137108);
        return 0;
    }
    {
        char *cd = D_0013D000;
        char *net_buf = cd + 0x40;
        int *if_id = &D_0013A180.id;

        ret = sceLibnetWaitGetInterfaceID(cd, net_buf, if_id, 1);
        if (ret < 0) {
            printf(D_00137128);
            return 0;
        }
        sceInetCtlUpInterface(cd, net_buf, D_0013A184);
        if (sceLibnetWaitGetAddress(cd, net_buf, if_id, 1, D_00131FC0, 0) < 0) {
            printf(D_00137140);
            return 0;
        }
    }
    return 1;
}
extern void PutStringS(int attr, const char *format, ...);
extern int padSysReadForLoader(void);
extern void Sync(void);
extern void ExecBaseProc(void);
extern char D_0013A0E8[];
extern char D_001371B0[];
extern char D_001371C8[];
extern char D_001371E0[];
extern char D_00137208[];
extern char D_00137230[];
extern char D_00137240[];

int func_00104818(void) {
    int i = 0;
    int pad;

    PutStringS(0x80C0FF00, D_0013A0E8);
    pad = 0;
    while (i++ < 30) {
        pad = padSysReadForLoader();
        if (pad != 0) {
            break;
        }
        Sync();
        ExecBaseProc();
    }
    switch (pad) {
    case 0x800:
        pad = 3;
        PutStringS(0x80C0FF00, D_001371B0);
        break;
    case 0x20:
        pad = 1;
        PutStringS(0x80C0FF00, D_001371C8);
        break;
    case 0x10:
        pad = 2;
        PutStringS(0x80C0FF00, D_001371E0);
        break;
    case 0x80:
        pad = 4;
        PutStringS(0x80C0FF00, D_00137208);
        break;
    case 0x40:
        pad = 5;
        PutStringS(0x80C0FF00, D_00137230);
        break;
    default:
        pad = 0;
        PutStringS(0x80C0FF00, D_00137240);
        break;
    }
    return pad;
}
/* Parked attempt: 1 word differs (+0xB8). The Original fills the bnez delay slot
 with the a1 = mode move stolen from the second func_00104668 call; gcc
 2.96 here picks bnezl. Fall-through clobbers, join barriers and branch
 shapes did not change it. */
extern void PutString(int attr, const char *format, ...);
extern void PutStringS(int attr, const char *format, ...);
extern int printf(const char *format, ...);
extern int func_00104818(void);
extern void func_00104090(int mode);
extern int func_00104668(int a, int mode);
extern int sceSifMInitRpc(int mode);
extern int sceLibnetInitialize(void *cd, int a, int b, int c);
extern int sceLibnetRegisterHandler(void *cd, void *buf);
extern int sceInetAddress2String(void *cd, void *buf, char *name, int len, void *addr);
extern int sceInetAddress2Name(void *cd, void *buf, int flags, char *name, int len, void *addr, int ms, int nretry);
extern int LoaderSysLoadIopModule(const char *path, int argsLen, const char *args);
extern int LoaderSysUnloadIopModuleByName(const char *name, int a, int b, int c);
extern int D_0013A0EC;
extern char D_0013D000[];
extern char D_00131FC0[];
extern char D_00137258[], D_00137270[], D_00137290[], D_001372B0[], D_001372D8[];
extern char D_001372E8[], D_00137300[], D_00137328[], D_00137340[], D_00137360[];
extern char D_00137380[], D_001373B8[], D_001373C8[];
extern char D_0013A0F0[], D_0013A0F8[], D_0013A100[], D_0013A108[], D_0013A110[];

/* The nops are in the Original source (Sony hang-loop idiom); an empty while (1) would compile to a bare branch. */
#define HANG()                       \
    while (1) {                      \
        __asm__ volatile("nop");     \
        __asm__ volatile("nop");     \
        __asm__ volatile("nop");     \
        __asm__ volatile("nop");     \
        __asm__ volatile("nop");     \
    }

void *LoaderSysInitTCP(void)
{
    char name[0x80];
    char addr[0x80];
    int mode;

    if (D_0013A0EC) {
        return D_0013D000;
    }
    mode = func_00104818();
    func_00104090(mode);
    sceSifMInitRpc(0);
    sceLibnetInitialize(D_0013D000, 0x800, 0x2000, 0x20);
    if (sceLibnetRegisterHandler(D_0013D000, D_0013D000 + 0x40) < 0) {
        printf(D_00137258);
        HANG();
    }
    LoaderSysLoadIopModule(D_00137270, 0, 0);
    LoaderSysLoadIopModule(D_00137290, 0, 0);
    PutString(-0x100, D_001372B0);
    if (mode == 0) {
        if (func_00104668(1, 0)) {
            goto connected;
        }
        PutStringS(0xFF804000, D_001372D8);
        PutString(-0x100, D_001372E8);
        mode = 3;
    }
    if (!func_00104668(0, mode)) {
        PutStringS(0xFF804000, D_001372D8);
        PutString(-0x100, D_00137300);
    }
connected:
    if (sceInetAddress2String(D_0013D000, D_0013D000 + 0x40, addr, 0x80, D_00131FC0)) {
        printf(D_00137328);
        HANG();
    }
    if (sceInetAddress2Name(D_0013D000, D_0013D000 + 0x40, 0, name, 0x80, D_00131FC0, 0, 0)) {
        name[0] = 0;
        printf(D_00137340, addr);
    } else {
        printf(D_00137360, name, addr);
    }
    PutString(-0x100, D_0013A0F0);
    LoaderSysUnloadIopModuleByName(D_0013A0F8, 0, 0, 0);
    LoaderSysUnloadIopModuleByName(D_0013A100, 0, 0, 0);
    PutString(-0x100, D_0013A108);
    PutString(0xFFFF00, D_00137380);
    if (name[0]) {
        PutString(0xFFFF00, D_001373B8);
        PutString(0x40FF8000, D_0013A110, name);
    }
    PutString(0xFFFF00, D_001373C8);
    PutString(0x40FF8000, D_0013A110, addr);
    PutString(0xFFFF00, D_00137380);
    PutStringS(0xFFFF00, D_0013A108);
    D_0013A0EC = 1;
    return D_0013D000;
}
