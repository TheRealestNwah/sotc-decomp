#ifndef MANAGER_GAMEUTIL_INTERP_H
#define MANAGER_GAMEUTIL_INTERP_H

typedef union { float f[4]; int i[4]; } FU;
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    int mode;
    int clip;
    int started;
    float time;
    float ratio;
    float start;
    float duration;
    float backwardScale;
} RatioControl;
typedef union Vector {
    s128 quad;
    float v[4];
} Vector;
typedef struct { int a; int b; int c; float f; int d; } InterpRatio;
typedef struct {
    float start;
    float value;
    float hope;
} InterpValueCntrl;
/* Two chained springs: middle follows the target and value follows middle. A negative speed is no limit. */
typedef struct DoubleSpring {
    float stiffness1;
    float maxSpeed1;
    float stiffness2;
    float maxSpeed2;
    float epsilon;
    int isAngle;
    float middle;
    float value;
} DoubleSpring;

/* The same for three components. */
typedef struct DoubleSpring3D {
    float stiffness1;
    float maxSpeed1;
    float stiffness2;
    float maxSpeed2;
    float epsilon;
    int isAngleX;
    int isAngleY;
    int isAngleZ;
    float middle[4];
    float value[4];
} DoubleSpring3D;

typedef struct {
    int mode;
    float rate, maximum, current;
} AimAngleControl;

void GAMEUTIL_get_spring_interpolate_value3D_extend(float *out, float *cur, float *target, int *flag, float k, float max_speed,
                                                    float eps, float dt);
float GAMEUTIL_doit_interp_ratio_cntrl(void *input, float delta);
float doit_double_spring_interp_cntrl(DoubleSpring *p, int reset, float target, float dt);
float GAMEUTIL_get_dist_ratio(float fparg0, float fparg1, float fparg2);
float GAMEUTIL_get_dist_ratio_by_dist_squ(float distanceSquared, float minimum, float maximum);
float GAMEUTIL_get_cos_ratio(float power, float value, float low, float high);
float GAMEUTIL_get_interp_value(float a, float b, float t);
void GAMEUTIL_get_interp_value3D(Vector *out, Vector *a, Vector *b, float t);
float GAMEUTIL_get_interp_value_ratio_pow(float a, float b, float t, float power);
float GAMEUTIL_get_spring_damp_offset(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float dt);
float GAMEUTIL_get_spring_interpolate_offset(float k, float max_speed, float cur, float target, float eps, float dt);
float GAMEUTIL_get_spring_interpolate_value_extend(int flag, float k, float max_speed, float cur, float target, float eps, float dt);
void GAMEUTIL_get_spring_interpolate_offset3D(float *out, float *cur, float *target, float k, float max_speed, float eps,
                                              float dt);
void GAMEUTIL_get_spring_interpolate_value3D(float *out, float *cur, float *target, float k, float max_speed, float eps,
                                             float dt);
void GAMEUTIL_constructor_interp_ratio_cntrl(InterpRatio *p);
void GAMEUTIL_reset_interp_ratio_cntrl(int *p);
void GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl(void *arg0);
float GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(void *arg0);
float GAMEUTIL_get_interp_timer_interp_ratio_cntrl(void *arg0);
void GAMEUTIL_set_act_interp_flag_interp_ratio_cntrl(int *arg0, int arg1);
void GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(void *arg0, int arg1);
void GAMEUTIL_set_param_interp_ratio_cntrl(char *input, float start, float duration);
void GAMEUTIL_set_param_extend_interp_ratio_cntrl(void *input, float start, float duration, float reverseDuration);
float GAMEUTIL_reset_interp_value_cntrl(InterpValueCntrl *cntrl, float value);
float GAMEUTIL_doit_interp_value_cntrl(void *input, void *ratioInput, float target);
float GAMEUTIL_get_interp_value_interp_value_cntrl(void *arg0);
float GAMEUTIL_get_hope_value_interp_value_cntrl(void *arg0);
void set_param_double_spring_interp_common(DoubleSpring *p, float f1, float f2, float f3, float f4);
void constructor_double_spring_interp_cntrl(DoubleSpring *arg0, float fparg0);
void set_rot_radi_value_flag_double_spring_interp_cntrl(void *arg0, int arg1);
float reset_double_spring_interp_cntrl(DoubleSpring *p, float v);
int is_reach_src_value_double_spring_interp_cntrl(void *control, float target);
void constructor_double_spring_interp_cntrl3D(DoubleSpring3D *p, float a, float b);
void set_rot_radi_value_flag_double_spring_interp_cntrl3D(DoubleSpring3D *p, int a1, int a2, int a3);
float *reset_double_spring_interp_cntrl3D(DoubleSpring3D *p, float *v);
float *doit_double_spring_interp_cntrl3D(DoubleSpring3D *p, float *target, int reset, float rate);
int is_reach_src_value_double_spring_interp_cntrl3D(void *control, float *target);
void constructor_aim_angle_interp_cntrl(void *arg0, int arg1);
float reset_aim_angle_interp_cntrl(char *p, float f);
float doit_aim_angle_interp_cntrl(AimAngleControl *state, int force,
                                  float target, float delta, float parameter);
void set_interp_param_aim_angle_interp_cntrl(char *p, float f1, float f2);

#endif /* MANAGER_GAMEUTIL_INTERP_H */
