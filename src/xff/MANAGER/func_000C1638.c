/* func_000C1638 (needs -fno-strict-aliasing, set for this file in
 * config/ee_cflags.json). ClipCollisionDirect takes its 16-byte vector by
 * value (EABI passes it as a pointer to a stack copy), built with a brace
 * initializer; the damage-letter vector is a separate local in the inner
 * block, so it reuses the initializer's stack slot. */
extern int DldSysUndefSymbol;
extern int D_001370D4;
extern int D_001370DC;
extern int info[];
typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; char padC[4]; char *data; } DldTable;
static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
}
typedef int s128 __attribute__((mode(TI)));
typedef union { float f[4]; s128 q; } Vec4;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4;
extern char *GetLayoutClass(int);
extern int ClipCollisionDirect(void *, int, V4, int);
extern void SendDamageLetter(int, int, void *, Vec4 *);

static void func_000C1638(char *a0, char *a1)
{
    char out[0x50];

    if (D_001370DC != 0) {
        if (*(int *)(a1 + 0xD8) != 0) {
            if (dldElement((int *)(*(char **)(a1 + 0xD8) + 0x44)) != 0) {
                V4 v = { *(float *)(a0 + 0x98), *(float *)(a0 + 0x9C), *(float *)(a0 + 0xA0), 1.0f };
                if (ClipCollisionDirect(out, *(int *)(GetLayoutClass(D_001370DC) + 0x134), v, D_001370D4) == 0) {
                    Vec4 w;
                    w.q = *(s128 *)a0;
                    w.f[3] = *(float *)(a0 + 0x4C);
                    SendDamageLetter(0, info[2], dldElement((int *)(*(char **)(a1 + 0xD8) + 0x44)), &w);
                }
            }
        }
    }
}
