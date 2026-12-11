/* Parked: 171 diffs with per-file -fno-gcse (was 182), same size (229 words). Fresh re-draft: the function takes three arguments (the first, in $a0, is unused; a1/a2 arrive in $a1/$a2), GetMeshClass takes one argument (the old draft passed the pair's low word; the ld/sd of RO_0017D210 is just the 16-byte copy to sp+0), and the pair is copied high word first. Body structure now lines up. The 16-byte pair is copied as one struct (high word first, as in the Original), each row keeps a copy of the row-table offset (o, in $s2), and the arguments, mesh, offset, row, column and cell offset are pinned to the Original registers. Remaining: gcc starts pass at 1 (the Original stores 0 and increments on the stack), and the float row value and the 1.0 constant are set up before the column-count test instead of after it. */
#ifdef NONMATCHING
typedef int Vec4 __attribute__((mode(TI)));
typedef struct {
    char pad0[8];
    int rows;
    int cols;
} Mesh;

typedef struct {
    long lo;
    long hi;
} Pair;

extern Mesh *GetMeshClass(int);
extern Pair RO_0017D210;
extern Vec4 ZUnitVector;

#define MESH(a) ((char *)GetMeshClass(a))
#define ROWS(a) (*(char **)(MESH(a) + o))
#define PITCH(a) ((GetMeshClass(a)->cols << 6) + 0x10)
#define CELL(a, r, c) (ROWS(a) + (r) * PITCH(a) + (c))

void func_0004A3D0(int unused, int a1_, int a2_)
{
    register int a1 asm("$17") = a1_;
    register int a2 asm("$23") = a2_;
    Pair v;
    register Mesh *m asm("$22");
    int pass = 0;
    register int off asm("$30") = 0;

    v = RO_0017D210;
    m = GetMeshClass(a1);

    do {
        register int r asm("$19");
        for (r = 0; r < m->rows; r++) {
            register int c asm("$21");
            register int cb asm("$20") = 0;
            float fr = (float)r;
            register int o asm("$18") = off;
            for (c = 0; c < m->cols; c++) {
                if (c == 0 && a2 == 0) {
                    *(float *)(CELL(a1, r, 0) + 0xD0) = fr;
                    *(float *)(CELL(a1, r, 0) + 0xD4) = 0;
                    *(float *)(CELL(a1, r, 0) + 0xD8) = 1.0f;
                    *(float *)(CELL(a1, r, 0) + 0xDC) = 0;
                } else {
                    unsigned int t = c + a2;
                    *(float *)(CELL(a1, r, cb) + 0xD0) = fr;
                    *(float *)(CELL(a1, r, cb) + 0xD4) = 0.99f - (float)(t % 2) * 0.5f;
                    *(float *)(CELL(a1, r, cb) + 0xD8) = 1.0f;
                    *(float *)(CELL(a1, r, cb) + 0xDC) = 0;
                }
                *(Vec4 *)(CELL(a1, r, cb) + 0xE0) = *(Vec4 *)&v;
                *(Vec4 *)(CELL(a1, r, cb) + 0xC0) = ZUnitVector;
                cb += 0x40;
            }
        }
        pass++;
        off += 4;
    } while (pass < 2);
}
#endif
