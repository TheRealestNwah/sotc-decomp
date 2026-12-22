typedef struct {
    float f0;
    float f4;
    float f8;
    int left;
    float f10;
    int right;
    float f18;
    float f1C;
    float f20;
    float f24;
} ExprParam;

typedef struct { char pad[0x180]; float dt; } GcGlobal;
extern GcGlobal gcGlobalVar;
extern int GAMEUTIL_is_player_obj(void *);
extern void *nico_playerGetSightOn(void *);
extern char *GetCharacterClass(void *);
extern void *nico_playerGetExpression(void *);
extern void update_type_expression(void *, int, float);
extern void func_00081FF0(ExprParam *, int);
extern int is_doing_nico_sight_on(void *);
extern float get_object_local_merge_yaw_nico_sight_on(void *);
extern float get_merge_pitch_nico_sight_on(void *);
extern float func_0008F220(void *, int, void *);
extern float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(float, float);
extern int func_0008F328(int);
extern float GAMEUTIL_get_cur_interp_ratio_expression(void *);
extern int get_pre_type_expression(void *);
static void func_000827C8(void *node, float x0, float y0, float scaleX, float scaleY);
extern void func_000841C0(void *, float, float, float, float);
extern void func_000860A0(void *, float, float, float, float);
extern void func_000886D0(void *, float, float, float, float);
extern void func_0008B410(void *, float, float, float, float);
extern void func_0008F378(void *, float, float, float, float);
extern void func_0008F560(void *, float, float, float, float);
extern void func_0008F748(void *, float, float, float, float);
extern void func_0008F930(void *, float, float, float, float);
extern void func_0008FB18(void *, float, float, float, float);
extern void func_0008D008(void *, float, float, float, float);
extern void func_0008DF68(void *, float, float, float, float);
extern void func_0008F360(void *, float, float, float, float);
extern void doit_expression(void *, float, float);

void nico_playerExpression(void *obj)
{
    ExprParam p;
    void *sight;
    char *cc;
    int kind;
    void *expr;
    float yaw, pitch, ky, kp;
    int type;

    if (GAMEUTIL_is_player_obj(obj) != 1)
        return;
    sight = nico_playerGetSightOn(obj);
    cc = GetCharacterClass(obj);
    if (*(char **)(cc + 0x578) != 0)
        kind = (*(unsigned int *)(*(char **)(cc + 0x578) + 0x6C) >> 10) & 0x1F;
    else
        kind = 1;
    expr = nico_playerGetExpression(obj);
    update_type_expression(expr, kind, gcGlobalVar.dt);
    pitch = 0.0f;
    yaw = pitch;
    func_00081FF0(&p, kind);
    kp = pitch;
    if (is_doing_nico_sight_on(sight) == 1) {
        yaw = get_object_local_merge_yaw_nico_sight_on(sight);
        pitch = get_merge_pitch_nico_sight_on(sight);
    }
    yaw = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(func_0008F220(obj, kind, sight), yaw);
    if (kp <= yaw)
        ky = p.f18;
    else
        ky = p.f1C;
    if (pitch >= 0.0f)
        kp = p.f20;
    else
        kp = p.f24;
    pitch *= kp;
    yaw *= -ky;
    type = kind;
    if (func_0008F328(type) == 1) {
        pitch = 0.0f;
        yaw = pitch;
        if (GAMEUTIL_get_cur_interp_ratio_expression(expr) < 1.0f)
            type = get_pre_type_expression(expr);
    }
    if (func_0008F328(type) == 0) {
        switch (type) {
        case 2: func_000827C8(expr, yaw, pitch, ky, kp); break;
        case 3: func_000841C0(expr, yaw, pitch, ky, kp); break;
        case 5: func_000860A0(expr, yaw, pitch, ky, kp); break;
        case 7: func_000886D0(expr, yaw, pitch, ky, kp); break;
        case 9: case 11: func_0008B410(expr, yaw, pitch, ky, kp); break;
        case 13: func_0008F378(expr, yaw, pitch, ky, kp); break;
        case 14: func_0008F560(expr, yaw, pitch, ky, kp); break;
        case 16: func_0008F748(expr, yaw, pitch, ky, kp); break;
        case 18: func_0008F930(expr, yaw, pitch, ky, kp); break;
        case 20: case 22: func_0008FB18(expr, yaw, pitch, ky, kp); break;
        case 24: func_0008D008(expr, yaw, pitch, ky, kp); break;
        case 25: func_0008DF68(expr, yaw, pitch, ky, kp); break;
        case 26: func_0008F360(expr, yaw, pitch, ky, kp); break;
        }
    }
    doit_expression(expr, p.f0, gcGlobalVar.dt);
}

extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern float powf(float, float);
extern void set_node_data_expression(void *, void *, float, float, float, int);
extern void *SkelFocusDef_PLAYER_HARA;
extern void *SkelFocusDef_PLAYER_MUNE;
extern void *SkelFocusDef_PLAYER_KUBI;
extern void *SkelFocusDef_PLAYER_HEAD;
extern void *SkelFocusDef_PLAYER_LEFT_SHOULDER;
extern void *SkelFocusDef_PLAYER_JOWA_L;
extern void *SkelFocusDef_PLAYER_UDE_L;
extern void *SkelFocusDef_PLAYER_HAND_A_L;
extern void *SkelFocusDef_PLAYER_RIGHT_SHOULDER;
extern void *SkelFocusDef_PLAYER_JOWA_R;
extern void *SkelFocusDef_PLAYER_UDE_R;
extern void *SkelFocusDef_PLAYER_HAND_A_R;

/* Pulls x towards its range by as much as y has already left its own, then stores both back. */
static inline void limitDirection(float *px, float *py, float rangeX, float rangeY)
{
    float x = *px, y = *py;
    float maxX = 1.0f, minX = -1.0f, maxY = 0.9f, minY = -0.9f;
    float ratioY, ratioX;
    float r;
    float lowX = -rangeX, lowY = -rangeY;

    ratioX = 0.0f;
    if (maxX < x)
        maxX = x;
    if (x < minX)
        minX = x;
    if (maxY < y)
        maxY = y;
    if (y < minY)
        minY = y;
    if (ratioX <= y)
        r = GAMEUTIL_get_dist_ratio(y, rangeY, maxY);
    else
        r = 1.0f - GAMEUTIL_get_dist_ratio(y, minY, lowY);
    ratioY = powf(r, 1.5f);
    if (0.0f <= x)
        ratioX = 1.0f - GAMEUTIL_get_dist_ratio(x, rangeX, maxX);
    else
        ratioX = GAMEUTIL_get_dist_ratio(x, minX, lowX);
    if (ratioX < ratioY) {
        if (0.0f <= x)
            *px = GAMEUTIL_get_interp_value(rangeX, x, ratioY - ratioX);
        else
            *px = GAMEUTIL_get_interp_value(lowX, x, ratioY - ratioX);
    } else
        *px = x;
    *py = y;
}

/* Sets the player's pose from the look direction (x0: yaw, y0: pitch): each joint angle is linear in both, with its own slope on each side of zero. */
static void func_000827C8(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0436332313f, scaleY * 0.0436332313f);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HARA,
        (y0 >= 0.0f ? y0 * -21.700003 : -(y0 * -17.745535)) + (x0 >= 0.0f ? x0 * -16.09999 : -(x0 * 15.299979)),
        (y0 >= 0.0f ? y0 * 16.599974 : -(y0 * 8.986654)) + (x0 >= 0.0f ? x0 * -0.000189 : -(x0 * -0.000189)),
        -((y0 >= 0.0f ? y0 * 8.100005 : -(y0 * -0.036449)) + (x0 >= 0.0f ? x0 * 3e-06 : -(x0 * 3e-06))), 1);
    set_node_data_expression(node, SkelFocusDef_PLAYER_MUNE,
        (y0 >= 0.0f ? y0 * -29.09999 : -(y0 * 62.178936)) + (x0 >= 0.0f ? x0 * 1.1e-05 : -(x0 * 1.1e-05)),
        (y0 >= 0.0f ? y0 * -24.000006 : -(y0 * -28.668582)) + (x0 >= 0.0f ? x0 * -2e-06 : -(x0 * -2e-06)),
        -((y0 >= 0.0f ? y0 * 17.200006 : -(y0 * -17.959973)) + (x0 >= 0.0f ? x0 * -14.2 : -(x0 * 14.699997))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_KUBI,
        (y0 >= 0.0f ? y0 * -24.500003 : -(y0 * -41.600004)),
        (y0 >= 0.0f ? y0 * 34.8 : -(y0 * 6.899983)),
        -(y0 >= 0.0f ? 0 : -(y0 * 2e-06)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HEAD,
        (y0 >= 0.0f ? y0 * -24 : -(y0 * -5.600009)) + (x0 >= 0.0f ? x0 * -2.2e-05 : -(x0 * -2.2e-05)),
        (y0 >= 0.0f ? y0 * -23.399997 : -(y0 * -12.399985)) + (x0 >= 0.0f ? x0 * 6.5 : -(x0 * -2.600001)),
        -((y0 >= 0.0f ? y0 * -23.999982 : -(y0 * 20.300005)) + (x0 >= 0.0f ? x0 * -17.299779 : -(x0 * -12.700074))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_LEFT_SHOULDER,
        (y0 >= 0.0f ? y0 * -57.299991 : -(y0 * 11.703053)),
        (y0 >= 0.0f ? y0 * 11.299991 : -(y0 * -16.020263)),
        -(y0 >= 0.0f ? 0 : -(y0 * 6.9e-05)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_L,
        (y0 >= 0.0f ? y0 * -20.200002 : -(y0 * -15.499989)) + (x0 >= 0.0f ? x0 * 3.300016 : -(x0 * 9e-06)),
        (y0 >= 0.0f ? y0 * 11.000018 : -(y0 * -26.600031)) + (x0 >= 0.0f ? x0 * 5.300023 : -(x0 * -1.699973)),
        -((y0 >= 0.0f ? 0 : -(y0 * -19.300111)) + (x0 >= 0.0f ? x0 * -2.7e-05 : -(x0 * -2.7e-05))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_UDE_L,
        (y0 >= 0.0f ? 0 : -(y0 * -12.70001)),
        (y0 >= 0.0f ? 0 : -(y0 * -9.6)),
        0.0f, 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HAND_A_L,
        (y0 >= 0.0f ? y0 * -3.699993 : -(y0 * 20.819372)) + (x0 >= 0.0f ? x0 * -2.300002 : 0),
        (y0 >= 0.0f ? y0 * -6.800037 : -(y0 * 3.297673)) + (x0 >= 0.0f ? x0 * -1.300027 : 0),
        -((y0 >= 0.0f ? y0 * 6.999984 : -(y0 * 39.649286)) + (x0 >= 0.0f ? x0 * -2.4e-05 : 0)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_RIGHT_SHOULDER,
        (y0 >= 0.0f ? y0 * -50.900173 : -(y0 * -4.328925)),
        (y0 >= 0.0f ? y0 * -11.099998 : -(y0 * 12.294575)),
        -(y0 >= 0.0f ? 0 : -(y0 * 0.000275)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_R,
        (y0 >= 0.0f ? y0 * -21.199987 : -(y0 * -24.616157)),
        (y0 >= 0.0f ? y0 * 13.600004 : -(y0 * 24.896372)),
        -(y0 >= 0.0f ? 0 : -(y0 * -11.49987)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_UDE_R,
        (y0 >= 0.0f ? y0 * -4.200001 : 0),
        (y0 >= 0.0f ? y0 * 15.899968 : -(y0 * 12.299994)),
        0.0f, 1);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HAND_A_R,
        (y0 >= 0.0f ? y0 * -25.099986 : -(y0 * 3.499998)) + (x0 >= 0.0f ? x0 * -4.100001 : -(x0 * 1.699999)),
        (y0 >= 0.0f ? y0 * -20.799995 : -(y0 * 3.000018)) + (x0 >= 0.0f ? x0 * 1.1e-05 : -(x0 * 1.1e-06)),
        -((y0 >= 0.0f ? y0 * -11.799999 : -(y0 * 29.600013)) + (x0 >= 0.0f ? x0 * -1.9e-05 : -(x0 * -1.9e-05))), 0);
}
