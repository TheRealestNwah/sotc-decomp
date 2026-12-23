#ifndef GAMECORE_GAMEUTIL_H
#define GAMECORE_GAMEUTIL_H

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    float x, y, z, w;
} Vec4f;

typedef struct {
    char p0[0x2B0];
    char playerGroup[8];
    char bossGroup[4];
} GcGlobalVar;

typedef struct {
    char p0[0x54];
    int node;
    char p58[0x18];
    s128 ofs;
    char p80[0x10];
} InterestData;

/* The camera's side offset while it looks at two targets. Angles in radians. */
typedef struct {
    float angle; /* 0x0 */
    float len; /* 0x4 */
    float diff; /* 0x8: angle between the two directions */
    float ratio; /* 0xC */
    int crossed; /* 0x10: angle changed sides */
    int near; /* 0x14 */
    int needDirRatio; /* 0x18 */
    char dirRatio[0x20]; /* 0x1C: interp_ratio_cntrl */
    float keepSide; /* 0x3C: does not change sides while diff is smaller */
    float diffMin; /* 0x40 */
    float diffMax; /* 0x44 */
    float angleAtMin; /* 0x48 */
    float angleAtMax; /* 0x4C */
    float changeSide; /* 0x50: may change sides up to this diff */
} LookAtOffset;

/* The surface an object stands on. */
typedef struct {
    char *obj; /* 0x0 */
    int valid; /* 0x4 */
    int contact; /* 0x8 */
    int pad0C;
    long attribute; /* 0x10 */
    long pad18;
    s128 normal; /* 0x20 */
    s128 pos; /* 0x30 */
    s128 objPos; /* 0x40 */
    char *geom; /* 0x50 */
} ColPlaneInfo;

/* Follows a ColPlaneInfo, without small moves and short losses of contact. */
typedef struct {
    ColPlaneInfo info; /* 0x0 */
    int changed; /* 0x60 */
    float moveSq; /* 0x64 */
    char *motion; /* 0x68 */
    float lostTime; /* 0x6C */
    float minMove; /* 0x70 */
    float keepTime; /* 0x74 */
} ColPlaneInfoFilter;

typedef struct {
    float velocity; /* 0x0 */
    float accel; /* 0x4 */
    float brake; /* 0x8 */
    float slowAngle; /* 0xC: slows down when nearer than this */
    float slowPower; /* 0x10 */
    float maxVelocity; /* 0x14 */
    float minVelocity; /* 0x18 */
} MoveAngle;

typedef struct {
    int contact; /* 0x0: 1 on the plane, 2 off it */
    char pad4[0xC];
    char dynamics[0x20]; /* 0x10 */
    char plane[0x10]; /* 0x30 */
    s128 point; /* 0x40: on the last plane */
    s128 offset; /* 0x50: from point */
} CollisionInfo;

typedef union { s128 q; float f[4]; } U128;

typedef union { s128 q; float f[4]; int i[4]; } Vec4;

typedef struct {
    char pad0[0x134];
    Vec4 *pos;
} LayoutClass;

typedef struct { int x0; int x4; int x8; int xC; int x10; } PadManagerData;

typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef union {
    u_long128 words[3];
    struct {
        u_long128 first;
        u_long128 second;
        int count;
    } fields;
} PositionFilter;

typedef struct {
    Vec4 current;
    Vec4 previous;
    int updated;
    float threshold;
} PositionFilterState;

typedef unsigned int u128 __attribute__((mode(TI)));

/* The last few records, newest first. */
typedef struct {
    int size; /* 0x0: of one record */
    int max; /* 0x4 */
    char *buf; /* 0x8 */
    int count; /* 0xC */
} RecordInfo;

typedef struct {
    int cur;
    int prev;
    int last_changed;
    float time;
} StatusManager;

int GAMEUTIL_get_boss_interest_position(s128 *out, int mode);
float GAMEUTIL_doit_look_at_vs_offset_vec(LookAtOffset *s, void *unused, void *dir, void *mtx, void *target, void *axis, float unused_f, float speed);
void GAMEUTIL_set_col_plane_info(ColPlaneInfo *cp, char *obj);
float GAMEUTIL_disp_col_plane_info_debug(ColPlaneInfo *plane, float x, float y, float dy);
void GAMEUTIL_doit_col_plane_info_filter(ColPlaneInfoFilter *f, ColPlaneInfo *in, float add);
int convert_from_button_value_to_bool(int arg0);
float convert_from_slide_bar_value_to_ratio(int v, float lo, float hi);
void GAMEUTIL_set_sight_on_reverse_cntrlLR(int arg0);
int GAMEUTIL_get_sight_on_reverse_cntrlLR_int(void);
int GAMEUTIL_get_sight_on_reverse_cntrlLR_bool(void);
void GAMEUTIL_set_sight_on_reverse_cntrlUD(int arg0);
int GAMEUTIL_get_sight_on_reverse_cntrlUD_int(void);
int GAMEUTIL_get_sight_on_reverse_cntrlUD_bool(void);
void GAMEUTIL_set_sight_on_angle_vel_ratio(int arg0);
int GAMEUTIL_get_sight_on_angle_vel_ratio_int(void);
float GAMEUTIL_get_sight_on_angle_vel_ratio_float(void);
void GAMEUTIL_set_game_camera_free_mode_reverse_cntrlLR(int arg0);
int GAMEUTIL_get_game_camera_free_mode_reverse_cntrlLR_int(void);
int GAMEUTIL_get_game_camera_free_mode_reverse_cntrlLR_bool(void);
void GAMEUTIL_set_game_camera_free_mode_reverse_cntrlUD(int arg0);
int GAMEUTIL_get_game_camera_free_mode_reverse_cntrlUD_int(void);
int GAMEUTIL_get_game_camera_free_mode_reverse_cntrlUD_bool(void);
void GAMEUTIL_set_game_camera_free_mode_angle_vel_ratio(int arg0);
int GAMEUTIL_get_game_camera_free_mode_angle_vel_ratio_int(void);
float GAMEUTIL_get_game_camera_free_mode_angle_vel_ratio_float(void);
void *GAMEUTIL_get_first_obj(void *group);
void GAMEUTIL_get_camera_target_look_at_position(Vec4 *pos, int id);
int GAMEUTIL_get_obj_from_stagelayout_sheet(unsigned int *h);
void GAMEUTIL_get_object_scale(s128 *arg0, void *arg1);
int GAMEUTIL_is_push_or_down_1p_button(int kind, int bit);
void GAMEUTIL_get_1p_left_analog_input(float *x, float *z);
void GAMEUTIL_get_1p_left_analog_input_extend(float *x, float *z, int mode, float threshold);
void GAMEUTIL_get_1p_right_analog_input(float *x, float *z);
int GAMEUTIL_is_overtake_aim_position(float *base, float *a, float *b, int flat);
int GAMEUTIL_is_advance_near_dir_to_aim_position(float *base, float *a, float *b, int flat);
int GAMEUTIL_get_character_type(void *actor);
float GAMEUTIL_get_object_move_noise(void *o);
float GAMEUTIL_get_object_move_noise_square(void *o);
int GAMEUTIL_is_swimming_now(void *o);
int GAMEUTIL_is_floating_now(int arg0);
int GAMEUTIL_is_sign_change(float fparg0, float fparg1);
void GAMEUTIL_get_add_cur_stage_ofst_position(Vec4 *out, Vec4 *ofs);
void *GAMEUTIL_get_player_obj(void);
int GAMEUTIL_is_player_obj(void *actor);
int GAMEUTIL_is_player_obj_standing_on_horse(void *actor);
int GAMEUTIL_get_weapon_release_position_of_player_obj(void *out, void *actor);
int GAMEUTIL_get_player_look_around_direction(float *out, void *obj);
void *GAMEUTIL_get_horse_obj(void);
int GAMEUTIL_is_horse_obj(void *actor);
void *GAMEUTIL_get_riding_horse_object(void *obj);
int GAMEUTIL_is_horse_obj_contact_ground(void **output, void *actor);
int GAMEUTIL_get_horse_move_status(int *out, void *actor);
void *GAMEUTIL_get_boss_obj(void);
int GAMEUTIL_is_boss_obj(void *actor, int parents);
int GAMEUTIL_is_parent_collision_attribute_boss(char *actor);
int GAMEUTIL_is_boss_booting(void);
void GAMEUTIL_set_auto_get_flag_boss_interest_position(int arg0);
void GAMEUTIL_set_custom_boss_interest_position(s128 *v);
int GAMEUTIL_is_boss_battle_area(void *pos);
void GAMEUTIL_constructor_move_angle(MoveAngle *work);
void GAMEUTIL_reset_move_angle(MoveAngle *m);
void GAMEUTIL_set_parameter_move_angle(MoveAngle *p, float a, float b, float c, float d, float e, float f);
void GAMEUTIL_begin_move_angle(MoveAngle *m);
float GAMEUTIL_update_and_get_move_angle(MoveAngle *m, float diff, float rate);
float GAMEUTIL_get_cur_velocity_move_angle(MoveAngle *m);
void GAMEUTIL_constructor_look_at_vs_offset(LookAtOffset *o);
void GAMEUTIL_set_parameter_look_at_vs_offset(LookAtOffset *p, float keepSide, float diffMin, float diffMax,
                                              float angleAtMin, float angleAtMax);
void GAMEUTIL_set_need_dir_ratio_flag_look_at_vs_offset(LookAtOffset *offset, int on);
void GAMEUTIL_set_enable_side_change_angle_look_at_vs_offset(LookAtOffset *offset, float angle);
void GAMEUTIL_reset_look_at_vs_offset(LookAtOffset *offset);
void GAMEUTIL_doit_look_at_vs_offset(void *c, float *base, void *b, float *p0, int d, float *p1, int e, float unused_f, float speed);
void GAMEUTIL_constructor_col_plane_info(ColPlaneInfo *p);
void GAMEUTIL_constructor_col_plane_info_filter(char *filter);
void GAMEUTIL_init_col_plane_info_filter(ColPlaneInfoFilter *f, float first, float second);
void GAMEUTIL_set_parameter_col_plane_info_filter(ColPlaneInfoFilter *p, float f1, float f2);
float GAMEUTIL_disp_col_plane_info_filter_debug(ColPlaneInfoFilter *plane, float x, float y0, float dy);
void GAMEUTIL_constructor_position_filter(PositionFilter *filter);
void GAMEUTIL_reset_position_filter(PositionFilter *filter, u_long128 *position);
void GAMEUTIL_set_parameter_position_filter(PositionFilterState *filter, float threshold);
int GAMEUTIL_doit_position_filter(PositionFilterState *filter, Vec4 *position, int mode);
void GAMEUTIL_reset_collision_info(CollisionInfo *info);
void GAMEUTIL_set_data_by_point_collision_info(void *out, void *point);
void GAMEUTIL_set_data_by_dynamics_collision_info(CollisionInfo *o, void *src, int filter);
void GAMEUTIL_constructor_record_info(RecordInfo *p);
void GAMEUTIL_destructor_record_info(RecordInfo *r);
void GAMEUTIL_init_record_info(RecordInfo *r, int size, int max, void *heap, int reset);
void GAMEUTIL_reset_record_info(RecordInfo *r);
void GAMEUTIL_add_data_record_info(RecordInfo *r, void *data);
int GAMEUTIL_get_data_record_info(RecordInfo *r, int index);
void GAMEUTIL_reset_status_manager(StatusManager *p, int status);
void GAMEUTIL_doit_status_manager(StatusManager *s, int state, int reset, float dt);
void GAMEUTIL_reset_status_continue_time_status_manager(StatusManager *s);
int GAMEUTIL_is_status_change_status_manager(StatusManager *s);
float GAMEUTIL_get_status_continue_time_status_manager(StatusManager *s);
int GAMEUTIL_get_cur_status_status_manager(StatusManager *s);
int GAMEUTIL_get_pre_status_status_manager(StatusManager *s);
int GAMEUTIL_get_pre_changed_status_status_manager(StatusManager *s);
void *getSightOnRevCntrlLR(void);
void *getSightOnRevCntrlUD(void);
void *getSightOnAngleVelRatio(void);
void *getFreeModeRevControlLR(void);
void *getFreeModeRevControlUD(void);
void *getFreeModeRevAngleVelRatio(void);

#endif /* GAMECORE_GAMEUTIL_H */
