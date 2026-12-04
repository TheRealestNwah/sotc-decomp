/* Warp timer of the camera warp control: while warping is enabled (0x1C) and the distance r is
   inside the limit at 0x118, flags 0x24 and, unless 0x1834 is set, counts the timer at 0x20 up by
   dt; otherwise counts it down by dt, clamped at zero. */
static void func_000E1E48(char *a, char *b, float r, float dt)
{
    int up = 0;
    float v;

    *(int *)(a + 0x24) = 0;
    if (*(int *)(a + 0x1C) != 0 && 0.0f < r && r <= *(float *)(b + 0x118)) {
        *(int *)(a + 0x24) = 1;
        if (*(int *)(b + 0x1834) == 0) {
            up = 1;
            *(float *)(a + 0x20) += dt;
        }
    }
    if (!up) {
        v = *(float *)(a + 0x20) - dt;
        *(float *)(a + 0x20) = v;
        if (v < 0.0f)
            *(float *)(a + 0x20) = 0.0f;
    }
}
