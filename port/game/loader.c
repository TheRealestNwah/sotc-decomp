/*
 * The Loader routines Game code calls (LoaderSys*), for the Native port. The
 * port has no Loader: it starts the modules itself (main.c), so these cover
 * only what Game code asks of it at run time.
 */
#include "lowmem.h"
#include "sdk_fileio.h"
#include "sdk_sif.h"

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

struct PortExport {
    const char *name;
    const void *address;
};
extern const struct PortExport port_exports[]; /* tools/port_link.py */
extern int MakeStrHashValue(const char *name);
extern void AddStrHashKey(void *hash, void *key);

/* The Original's heap ends below the main thread's stack. */
#define HEAP_END 0x01FE0000u

/* What KERNEL compares its own version against. */
char __loader_version_id__[] = "sotc port";

/* kernel/ioskernel.h's MemoryInfo, as the words the Loader fills. */
int LoaderSysGetMemoryInfo(uint32_t *info)
{
    info[6] = lowmem_init(); /* heap start */
    info[7] = HEAP_END;
    return 1;
}

int LoaderSysPrintf(const char *format, ...)
{
    va_list ap;
    int n;

    va_start(ap, format);
    n = vprintf(format, ap);
    va_end(ap);
    return n;
}

/* The Original returns to its recovery point, which restarts the game. */
void LoaderSysJumpRecoverPoint(const char *message)
{
    fprintf(stderr, "game: fatal: %s\n", message);
    __builtin_trap();
}

int LoaderSysResetSystem(void)
{
    puts("game: asked for a system reset");
    exit(0);
}

/* The Loader's lists of what to delete before a restart, which the port doesn't do. */
void LoaderSysEntryExternalThreadList(int id) { (void)id; }
void LoaderSysDeleteExternalThreadList(int id) { (void)id; }
void LoaderSysEntryExternalSemaList(int id) { (void)id; }
void LoaderSysDeleteExternalSemaList(int id) { (void)id; }
void LoaderSysEntryExternalIntcHandlerList(int cause, int id) { (void)cause, (void)id; }
void LoaderSysDeleteExternalIntcHandlerList(int cause, int id) { (void)cause, (void)id; }
void LoaderSysEntryExternalIopMemoryList(void *p) { (void)p; }
void LoaderSysDeleteExternalIopMemoryList(void *p) { (void)p; }

/* As booted from the disc. */
int LoaderSysCheckCDBootMode(void) { return 2; }

/* No power button: the window closing ends the program. */
void LoaderSysSetPowerOffCallBackFunc(void *func) { (void)func; }

char *LoaderSysGetBootArg(void)
{
    static char arg[16];
    return arg;
}

/* The Loader's file and IOP calls are thin wrappers over the SDK's. */
int LoaderSysFOpen(const char *name, int flags) { return sceOpen(name, flags); }
int LoaderSysFClose(int fd) { return sceClose(fd); }
int LoaderSysFRead(int fd, void *buf, int size) { return sceRead(fd, buf, size); }
int LoaderSysFWrite(int fd, const void *buf, int size) { return sceWrite(fd, buf, size); }
int LoaderSysFSeek(int fd, int offset, int whence) { return sceLseek(fd, offset, whence); }
long long LoaderSysFSeek64(int fd, long long offset, int whence) { return sceLseek64(fd, offset, whence); }
int LoaderSysGetstat(const char *name, struct sce_stat *stat) { return sceGetstat(name, stat); }
int LoaderSysChstat(const char *name, const struct sce_stat *stat, unsigned int mask) { return sceChstat(name, stat, mask); }
int LoaderSysMkdir(const char *name, int mode) { return sceMkdir(name, mode); }
int LoaderSysRmdir(const char *name) { return sceRmdir(name); }
int LoaderSysRemove(const char *name) { return sceRemove(name); }
void LoaderSysFlushPrint(void) {}
void LoaderSysHookPoint(void) {}

int LoaderSysLoadIopModule(const char *path, int args_len, const char *args)
{
    return sceSifLoadModule(path, args_len, args) < 0 ? -1 : 0;
}

/* The buffer's module never runs (ADR 0011), so only its name matters. */
int LoaderSysLoadIopModuleFromEEBuffer(const char *name, void *buf, int size, int args_len, const char *args)
{
    (void)size;
    if (name && sceSifSearchModuleByName(name) >= 0)
        return 0;
    return sceSifLoadModuleBuffer(buf, args_len, args);
}

void LoaderSysRebootIop(const char *image) { sceSifRebootIop(image); }

int LoaderSysUnloadIopModuleByName(const char *name, int a, int b, int *result)
{
    int id = sceSifSearchModuleByName(name);

    (void)a, (void)b;
    return id < 0 || sceSifStopModule(id, 0, "", result) < 0 ? -1 : sceSifUnloadModule(id);
}

/* No network: the Original only brings it up for its debug host. */
void *LoaderSysInitTCP(void) { return 0; }

/* Run when the Original recovers from a crash, which the port ends on instead. */
void loaderSetResetCallback(void (*callback)(void)) { (void)callback; }

/* The strings the Loader's relocation code prints (it lives in the Loader, not
 * in a Game module). */
char D_00136100[] = "loader: next element %p\n";
char D_00136120[] = "loader: relocation %d has no matching LO16\n";
char D_00136160[] = "loader: unknown relocation type %u at %x\n";
char D_00136218[] = "loader: decoding sections\n";
char D_00136230[] = "loader: %s copied to %x (%x bytes, %s)\n";
char D_00136258[] = "loader: %s at %x (%x bytes, %s)\n";
char D_00136288[] = "loader: %s zeroed at %x (%x bytes, %s)\n";
const char *D_00131CC0[] = {"in place", "allocated", "allocated high"};
int D_00131CB8[1] = {0x32666678}; /* "xff2" */

/* The modules' exported names, which the data files the game loads refer to by
 * hash. The Original's module loader added them to its symbol table `hash`. */
void port_register_exports(void *hash)
{
    /* KERNEL's StrHashKey and the ELF symbol its `b` points at. */
    struct {
        int key;
        void *a, *sym;
        void *next;
    } *keys;
    struct {
        int name;
        const void *value;
        int size, info;
    } *symbols;
    size_t count = 0;

    while (port_exports[count].name)
        count++;
    keys = calloc(count, sizeof(*keys));
    symbols = calloc(count, sizeof(*symbols));
    if (!keys || !symbols) {
        fputs("port: out of memory\n", stderr);
        exit(1);
    }
    for (size_t i = 0; i < count; i++) {
        symbols[i].value = port_exports[i].address;
        keys[i].key = MakeStrHashValue(port_exports[i].name);
        keys[i].sym = &symbols[i];
        AddStrHashKey(hash, &keys[i]);
    }
}
