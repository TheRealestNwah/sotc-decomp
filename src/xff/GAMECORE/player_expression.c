/*
 * GAMECORE player expression (initExpressionParam .. setExpressionPose20): the player's upper-body pose for the
 * direction they look in. nico_playerExpression picks the pose function for the motion's expression type; each one
 * sets the joint angles from the look direction's yaw and pitch.
 */
#include "port.h"
#include "motion_class.h"
#include "gc_global.h"
#include "object_class.h"
#include "gamecore/player_expression.h"

extern int ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
extern int ScriptCtrlDef_SCRPlayerExpressionTurnRight;
extern int SkelFocusDef_PLAYER_HAND_A_L;
extern int SkelFocusDef_PLAYER_HAND_A_R;
extern int SkelFocusDef_PLAYER_HARA;
extern int SkelFocusDef_PLAYER_HEAD;
extern int SkelFocusDef_PLAYER_JOWA_L;
extern int SkelFocusDef_PLAYER_JOWA_R;
extern int SkelFocusDef_PLAYER_KUBI;
extern int SkelFocusDef_PLAYER_LEFT_SHOULDER;
extern int SkelFocusDef_PLAYER_MOMO_L;
extern int SkelFocusDef_PLAYER_MOMO_R;
extern int SkelFocusDef_PLAYER_MUNE;
extern int SkelFocusDef_PLAYER_RIGHT_SHOULDER;
extern int SkelFocusDef_PLAYER_RIGHT_WAIST;
extern int SkelFocusDef_PLAYER_SUNE_L;
extern int SkelFocusDef_PLAYER_SUNE_R;
extern int SkelFocusDef_PLAYER_TOE_L;
extern int SkelFocusDef_PLAYER_TOE_R;
extern int SkelFocusDef_PLAYER_UDE_L;
extern int SkelFocusDef_PLAYER_UDE_R;

extern float powf(float, float);
extern char *GetCharacterClass(void *);
extern int GAMEUTIL_is_player_obj(void *);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(float, float);
extern float GAMEUTIL_get_cur_interp_ratio_expression(void *);

extern void *nico_playerGetSightOn(void *);
extern void *nico_playerGetExpression(void *);
extern void *nico_playerGetExpressionChange(void *);
extern int is_doing_nico_sight_on(void *);
extern float get_object_local_base_yaw_nico_sight_on(void *);
extern float get_object_local_merge_yaw_nico_sight_on(void *);
extern float get_merge_pitch_nico_sight_on(void *);

extern void init_expression(void *, void *);
extern void add_node_expression(void *, int);
extern void update_type_expression(void *, int, float);
extern int get_pre_type_expression(void *);
extern void doit_expression(void *, float, float);
extern void set_node_data_expression(void *node, int id, float x, float y, float z, int mode);
#ifdef TARGET_PC
#define set_node_data_expression(a0, a1, a2, a3, a4, a5) \
    ((void (*)(int, int, int, float, float, float))set_node_data_expression)(a0, a1, a5, a2, a3, a4)
#endif
extern void set_root_node_data_expression(void *, float, float, float, float, float, float);
extern void constructor_expression_change(void *);
extern void add_element_expression_change(void *, int, int, int, float, float, float);
extern float *doit_expression_change(void *, int, float, void *);
#ifdef TARGET_PC
#define doit_expression_change(a0, a1, a2, a3) ((int (*)(int, int, int, float))doit_expression_change)(a0, a1, a3, a2)
#endif

static void initExpressionParam(ExpressionParam *p, int kind);
static void setExpressionPose2(void *node, float x0, float y0, float scaleX, float scaleY);
static void setExpressionPose3(void *node, float x0, float y0, float scaleX, float scaleY);
static void setExpressionPose5(void *node, float x0, float y0, float scaleX, float scaleY);
static void setExpressionPose7(void *node, float x0, float y0, float scaleX, float scaleY);
static void setExpressionPose9(void *node, float x0, float y0, float scaleX, float scaleY);
static void setExpressionPose24(void *node, float x0, float y0, float scaleX, float scaleY);
static void setExpressionPose25(void *node, float x0, float y0, float scaleX, float scaleY);
static void setExpressionPoseNoLimit(void *node, float a, float b, float unused1, float unused2);
static float getExpressionYaw(void *player, int kind, void *obj);
static int func_0008F328(unsigned int kind);
static void setExpressionPose26(void *node, float x0, float y0, float scaleX, float scaleY);
static void setExpressionPose13(void *node, float x0, float y0, float scaleX, float scaleY);
static void setExpressionPose14(void *node, float x0, float y0, float scaleX, float scaleY);
static void setExpressionPose16(void *node, float x0, float y0, float scaleX, float scaleY);
static void setExpressionPose18(void *node, float x0, float y0, float scaleX, float scaleY);
static void setExpressionPose20(void *node, float x0, float y0, float scaleX, float scaleY);

/* Sets the speed, angles and turn controls of one player expression, then mirrors them left to right. */
static void initExpressionParam(ExpressionParam *p, int kind)
{
    float t;
    int lc;

    p->speed = 5.0f;
    p->yaw = 0.0f;
    p->leftAngle = 0.0f;
    p->leftCtrl = 0;
    p->rightAngle = 0.0f;
    p->rightCtrl = 0;
    p->leftRate = p->rightRate = p->rate20 = p->rate24 = 0.63661975f;
    switch (kind) {
    case 1:
    case 4:
    case 6:
    case 8:
    case 10:
    case 12:
    case 15:
    case 17:
    case 19:
    case 21:
    case 23:
        p->speed = 0.29999999f;
        break;
    case 2:
    case 3:
    case 5:
    case 7:
    case 9:
    case 11:
    case 14:
    case 16:
    case 18:
    case 20:
    case 22:
        p->speed = 1.0f;
        break;
    case 13:
    case 24:
    case 25:
    case 26:
        p->speed = 0.5f;
        break;
    }
    switch (kind) {
    case 3:
    case 4:
        p->yaw = 0.0f;
        p->leftAngle = 80.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightAngle = -70.0f;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        p->leftRate = p->rightRate = 0.79577476f;
        break;
    case 5:
    case 6:
        p->yaw = 144.0f;
        p->leftAngle = 80.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightAngle = -80.0f;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        p->leftRate = p->rightRate = 0.79577476f;
        break;
    case 9:
    case 10:
        p->yaw = 0.0f;
        p->leftAngle = 100.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightAngle = -100.0f;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        break;
    case 11:
    case 12:
        p->yaw = 180.0f;
        p->leftAngle = 100.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightAngle = -100.0f;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        break;
    case 13:
        p->leftRate = p->rightRate = 0.63661975f;
        break;
    case 14:
    case 15:
        p->yaw = 0.0f;
        p->leftAngle = 80.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightAngle = -70.0f;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        p->leftRate = p->rightRate = 0.79577476f;
        break;
    case 16:
    case 17:
        p->yaw = 144.0f;
        p->leftAngle = 80.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightAngle = -80.0f;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        p->leftRate = p->rightRate = 0.79577476f;
        break;
    case 7:
    case 8:
    case 18:
    case 19:
        p->yaw = -72.0f;
        p->leftAngle = 40.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightAngle = -80.0f;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        p->leftRate = p->rightRate = 0.79577476f;
        break;
    case 20:
    case 21:
        p->yaw = 0.0f;
        p->leftAngle = 65.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightAngle = -125.0f;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        break;
    case 22:
    case 23:
        p->yaw = 180.0f;
        p->leftAngle = 65.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightAngle = -125.0f;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        break;
    case 2:
    case 24:
        p->leftRate = p->rightRate = 1.9098595f;
        break;
    case 25:
    case 26:
        p->leftAngle = 85.0f;
        p->rightAngle = -85.0f;
        break;
    }
    p->yaw = -p->yaw;
    t = p->leftAngle;
    p->leftAngle = -p->rightAngle;
    p->rightAngle = -t;
    lc = p->leftCtrl;
    p->leftCtrl = p->rightCtrl;
    p->rightCtrl = lc;
    t = p->leftRate;
    p->leftRate = p->rightRate;
    p->rightRate = t;
}

void init_player_expression(void *obj)
{
    void *expr = nico_playerGetExpression(obj);
    init_expression(expr, obj);
    add_node_expression(expr, SkelFocusDef_PLAYER_HARA);
    add_node_expression(expr, SkelFocusDef_PLAYER_MUNE);
    add_node_expression(expr, SkelFocusDef_PLAYER_KUBI);
    add_node_expression(expr, SkelFocusDef_PLAYER_HEAD);
    add_node_expression(expr, SkelFocusDef_PLAYER_LEFT_SHOULDER);
    add_node_expression(expr, SkelFocusDef_PLAYER_JOWA_L);
    add_node_expression(expr, SkelFocusDef_PLAYER_UDE_L);
    add_node_expression(expr, SkelFocusDef_PLAYER_HAND_A_L);
    add_node_expression(expr, SkelFocusDef_PLAYER_RIGHT_SHOULDER);
    add_node_expression(expr, SkelFocusDef_PLAYER_JOWA_R);
    add_node_expression(expr, SkelFocusDef_PLAYER_UDE_R);
    add_node_expression(expr, SkelFocusDef_PLAYER_HAND_A_R);
    add_node_expression(expr, SkelFocusDef_PLAYER_RIGHT_WAIST);
    add_node_expression(expr, SkelFocusDef_PLAYER_MOMO_L);
    add_node_expression(expr, SkelFocusDef_PLAYER_MOMO_R);
    add_node_expression(expr, SkelFocusDef_PLAYER_SUNE_L);
    add_node_expression(expr, SkelFocusDef_PLAYER_SUNE_R);
    add_node_expression(expr, SkelFocusDef_PLAYER_TOE_L);
    add_node_expression(expr, SkelFocusDef_PLAYER_TOE_R);
    constructor_expression_change(nico_playerGetExpressionChange(obj));
}

void nico_playerExpression(void *obj)
{
    ExpressionParam p;
    void *sight;
    ObjCharacter *cc;
    int kind;
    void *expr;
    float yaw, pitch;
    float ky, kp;
    int type;

    if (GAMEUTIL_is_player_obj(obj) != 1)
        return;
    sight = nico_playerGetSightOn(obj);
    cc = GetCharacterClass(obj);
    if (cc->motion != 0)
        kind = (((MotionDef *)cc->motion)->flags6C >> 10) & 0x1F;
    else
        kind = 1;
    expr = nico_playerGetExpression(obj);
    update_type_expression(expr, kind, gcGlobalVar.gameDelta);
    pitch = 0.0f;
    yaw = pitch;
    initExpressionParam(&p, kind);
    kp = pitch;
    if (is_doing_nico_sight_on(sight) == 1) {
        yaw = get_object_local_merge_yaw_nico_sight_on(sight);
        pitch = get_merge_pitch_nico_sight_on(sight);
    }
    yaw = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(getExpressionYaw(obj, kind, sight), yaw);
    if (kp <= yaw)
        ky = p.leftRate;
    else
        ky = p.rightRate;
    if (pitch >= 0.0f)
        kp = p.rate20;
    else
        kp = p.rate24;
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
        case 2: setExpressionPose2(expr, yaw, pitch, ky, kp); break;
        case 3: setExpressionPose3(expr, yaw, pitch, ky, kp); break;
        case 5: setExpressionPose5(expr, yaw, pitch, ky, kp); break;
        case 7: setExpressionPose7(expr, yaw, pitch, ky, kp); break;
        case 9: case 11: setExpressionPose9(expr, yaw, pitch, ky, kp); break;
        case 13: setExpressionPose13(expr, yaw, pitch, ky, kp); break;
        case 14: setExpressionPose14(expr, yaw, pitch, ky, kp); break;
        case 16: setExpressionPose16(expr, yaw, pitch, ky, kp); break;
        case 18: setExpressionPose18(expr, yaw, pitch, ky, kp); break;
        case 20: case 22: setExpressionPose20(expr, yaw, pitch, ky, kp); break;
        case 24: setExpressionPose24(expr, yaw, pitch, ky, kp); break;
        case 25: setExpressionPose25(expr, yaw, pitch, ky, kp); break;
        case 26: setExpressionPose26(expr, yaw, pitch, ky, kp); break;
        }
    }
    doit_expression(expr, p.speed, gcGlobalVar.gameDelta);
}

/* Pulls x towards its range by as much as y has already left its own, then stores both back. */
static inline void limitDirection(float *px, float *py, float rangeX, float rangeY, float limitX, float limitY,
                                  float power)
{
    float x = *px, y = *py;
    float maxX = limitX, minX = -limitX, maxY = limitY, minY = -limitY;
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
    ratioY = powf(r, power);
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

/* Sets the player's pose from the look direction (x0: yaw, y0: pitch): each joint angle is linear in both, with its
   own slope on each side of zero. */
static void setExpressionPose2(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0436332313f, scaleY * 0.0436332313f, 1.0f, 0.9f, 1.5f);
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

/* Sets the player's pose from the look direction (x0: yaw, y0: pitch): each joint angle is linear in both, with its
   own slope on each side of zero. */
static void setExpressionPose3(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0872664626f, scaleY * 0.0872664626f, 1.2f, 1.0f, 1.5f);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HARA,
        (y0 >= 0.0f ? y0 * -21.699974 : -(y0 * -17.745535)) + (x0 >= 0.0f ? x0 * -61.700106 : -(x0 * 19.200001)),
        (y0 >= 0.0f ? y0 * 16.831632 : -(y0 * 9.218169)) + (x0 >= 0.0f ? x0 * -0.000149 : 0),
        -((y0 >= 0.0f ? y0 * 38.331464 : -(y0 * 30.195011)) + (x0 >= 0.0f ? x0 * 1.4e-05 : 0)), 1);
    set_node_data_expression(node, SkelFocusDef_PLAYER_MUNE,
        (y0 >= 0.0f ? y0 * -31.340552 : -(y0 * 59.938382)) + (x0 >= 0.0f ? x0 * -1.199994 : -(x0 * 6.79999)),
        (y0 >= 0.0f ? y0 * -29.767059 : -(y0 * -34.435635)) + (x0 >= 0.0f ? x0 * -1.1e-05 : -(x0 * -4.500001)),
        -((y0 >= 0.0f ? y0 * -12.586519 : -(y0 * -47.746476)) + (x0 >= 0.0f ? x0 * -6.199988 : -(x0 * 11.700004))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_KUBI,
        (y0 >= 0.0f ? y0 * -24.49951 : -(y0 * -41.599493)) + (x0 >= 0.0f ? x0 * -7e-06 : 0),
        (y0 >= 0.0f ? y0 * 34.799857 : -(y0 * 6.89985)) + (x0 >= 0.0f ? x0 * 7e-06 : -(x0 * 8.500007)),
        -(y0 >= 0.0f ? y0 * -0.000271 : -(y0 * -0.000271)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HEAD,
        (y0 >= 0.0f ? y0 * -23.923405 : -(y0 * 5.676603)) + (x0 >= 0.0f ? x0 * 2.4e-05 : -(x0 * -12.399995)),
        (y0 >= 0.0f ? y0 * -23.35601 : -(y0 * -12.356022)) + (x0 >= 0.0f ? x0 * 11.300029 : -(x0 * -11.8)),
        -((y0 >= 0.0f ? y0 * -23.838167 : -(y0 * 20.461786)) + (x0 >= 0.0f ? x0 * -0.000258 : -(x0 * 0.799998))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_LEFT_SHOULDER,
        (y0 >= 0.0f ? y0 * -57.49577 : -(y0 * 11.507256)) + (x0 >= 0.0f ? x0 * -2.9e-05 : 0),
        (y0 >= 0.0f ? y0 * 11.247325 : -(y0 * -16.072907)) + (x0 >= 0.0f ? x0 * 3e-06 : -(x0 * -22.700007)),
        -(y0 >= 0.0f ? y0 * -0.001283 : -(y0 * 0.001283)) + (x0 >= 0.0f ? x0 * -0.000132 : 0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_L,
        (y0 >= 0.0f ? y0 * -20.186832 : -(y0 * -15.486819)) + (x0 >= 0.0f ? x0 * 2e-06 : -(x0 * -26.199996)),
        (y0 >= 0.0f ? y0 * 10.779999 : -(y0 * -26.82007)) + (x0 >= 0.0f ? x0 * 2.7e-05 : -(x0 * 1.4)),
        -(y0 >= 0.0f ? y0 * -0.138086 : -(y0 * -19.43817)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_UDE_L,
        (y0 >= 0.0f ? 0 : -(y0 * -12.70001)),
        (y0 >= 0.0f ? 0 : -(y0 * -9.6)),
        0.0f, 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HAND_A_L,
        (y0 >= 0.0f ? y0 * -3.759242 : -(y0 * 20.760125)) + (x0 >= 0.0f ? x0 * -2.6e-05 : x0 * 6.399995),
        (y0 >= 0.0f ? y0 * -6.84148 : -(y0 * 3.256214)) + (x0 >= 0.0f ? x0 * -2e-05 : x0 * -2.000003),
        -((y0 >= 0.0f ? y0 * 6.965745 : -(y0 * 39.615057)) + (x0 >= 0.0f ? x0 * 1e-05 : x0 * -8.199997)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_RIGHT_SHOULDER,
        (y0 >= 0.0f ? y0 * -50.917642 : -(y0 * -4.346486)) + (x0 >= 0.0f ? x0 * -2.9e-05 : 0),
        (y0 >= 0.0f ? y0 * -11.288243 : -(y0 * 12.106306)) + (x0 >= 0.0f ? 0 : -(x0 * 36.800006)),
        -((y0 >= 0.0f ? y0 * 0.010336 : -(y0 * 0.010336)) + (x0 >= 0.0f ? x0 * 2.3e-05 : 0)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_R,
        (y0 >= 0.0f ? y0 * -21.468659 : -(y0 * -24.99596)) + (x0 >= 0.0f ? x0 * 1.4e-06 : -(x0 * -7.29999)),
        (y0 >= 0.0f ? y0 * 13.638431 : -(y0 * 24.93481)) + (x0 >= 0.0f ? x0 * -2.8e-05 : 0),
        -((y0 >= 0.0f ? y0 * -0.080266 : -(y0 * -11.580107)) + (x0 >= 0.0f ? x0 * -5.7e-05 : 0)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_UDE_R,
        (y0 >= 0.0f ? y0 * -4.199998 : 0),
        (y0 >= 0.0f ? y0 * 15.920761 : -(y0 * 12.320867)) + (x0 >= 0.0f ? x0 * 7.299998 : -(x0 * -1.1e-05)),
        0.0f, 1);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HAND_A_R,
        (y0 >= 0.0f ? y0 * -25.129834 : -(y0 * 3.470145)) + (x0 >= 0.0f ? x0 * 3e-06 : -(x0 * -3.1)),
        (y0 >= 0.0f ? y0 * -20.777831 : -(y0 * 3.022205)) + (x0 >= 0.0f ? x0 * -10.000025 : -(x0 * 4.799998)),
        -((y0 >= 0.0f ? y0 * -11.771071 : -(y0 * 29.62897)) + (x0 >= 0.0f ? x0 * 4e-06 : 0)), 0);
}

/* Sets the player's pose from the look direction (x0: yaw, y0: pitch): each joint angle is linear in both, with its
   own slope on each side of zero. */
static void setExpressionPose5(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0872664626f, scaleY * 0.0872664626f, 1.2f, 1.0f, 1.5f);
    set_root_node_data_expression(node,
        (x0 >= 0.0f ? x0 * -5.408335 : -(x0 * 15.700018)),
        0.0f,
        0.0f,
        (x0 >= 0.0f ? x0 * 0.000503 : -(x0 * -0.006038)),
        (y0 >= 0.0f ? y0 * -0.0045 : 0),
        (y0 >= 0.0f ? y0 * -0.029412 : 0) + (x0 >= 0.0f ? x0 * -0.001307 : -(x0 * 0.015686)));
    set_node_data_expression(node, SkelFocusDef_PLAYER_HARA,
        y0 * -0.000235 + (x0 >= 0.0f ? x0 * -26.200048 : -(x0 * 24.399751)),
        (y0 >= 0.0f ? y0 * -6.300158 : -(y0 * -14.699719)) + (x0 >= 0.0f ? x0 * -5.499994 : -(x0 * -8.999935)),
        -(y0 * 0.000115 + (x0 >= 0.0f ? 0 : -(x0 * -20.400048))), 1);
    set_node_data_expression(node, SkelFocusDef_PLAYER_MUNE,
        (y0 >= 0.0f ? y0 * -60.800004 : -(y0 * 43.100276)) + (x0 >= 0.0f ? x0 * -8.900001 : -(x0 * -9.400018)),
        (y0 >= 0.0f ? y0 * -22.199997 : -(y0 * 8.599978)) + (x0 >= 0.0f ? x0 * -0.9 : -(x0 * -9.499987)),
        -((y0 >= 0.0f ? y0 * -26.400017 : -(y0 * -21.399988)) + (x0 >= 0.0f ? x0 * -34.40004 : -(x0 * 35.799995))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_KUBI,
        (y0 >= 0.0f ? y0 * 16.299989 : 0),
        (y0 >= 0.0f ? y0 * 6.499997 : 0),
        -(y0 >= 0.0f ? y0 * 1e-06 : 0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HEAD,
        (y0 >= 0.0f ? y0 * -20.699993 : 0) + (x0 >= 0.0f ? x0 * -8.3 : -(x0 * -11.600008)),
        (y0 >= 0.0f ? y0 * -6.29999 : 0) + (x0 >= 0.0f ? x0 * -11.5 : -(x0 * -10.80001)),
        -((y0 >= 0.0f ? y0 * -15.099809 : 0) + (x0 >= 0.0f ? x0 * 2.2 : -(x0 * 6.599995))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_LEFT_SHOULDER,
        (y0 >= 0.0f ? y0 * -26.400108 : -(y0 * 17.200262)) + (x0 >= 0.0f ? 0 : -(x0 * 9.099779)),
        (y0 >= 0.0f ? y0 * -6.499975 : -(y0 * 2.199988)) + (x0 >= 0.0f ? 0 : -(x0 * -11.299987)),
        -(y0 * 0.000126 + (x0 >= 0.0f ? 0 : -(x0 * 0.000126))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_L,
        (y0 >= 0.0f ? y0 * 8.499968 : -(y0 * -6.300001)) + (x0 >= 0.0f ? x0 * 10.89999 : -(x0 * -1.600002)),
        (y0 >= 0.0f ? y0 * 7.100016 : -(y0 * -14.399996)) + (x0 >= 0.0f ? x0 * -0.100003 : -(x0 * 6.100031)),
        -((y0 >= 0.0f ? y0 * 10.999996 : -(y0 * 35.699977)) + (x0 >= 0.0f ? 0 : -(x0 * -12.499982))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HAND_A_L,
        (y0 >= 0.0f ? y0 * 1.699981 : -(y0 * 0.399997)) + (x0 >= 0.0f ? 0 : -(x0 * 2.400022)),
        (y0 >= 0.0f ? y0 * 2.099997 : -(y0 * 10.700007)) + (x0 >= 0.0f ? 0 : -(x0 * 3e-06)),
        -((y0 >= 0.0f ? y0 * -0.000201 : -(y0 * -28.300305)) + (x0 >= 0.0f ? 0 : -(x0 * -0.000201))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_RIGHT_SHOULDER,
        (y0 >= 0.0f ? y0 * -32.000214 : -(y0 * 16.799747)) + (x0 >= 0.0f ? 0 : -(x0 * 5.2e-05)),
        (y0 >= 0.0f ? y0 * 2.6e-05 : -(y0 * 1.499972)) + (x0 >= 0.0f ? x0 * -7.5 : -(x0 * 19.500014)),
        -(y0 * 2.3e-05 + (x0 >= 0.0f ? 0 : -(x0 * 2.3e-05))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_R,
        (y0 >= 0.0f ? y0 * 1.900017 : -(y0 * -9.80001)) + (x0 >= 0.0f ? 0 : -(x0 * -1.399991)),
        (y0 >= 0.0f ? y0 * -3.299975 : -(y0 * 5.699988)) + (x0 >= 0.0f ? 0 : -(x0 * -2.5e-05)),
        -((y0 >= 0.0f ? y0 * 20.599924 : -(y0 * -7.799875)) + (x0 >= 0.0f ? 0 : -(x0 * 3.200342))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_UDE_R,
        0.0f,
        (y0 >= 0.0f ? y0 * -3.799856 : -(y0 * 5.000203)) + (x0 >= 0.0f ? 0 : -(x0 * -6.599907)),
        0.0f, 1);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HAND_A_R,
        (y0 >= 0.0f ? y0 * -18.600014 : -(y0 * -1.500002)) + (x0 >= 0.0f ? x0 * 0.3 : -(x0 * -5.099982)),
        (y0 >= 0.0f ? y0 * 4.899998 : -(y0 * 2.7)) + (x0 >= 0.0f ? x0 * -2.299999 : -(x0 * 15.10001)),
        -((y0 >= 0.0f ? y0 * 32.900006 : -(y0 * 17.400007)) + (x0 >= 0.0f ? 0 : -(x0 * 2.3e-05))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_RIGHT_WAIST,
        y0 * 0.000115 + (x0 >= 0.0f ? x0 * -11.399993 : -(x0 * 0.000115)),
        (y0 >= 0.0f ? y0 * -14.900209 : -(y0 * 2.400252)) + (x0 >= 0.0f ? 0 : -(x0 * 3.499758)),
        -(y0 * -0.000235 + (x0 >= 0.0f ? 0 : -(x0 * 14.100262))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_MOMO_L,
        y0 * -1e-06 + (x0 >= 0.0f ? x0 * 17.400003 : 0),
        (y0 >= 0.0f ? y0 * 3.000064 : -(y0 * -3.399874)) + (x0 >= 0.0f ? x0 * -0.300001 : -(x0 * 5.7e-05)),
        -((y0 >= 0.0f ? y0 * 23.099945 : -(y0 * -11.40013)) + (x0 >= 0.0f ? 0 : -(x0 * -4.499999))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_MOMO_R,
        (y0 >= 0.0f ? y0 * 14.9003 : -(y0 * -10.899995)) + (x0 >= 0.0f ? x0 * 2.300013 : -(x0 * -4.500051)),
        y0 * 2e-06 + (x0 >= 0.0f ? x0 * 11.099998 : -(x0 * -4.899991)),
        -((y0 >= 0.0f ? y0 * 6.199753 : -(y0 * -2.29e-05)) + (x0 >= 0.0f ? x0 * 7.099967 : -(x0 * -0.000229))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_SUNE_R,
        (x0 >= 0.0f ? x0 * 1.8 : -(x0 * 1.099999)),
        (y0 >= 0.0f ? 0 : -(y0 * -8.600171)) + (x0 >= 0.0f ? x0 * -0.199974 : -(x0 * 1.699886)),
        0.0f, 0);
}

/* Sets the player's pose from the look direction (x0: yaw, y0: pitch): each joint angle is linear in both, with its
   own slope on each side of zero. */
static void setExpressionPose7(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0872664626f, scaleY * 0.0872664626f, 1.2f, 1.0f, 1.5f);
    set_root_node_data_expression(node,
        (y0 >= 0.0f ? 0 : -(y0 * 16.399983)) + (x0 >= 0.0f ? x0 * -11.900116 : -(x0 * 28.500273)),
        (y0 >= 0.0f ? y0 * 10.2 : -(y0 * -6.799978)) + (x0 >= 0.0f ? 0 : -(x0 * -4.599998)),
        (y0 >= 0.0f ? y0 * 11.999999 : -(y0 * 3.1)) + (x0 >= 0.0f ? 0 : -(x0 * 3.399995)),
        (y0 >= 0.0f ? y0 * 0.020235 : -(y0 * 0.004596)) + (x0 >= 0.0f ? x0 * 0.001641 : -(x0 * -0.00061)),
        0.0f,
        (y0 >= 0.0f ? y0 * 0.0052 : -(y0 * -0.007893)) + (x0 >= 0.0f ? x0 * 0.003682 : -(x0 * -0.023273)));
    set_node_data_expression(node, SkelFocusDef_PLAYER_HARA,
        (y0 >= 0.0f ? 0 : -(y0 * 0.2999999)) + (x0 >= 0.0f ? x0 * -16.199983 : 0),
        (y0 >= 0.0f ? y0 * -4.900004 : -(y0 * -37.399774)) + x0 * 5.2e-05,
        -((y0 >= 0.0f ? y0 * 8.1 : -(y0 * -39.200002)) + (x0 >= 0.0f ? 1.7e-05 : -(x0 * 6.199992))), 1);
    set_node_data_expression(node, SkelFocusDef_PLAYER_MUNE,
        (y0 >= 0.0f ? y0 * -32.1 : -(y0 * 27.800045)) + (x0 >= 0.0f ? x0 * -12.2 : -(x0 * -5.099999)),
        (y0 >= 0.0f ? y0 * 16.000005 : -(y0 * -5.099999)) + (x0 >= 0.0f ? x0 * -8.700002 : -(x0 * -9.000003)),
        -((y0 >= 0.0f ? y0 * -6.800015 : -(y0 * -9.899984)) + (x0 >= 0.0f ? x0 * -52.800028 : -(x0 * 10.100024))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_KUBI,
        (y0 >= 0.0f ? y0 * -1.40001 : 0) + (x0 >= 0.0f ? x0 * -13.599985 : 0),
        (y0 >= 0.0f ? y0 * 29.300017 : 0) + (x0 >= 0.0f ? x0 * -2.8e-05 : 0),
        -(x0 >= 0.0f ? x0 * 15.80001 : 0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HEAD,
        (y0 >= 0.0f ? y0 * -18.799995 : -(y0 * 2.6e-05)) + x0 * 2.6e-05,
        (y0 >= 0.0f ? y0 * -3.400011 : -(y0 * 2.3e-05)) + (x0 >= 0.0f ? x0 * 8.000002 : -(x0 * 2.3e-05)),
        -((y0 >= 0.0f ? y0 * -0.899985 : -(y0 * 13.399963)) + (x0 >= 0.0f ? x0 * 5.199793 : -(x0 * 25.499974))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_LEFT_SHOULDER,
        (y0 >= 0.0f ? y0 * -26.500008 : -(y0 * 18.099977)) + (x0 >= 0.0f ? 0 : -(x0 * 7.399979)),
        (y0 >= 0.0f ? y0 * -4.999999 : -(y0 * -17.900001)) + (x0 >= 0.0f ? 0 : -(x0 * -22.499994)),
        -((y0 >= 0.0f ? 0 : -(y0 * -0.000126)) + (x0 >= 0.0f ? 0 : -(x0 * -0.000126))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_L,
        (y0 >= 0.0f ? y0 * -6.700002 : -(y0 * 5.700003)) + (x0 >= 0.0f ? x0 * -11.799997 : -(x0 * -12.400009)),
        (y0 >= 0.0f ? y0 * 18.800028 : -(y0 * -25.800013)) + (x0 >= 0.0f ? x0 * -2.599996 : -(x0 * -2.899997)),
        -((y0 >= 0.0f ? 0 : -(y0 * 0.000189)) + x0 * 0.000189), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HAND_A_L,
        (y0 >= 0.0f ? y0 * -2.20003 : -(y0 * 5.699992)) + (x0 >= 0.0f ? x0 * 2.900005 : -(x0 * 4.600028)),
        (y0 >= 0.0f ? y0 * -3.500031 : -(y0 * 5.399975)) + (x0 >= 0.0f ? x0 * -2.600005 : -(x0 * -1.00002)),
        -((y0 >= 0.0f ? y0 * 14.7 : -(y0 * -1.4e-05)) + (x0 >= 0.0f ? x0 * -1.4e-05 : -(x0 * -6.79999))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_RIGHT_SHOULDER,
        (y0 >= 0.0f ? y0 * -63.199995 : -(y0 * 15.300036)) + x0 * -0.000235,
        (y0 >= 0.0f ? 0 : -(y0 * -2e-06)) + (x0 >= 0.0f ? x0 * -10.099988 : -(x0 * 5.00028)),
        -((y0 >= 0.0f ? 0 : -(y0 * -0.000218)) + x0 * -0.000218), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_R,
        (y0 >= 0.0f ? y0 * -25.499991 : -(y0 * -13.199967)) + (x0 >= 0.0f ? x0 * -25.599978 : -(x0 * -27.50005)),
        (y0 >= 0.0f ? y0 * 18.499995 : -(y0 * 8.800011)) + (x0 >= 0.0f ? x0 * 1e-05 : -(x0 * -0.800011)),
        -((y0 >= 0.0f ? y0 * -16.499987 : -(y0 * -0.000218)) + x0 * -0.000218), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_UDE_R,
        0.0f,
        (y0 >= 0.0f ? y0 * 8.999987 : -(y0 * 7.400002)) + (x0 >= 0.0f ? x0 * 10.399998 : -(x0 * 17.100166)),
        0.0f, 1);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HAND_A_R,
        (y0 >= 0.0f ? y0 * -3.400004 : -(y0 * 1.899996)) + (x0 >= 0.0f ? x0 * -5.10003 : -(x0 * 0.399999)),
        (y0 >= 0.0f ? y0 * 1e-06 : -(y0 * -6.599999)) + (x0 >= 0.0f ? x0 * -4.299997 : -(x0 * -15.999996)),
        -((y0 >= 0.0f ? y0 * 29.200003 : -(y0 * 24.299996)) + (x0 >= 0.0f ? x0 * 14.499994 : -(x0 * -2.6e-05))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_RIGHT_WAIST,
        (y0 >= 0.0f ? y0 * 4.90001 : -(y0 * 0.000115)) + (x0 >= 0.0f ? x0 * 4.100195 : -(x0 * 0.000115)),
        (y0 >= 0.0f ? y0 * -5.199953 : -(y0 * -0.00016)) + x0 * 0.00016,
        -((y0 >= 0.0f ? 0 : -(y0 * 14.900277)) + (x0 >= 0.0f ? x0 * -6.3e-05 : -(x0 * 16.100051))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_MOMO_L,
        (y0 >= 0.0f ? y0 * 17.10004 : -(y0 * -7.399819)) + (x0 >= 0.0f ? x0 * -6.000077 : -(x0 * 10.199732)),
        (y0 >= 0.0f ? y0 * 0.599996 : -(y0 * 1.9e-05)) + (x0 >= 0.0f ? x0 * 9.899985 : -(x0 * 7.600018)),
        -((y0 >= 0.0f ? y0 * -17.099994 : -(y0 * -6.099766)) + (x0 >= 0.0f ? x0 * 24.90011 : -(x0 * -13.300127))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_SUNE_L,
        0.0f,
        (y0 >= 0.0f ? y0 * -7.899988 : -(y0 * 10.099991)) + (x0 >= 0.0f ? 0 : -(x0 * -11.899869)),
        0.0f, 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_TOE_L,
        (x0 >= 0.0f ? 0 : -(x0 * -15.500022)),
        (x0 >= 0.0f ? 0 : -(x0 * 2.4e-05)),
        -(x0 >= 0.0f ? 0 : -(x0 * -22.999885)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_MOMO_R,
        (y0 >= 0.0f ? 0 : -(y0 * -32.500024)) + (x0 >= 0.0f ? x0 * 10.700021 : -(x0 * -11.099993)),
        (y0 >= 0.0f ? 0 : -(y0 * -6.399927)) + (x0 >= 0.0f ? x0 * -1.199762 : -(x0 * -1.800222)),
        -((y0 >= 0.0f ? y0 * 13.000023 : -(y0 * 29.800022)) + (x0 >= 0.0f ? x0 * -9.7e-05 : -(x0 * -12.000125))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_SUNE_R,
        0.0f,
        (y0 >= 0.0f ? y0 * -16.000006 : -(y0 * -14.500169)) + (x0 >= 0.0f ? 0 : -(x0 * -8.099999)),
        0.0f, 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_TOE_R,
        (y0 >= 0.0f ? 0 : -(y0 * -2.6e-05)),
        (y0 >= 0.0f ? y0 * -12.899993 : -(y0 * 22.499928)),
        -(y0 >= 0.0f ? 0 : -(y0 * -1.7e-05)), 0);
}

/* Sets the player's pose from the look direction (x0: yaw, y0: pitch): each joint angle is linear in both, with its
   own slope on each side of zero. */
static void setExpressionPose9(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0872664626f, scaleY * 0.0872664626f, 1.2f, 1.0f, 1.5f);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HARA,
        (y0 >= 0.0f ? y0 * -21.7 : -(y0 * -17.75)) + (x0 >= 0.0f ? x0 * -21.1 : -(x0 * 22.8)),
        (y0 >= 0.0f ? y0 * 16.6 : -(y0 * 8.99)) + (x0 >= 0.0f ? x0 * -0.6 : 0),
        -(y0 >= 0.0f ? y0 * 8.1 : -(y0 * -0.04)), 1);
    set_node_data_expression(node, SkelFocusDef_PLAYER_MUNE,
        (y0 >= 0.0f ? y0 * -29.1 : -(y0 * 62.18)) + (x0 >= 0.0f ? x0 * 1.9 : -(x0 * 7.3)),
        (y0 >= 0.0f ? y0 * -24 : -(y0 * -28.67)) + (x0 >= 0.0f ? x0 * -12 : -(x0 * 3)),
        -((y0 >= 0.0f ? y0 * 17.2 : -(y0 * -17.96)) + (x0 >= 0.0f ? x0 * -47.1 : -(x0 * 35.8))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_KUBI,
        (y0 >= 0.0f ? y0 * -24.5 : -(y0 * -41.6)),
        (y0 >= 0.0f ? y0 * 34.8 : -(y0 * 6.9)),
        0.0f, 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HEAD,
        (y0 >= 0.0f ? y0 * -24 : -(y0 * -5.6)),
        (y0 >= 0.0f ? y0 * -23.4 : -(y0 * -12.4)) + (x0 >= 0.0f ? x0 * 6.5 : -(x0 * -2.6)),
        -((y0 >= 0.0f ? y0 * -24 : -(y0 * 20.3)) + (x0 >= 0.0f ? x0 * -35.3 : -(x0 * 1.2))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_LEFT_SHOULDER,
        (y0 >= 0.0f ? y0 * -57.3 : -(y0 * 11.7)) + (x0 >= 0.0f ? 0 : -(x0 * 0.7)),
        (y0 >= 0.0f ? y0 * 11.3 : -(y0 * -16.02)) + (x0 >= 0.0f ? x0 * 12 : -(x0 * -21.6)),
        0.0f, 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_L,
        (y0 >= 0.0f ? y0 * -20.2 : -(y0 * -15.5)) + (x0 >= 0.0f ? x0 * 3.3 : -(x0 * -11.3)),
        (y0 >= 0.0f ? y0 * 11 : -(y0 * -26.6)) + (x0 >= 0.0f ? x0 * 5.3 : -(x0 * -3.1)),
        -(y0 >= 0.0f ? 0 : -(y0 * -19.3)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_UDE_L,
        (y0 >= 0.0f ? 0 : -(y0 * -12.70001)),
        (y0 >= 0.0f ? 0 : -(y0 * -9.6)),
        0.0f, 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HAND_A_L,
        (y0 >= 0.0f ? y0 * -3.7 : -(y0 * 20.82)) + (x0 >= 0.0f ? x0 * -2.3 : -(x0 * 4)),
        (y0 >= 0.0f ? y0 * -6.8 : -(y0 * 3.3)) + (x0 >= 0.0f ? x0 * -1.3 : -x0),
        -((y0 >= 0.0f ? y0 * 7 : -(y0 * 39.65)) + (x0 >= 0.0f ? 0 : -(x0 * -9.4))), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_RIGHT_SHOULDER,
        (y0 >= 0.0f ? y0 * -50.9 : -(y0 * -4.33)) + (x0 >= 0.0f ? x0 * -2.5 : 0),
        (y0 >= 0.0f ? y0 * -11.1 : -(y0 * 12.29)) + (x0 >= 0.0f ? x0 * -20.9 : -(x0 * 18.8)),
        0.0f, 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_R,
        (y0 >= 0.0f ? y0 * -21.2 : -(y0 * -24.62)) + (x0 >= 0.0f ? x0 * 1.9 : -(x0 * -19.6)),
        (y0 >= 0.0f ? y0 * 13.6 : -(y0 * 24.9)) + (x0 >= 0.0f ? x0 * 0.4 : 0),
        -(y0 >= 0.0f ? 0 : -(y0 * -11.5)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_UDE_R,
        (y0 >= 0.0f ? y0 * -4.2 : 0) + (x0 >= 0.0f ? x0 * -3.8 : 0),
        (y0 >= 0.0f ? y0 * 15.9 : -(y0 * 12.3)) + (x0 >= 0.0f ? 0 : -(x0 * 10.4)),
        0.0f, 1);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HAND_A_R,
        (y0 >= 0.0f ? y0 * -25.1 : -(y0 * 3.5)) + (x0 >= 0.0f ? x0 * -4.5 : -(x0 * -2.2)),
        (y0 >= 0.0f ? y0 * -20.8 : -(y0 * 3)) + (x0 >= 0.0f ? x0 * -9.6 : -(x0 * -2.3)),
        -(y0 >= 0.0f ? y0 * -11.8 : -(y0 * 29.6)), 0);
}

/* Same code as horse_hoist_sword. Piecewise blend in double precision (soft-float on the R5900): knots at -0.5, 0 and
   0.5 on x,
   each side mixing a linear term with a quadratic ease, plus an offset term from y. */
float test(float c0, float c1, float c2, float c3, float c4, float c5, float x, float y)
{
    double tail;
    double u;
    double a;
    double r;
    float f;

    if (y >= 0.0f)
        f = y * c4;
    else
        f = -(y * c5);
    tail = f;
    if (x >= 0.0f) {
        double xd = x;
        if (xd < 0.5) {
            r = 2.0f * (x * c0) + tail;
        } else {
            a = 2.0f * (x * c0);
            u = (xd - 0.5) * 2.0;
            r = a * (1.0 - u) + u * (double)(x * c1) + tail;
        }
    } else {
        double xd = x;
        if (xd > -0.5) {
            r = 2.0f * (x * -c2) + tail;
        } else {
            a = 2.0f * (x * -c2);
            u = (xd + 0.5) * 2.0;
            r = a * (u + 1.0) - u * (double)(x * -c3) + tail;
        }
    }
    return r;
}

/* Sets the player's pose from the look direction (x0: yaw, y0: pitch). Each joint angle blends between six poses. */
static void setExpressionPose24(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0f, scaleY * 0.0f, 1.15f, 0.9f, 1.0f);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HARA,
        test(20.5f, 33.43f, 1.13f, 1.23f, 1.13f, 1.13f, y0, x0),
        test(-8.5f, -13.71f, -9.81f, -21.61f, -8.31f, -13.51f, y0, x0),
        -test(-25.48f, -21.96f, 6.74f, -3.76f, -6.46f, 13.93f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_MUNE,
        test(-17.73f, -16.17f, -15.77f, -36.37f, -10.97f, -18.27f, y0, x0),
        test(2.08f, 6.66f, 9.06f, 8.96f, 6.86f, 6.76f, y0, x0),
        -test(-21.84f, -24.79f, -5.79f, 0.51f, -16.69f, 1.31f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_KUBI,
        test(9.35f, 20.3f, 12.8f, 21.7f, 6.2f, 9.6f, y0, x0),
        test(-6.85f, 12.35f, -6.65f, -11.55f, 10.85f, -7.85f, y0, x0),
        -test(36.18f, 26.78f, 10.78f, 7.58f, 4.98f, -11.82f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HEAD,
        test(-12.62f, -12.42f, -16.12f, -24.32f, -14.32f, 2.18f, y0, x0),
        test(28.34f, 27.49f, -0.11f, -8.71f, -8.41f, -2.81f, y0, x0),
        -test(-13.03f, -22.53f, -13.93f, -15.33f, -50.53f, 17.87f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_RIGHT_SHOULDER,
        test(18.09f, 36.94f, -10.72f, -18.16f, 2.54f, 2.54f, y0, x0),
        test(13.28f, 8.13f, 6.45f, -0.97f, 28.13f, 13.13f, y0, x0),
        -test(0.38f, 0.39f, 0.39f, 0.68f, 0.39f, 0.39f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_R,
        test(-1.08f, -7.48f, 18.12f, -10.88f, 16.72f, 9.82f, y0, x0),
        test(4.47f, 4.12f, -0.88f, -52.48f, 5.72f, 10.82f, y0, x0),
        -test(-19.99f, -31.3f, 4.41f, 47.41f, -17.69f, -39.39f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_UDE_R,
        test(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0),
        test(-20.04f, -20.04f, -11.44f, -7.74f, 4.54f, 12.66f, y0, x0),
        -test(45.56f, 12.6f, 8.6f, 0.0f, 29.3f, 0.0f, y0, x0), 1);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HAND_A_R,
        test(-34.95f, 84.01f, 78.01f, 0.81f, 37.21f, -4.19f, y0, x0),
        test(-19.25f, -46.11f, -26.61f, 7.49f, -23.51f, -0.41f, y0, x0),
        -test(12.15f, -41.88f, -45.48f, 29.31f, -71.19f, 24.32f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_LEFT_SHOULDER,
        test(3.06f, 3.06f, 3.66f, 3.06f, 6.36f, 3.06f, y0, x0),
        test(5.87f, 1.77f, 2.97f, 9.97f, 0.07f, 9.97f, y0, x0),
        -test(1.15f, 1.15f, 1.15f, 1.15f, 1.15f, 1.15f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_L,
        test(-11.4f, -6.85f, -5.35f, -11.25f, -9.75f, 2.75f, y0, x0),
        test(3.98f, 4.78f, 8.88f, -7.42f, 9.58f, 5.28f, y0, x0),
        -test(-11.64f, -34.99f, -45.09f, -24.29f, -20.89f, -14.19f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_UDE_L,
        test(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0),
        test(1.28f, -4.22f, -8.32f, -6.22f, 4.88f, 14.18f, y0, x0),
        -test(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0), 1);
}

/* Piecewise blend in double precision (soft-float on the R5900): knots at -0.5, 0 and 0.5 on x,
   each side mixing a linear term with a quadratic ease, plus an offset term from y. */
float horse_hoist_sword(float c0, float c1, float c2, float c3, float c4, float c5, float x, float y)
{
    double tail;
    double u;
    double a;
    double r;
    float f;

    if (y >= 0.0f)
        f = y * c4;
    else
        f = -(y * c5);
    tail = f;
    if (x >= 0.0f) {
        double xd = x;
        if (xd < 0.5) {
            r = 2.0f * (x * c0) + tail;
        } else {
            a = 2.0f * (x * c0);
            u = (xd - 0.5) * 2.0;
            r = a * (1.0 - u) + u * (double)(x * c1) + tail;
        }
    } else {
        double xd = x;
        if (xd > -0.5) {
            r = 2.0f * (x * -c2) + tail;
        } else {
            a = 2.0f * (x * -c2);
            u = (xd + 0.5) * 2.0;
            r = a * (u + 1.0) - u * (double)(x * -c3) + tail;
        }
    }
    return r;
}

/* Sets the player's pose from the look direction (x0: yaw, y0: pitch). Each joint angle blends between six poses. */
static void setExpressionPose25(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0f, scaleY * 0.0f, 1.15f, 0.9f, 1.0f);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HARA,
        horse_hoist_sword(10.6f, 10.6f, -0.88f, 0.0f, -9.5f, 14.8f, y0, x0),
        horse_hoist_sword(-4.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0),
        -horse_hoist_sword(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_MUNE,
        horse_hoist_sword(8.9f, 19.8f, 0.0f, -16.6f, -8.6f, 2.9f, y0, x0),
        horse_hoist_sword(0.0f, 0.0f, -20.5f, -20.5f, -7.7f, -4.9f, y0, x0),
        -horse_hoist_sword(6.7f, 6.7f, 0.0f, 21.0f, -23.1f, 39.4f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_KUBI,
        horse_hoist_sword(0.0f, 0.0f, -5.1f, 16.7f, 0.0f, 0.0f, y0, x0),
        horse_hoist_sword(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0),
        -horse_hoist_sword(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HEAD,
        horse_hoist_sword(0.0f, -5.1f, 2.5f, -5.1f, 0.0f, 6.7f, y0, x0),
        horse_hoist_sword(17.5f, 29.8f, 0.0f, 0.0f, 0.0f, 1.8f, y0, x0),
        -horse_hoist_sword(0.0f, 0.0f, 8.1f, 8.1f, -32.9f, 0.0f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_RIGHT_SHOULDER,
        horse_hoist_sword(7.2f, 22.0f, -16.6f, -25.7f, 0.0f, 0.0f, y0, x0),
        horse_hoist_sword(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 11.6f, y0, x0),
        -horse_hoist_sword(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_R,
        horse_hoist_sword(0.0f, -20.3f, -17.8f, -17.7f, 0.0f, -18.8f, y0, x0),
        horse_hoist_sword(5.2f, 7.4f, -10.9f, -50.9f, 8.3f, -4.5f, y0, x0),
        -horse_hoist_sword(-27.7f, 0.0f, 0.0f, 0.0f, -29.0f, 0.0f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_UDE_R,
        horse_hoist_sword(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0),
        horse_hoist_sword(0.0f, -10.4f, 27.3f, 0.0f, 48.6f, 19.3f, y0, x0),
        -horse_hoist_sword(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0), 1);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HAND_A_R,
        horse_hoist_sword(2.8f, 22.2f, 11.69f, -18.5f, -24.3f, -17.0f, y0, x0),
        horse_hoist_sword(9.8f, -14.6f, 21.0f, -32.3f, -2.7f, 25.6f, y0, x0),
        -horse_hoist_sword(-31.8f, -62.2f, -30.77f, 15.8f, -29.5f, 12.0f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_LEFT_SHOULDER,
        horse_hoist_sword(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0),
        horse_hoist_sword(0.0f, 13.3f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0),
        -horse_hoist_sword(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_L,
        horse_hoist_sword(0.0f, -3.6f, -13.9f, -13.9f, -12.3f, 16.8f, y0, x0),
        horse_hoist_sword(8.6f, 17.9f, 0.0f, 0.0f, 0.0f, 0.0f, y0, x0),
        -horse_hoist_sword(0.0f, 25.1f, 13.8f, 13.8f, 14.8f, 28.4f, y0, x0), 0);
}

/* The joint angle for v, with slope p above zero and -n below; Z is 0 below zero. */
#define F(v, n, p) ((v) >= 0.0f ? (v) * (p) : -((v) * (n)))
#define Z(v, p) ((v) >= 0.0f ? (v) * (p) : 0.0f)

static void setExpressionPoseNoLimit(void *node, float a, float b, float unused1, float unused2)
{
    set_node_data_expression(node, SkelFocusDef_PLAYER_HARA, a * (a >= 0.0f ? -10.0f : -40.0f), 0.0f, 0.0f, 1);
    set_node_data_expression(node, SkelFocusDef_PLAYER_MUNE, F(b, 18.0f, -20.375f), F(b, -33.5f, 17.348f),
        -(Z(b, 14.9f) + a * (a >= 0.0f ? -10.0f : -40.0f)), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_KUBI, F(b, 8.0f, -1.71f), Z(b, -3.4f), -Z(b, -8.05f), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HEAD, F(b, 9.3f, -17.98f), Z(b, 7.5f),
        -(F(b, 3.4f, 24.06f) + a * -30.0f), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_LEFT_SHOULDER, F(b, 6.4f, -14.77f), Z(b, 17.99f), 0.0f, 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_L, F(b, 22.6f, 1.69f), F(b, -2.6f, 4.97f), -F(b, -41.3f,
        -27.1f), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_UDE_L, 0.0f, Z(b, -7.98f), 0.0f, 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_RIGHT_SHOULDER, F(b, 4.4f, -23.42f),
        F(b, 9.0f, -18.94f) + a * (a >= 0.0f ? -30.0f : -10.0f), 0.0f, 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_JOWA_R, F(b, 17.6f, -5.84f), F(b, 15.2f, -21.196f), -F(b, 7.7f,
        35.786f), 0);
    set_node_data_expression(node, SkelFocusDef_PLAYER_HAND_A_R, F(b, 35.5f, 9.19f), 0.0f, -F(b, 11.2f, -12.91f), 0);
}

/* The 25..26 range test keeps an empty asm between its two compares so gcc does not fold it into one unsigned test. */
void get_sight_on_cntrl_param_player_expression(int *p0, int *p1, int *p2, float *f3, float *f4, float *f5, float *f6,
                                                float *f7, float *p8, float *p9, int *p10, int *p11, int *p12,
                                                float *p13, float *p14, float *p15, float *p16, float *p17,
                                                float *p18, void *obj)
{
    ExpressionParam param __attribute__((aligned(16)));
    ObjCharacter *chr = GetCharacterClass(obj);
    int s0;
    int s3;
    float z;

    s0 = chr->motion == 0 ? 1 : (((MotionDef *)chr->motion)->flags6C >> 10) & 0x1F;
    *p0 = 0;
    *p1 = 2;
    *p2 = 0;
    *(int *)f3 = 0;
    z = *f3;
    *f5 = z;
    *f4 = z;
    *f7 = z;
    *f6 = z;
    *p9 = z;
    *p8 = z;
    *p12 = 0;
    *p11 = 0;
    *p10 = 0;
    *p15 = z;
    *p14 = z;
    *p13 = z;
    *p16 = 89.0f;
    *p17 = -89.0f;
    *p18 = z;
    if (s0 < 13) {
        if (s0 >= 11)
            *p2 = 1;
    }
    s3 = s0 < 0x18;
    if (s3 && !(s0 < 13))
        *f3 = 0.5f;
    else
        *f3 = 0.29999999f;
    if (s0 < 0x1B && !({ ASM_BARRIER(""); s0 < 0x19; })) {
        *f4 = 10.0f;
        *f5 = -10.0f;
        *f6 = 80.0f;
        *f7 = -80.0f;
    }
    switch (s0) {
    case 2:
    case 13:
    case 0x18:
        *p8 = 30.0f;
        *p9 = -30.0f;
        break;
    }
    switch (s0) {
    case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
    case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23:
    case 25: case 26:
        if ((unsigned)(s0 - 0x19) < 2) {
            *p0 = 1;
            *p1 = 0;
        } else {
            *p1 = 1;
        }
        initExpressionParam(&param, s0);
        *p10 = 1;
        *p13 = param.yaw;
        if (param.leftCtrl == 0)
            *p11 = 1;
        if (param.rightCtrl == 0)
            *p12 = 1;
        {
            float a = param.leftAngle;
            float b = param.rightAngle;
            *p16 = a;
            *p14 = a;
            *p17 = b;
            *p15 = b;
        }
        *p16 = *p16 + 1.0f;
        *p17 = *p17 - 1.0f;
        break;
    case 13:
    case 24:
    default:
        break;
    }
    if (s0 < 0x1A && !s3)
        *p18 = -5.0f;
    else
        *p18 = 5.0f;
}

static float getExpressionYaw(void *player, int kind, void *obj)
{
    ExpressionParam param;
    void *change = nico_playerGetExpressionChange(player);
    float yaw = 0;
    float *r;

    constructor_expression_change(change);
    if (kind >= 3) {
        if (kind < 13)
            goto add;
        if (kind < 24) {
            if (kind >= 14) {
            add:
                initExpressionParam(&param, kind);
                add_element_expression_change(change, kind, param.leftCtrl, param.rightCtrl, param.yaw * 0.0174532925f,
                                              param.leftAngle * 0.0174532925f, param.rightAngle * 0.0174532925f);
            }
        }
    }
    if (is_doing_nico_sight_on(obj) == 1)
        yaw = get_object_local_base_yaw_nico_sight_on(obj);
    r = doit_expression_change(change, kind, yaw, player);
    return r ? r[1] : 0;
}

static int func_0008F328(unsigned int kind)
{
    switch (kind) {
    case 0:
    case 1:
    case 4:
    case 6:
    case 8:
    case 10:
    case 12:
    case 15:
    case 17:
    case 19:
    case 21:
    case 23:
        return 1;
    }
    return 0;
}

static void setExpressionPose26(void *node, float x0, float y0, float scaleX, float scaleY)
{
    setExpressionPose25(node, x0, y0, scaleX, scaleY);
}

static void setExpressionPose13(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.043633230961859226f, scaleY * 0.043633230961859226f, 1.0f, 0.9f, 1.5f);
    setExpressionPoseNoLimit(node, x0, y0, scaleX, scaleY);
}

static void setExpressionPose14(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0872664626f, scaleY * 0.0872664626f, 1.2f, 1.0f, 1.5f);
    setExpressionPoseNoLimit(node, x0, y0, scaleX, scaleY);
}

static void setExpressionPose16(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0872664626f, scaleY * 0.0872664626f, 1.2f, 1.0f, 1.5f);
    setExpressionPoseNoLimit(node, x0, y0, scaleX, scaleY);
}

static void setExpressionPose18(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0872664626f, scaleY * 0.0872664626f, 1.2f, 1.0f, 1.5f);
    setExpressionPoseNoLimit(node, x0, y0, scaleX, scaleY);
}

static void setExpressionPose20(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0872664626f, scaleY * 0.0872664626f, 1.2f, 1.0f, 1.5f);
    setExpressionPoseNoLimit(node, x0, y0, scaleX, scaleY);
}
