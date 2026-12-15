/* Parked attempt: 5 differing words, try_compilers -O2 -G0 -fno-strict-aliasing (53 without).
 * Static ADPCM stream position lookup: maps base + a1 against the current segment's end.
 * When a seek callback exists and the position crosses the boundary, it asks the callback
 * to prefetch, advances the 5-bit cur bitfield to the next non-empty slot (12 slots at
 * 0xC) and resolves its entry in SH_AdpcmFileDEFAULT. Otherwise it computes the position
 * inside the current segment.
 * The word at 0x3C is unsigned int bitfields in an 8-byte aligned struct, so gcc accesses
 * them with ld/sd 0x38 as the Original does. The slot search breaks out of a while (1)
 * loop so the mask and address loads hoist out of it. cur stays an address-taken local
 * passed to the callback. (108 -> 5)
 * Left: the ld of 0x38 before the loop lands in v1 where the Original uses v0.
 */
#ifdef NONMATCHING
extern int DldSysUndefSymbol;
extern char B_0014E898[];

typedef struct Seg {
    char pad0[0xC];
    int preload;
    int addr;
    int end;
} Seg;

typedef struct Res {
    char pad0[0x10];
    Seg *seg;
} Res;

typedef struct File {
    char pad0[0x10];
    Res *res;
} File;

extern File SH_AdpcmFileDEFAULT;

typedef int (*SeekFn)(unsigned int, int, void *, int *, int);

typedef struct Adpcm {
    int active;
    int f4;
    int f8;
    int slot[12];
    unsigned int b32 : 8;
    unsigned int loop : 1;
    unsigned int cur : 5;
    unsigned int rest : 18;
    char pad40[0x7C - 0x40];
    SeekFn seek;
    int user;
    char pad84[0x274 - 0x84];
    Res *res;
    int base;
} __attribute__((aligned(8))) Adpcm;

static void func_000DB530(Adpcm *o, int a1, int *out1, int *out2, int *out3)
{
    int base = o->base;
    SeekFn fn = o->seek;
    Res *res = o->res;
    int pos = base + a1;
    Seg *seg;
    int lo;

    if (fn != 0) {
        unsigned int index = (unsigned int)(B_0014E898 - (char *)o) / 0x560u;
        int cur;

        seg = res->seg;
        lo = seg->end;
        if (base < lo && !(pos < lo)) {
            File *file;
            Res *e;

            fn(index, lo, &o->f4, &cur, o->user);
            cur = o->cur + 1;
            while (1) {
                if (cur >= 12)
                    cur = 0;
                if (o->slot[cur] != 0) {
                    o->cur = cur;
                    file = DldSysUndefSymbol == (int)&SH_AdpcmFileDEFAULT ? 0 : &SH_AdpcmFileDEFAULT;
                    e = file->res; e += o->slot[cur];
                    break;
                }
                cur++;
            }
            if (e == o->res) {
                *out3 = e->seg->addr + (pos - lo);
                *out1 = pos - o->base;
            } else {
                *out3 = e->seg->addr;
                *out1 = lo - o->base;
            }
            *out2 = (int)e;
            return;
        }
    }
    seg = res->seg;
    {
        int end = seg->end;
        if (base < end && !(pos < end)) {
            *out1 = pos - base;
            *out3 = seg->addr + (pos - end);
            *out2 = (int)o->res;
            if (seg->preload == 0) {
                o->loop = 1;
            }
        } else {
            *out1 = a1;
            *out2 = (int)o->res;
            *out3 = o->base + a1;
        }
    }
}
#endif
