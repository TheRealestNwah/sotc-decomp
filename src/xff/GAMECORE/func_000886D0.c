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
extern void *SkelFocusDef_PLAYER_SUNE_L;
extern void *SkelFocusDef_PLAYER_TOE_L;
extern void *SkelFocusDef_PLAYER_MOMO_R;
extern void *SkelFocusDef_PLAYER_SUNE_R;
extern void *SkelFocusDef_PLAYER_TOE_R;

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
static void func_000886D0(void *node, float x0, float y0, float scaleX, float scaleY)
{
    limitDirection(&x0, &y0, scaleX * 0.0872664626f, scaleY * 0.0872664626f);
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
