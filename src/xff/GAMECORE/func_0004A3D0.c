/* Parked attempt: 2 diffs (was 171), same size, built with -fno-strict-aliasing only (no -fno-gcse) and no register pins. The mesh holds two row tables, each cell address is rebuilt through GetMeshClass, the colour is a local initialised from .rodata, and the column loop is an explicit guarded do/while with its own byte offset. Remaining: the Original sets up the row-table offset copy ($s2) before the zeroed byte offset ($s4) in the loop preheader; ours has them the other way round. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    char *tbl[2];
    int rows;
    int cols;
} Mesh;
typedef struct {
    float f[4];
} Color __attribute__((aligned(16)));

extern Mesh *GetMeshClass(int);
extern s128 ZUnitVector;

#define PITCH ((GetMeshClass(a1)->cols << 6) + 0x10)
#define CELL0 (GetMeshClass(a1)->tbl[pass] + r * PITCH)
#define CELLB ((char *)(cb + (int)GetMeshClass(a1)->tbl[pass]) + r * PITCH)

void func_0004A3D0(int unused, int a1, int a2)
{
    union { float f[4]; s128 q; } col = { { 255.0f, 255.0f, 255.0f, 127.0f } };
    int pass, r, c, cb;
    Mesh *m = GetMeshClass(a1);

    for (pass = 0; pass < 2; pass++) {
        for (r = 0; r < m->rows; r++) {
            c = 0;
            if (c < m->cols) {
                cb = 0;
                do {
                if (c == 0 && a2 == 0) {
                    *(float *)(CELL0 + 0xD0) = (float)r;
                    *(float *)(CELL0 + 0xD4) = 0.0f;
                    *(float *)(CELL0 + 0xD8) = 1.0f;
                    *(float *)(CELL0 + 0xDC) = 0.0f;
                } else {
                    *(float *)(CELLB + 0xD0) = (float)r;
                    *(float *)(CELLB + 0xD4) = 0.99f - (float)((c + a2) % 2) * 0.5f;
                    *(float *)(CELLB + 0xD8) = 1.0f;
                    *(float *)(CELLB + 0xDC) = 0.0f;
                }
                *(s128 *)(CELLB + 0xE0) = col.q;
                *(s128 *)(CELLB + 0xC0) = ZUnitVector;
                    c++;
                    cb += 0x40;
                } while (c < m->cols);
            }
        }
    }
}
#endif
