/* Parked attempt: about 14 instructions differ. Pinning info, print and names
   to the Original's callee-saved registers fixes the allocation, and the
   do/while (0) around the two field loads moves them past the base = 0 store
   as in the Original. What is left is scheduling: the format pointer lui in
   the print block and the order of the final sum's loads. */
#ifdef NONMATCHING
struct Section {
    int addr;
    int data;
    int size;
    int align;
    unsigned int type;
    int flag;
    int state;
    int unk1C;
};

struct ElfInfo {
    char unk0[0x10];
    int entry;
    char unk14[0x1C];
    struct Section *sections;
    char unk34[0xC];
    int numSections;
    int *names;
    char *strtab;
    int entryOffset;
};

extern void *memcpy(void *dst, const void *src, unsigned int n);
extern void *memset(void *dst, int c, unsigned int n);
extern char D_00136218[];
extern char D_00136230[];
extern char D_00136258[];
extern char D_00136288[];
extern char *D_00131CC0[];
typedef int (*PrintFn)(const char *, ...);

void DecodeSection(struct ElfInfo *info_, int (*alloc)(int size, int align),
                   int (*allocHigh)(int size), int (*print_)(const char *format, ...))
{
    register struct ElfInfo *info asm("$18");
    register PrintFn print asm("$17");
    struct Section *sec;
    register int *names asm("$19");
    int high;
    int i;
    volatile int base;
    char *fmt;
    int p;

    info = info_;
    print = print_;
    high = 2;
    sec = info->sections + 1;
    base = 0;
    do {
        i = info->numSections;
        names = info->names;
    } while (0);
    if (print) {
        print(D_00136218);
    }
    for (i -= 2; i != -1; i--, sec++, names++) {
        sec->state = 0;
        if (sec->size != 0) {
            switch (sec->type) {
            case 1:
            case 0x7FFFF420:
                if (sec->flag) {
                    sec->addr = (p = allocHigh(sec->size));
                    memcpy((void *)p, (void *)sec->data, sec->size);
                    sec->state = high;
                } else if ((sec->data & (sec->align - 1)) != 0) {
                    sec->addr = (p = alloc(sec->size, sec->align));
                    memcpy((void *)p, (void *)sec->data, sec->size);
                    sec->state = 1;
                } else {
                    sec->addr = sec->data;
                }
                if (print) {
                    if (sec->type == 1) {
                        fmt = D_00136230;
                    } else {
                        fmt = D_00136258;
                    }
                    goto print;
                }
                break;

            case 8:
                if (sec->flag) {
                    sec->addr = allocHigh(sec->size);
                    sec->state = 2;
                } else {
                    sec->addr = alloc(sec->size, sec->align);
                    sec->state = 1;
                }
                memset((void *)sec->addr, 0, sec->size);
                if (print) {
                    fmt = D_00136288;
                print:
                    print(fmt, info->strtab + *names, sec->addr, sec->size,
                          D_00131CC0[sec->state]);
                }
                break;
            }
        } else {
            sec->addr = 0;
        }
        if (base == 0) {
            base = sec->addr;
        }
    }

    info->entry = info->entryOffset;
    info->entry += base;
}
#endif
