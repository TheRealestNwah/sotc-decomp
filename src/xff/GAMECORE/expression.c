/* Expression controller: the pose values of the root and of up to 30 nodes, blended by an interpolation ratio,
 * and the table of motions that change the expression. */

#include "object_class.h"

typedef struct {
    char unk0[0xC];
} InterpValue;

typedef struct {
    int id;
    float x;
    float y;
    union { int i; float f; } z;
    InterpValue v[3];
} ExprBlock;

typedef struct {
    ExprBlock block;
    int mode;
} ExprNode;

typedef struct {
    int obj;
    char status[0x10];
    char ratio[0x20];
    ExprBlock root[2];
    int count;
    ExprNode node[30];
} Expression;

typedef struct {
    int type;
    float yaw;
    float max;
    int motionMax;
    float min;
    int motionMin;
} ExprChange;

typedef struct {
    int count;
    ExprChange e[5];
} ExprChangeList;

extern ObjCharacter *GetCharacterClass(int);
extern void GAMEUTIL_reset_status_manager(void *, int);
extern void GAMEUTIL_doit_status_manager(void *, int, int, float);
extern int GAMEUTIL_is_status_change_status_manager(void *);
extern int GAMEUTIL_get_cur_status_status_manager(void *);
extern int GAMEUTIL_get_pre_changed_status_status_manager(void *);
extern void GAMEUTIL_constructor_interp_ratio_cntrl(void *);
extern void GAMEUTIL_reset_interp_ratio_cntrl(void *);
extern void GAMEUTIL_set_param_interp_ratio_cntrl(void *, float, float);
extern void GAMEUTIL_doit_interp_ratio_cntrl(void *, float);
#ifdef TARGET_PC
#define GAMEUTIL_doit_interp_ratio_cntrl(a0, a1) ((float (*)(int, float))GAMEUTIL_doit_interp_ratio_cntrl)(a0, a1)
#endif
extern float GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(void *);
extern float GAMEUTIL_reset_interp_value_cntrl(void *, float);
extern void GAMEUTIL_doit_interp_value_cntrl(void *, void *, float);
#ifdef TARGET_PC
#define GAMEUTIL_doit_interp_value_cntrl(a0, a1, a2) \
    ((float (*)(int, int, float))GAMEUTIL_doit_interp_value_cntrl)(a0, a1, a2)
#endif
extern float GAMEUTIL_get_interp_value_interp_value_cntrl(void *);
extern float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(float, float);
extern void SCRRequestMotionDirect(void *, int);
extern void _setRootXYZHPB(int, int, int, float, float, float, float, float, float, int, int);
#ifdef TARGET_PC
#define _setRootXYZHPB(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10) \
    ((void (*)(int, int, int, int, int, float, float, float, float, float, float))_setRootXYZHPB)(a0, a1, a2, a9, a10, a3, a4, a5, a6, a7, a8)
#endif
extern void _setNodeHPB(int, int, int, int, int, float, float, float);

static inline void resetBlock(ExprBlock *b)
{
    b->id = 0;
    b->z.i = 0;
    b->y = 0;
    b->x = 0;
    GAMEUTIL_reset_interp_value_cntrl(&b->v[0], b->z.f);
    GAMEUTIL_reset_interp_value_cntrl(&b->v[1], 0.0f);
    GAMEUTIL_reset_interp_value_cntrl(&b->v[2], 0.0f);
}

static inline void resetPair(ExprBlock *p)
{
    p[0].id = 0;
    p[0].z.i = 0;
    p[0].y = 0;
    p[0].x = 0;
    GAMEUTIL_reset_interp_value_cntrl(&p[0].v[0], p[0].z.f);
    GAMEUTIL_reset_interp_value_cntrl(&p[0].v[1], 0.0f);
    GAMEUTIL_reset_interp_value_cntrl(&p[0].v[2], 0.0f);
    p[1].id = 0;
    p[1].z.i = 0;
    p[1].y = 0;
    p[1].x = 0;
    GAMEUTIL_reset_interp_value_cntrl(&p[1].v[0], p[1].z.f);
    GAMEUTIL_reset_interp_value_cntrl(&p[1].v[1], 0.0f);
    GAMEUTIL_reset_interp_value_cntrl(&p[1].v[2], 0.0f);
}

void init_expression(Expression *ex, int obj)
{
    int i;
    ExprNode *s;

    ex->obj = obj;
    GAMEUTIL_reset_status_manager(ex->status, 0);
    GAMEUTIL_constructor_interp_ratio_cntrl(ex->ratio);
    resetPair(ex->root);
    ex->count = 0;
    for (i = 0; i < 30; i++) {
        s = &ex->node[i];
        resetBlock(&s->block);
        s->mode = 0;
    }
}

void doit_expression(Expression *ex, float a, float b)
{
    int i;
    ObjCharacter *cls = GetCharacterClass(ex->obj);
    int s4 = (int)cls->skeleton;
    int s8 = (int)cls->localQuats;
    char *ic = ex->ratio;
    InterpValue *p44;
    ExprBlock *p;
    InterpValue *q;
    InterpValue *r;
    InterpValue *t;
    InterpValue *u;
    InterpValue *w;
    Expression *m;
    float f0, f1, f2, f3, f4;

    if (GAMEUTIL_is_status_change_status_manager(ex->status) == 1)
        GAMEUTIL_reset_interp_ratio_cntrl(ic);
    p44 = &ex->root[0].v[0];
    GAMEUTIL_set_param_interp_ratio_cntrl(ic, 0.0f, a);
    p = ex->root;
    GAMEUTIL_doit_interp_ratio_cntrl(ic, b);
    t = &ex->root[0].v[1];
    u = &ex->root[0].v[2];
    GAMEUTIL_doit_interp_value_cntrl(p44, ic, p[0].x);
    q = &ex->root[1].v[0];
    r = &ex->root[1].v[1];
    GAMEUTIL_doit_interp_value_cntrl(t, ic, p[0].y);
    i = 0;
    GAMEUTIL_doit_interp_value_cntrl(u, ic, p[0].z.f);
    w = &ex->root[1].v[2];
    GAMEUTIL_doit_interp_value_cntrl(q, ic, p[1].x);
    GAMEUTIL_doit_interp_value_cntrl(r, ic, p[1].y);
    GAMEUTIL_doit_interp_value_cntrl(w, ic, p[1].z.f);
    f0 = GAMEUTIL_get_interp_value_interp_value_cntrl(q);
    f1 = GAMEUTIL_get_interp_value_interp_value_cntrl(r);
    f2 = GAMEUTIL_get_interp_value_interp_value_cntrl(w);
    f3 = GAMEUTIL_get_interp_value_interp_value_cntrl(p44);
    f4 = GAMEUTIL_get_interp_value_interp_value_cntrl(t);
    _setRootXYZHPB(s4, s8, (int)(cls->motionQuat), f0, f1, f2, f3, f4,
                   GAMEUTIL_get_interp_value_interp_value_cntrl(u), (int)(cls->position), (int)(cls->scale));
    *(volatile float *)&p[0].x = 0.0f;
    *(volatile float *)&p[1].z.f = 0.0f;
    *(volatile float *)&p[0].y = 0.0f;
    *(volatile float *)&p[0].z.f = 0.0f;
    *(volatile int *)&p[1].id = 0;
    *(volatile float *)&p[1].x = 0.0f;
    *(volatile float *)&p[1].y = 0.0f;
    if (*(volatile int *)&ex->count > 0) {
        m = ex;
        do {
            float g0, g1;
            GAMEUTIL_doit_interp_value_cntrl(&m->node[0].block.v[0], ic, m->node[0].block.x);
            GAMEUTIL_doit_interp_value_cntrl(&m->node[0].block.v[1], ic, m->node[0].block.y);
            i++;
            GAMEUTIL_doit_interp_value_cntrl(&m->node[0].block.v[2], ic, m->node[0].block.z.f);
            g0 = GAMEUTIL_get_interp_value_interp_value_cntrl(&m->node[0].block.v[0]);
            g1 = GAMEUTIL_get_interp_value_interp_value_cntrl(&m->node[0].block.v[1]);
            _setNodeHPB(*(int *)(m->node[0].block.id + 8), s4, s8, (int)(cls->motionQuat), m->node[0].mode, g0, g1,
                        GAMEUTIL_get_interp_value_interp_value_cntrl(&m->node[0].block.v[2]));
            *(int *)&m->node[0].block.x = 0;
            *(int *)&m->node[0].block.y = 0;
            *(int *)&m->node[0].block.z.f = 0;
            m = (Expression *)((char *)m + sizeof(ExprNode));
        } while (i < ex->count);
    }
}

static inline void resetInterp(void *p)
{
    GAMEUTIL_reset_interp_value_cntrl(p, 0.0f);
}

/* Each access recomputes the node address, which gives the original
   (n * size) + w operand order. */
#define NODE (&ex->node[n])

void add_node_expression(Expression *ex, int id)
{
    int n = ex->count;

    if (n >= 30)
        return;
    NODE->block.z.i = 0;
    NODE->block.id = 0;
    NODE->block.y = 0;
    NODE->block.x = 0;
    GAMEUTIL_reset_interp_value_cntrl(&NODE->block.v[0], NODE->block.z.f);
    resetInterp(&NODE->block.v[1]);
    resetInterp(&NODE->block.v[2]);
    NODE->mode = 0;
    NODE->block.id = id;
    ex->count++;
}

void update_type_expression(Expression *ex, int state, float delta)
{
    GAMEUTIL_doit_status_manager(ex->status, state, 0, delta);
}

void set_root_node_data_expression(Expression *ex, float x0, float y0, float z0, float x1, float y1, float z1)
{
    ExprBlock *root = ex->root;

    root[1].z.f = z1;
    root[0].x = x0;
    root[0].y = y0;
    root[0].z.f = z0;
    root[1].x = x1;
    root[1].y = y1;
    root[1].id = 0;
}

void set_node_data_expression(Expression *ex, int id, int mode, float x, float y, float z)
{
    ExprNode *e;
    int n;
    int i;

    if (id == 0)
        return;
    n = ex->count;
    i = 0;
    if (n > 0) {
        e = ex->node;
        do {
            if (e->block.id == id) {
                e->block.x = x;
                e->block.y = y;
                e->block.z.f = z;
                e->mode = mode;
                return;
            }
            i++;
            e++;
        } while (i < n);
    }
}

int get_cur_type_expression(Expression *ex)
{
    return GAMEUTIL_get_cur_status_status_manager(ex->status);
}

int get_pre_type_expression(Expression *ex)
{
    return GAMEUTIL_get_pre_changed_status_status_manager(ex->status);
}

float GAMEUTIL_get_cur_interp_ratio_expression(Expression *ex)
{
    return GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(ex->ratio);
}

void constructor_expression_change(ExprChangeList *list)
{
    ExprChange *e = list->e;
    int i;

    list->count = 0;
    for (i = 4; i >= 0; --i, ++e) {
        e->type = 0;
        e->yaw = 0.0f;
        e->min = 0.0f;
        e->max = 0.0f;
        e->motionMin = 0;
        e->motionMax = 0;
    }
}

void add_element_expression_change(volatile ExprChangeList *list, int type, int motionMax, int motionMin, float yaw,
                                   float max, float min)
{
    int count = list->count;
    char *base = (char *)(count * sizeof(ExprChange) + (int)list);

    if (count < 5) {
        volatile ExprChange *e = (ExprChange *)(base + 4);

        e->motionMin = motionMin;
        *(volatile int *)(base + 4) = type;
        e->yaw = yaw;
        e->max = max;
        e->motionMax = motionMax;
        e->min = min;
        list->count += 1;
    }
}

ExprChange *doit_expression_change(ExprChangeList *list, int type, void *motion, float yaw)
{
    int i;
    for (i = 0; i < list->count; i++) {
        ExprChange *e = &list->e[i];
        int r = 0;
        if (e->type == type) {
            float d = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(e->yaw, yaw);
            if (0.0f <= d) {
                if (e->max <= d)
                    SCRRequestMotionDirect(motion, e->motionMax);
            } else {
                if (d <= e->min)
                    SCRRequestMotionDirect(motion, e->motionMin);
            }
            r = 1;
        }
        if (r == 1)
            return e;
    }
    return 0;
}
