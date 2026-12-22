/* The file is initLightObj2.c because InitLightObj.c already exists, and Windows file names ignore
 * case. */
typedef union { float f[4]; int i[4]; } __attribute__((aligned(16))) Vec4;
typedef struct {
    char *name;
    int one;
    char pad8[0x4C - 0x8];
    int b5;
    float b6;
    int b9;
    char pad58[0x7C - 0x58];
} LightBase;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct {
    LightBase base;
    int kind;
    V4 first;
    V4 second;
    float param0;
    float param1;
} LightDefinition;
typedef struct { int x0; int kind; float first[3]; float second[3]; float param0; float param1; } LightArgs;
typedef struct { char pad0[0x14]; int x14; float x18; char pad1C[8]; int x24; } LightSpec;

extern char RO_0013FD30[];
extern void CreateLightObj(void *, int, LightDefinition);

void initLightObj(void *heap, LightArgs *a, LightSpec *b)
{
    LightDefinition d = { { name: RO_0013FD30, one: 1, b5: b->x14, b6: b->x18, b9: b->x24 }, a->kind, { a->first[0], a->first[1], a->first[2], 0.0f }, { a->second[0], a->second[1], a->second[2], 0.0f }, a->param0, a->param1 };

    CreateLightObj(heap, 0x10, d);
}
