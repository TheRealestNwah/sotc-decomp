#ifndef GAMECORE_NICO_YAW_PITCH_CNTRL_H
#define GAMECORE_NICO_YAW_PITCH_CNTRL_H

/* A yaw/pitch controller: a base direction that turns at a limited speed, and an offset from it that follows the
 * input. Angles are in radians. */
typedef struct {
    int histCount; /* 0x0 */
    float hist[5][2]; /* 0x4: last inputs: yaw, pitch */
    int active; /* 0x2C */
    int stopBase; /* 0x30: base rotation stopped for now */
    int yawAtMax; /* 0x34 */
    int yawAtMin; /* 0x38 */
    int yawDir; /* 0x3C: 1, 0 or -1 */
    float offsetYaw; /* 0x40 */
    int pitchAtMax; /* 0x44 */
    int pitchAtMin; /* 0x48 */
    int pitchDir; /* 0x4C */
    float offsetPitch; /* 0x50 */
    float baseYawVel; /* 0x54 */
    float baseYawMove; /* 0x58: in the last frame */
    float baseYaw; /* 0x5C */
    float basePitchVel; /* 0x60 */
    float basePitchMove; /* 0x64 */
    float basePitch; /* 0x68 */
    float yawNear; /* 0x6C: input borders */
    float yawFar; /* 0x70 */
    float pitchNear; /* 0x74 */
    float pitchFar; /* 0x78 */
    float offsetYawCenter; /* 0x7C */
    float offsetYawMax; /* 0x80 */
    float offsetYawMin; /* 0x84 */
    char yawMove[0x1C]; /* 0x88: move angle work */
    float offsetPitchCenter; /* 0xA4 */
    float offsetPitchMax; /* 0xA8 */
    float offsetPitchMin; /* 0xAC */
    char pitchMove[0x1C]; /* 0xB0 */
    int baseYawEnable; /* 0xCC */
    float baseYawSpeed[4]; /* 0xD0: acceleration, its maximum, brake, speed */
    float baseYawSlowRange; /* 0xE0: slows down this close to a limit */
    float baseYawSlowPower; /* 0xE4 */
    int basePitchEnable; /* 0xE8 */
    float basePitchSpeed[4]; /* 0xEC */
    float basePitchSlowRange; /* 0xFC */
    float basePitchSlowPower; /* 0x100 */
    int limitYaw; /* 0x104 */
    int useMaxYaw; /* 0x108 */
    int useMinYaw; /* 0x10C */
    float centerYaw; /* 0x110 */
    float maxYaw; /* 0x114 */
    float minYaw; /* 0x118 */
    float centerPitch; /* 0x11C */
    float maxPitch; /* 0x120 */
    float minPitch; /* 0x124 */
    float maxYawRange; /* 0x128: used while useMaxYaw is off */
    float minYawRange; /* 0x12C */
    int flipYaw; /* 0x130 */
    int flipPitch; /* 0x134 */
    float yawScale; /* 0x138 */
    float pitchScale; /* 0x13C */
} NicoYawPitchCntrl; /* 0x140 bytes */

void constructor_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c);
int is_predict_to_acting_base_yaw_rot_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float x, float y);
void reset_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c);
void set_yaw_pitch_input_border_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p, float f1, float f2, float f3,
    float f4);
void set_offset_yaw_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p, float a, float b, float c, float d, float e,
    float f, float g, float h, const float i);
void set_offset_pitch_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p, float a, float b, float c, float d,
    float e, float f, float g, float h, float i);
void set_base_yaw_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p, int mode, float a, float b, float c, float d,
    float e, float f);
void set_base_pitch_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p, int mode, float a, float b, float c,
    float d, float e, float f);
void set_max_min_yaw_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, int a, int b, int d, float base, float max,
    float min);
void set_max_min_yaw_parameter_extend_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, int a, int b, int d, float base,
    float max, float min, float max2, float min2);
void set_max_min_pitch_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float max, float min);
void set_reverse_input_yaw_flag_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, int flag);
void set_reverse_input_pitch_flag_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, int flag);
void set_yaw_parameter_effective_ratio_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0);
void set_pitch_parameter_effective_ratio_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0);
void set_base_vel_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p, float f1, float f2);
void begin_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0, float fparg1);
void doit_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float yaw, float pitch);
void end_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c);
int is_doing_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c);
void set_temp_stop_base_rot_flag_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, int arg1);
void update_offset_yaw_pitch_another_factor_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0, float fparg1);
float update_base_yaw_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0);
float update_base_pitch_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0);
float get_max_min_clip_base_yaw_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float yaw);
float get_max_min_clip_base_pitch_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float pitch);
float get_offset_yaw_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c);
float get_offset_pitch_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c);
int is_enable_base_yaw_rot_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c);
int is_enable_base_pitch_rot_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c);
float get_base_yaw_move_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c);
float get_base_pitch_move_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c);
void set_base_yaw_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0);
void set_base_pitch_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0);
float get_base_yaw_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c);
float get_base_pitch_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c);
float get_merge_yaw_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c);
float get_merge_pitch_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p);

#endif /* GAMECORE_NICO_YAW_PITCH_CNTRL_H */
