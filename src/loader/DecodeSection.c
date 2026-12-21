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

#define PRINT(fmt) print(fmt, info->strtab + *names, sec->addr, sec->size, D_00131CC0[sec->state])
void DecodeSection(struct ElfInfo *info, int (*alloc)(int size, int align),
                   int (*allocHigh)(int size), int (*print)(const char *format, ...))
{
    struct Section *sec;
    int *names;
    int i;
    int base[1]; /* lives on the stack in the Original and is reloaded after every call; a volatile int orders the stores differently */
    int p;
    int q;

    sec = &info->sections[1];
    base[0] = 0;
    i = info->numSections;
    names = info->names;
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
                    sec->state = 2;
                } else if ((sec->data & (sec->align - 1)) != 0) {
                    sec->addr = (p = alloc(sec->size, sec->align));
                    memcpy((void *)p, (void *)sec->data, sec->size);
                    sec->state = 1;
                } else {
                    sec->addr = sec->data;
                }
                if (print) {
                    if (sec->type == 1) {
                        PRINT(D_00136230);
                    } else {
                        PRINT(D_00136258);
                    }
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
                    PRINT(D_00136288);
                }
                break;
            }
        } else {
            sec->addr = 0;
        }
        if (base[0] == 0) {
            base[0] = sec->addr;
        }
    }

    info->entry = base[0] + info->entryOffset;
}
