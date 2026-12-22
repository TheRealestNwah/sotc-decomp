extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern float powf(float, float);
extern float test(float, float, float, float, float, float, float, float);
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
extern void *SkelFocusDef_PLAYER_UDE_L;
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
static void func_0008D008(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0f, scaleY * 0.0f, 1.15f, -1.15f, 0.9f, -0.9f, 1.0f);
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
