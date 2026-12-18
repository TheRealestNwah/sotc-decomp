#ifndef GAMECORE_NICO_YAW_PITCH_CNTRL_H
#define GAMECORE_NICO_YAW_PITCH_CNTRL_H

typedef struct {
    char pad0[0x2C];
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
    int f64;
    int f68;
} ResetFields;

typedef struct {
    char pad0[0x6C];
    float f6C;
    float f70;
    float f74;
    float f78;
    float f7C;
    float max0;
    float min0;
    char move0[0xA4 - 0x88];
    float fA4;
    float max1;
    float min1;
    char move1[0xCC - 0xB0];
    float fCC;
    float fD0;
    float fD4;
    float fD8;
    float fDC;
    float fE0;
    float fE4;
    float fE8;
    float fEC;
    float fF0;
    float fF4;
    float fF8;
    float fFC;
    float f100;
    float f104;
    float f108;
    float f10C;
    float f110;
    float f114;
    float f118;
    float f11C;
    float f120;
    float f124;
    float f128;
    float f12C;
    float f130;
    float f134;
    float f138;
    float f13C;
} CtorFields;

typedef struct {
    char pad0[0x34];
    int atMin;
    int atMax;
    char state[0x40 - 0x3C];
    float value;
    char pad44[0x5C - 0x44];
    float yaw;
    char pad60[0x6C - 0x60];
    float p6C;
    float p70;
    char pad74[0x7C - 0x74];
    float p7C;
    float min;
    float max;
    char work[0x108 - 0x88];
    int useMin;
    int useMax;
    float baseYaw;
    float minYaw;
    float maxYaw;
} YawLimit;

typedef struct {
    char pad[0xA4];
    float offset;
    float max;
    float min;
    float move[1];
} OffsetPitchFields;

typedef struct {
    char pad0[0x2C];
    int active;
    char pad30[0xD0 - 0x30];
    float yawVec[4];
    char padE0[0xEC - 0xE0];
    float pitchVec[4];
    char padFC[0x130 - 0xFC];
    int flipYaw;
    int flipPitch;
    float yawScale;
    float pitchScale;
} NicoYawPitchCntrl;

typedef struct {
    char pad0[0x40];
    float add;
    char pad44[0x5C - 0x44];
    float yaw;
    char pad60[0x108 - 0x60];
    int mode0;
    int mode1;
    char pad110[0x114 - 0x110];
    float min;
    float max;
} MergeYawFields;

void constructor_nico_yaw_pitch_cntrl(CtorFields *c);
int is_predict_to_acting_base_yaw_rot_nico_yaw_pitch_cntrl(char *c, float x, float y);
void reset_nico_yaw_pitch_cntrl(ResetFields *c);
void set_yaw_pitch_input_border_parameter_nico_yaw_pitch_cntrl(char *p, float f1, float f2, float f3, float f4);
void set_offset_yaw_parameter_nico_yaw_pitch_cntrl(char *p, float a, float b, float c, float d, float e, float f, float g, float h, const float i);
void set_offset_pitch_parameter_nico_yaw_pitch_cntrl(OffsetPitchFields *p, float a, float b, float c, float d, float e, float f, float g, float h, float i);
void set_base_yaw_parameter_nico_yaw_pitch_cntrl(char *p, int mode, float a, float b, float c, float d, float e, float f);
void set_base_pitch_parameter_nico_yaw_pitch_cntrl(char *p, int mode, float a, float b, float c, float d, float e, float f);
void set_max_min_yaw_parameter_nico_yaw_pitch_cntrl(char *c, int a, int b, int d, float base, float max, float min);
void set_max_min_yaw_parameter_extend_nico_yaw_pitch_cntrl(char *c, int a, int b, int d, float base, float max, float min, float max2, float min2);
void set_max_min_pitch_parameter_nico_yaw_pitch_cntrl(char *c, float max, float min);
void set_reverse_input_yaw_flag_nico_yaw_pitch_cntrl(int *c, int flag);
void set_reverse_input_pitch_flag_nico_yaw_pitch_cntrl(int *c, int flag);
void set_yaw_parameter_effective_ratio_nico_yaw_pitch_cntrl(void *arg0, float fparg0);
void set_pitch_parameter_effective_ratio_nico_yaw_pitch_cntrl(void *arg0, float fparg0);
void set_base_vel_nico_yaw_pitch_cntrl(char *p, float f1, float f2);
void begin_nico_yaw_pitch_cntrl(void *arg0, float fparg0, float fparg1);
void doit_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float yaw, float pitch);
void end_nico_yaw_pitch_cntrl(char *c);
int is_doing_nico_yaw_pitch_cntrl(void *arg0);
void set_temp_stop_base_rot_flag_nico_yaw_pitch_cntrl(void *arg0, int arg1);
void update_offset_yaw_pitch_another_factor_nico_yaw_pitch_cntrl(void *arg0, float fparg0, float fparg1);
float update_base_yaw_nico_yaw_pitch_cntrl(void *arg0, float fparg0);
float update_base_pitch_nico_yaw_pitch_cntrl(void *arg0, float fparg0);
float get_max_min_clip_base_yaw_nico_yaw_pitch_cntrl(char *c, float yaw);
float get_max_min_clip_base_pitch_nico_yaw_pitch_cntrl(void *cntrl, float pitch);
float get_offset_yaw_nico_yaw_pitch_cntrl(void *arg0);
float get_offset_pitch_nico_yaw_pitch_cntrl(void *arg0);
int is_enable_base_yaw_rot_nico_yaw_pitch_cntrl(void *arg0);
int is_enable_base_pitch_rot_nico_yaw_pitch_cntrl(void *arg0);
float get_base_yaw_move_nico_yaw_pitch_cntrl(void *arg0);
float get_base_pitch_move_nico_yaw_pitch_cntrl(void *arg0);
void set_base_yaw_nico_yaw_pitch_cntrl(void *arg0, float fparg0);
void set_base_pitch_nico_yaw_pitch_cntrl(void *arg0, float fparg0);
float get_base_yaw_nico_yaw_pitch_cntrl(void *arg0);
float get_base_pitch_nico_yaw_pitch_cntrl(void *arg0);
float get_merge_yaw_nico_yaw_pitch_cntrl(MergeYawFields *c);
float get_merge_pitch_nico_yaw_pitch_cntrl(char *p);

#endif /* GAMECORE_NICO_YAW_PITCH_CNTRL_H */
