/* Parked attempt: 13 words differ. Reading the state before choosing the
   format puts its load in the type branch's delay slot as in the Original, and
   storing state before addr in each case 8 branch lets gcc merge the addr
   store. Left: the base = 0 store and the numSections load swap at the top;
   the type is loaded into v1 (the state pin takes v0); the shared print tail
   computes the name index before loading strtab; and the last base reload and
   the final sum use v0/v1 the other way round. */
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
    int q;
    register int st asm("$2");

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
                    st = sec->state;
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
                    q = allocHigh(sec->size);
                    sec->state = 2;
                    sec->addr = q;
                } else {
                    q = alloc(sec->size, sec->align);
                    sec->state = 1;
                    sec->addr = q;
                }
                memset((void *)sec->addr, 0, sec->size);
                if (print) {
                    fmt = D_00136288;
                    st = sec->state;
                print:
                    print(fmt, info->strtab + *names, sec->addr, sec->size,
                          D_00131CC0[st]);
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
