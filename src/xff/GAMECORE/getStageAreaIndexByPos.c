/* Maps a world position to a stage-area grid cell: x/z are negated and offset by D_0017A340 f50/f54, divided by the cell sizes f40/f44, the integer cells divided again by d38 / d3C (the C divide-by-zero guards are the `break 0, 7` words) with the row flipped (n34 - z/d3C - 1), both clamped to -1 outside [0, n30) / [0, n34), and the index is row * n48 + col only when col < n48 and row < n4C, else -1. The tail is an inline grid-index helper (same shape as get_chip_no in EntrySeamlessStageObject.c): the width is read into a variable pinned to $3, and the row is tested through a long copy. An empty asm makes the clamped row opaque before the call, so that copy is a separate register made after the clamp, as in the Original. */
typedef struct {
    char pad0[0x30];
    int n30;
    int n34;
    int d38;
    int d3C;
    float f40;
    float f44;
    int n48;
    int n4C;
    float f50;
    float f54;
} StageGrid;

extern StageGrid D_0017A340;

static inline int get_chip_no(int x, int y)
{
    register int w asm("$3");
    long yy = y;
    if (x < 0 || x >= (w = D_0017A340.n48) || yy < 0 || yy >= D_0017A340.n4C)
        return -1;
    return y * w + x;
}

int getStageAreaIndexByPos(float *pos)
{
    int row, col;
    long r0;
    float fx = -pos[0] - D_0017A340.f50;
    float fz = -pos[2] - D_0017A340.f54;
    col = (int)(fx / D_0017A340.f40);
    row = (int)(fz / D_0017A340.f44);
    col = col / D_0017A340.d38;
    row = D_0017A340.n34 - row / D_0017A340.d3C - 1;
    r0 = row;
    if (col < 0 || col > D_0017A340.n30 - 1)
        col = -1;
    if (r0 < 0 || r0 > D_0017A340.n34 - 1)
        row = -1;
    __asm__("" : "+r"(row));
    return get_chip_no(col, row);
}
