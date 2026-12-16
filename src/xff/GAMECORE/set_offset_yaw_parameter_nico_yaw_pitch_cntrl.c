/* i is the stack-passed parameter; declaring it const lets its load from the incoming
 * argument area be scheduled behind the offset store (into the first call's delay slot),
 * which also moves the copy of d after the other parameter copies, as in the Original. */
extern float GAMEUTIL_increase_yaw(int, float, float);
extern void GAMEUTIL_set_parameter_move_angle(float *, float, float, float, float, float, float);

void set_offset_yaw_parameter_nico_yaw_pitch_cntrl(char *p, float a, float b, float c, float d, float e, float f, float g, float h, const float i)
{
    float k = 0.017453293f;
    float t = a * k;
    *(float *)(p + 0x7C) = t;
    *(float *)(p + 0x80) = GAMEUTIL_increase_yaw(0, t, b * k);
    *(float *)(p + 0x84) = GAMEUTIL_increase_yaw(0, *(float *)(p + 0x7C), c * k);
    GAMEUTIL_set_parameter_move_angle((float *)(p + 0x88), d, e, f, g, h, i);
}
