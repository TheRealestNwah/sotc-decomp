typedef struct {
    unsigned int lsn;
    int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
} CdFile;

typedef struct {
    char pad0[0x10];
    int (*entry)(void *);
} XffHead;

typedef struct {
    char pad0[0x1C];
    XffHead *head;
} Module;

extern int iosDefaultPadData;
extern char RO_00042A10[];
extern char RO_00042A18[];
extern char RO_00042A40[];
extern char RO_00042AC8[];
extern char RO_00042AE0[];
extern char RO_00042AF8[];
extern char rootPtn[];
extern int strncmp(const char *, const char *, int);
extern char *strstr(const char *, const char *);
extern int sceCdSearchFile(CdFile *, const char *);
extern void iosJumpRecoverPoint(void *, ...);
extern int iosLoaderGetFileSizeName(char *);
extern Module *func_00008BB0(char *, int, void *);
extern void isysLaunchModule(Module *);
extern void FlushCache(int);
extern void LoaderSysHookPoint(void);

static inline Module *readE(char *name, void *arg, CdFile *fp) {
    Module *result = 0;

    if (strncmp(name, RO_00042A40, 7) == 0) {
        char *path = strstr(name, RO_00042A10) + 1;
        if (sceCdSearchFile(fp, path) == 0) {
            iosJumpRecoverPoint(RO_00042A18, path);
        }
        if (fp->size >= 0) {
            result = func_00008BB0(name, fp->size, arg);
        }
    } else {
        int n = iosLoaderGetFileSizeName(name);

        if (n >= 0) {
            result = func_00008BB0(name, n, arg);
            goto end;
        }
    }
end:
    return result;
}

static inline Module *readA(char *name, void *arg, CdFile *fp) {
    Module *r;
    if (strncmp(name, RO_00042A40, 7) == 0) {
        char *path = strstr(name, RO_00042A10) + 1;
        if (sceCdSearchFile(fp, path) == 0) {
            iosJumpRecoverPoint(RO_00042A18, path);
        }
        r = 0;
        if (fp->size >= 0)
            r = func_00008BB0(name, fp->size, arg);
    } else {
        register int n asm("$5") = iosLoaderGetFileSizeName(name);
        r = 0;
        if (n >= 0)
            r = func_00008BB0(name, n, arg);
    }
    return r;
}
static inline void launch(Module *m) {
    int (*entry)(void *);

    isysLaunchModule(m);
    entry = m->head->entry;
    FlushCache(0);
    FlushCache(2);
    entry(m);
}

/* Loads and launches three E modules. The helpers share the caller's one CdFile, as the
   Original's 0x60 frame has a single CdFile; readE is readEModule's body (its calls
   cross-jump), readA a variant whose two calls don't. */
int IosCdvdManagerSimulation(void) {
    Module *m;
    CdFile file;

    if ((iosDefaultPadData & 0x900) != 0x900) {
        m = readA(RO_00042AC8, rootPtn, &file);
        if (m == 0)
            return 0;
        launch(m);
        m = readE(RO_00042AE0, rootPtn, &file);
        if (m == 0)
            return 0;
        LoaderSysHookPoint();
        launch(m);
    } else {
        m = readE(RO_00042AF8, rootPtn, &file);
        if (m == 0)
            return 0;
        launch(m);
    }
    return 1;
}
