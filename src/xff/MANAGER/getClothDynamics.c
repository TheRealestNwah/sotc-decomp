#ifdef NONMATCHING /* 8 diffs (was 29; two empty asms before the func_000BC5C8 call give the Original's 83 words). Earlier notes at 29, C 82 words: Each vertex copy loop compares against an end variable e = -1, which gives the Original's separate -1 register in the loop. The entry test is still beqz on the count, where the Original compares count - 1 with a -1 it loads separately (an asm-opaque counter or end value scores 35-58). The C is one word short overall, which shifts the tail. The callback branch also sets a0 before a2 where the Original sets a2 first. */
typedef struct { int a; int b; char pad8[8]; int c; int d; } ClothVert;
typedef struct { int pad0; int count; } ClothHeader;
typedef struct { ClothHeader *header; char pad4[8]; ClothVert *verts; char pad10[0x70]; unsigned char flip; } Cloth;
typedef void (*ClothCallback)(Cloth *, void *, void *);
extern void func_000BBE58(Cloth *, void *, int, float, float);
extern void func_000BC5C8(Cloth *, void *, int);
extern void func_000BC3B0(Cloth *, void *, float, float);

int getClothDynamics(Cloth *cloth, void *work, int flag, ClothCallback callback, void *arg, float t0, float t1)
{
    if (t0 != 0.0f) {
        ClothVert *v = cloth->verts;
        int n = cloth->header->count;
        if ((cloth->flip = (cloth->flip + 1) & 1) != 0) {
            int i;
            int e;
            for (i = n - 1, e = -1; i != e; i--) {
                v->c = v->b;
                v->d = v->a;
                v++;
            }
        } else {
            int i;
            int e;
            for (i = n - 1, e = -1; i != e; i--) {
                v->c = v->a;
                v->d = v->b;
                v++;
            }
        }
        func_000BBE58(cloth, work, flag, t0, t1);
        if (callback) {
            callback(cloth, work, arg);
        } else {
            __asm__("");
            __asm__("");
            func_000BC5C8(cloth, work, 0);
        }
        func_000BC3B0(cloth, work, t0, t1);
    }
    return 1;
}
#endif
