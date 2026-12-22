/* loadCdSeamlessStageFile: loadModule is an inline helper that takes rootPtn as a parameter (the Original sets it up before the allocation loop), each arm has its own p, and the chip flags are the bitfields of the sibling stage-chip functions. */
typedef struct { unsigned int lo : 4; unsigned int hi : 28; } ChipFlags;
typedef struct { int data[2]; ChipFlags flags[2]; char pad10[8]; } ChipRow;
typedef struct { char pad0[8]; int chips; char padC[0x3C]; int width; int height; } MapSize;
extern MapSize D_0017A340;
extern char D_0017A3AC[];
extern int D_0017A3D0;
extern int *D_0017A3D4;
extern char gcGlobalVar[];
extern char rootPtn[];
extern int schedGarbageDisableFlag;
extern void T_0001F8E8();
extern void func_00023450();
extern int createScriptObj(void *, void *, int, int, int, int, int, int);
extern void func_0001F838(int, int);
extern int *iosMallocAlign(void *, int, int);
extern int iosMallocInGarbagePtn(int, int);
extern int isysAddGroupWithLinkParam(int, void *, int, int);
extern int isysCreateModuleObjExisted(int, int, void *, int, int, int, int);
extern int isysGetXffEntryPointPreRelocation(int);
extern int isysResolveOneModuleObj(int);
extern int modelGetWorkSize(int);
extern void sheetFileRead(int, int, int);
extern void sheetWait(void);
extern void vschedSetNextFrameForceGarbage(void);
#define ROW(c) (((ChipRow *)D_0017A340.chips)[c])

static inline int get_chip_no(int x, int y)
{
    if (x < 0 || x >= D_0017A340.width || y < 0 || y >= D_0017A340.height)
        return -1;
    return y * D_0017A340.width + x;
}

static inline int loadModule(int file, int size, void *ptn)
{
    int buf;
    int mod;

    for (;;) {
        buf = iosMallocInGarbagePtn(size, 0x80);
        if (buf != 0)
            break;
        vschedSetNextFrameForceGarbage();
        sheetWait();
    }
    sheetFileRead(file, buf, size);
    mod = isysCreateModuleObjExisted(buf, modelGetWorkSize(isysGetXffEntryPointPreRelocation(buf)), ptn, 1, 0, 1, 0);
    if (mod != 0) {
        isysResolveOneModuleObj(mod);
        isysAddGroupWithLinkParam(mod, D_0017A3AC, 0, 0);
        isysAddGroupWithLinkParam(mod, gcGlobalVar + 0x1CC, 0, 0);
    }
    return mod;
}

int loadCdSeamlessStageFile(int file, int mode, int arg2, int size, int x, int y, int z)
{
    int mod;

    if (mode == 0) {
        int chip = get_chip_no(x, y);
        int *p = iosMallocAlign(rootPtn, 0x10, 0x10);

        p[2] = 5;
        p[0] = z;
        p[1] = chip;
        ROW(chip).flags[z].lo = 4;
        createScriptObj(T_0001F8E8, p, *(int *)(gcGlobalVar + 0x308), 0x1000, 0, 1, 0, 0);
        func_0001F838(x, y);
        return 0;
    }
    mod = loadModule(file, size, rootPtn);
    if (mod != 0) {
        int *p = iosMallocAlign(rootPtn, 0x1C, 4);

        p[0] = mod;
        p[1] = mode;
        p[2] = arg2;
        p[3] = size;
        p[4] = x;
        p[5] = y;
        p[6] = z;
        schedGarbageDisableFlag += 1;
        createScriptObj(func_00023450, p, *(int *)(gcGlobalVar + 0x308), 0x1000, 0, 1, 0, 0);
    } else {
        int chip = get_chip_no(x, y);
        int *p = iosMallocAlign(rootPtn, 0x1C, 0x10);

        p[0] = x;
        p[1] = y;
        p[2] = z;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = (int)D_0017A3D4;
        if (D_0017A3D4 != 0)
            D_0017A3D4[5] = (int)p;
        D_0017A3D0 += 1;
        D_0017A3D4 = p;
        ROW(chip).data[z] = (int)p;
        ROW(chip).flags[z].hi = 0;
        ROW(chip).flags[z].lo = 6;
    }
    return mod;
}
