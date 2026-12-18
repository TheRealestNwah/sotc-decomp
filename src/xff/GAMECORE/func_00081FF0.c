/* func_00081FF0: Parked attempt, 116 diffs, same size. Archived draft (dropped at 137) plus edits from tools/sweep.py (empty asm / register pin). Remaining: register allocation and scheduling. */
#ifdef NONMATCHING
typedef struct {
    float speed;
    float yaw;
    float leftAngle;
    int leftCtrl;
    float rightAngle;
    int rightCtrl;
    float leftRate;
    float rightRate;
    float rate20;
    float rate24;
} ExpressionParam;

extern int ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
extern int ScriptCtrlDef_SCRPlayerExpressionTurnRight;

void func_00081FF0(ExpressionParam *p, int kind)
{
    float yaw, l, r, lr;
    int lc;

    p->leftRate = p->rightRate = p->rate20 = p->rate24 = 0.63661975f;
    p->speed = 5.0f;
    p->yaw = 0.0f;
    p->leftAngle = 0.0f;
    p->leftCtrl = 0;
    p->rightAngle = 0.0f;
    p->rightCtrl = 0;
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
        p->rightAngle = -70.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        p->leftRate = p->rightRate = 0.79577476f;
        break;
    case 5:
    case 6:
        p->yaw = 144.0f;
        p->leftAngle = 80.0f;
        p->rightAngle = -80.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        p->leftRate = p->rightRate = 0.79577476f;
        break;
    case 9:
    case 10:
        p->yaw = 0.0f;
        p->leftAngle = 100.0f;
        p->rightAngle = -100.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        break;
    case 11:
    case 12:
        p->yaw = 180.0f;
        p->leftAngle = 100.0f;
        p->rightAngle = -100.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        break;
    case 13:
        p->leftRate = p->rightRate = 0.63661975f;
        break;
    case 14:
    case 15:
        p->yaw = 0.0f;
        p->leftAngle = 80.0f;
        p->rightAngle = -70.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        p->leftRate = p->rightRate = 0.79577476f;
        break;
    case 16:
    case 17:
        p->yaw = 144.0f;
        p->leftAngle = 80.0f;
        p->rightAngle = -80.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        p->leftRate = p->rightRate = 0.79577476f;
        break;
    case 7:
    case 8:
    case 18:
    case 19:
        p->yaw = -72.0f;
        p->leftAngle = 40.0f;
        p->rightAngle = -80.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        p->leftRate = p->rightRate = 0.79577476f;
        break;
    case 20:
    case 21:
        p->yaw = 0.0f;
        __asm__ volatile("");
        p->leftAngle = 65.0f;
        p->rightAngle = -125.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        break;
    case 22:
    case 23:
        p->yaw = 180.0f;
        p->leftAngle = 65.0f;
        p->rightAngle = -125.0f;
        p->leftCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnLeft;
        p->rightCtrl = ScriptCtrlDef_SCRPlayerExpressionTurnRight;
        break;
    case 2:
    case 24:
        p->leftRate = p->rightRate = 1.9098594f;
        break;
    case 25:
    case 26:
        p->leftAngle = 85.0f;
        p->rightAngle = -85.0f;
        break;
    }
    yaw = p->yaw;
    l = p->leftAngle;
    r = p->rightAngle;
    lc = p->leftCtrl;
    lr = p->leftRate;
    p->yaw = -yaw;
    p->leftAngle = -r;
    p->rightAngle = -l;
    p->leftCtrl = p->rightCtrl;
    p->rightCtrl = lc;
    p->leftRate = p->rightRate;
    p->rightRate = lr;
}

#endif
