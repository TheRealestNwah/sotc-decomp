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
static void func_000841C0(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0872664626f, scaleY * 0.0872664626f);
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
