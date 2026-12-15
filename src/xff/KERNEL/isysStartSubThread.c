typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct {
    int sp, base, a, start, end, size, x18, x1C;
} Env;
typedef unsigned long u64;
typedef union {
    u128 q;
    int w[4];
} Q;
extern int isysWakeupSubThread(unsigned char *);

/* The quadword stores go through a union so the Original's reload of e->end happens,
   with each value widened through a u64 first; sp is pinned to $a2 because sched1
   otherwise moves the 64-bit extension of arg above the e->end load. */
int isysStartSubThread(unsigned char *o, unsigned int arg) {
    Env *e;
    register int sp asm("$6");
    switch (o[8]) {
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
    case 14:
    case 22:
    case 29:
    case 33:
        e = (Env *)(o + 0x20);
        break;
    case 7:
    case 8:
    case 10:
    case 15 ... 21:
    case 23 ... 28:
    case 30 ... 32:
        e = 0;
        break;
    default:
        e = 0;
        break;
    }
    sp = e->end;
    e->end = sp - 0x2C0;
    {
        u64 t = arg;
        ((Q *)(sp - 0x200))->q = t;
    }
    {
        u64 t = (unsigned int)e->base;
        ((Q *)(e->end + 0x270))->q = t;
    }
    e->x1C = 0;
    return isysWakeupSubThread(o);
}