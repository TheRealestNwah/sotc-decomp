#ifndef GAMECORE_PLAYER_EXPRESSION_H
#define GAMECORE_PLAYER_EXPRESSION_H

/* GAMECORE player expression (src/xff/GAMECORE/player_expression.c). Names of fields and types are descriptive; a field
 * named rateNN is at offset 0xNN. */

typedef struct {
    char pad0[0x180];
    float dt;
} GcGlobal;

/* One expression type's parameters, set by func_00081FF0; angles in degrees. */
typedef struct {
    float speed;
    float yaw;
    float leftAngle;
    int leftCtrl; /* script control that turns the player past leftAngle, or 0 */
    float rightAngle;
    int rightCtrl;
    float leftRate;
    float rightRate;
    float rate20; /* pitch above zero */
    float rate24; /* pitch below zero */
} ExpressionParam;

void init_player_expression(void *obj);
void nico_playerExpression(void *obj);
float test(float c0, float c1, float c2, float c3, float c4, float c5, float x, float y);
float horse_hoist_sword(float c0, float c1, float c2, float c3, float c4, float c5, float x, float y);
void get_sight_on_cntrl_param_player_expression(int *p0, int *p1, int *p2, float *f3, float *f4, float *f5, float *f6,
                                                float *f7, float *p8, float *p9, int *p10, int *p11, int *p12,
                                                float *p13, float *p14, float *p15, float *p16, float *p17,
                                                float *p18, void *obj);

#endif
