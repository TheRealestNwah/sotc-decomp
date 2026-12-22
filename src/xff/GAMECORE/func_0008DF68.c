extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern float powf(float, float);
extern float horse_hoist_sword(float, float, float, float, float, float, float, float);
extern void set_node_data_expression(void *, void *, float, float, float, int);
extern void *SkelFocusDef_PLAYER_HARA;
extern void *SkelFocusDef_PLAYER_MUNE;
extern void *SkelFocusDef_PLAYER_KUBI;
extern void *SkelFocusDef_PLAYER_HEAD;
extern void *SkelFocusDef_PLAYER_RIGHT_SHOULDER;
extern void *SkelFocusDef_PLAYER_JOWA_R;
extern void *SkelFocusDef_PLAYER_UDE_R;
extern void *SkelFocusDef_PLAYER_HAND_A_R;
extern void *SkelFocusDef_PLAYER_LEFT_SHOULDER;
extern void *SkelFocusDef_PLAYER_JOWA_L;
/* Pulls x towards its range by as much as y has already left its own, then stores both back. */
static inline void limitDirection(float *px, float *py, float rangeX, float rangeY, float maxX, float minX, float maxY, float minY, float power)
{
    float x = *px, y = *py;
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

/* Sets the player's pose from the look direction (x0: yaw, y0: pitch). Each joint angle blends between six poses. */
static void func_0008DF68(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0f, scaleY * 0.0f, 1.15f, -1.15f, 0.9f, -0.9f, 1.0f);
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
