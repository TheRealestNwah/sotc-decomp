extern float GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(void *);
extern float GAMEUTIL_get_interp_yaw(float, float, float);
extern float GAMEUTIL_get_interp_pitch(float, float, float);

/* Blends the yaw/pitch pair at 0x40 from the start (0x38) to the target (0x1C, 0x2C) by the
   interp ratio control at 0x60 while it runs; otherwise snaps both pairs to the target. */
static void func_000D6C88(char *s)
{
    float r;
    float yaw;
    float pitch;

    if (*(int *)(s + 0x60) == 1) {
        r = GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(s + 0x60);
        *(float *)(s + 0x40) = GAMEUTIL_get_interp_yaw(*(float *)(s + 0x38), *(float *)(s + 0x1C), r);
        *(float *)(s + 0x44) = GAMEUTIL_get_interp_pitch(*(float *)(s + 0x3C), *(float *)(s + 0x2C), r);
    } else {
        yaw = *(float *)(s + 0x1C);
        pitch = *(float *)(s + 0x2C);
        *(float *)(s + 0x38) = yaw;
        *(float *)(s + 0x3C) = pitch;
        *(float *)(s + 0x40) = yaw;
        *(float *)(s + 0x44) = pitch;
    }
}
