typedef int s128 __attribute__((mode(TI)));

extern s128 ZeroPoint;
extern s128 ZeroVector;
extern void CAM_set_all_camera_base_data(void *, void *, void *, float, float, float);
extern void constructor_camera_lws_anime_data(void *);

#define I(o) (*(int *)(a + (o)))
#define F(o) (*(float *)(a + (o)))
#define Q(o) (*(s128 *)(a + (o)))

/* Constructor of the camera work: clears the positions and vectors, the mode words and
   timers, and resets the four camera base data blocks and the LWS animation data. */
static void func_000E95E0(char *a)
{
    float zero = 0.0f;
    float one = 1.0f;

    Q(0x0) = ZeroPoint;
    Q(0x10) = ZeroVector;
    Q(0x20) = ZeroVector;
    Q(0x30) = ZeroVector;
    Q(0x40) = ZeroPoint;
    Q(0x50) = ZeroVector;
    Q(0x60) = ZeroVector;
    Q(0x70) = ZeroVector;
    I(0x8C) = 4;
    F(0xBC) = 0.1f;
    F(0xC0) = 0.4f;
    F(0xA8) = zero;
    I(0x80) = 0;
    I(0x84) = 0;
    I(0x88) = 0;
    I(0x90) = 0;
    I(0x94) = 0;
    I(0x98) = 0;
    I(0x9C) = 0;
    I(0xA0) = 0;
    F(0xA4) = zero;
    F(0xB0) = zero;
    F(0xAC) = zero;
    F(0xB4) = one;
    F(0xD4) = one;
    F(0x104) = -1.0f;
    F(0xE8) = zero;
    F(0xE4) = zero;
    F(0xE0) = zero;
    F(0xEC) = zero;
    F(0xF0) = zero;
    F(0xF4) = zero;
    F(0x100) = zero;
    I(0xB8) = 0;
    I(0xC4) = 0;
    I(0xC8) = 0;
    I(0xCC) = 0;
    I(0xD0) = 0;
    I(0xD8) = 0;
    I(0xDC) = 0;
    I(0xF8) = 0;
    I(0xFC) = 0;
    CAM_set_all_camera_base_data(a + 0x110, &ZeroPoint, &ZeroPoint, zero, zero, one);
    CAM_set_all_camera_base_data(a + 0x140, &ZeroPoint, &ZeroPoint, zero, zero, one);
    constructor_camera_lws_anime_data(a + 0x170);
    CAM_set_all_camera_base_data(a + 0x200, &ZeroPoint, &ZeroPoint, zero, zero, one);
    CAM_set_all_camera_base_data(a + 0x230, &ZeroPoint, &ZeroPoint, zero, zero, one);
    I(0x260) = 0;
}
