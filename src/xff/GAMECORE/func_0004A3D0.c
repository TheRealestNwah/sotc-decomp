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

#define ROW_SIZE ((GetMeshClass(a1)->cols << 6) + 0x10)

static inline char *cell(int a1, int pass, int r, int c)
{
    int off = c * 0x40;

    return (char *)(off + (int)GetMeshClass(a1)->tbl[pass]) + r * ROW_SIZE;
}

/* Sets up both row tables of a ribbon mesh: v is the row, u alternates between the columns, and the normal is +z. */
static void func_0004A3D0(int unused, int a1, int a2)
{
    union { float f[4]; s128 q; } col = { { 255.0f, 255.0f, 255.0f, 127.0f } };
    int pass, r, c;
    Mesh *m = GetMeshClass(a1);

    for (pass = 0; pass < 2; pass++) {
        for (r = 0; r < m->rows; r++) {
            for (c = 0; c < m->cols; c++) {
                if (c == 0 && a2 == 0) {
                    *(float *)(cell(a1, pass, r, c) + 0xD0) = (float)r;
                    *(float *)(cell(a1, pass, r, c) + 0xD4) = 0.0f;
                    *(float *)(cell(a1, pass, r, c) + 0xD8) = 1.0f;
                    *(float *)(cell(a1, pass, r, c) + 0xDC) = 0.0f;
                } else {
                    *(float *)(cell(a1, pass, r, c) + 0xD0) = (float)r;
                    *(float *)(cell(a1, pass, r, c) + 0xD4) = 0.99f - (float)((c + a2) % 2) * 0.5f;
                    *(float *)(cell(a1, pass, r, c) + 0xD8) = 1.0f;
                    *(float *)(cell(a1, pass, r, c) + 0xDC) = 0.0f;
                }
                *(s128 *)(cell(a1, pass, r, c) + 0xE0) = col.q;
                *(s128 *)(cell(a1, pass, r, c) + 0xC0) = ZUnitVector;
            }
        }
    }
}
