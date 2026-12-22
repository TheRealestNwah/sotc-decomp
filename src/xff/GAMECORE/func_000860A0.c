extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern float powf(float, float);
extern void set_root_node_data_expression(void *, float, float, float, float, float, float);
extern void set_node_data_expression(void *, void *, float, float, float, int);
extern void *SkelFocusDef_PLAYER_HARA;
extern void *SkelFocusDef_PLAYER_MUNE;
extern void *SkelFocusDef_PLAYER_KUBI;
extern void *SkelFocusDef_PLAYER_HEAD;
extern void *SkelFocusDef_PLAYER_LEFT_SHOULDER;
extern void *SkelFocusDef_PLAYER_JOWA_L;
extern void *SkelFocusDef_PLAYER_HAND_A_L;
extern void *SkelFocusDef_PLAYER_RIGHT_SHOULDER;
extern void *SkelFocusDef_PLAYER_JOWA_R;
extern void *SkelFocusDef_PLAYER_UDE_R;
extern void *SkelFocusDef_PLAYER_HAND_A_R;
extern void *SkelFocusDef_PLAYER_RIGHT_WAIST;
extern void *SkelFocusDef_PLAYER_MOMO_L;
extern void *SkelFocusDef_PLAYER_MOMO_R;
extern void *SkelFocusDef_PLAYER_SUNE_R;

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
static void func_000860A0(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0872664626f, scaleY * 0.0872664626f);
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
