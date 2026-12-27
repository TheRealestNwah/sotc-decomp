/*
 * The Loader routines Game code calls (LoaderSys*), for the Native port. The
 * port has no Loader: it starts the modules itself (main.c), so these cover
 * only what Game code asks of it at run time.
 */
#include "lowmem.h"
#include "module_data.h"
#include "sdk_fileio.h"
#include "sdk_sif.h"

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

struct PortExport {
    const char *name;
    const void *address;
};
extern const struct PortExport port_exports[]; /* tools/port_link.py */
extern int MakeStrHashValue(const char *name);
extern void AddStrHashKey(void *hash, void *key);

/* The Original's heap ends below the main thread's stack. */
#define HEAP_END 0x03FE0000u

/* What KERNEL compares its own version against. */
char __loader_version_id__[] = "sotc port";

/* The Loader's newlib reentrancy structure, of which Game code reads only the
 * random number state (rand, srand), seeded to 1 as newlib does. */
static struct {
    char pad[0xA8];
    unsigned long long rand_next;
} reent = {.rand_next = 1};
void *_impure_ptr = &reent;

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

/* The Loader's two pads (struct PadSys). */
char D_0013D840[2][0x140];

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

/* Imports the data files define (tools/port_link.py). The Original's code holds
 * DldSysUndefSymbol until a file defines the name, then its module loader
 * patches the code. So does the port: it records every place that holds an
 * import's stand-in address, and writes the value there. */
#define IMPORT_SLOT 0x1000u

extern unsigned char port_imports[];
extern const char *const port_import_names[];
extern int DldSysUndefSymbol;
extern int isysSearchSymbol(int *out, int hash);

struct ImportSite {
    uint32_t *at;
    uint32_t import;
    int32_t addend;
};

static struct ImportSite *sites;
static size_t site_count, site_max, import_count;
static uint32_t *import_values;

static void add_site(uint32_t *at)
{
    uint32_t offset;

    memcpy(&offset, at, 4);
    offset -= (uint32_t)(uintptr_t)port_imports;
    if (offset >= import_count * IMPORT_SLOT)
        return;
    if (site_count == site_max) {
        site_max = site_max ? site_max * 2 : 4096;
        sites = realloc(sites, site_max * sizeof(*sites));
        if (!sites) {
            fputs("port: out of memory\n", stderr);
            exit(1);
        }
    }
    sites[site_count].at = at;
    sites[site_count].import = offset / IMPORT_SLOT;
    sites[site_count].addend = (int32_t)(offset % IMPORT_SLOT) - (int32_t)(IMPORT_SLOT / 2);
    site_count++;
}

/* The sites in the program itself, from its base relocations, and in the
 * modules' data, from their maps. Call once, after loading the data. */
void port_find_import_sites(const ModuleData *const *modules, int count)
{
    unsigned char *base = (unsigned char *)GetModuleHandleA(NULL);
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(base + ((IMAGE_DOS_HEADER *)base)->e_lfanew);
    IMAGE_DATA_DIRECTORY dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
    unsigned char *p = base + dir.VirtualAddress, *end = p + dir.Size;
    IMAGE_SECTION_HEADER *section = IMAGE_FIRST_SECTION(nt);
    DWORD old;

    while (port_import_names[import_count])
        import_count++;
    if (!dir.Size) {
        fputs("port: the program has no relocations to find its imports with\n", stderr);
        exit(1);
    }
    while (p < end) {
        IMAGE_BASE_RELOCATION *block = (IMAGE_BASE_RELOCATION *)p;
        WORD *entry = (WORD *)(block + 1);

        for (; (unsigned char *)entry < p + block->SizeOfBlock; entry++)
            if (*entry >> 12 == IMAGE_REL_BASED_HIGHLOW)
                add_site((uint32_t *)(base + block->VirtualAddress + (*entry & 0xFFF)));
        p += block->SizeOfBlock;
    }
    for (int m = 0; m < count; m++)
        for (uint32_t i = 0; i < modules[m]->reloc_count; i++) {
            const ModuleReloc *r = &modules[m]->relocs[i];
            if (r->target == MODULE_FUNCTION)
                add_site((uint32_t *)(modules[m]->sections[r->section].block + r->offset));
        }
    /* shortcut: code and constants stay writable, rather than unprotected around each patch */
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++)
        if (!(section[i].Characteristics & IMAGE_SCN_MEM_WRITE))
            VirtualProtect(base + section[i].VirtualAddress, section[i].Misc.VirtualSize, PAGE_EXECUTE_READWRITE, &old);
    import_values = calloc(import_count + 1, sizeof(*import_values));
}

/* Called where the Original resolves a module's imports. */
void port_resolve_imports(void)
{
    static int started;
    int changed = !started;

    for (size_t i = 0; i < import_count; i++) {
        int value;
        if (!isysSearchSymbol(&value, MakeStrHashValue(port_import_names[i])))
            value = DldSysUndefSymbol;
        if (import_values[i] != (uint32_t)value) {
            import_values[i] = (uint32_t)value;
            changed = 1;
        }
    }
    if (!changed)
        return;
    started = 1;
    for (size_t i = 0; i < site_count; i++) {
        uint32_t value = import_values[sites[i].import] + (uint32_t)sites[i].addend;
        memcpy(sites[i].at, &value, 4);
    }
}

/* For --drive's peek: an import's current value by name, and the name behind a value. */
uint32_t port_import_value(const char *name)
{
    for (size_t i = 0; i < import_count; i++)
        if (!strcmp(port_import_names[i], name))
            return import_values[i];
    return 0;
}

const char *port_import_name(uint32_t value)
{
    for (size_t i = 0; i < import_count; i++)
        if (import_values[i] == value && value != (uint32_t)DldSysUndefSymbol)
            return port_import_names[i];
    return NULL;
}

/* The Loader's in-memory log, printed straight out. */
int memprintf(const char *format, ...)
{
    va_list ap;
    int n;

    va_start(ap, format);
    n = vprintf(format, ap);
    va_end(ap);
    return n;
}

void initmemprintf(void) {}

/* The 64-bit helpers the GNU-target Game code calls (CMakeLists.txt); here
 * each is the same operation in the MSVC target's terms. */
long long __divdi3(long long a, long long b) { return a / b; }
long long __moddi3(long long a, long long b) { return a % b; }
unsigned long long __udivdi3(unsigned long long a, unsigned long long b) { return a / b; }
unsigned long long __umoddi3(unsigned long long a, unsigned long long b) { return a % b; }
double __floatdidf(long long a) { return (double)a; }
float __floatdisf(long long a) { return (float)a; }
double __floatundidf(unsigned long long a) { return (double)a; }
float __floatundisf(unsigned long long a) { return (float)a; }
long long __fixdfdi(double a) { return (long long)a; }
long long __fixsfdi(float a) { return (long long)a; }
unsigned long long __fixunsdfdi(double a) { return (unsigned long long)a; }
unsigned long long __fixunssfdi(float a) { return (unsigned long long)a; }

/* newlib's validate_structure, the static of its mktime that the matching
 * work identified as an SDK routine (config/sdk_routines.txt): brings the
 * fields of a struct tm into range. tm is {sec, min, hour, mday, mon, year}. */
void func_00030460(int *tm)
{
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    static const int range[3] = {60, 60, 24};

    for (int i = 0; i < 3; i++) { /* carry seconds, minutes, hours upwards */
        int carry = tm[i] / range[i];

        tm[i] %= range[i];
        if (tm[i] < 0)
            tm[i] += range[i], carry--;
        tm[i + 1] += carry;
    }
    for (;;) {
        int year, length;

        tm[5] += tm[4] / 12;
        tm[4] %= 12;
        if (tm[4] < 0)
            tm[4] += 12, tm[5]--;
        year = tm[5] + 1900;
        length = days[tm[4]] + (tm[4] == 1 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
        if (tm[3] > length) {
            tm[3] -= length;
            tm[4]++;
        } else if (tm[3] < 1) {
            int previous = (tm[4] + 11) % 12;

            year = previous == 11 ? year - 1 : year;
            tm[3] += days[previous] + (previous == 1 && year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
            tm[4]--;
        } else {
            break;
        }
    }
}

/* The stack protector of the Game code (CMakeLists.txt). */
unsigned int __stack_chk_guard = 0x595E9FBD;

void __stack_chk_fail(void)
{
    fputs("port: a Game function overwrote its stack frame\n", stderr);
    __builtin_trap();
}

/* libgcc's soft-double helpers: the EE has no double unit and passes a double
 * as a 64-bit integer. Each takes and returns what Game code declares it with
 * (dpmul and dpdiv as doubles, the rest as their bits). */
static double as_double(long long bits)
{
    double d;

    memcpy(&d, &bits, sizeof(d));
    return d;
}

static long long as_bits(double d)
{
    long long bits;

    memcpy(&bits, &d, sizeof(bits));
    return bits;
}

long long litodp(long long a) { return as_bits((double)a); }
long long fptodp(float a) { return as_bits((double)a); }
long long dpadd(long long a, long long b) { return as_bits(as_double(a) + as_double(b)); }
double dpmul(double a, double b) { return a * b; }
double dpdiv(double a, double b) { return a / b; }
int dptoli(long long a) { return (int)as_double(a); }

int dpcmp(long long a, long long b)
{
    double x = as_double(a), y = as_double(b);

    return x < y ? -1 : x != y; /* unordered compares as greater */
}
