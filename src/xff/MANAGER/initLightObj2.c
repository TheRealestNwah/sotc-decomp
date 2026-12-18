/* Parked: 16 diffs (19 before kind was pinned to $a0; was 23; reading a[1] into a local right after the b[5] store, a permuter find, fixes the early load order). Earlier: 23 diffs (was 56). Named struct fields replace the char * writes, which removes the extra copy pointer. Left: the float load/store order and the first.f[3] = 0 store. Earlier notes: Parked: 56 diffs. Struct-by-value argument; the original copies the 0xB0-byte local straight into the argument area (no separate copy local) and stores the fields in a different order. File is initLightObj2.c because InitLightObj.c already exists (case-insensitive file names). */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct {
    char *name;
    int one;
    char pad8[0x4C - 0x8];
    int b5;
    float b6;
    int b9;
    char pad58[0x7C - 0x58];
    int kind;
    Vec4 first;
    Vec4 second;
    float param0;
    float param1;
} LightDefinition;

extern char RO_0013FD30[];
extern void CreateLightObj(void *, int, LightDefinition);
extern void *memset(void *, int, unsigned int);

#ifdef NONMATCHING
void initLightObj(void *heap, int *a, int *b)
{
    LightDefinition e;
    LightDefinition d;
    register int kind asm("$4");

    memset(&d, 0, 0x7C);
    d.name = RO_0013FD30;
    d.one = 1;
    d.b5 = b[5];
    kind = a[1];
    d.b6 = ((float *)b)[6];
    d.b9 = b[9];
    d.kind = kind;
    d.first.f[0] = ((float *)a)[2];
    d.first.f[1] = ((float *)a)[3];
    d.first.f[2] = ((float *)a)[4];
    d.first.f[3] = 0;
    d.second.f[0] = ((float *)a)[5];
    d.second.f[1] = ((float *)a)[6];
    d.second.f[2] = ((float *)a)[7];
    d.param0 = ((float *)a)[8];
    d.param1 = ((float *)a)[9];
    d.second.f[3] = 0;
    e = d;
    CreateLightObj(heap, 0x10, e);
}
#else
extern void initLightObj(void *, int *, int *);
#endif
