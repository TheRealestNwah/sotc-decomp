/* Same shape as func_000EC8C8, with the interest position from func_000ED2E8. */

typedef int s128 __attribute__((mode(TI)));
extern s128 ZeroPoint;
extern s128 ZeroVector;
extern int func_000ED2E8(void *);
extern void constructor_double_spring_interp_cntrl3D(char *, float, float);
extern void func_000ED110(char *, void *, int, void *);
extern void CAM_init_aim_angle_rot(char *, int);
extern void CAM_init_camera_warp_cntrl(char *, int, int, int);
static void func_000EC9E0(char *self, char *c)
{
  struct { s128 buf; float v[4]; } L;
  char *a = c + 0x10;
  char *b = c + 0x90;
  int boss = func_000ED2E8(&L.buf);
  float *src = *((float **) c);
  L.v[0] = src[4];
  L.v[1] = src[5];
  L.v[2] = src[6];
  L.v[3] = src[7];
  src = (int *) a;
  *src = 0;
  *((s128 *) (a + 0x10)) = ZeroPoint;
  constructor_double_spring_interp_cntrl3D(c + 0x30, 0.001f, 1.0f);
  *((int *) (a + 0x60)) = 0;
  *((s128 *) (a + 0x70)) = ZeroVector;
  func_000ED110(a, L.v, boss, &L.buf);
  CAM_init_aim_angle_rot(b, 0);
  CAM_init_aim_angle_rot(c + 0xD4, 1);
  *((int *) (b + 0x88)) = 0;
  *((int *) (b + 0x8C)) = 0;
  CAM_init_camera_warp_cntrl(self + 0x1840, 2, 3, 0);
}
