/* 11 diffs, same size (67 words). Maps a world position to a stage-area grid cell: x/z are negated and offset by D_0017A340 f50/f54, divided by the cell sizes f40/f44, the integer cells divided again by d38 / d3C (the C divide-by-zero guards are the `break 0, 7` words) with the row flipped (n34 - z/d3C - 1), both clamped to -1 outside [0, n30) / [0, n34), and the index is row * n48 + col only when col < n48 and row < n4C, else -1. The row tests go through 64-bit (long) copies of the int row: an int copy is copy-propagated away by gcse, a sign extension survives ($t0 before the clamp, $a0 after it). The second copy must come after the col < 0 test, or gcse PRE splits it across the clamp paths. The result variable first holds n48 (one register, as in the Original), which keeps the three r = -1 stores in their own annulled delay slots. Remaining, all in the tail: the Original has the second row copy first in its block (in the bltz delay slot; ours is scheduled behind the address and lands in the next branch's slot, which costs the beql), and loads n4C before the multiply (so the product goes through $a3 and the add fills the last delay slot). Pinning r to $3 fixes the registers (15 to 11) but puts the multiply first; r1 or the address pinned instead is worse. */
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
    int row, col; register int r asm("$3"); long r0, r1;
    float fx = -pos[0] - D_0017A340.f50;
    float fz = -pos[2] - D_0017A340.f54;
    col = (int)(fx / D_0017A340.f40);
    row = (int)(fz / D_0017A340.f44);
    col = col / D_0017A340.d38;
    row = D_0017A340.n34 - row / D_0017A340.d3C - 1; r0 = row;
    if (col < 0 || col > D_0017A340.n30 - 1)
        col = -1;
    if (r0 < 0 || r0 > D_0017A340.n34 - 1)
        row = -1;
    
    if (col < 0) goto neg;
    r1 = row;
    r = D_0017A340.n48;
    if (!(col < r)) r = -1;
    else if (r1 < 0) r = -1;
    else { r = row * r + col; if (!(r1 < D_0017A340.n4C)) { neg: r = -1; } }
    return r;
}
#endif
