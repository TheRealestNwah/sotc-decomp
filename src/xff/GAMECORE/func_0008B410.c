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
    float maxX = 1.2f, minX = -1.2f, maxY = 1.0f, minY = -1.0f;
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
static void func_0008B410(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0872664626f, scaleY * 0.0872664626f);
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
