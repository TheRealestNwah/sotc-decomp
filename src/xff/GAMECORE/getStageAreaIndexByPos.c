/* 19 diffs, 1 word short (66 vs 67). Maps a world position to a stage-area grid cell: x/z are negated and offset by D_0017A340 f50/f54, divided by the cell sizes f40/f44, the integer cells divided again by d38 / d3C (the C divide-by-zero guards are the `break 0, 7` words) with the row flipped (n34 - z/d3C - 1), both clamped to -1 outside [0, n30) / [0, n34), and the index is row * n48 + col only when col < n48 and row < n4C, else -1. Computing x before z and the col divide before the row divide took it from 50 to 42; the empty asm after the divides (sweep) to 32; n48 read once into a local (permuter) to 22; pinning it to $8 (sweep) to 19. Remaining: the Original keeps a copy of row in $t0 for the clamp, and its final tests use beql/bltzl into a shared -1 result. */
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


#ifdef NONMATCHING
int getStageAreaIndexByPos(float *pos)
{
    register int n48 asm("$8");
    int row;
    int col;
    float fx = -pos[0] - D_0017A340.f50;
    float fz = -pos[2] - D_0017A340.f54;
    col = (int)(fx / D_0017A340.f40);
    row = (int)(fz / D_0017A340.f44);
    col = col / D_0017A340.d38;
    row = D_0017A340.n34 - row / D_0017A340.d3C - 1;
    __asm__ volatile("");
    n48 = D_0017A340.n48;
    if (col < 0 || col > D_0017A340.n30 - 1)
        col = -1;
    if (row < 0 || row > D_0017A340.n34 - 1)
        row = -1;
    if (col >= 0 && col < n48 && row >= 0 && row < D_0017A340.n4C)
        return row * n48 + col;
    return -1;
}
#endif
