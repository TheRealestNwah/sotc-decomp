#ifdef NONMATCHING /* 32 diffs (was 44), C 82 words to the Original's 83. Each vertex copy loop's entry test is beqz on the count, where the Original compares count - 1 with a -1 it loads separately. The C is one word short overall, which shifts the tail. The callback branch also sets a0 before a2 where the Original sets a2 first. while (--n != -1) and an asm-opaque counter score 49-58. */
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
            for (i = n - 1; i != -1; i--) {
                v->c = v->b;
                v->d = v->a;
                v++;
            }
        } else {
            int i;
            for (i = n - 1; i != -1; i--) {
                v->c = v->a;
                v->d = v->b;
                v++;
            }
        }
        func_000BBE58(cloth, work, flag, t0, t1);
        if (callback) {
            callback(cloth, work, arg);
        } else {
            func_000BC5C8(cloth, work, 0);
        }
        func_000BC3B0(cloth, work, t0, t1);
    }
    return 1;
}
#endif
