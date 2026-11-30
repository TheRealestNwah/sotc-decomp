extern void CAM_init_camera_warp_cntrl(void *, int, int, int);
extern void begin_nico_yaw_pitch_cntrl(void *, float, float);
extern void set_base_pitch_parameter_nico_yaw_pitch_cntrl(char *, int, float, float, float, float, float, float);
extern void set_base_yaw_parameter_nico_yaw_pitch_cntrl(char *, int, float, float, float, float, float, float);
extern void set_max_min_pitch_parameter_nico_yaw_pitch_cntrl(char *, float, float);
extern void set_offset_pitch_parameter_nico_yaw_pitch_cntrl(char *, float, float, float, float, float, float, float, float, float);
extern void set_offset_yaw_parameter_nico_yaw_pitch_cntrl(char *, float, float, float, float, float, float, float, float, float);
extern void set_yaw_pitch_input_border_parameter_nico_yaw_pitch_cntrl(char *, float, float, float, float);

#define F(b, o) (*(float *)((char *)(b) + (o)))

static void func_000E8F08(char *cam, char *work)
{
    char *p = *(char **)work;
    char *ctrl = work + 4;
    float yaw = F(cam, 0xD0);
    float pitch = F(cam, 0xD4);

    set_yaw_pitch_input_border_parameter_nico_yaw_pitch_cntrl(ctrl, F(p, 0x10), F(p, 0x10), F(p, 0x14), F(p, 0x14));
    set_offset_yaw_parameter_nico_yaw_pitch_cntrl(ctrl, 0.0f, F(p, 0x18), F(p, 0x1C), F(p, 0x20), F(p, 0x24), F(p, 0x28), F(p, 0x2C), F(p, 0x30), F(p, 0x34));
    set_offset_pitch_parameter_nico_yaw_pitch_cntrl(ctrl, 0.0f, F(p, 0x38), F(p, 0x3C), F(p, 0x40), F(p, 0x44), F(p, 0x48), F(p, 0x4C), F(p, 0x50), F(p, 0x54));
    set_base_yaw_parameter_nico_yaw_pitch_cntrl(ctrl, 1, F(p, 0x58), F(p, 0x5C), F(p, 0x60), F(p, 0x64), 0.0f, 1.0f);
    set_base_pitch_parameter_nico_yaw_pitch_cntrl(ctrl, 1, F(p, 0x68), F(p, 0x6C), F(p, 0x70), F(p, 0x74), F(p, 0x78), F(p, 0x7C));
    set_max_min_pitch_parameter_nico_yaw_pitch_cntrl(ctrl, F(p, 0x80), F(p, 0x84));
    begin_nico_yaw_pitch_cntrl(ctrl, yaw, pitch);
    CAM_init_camera_warp_cntrl(cam + 0x1840, 2, 0, 0);
}
