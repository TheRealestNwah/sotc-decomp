typedef unsigned int u128 __attribute__((mode(TI)));

typedef union {
    u128 q;
    float f[4];
    unsigned int i[4];
} Vec4;

typedef struct {
    int width;
    int height;
    float aspect;
    float dist;
    char pad10[0x20];
    float farz;
    char pad34[0x16C];
    float m1A0[4][4];
    float m1E0[4][4];
    float m220[4][4];
    float m260[4][4];
    char pad2A0[0x200];
    float m4A0[4][4];
    char pad4E0[0x40];
    float m520[4][4];
} CameraContext;

/* The constants the model microprograms read, unpacked to VU1 address 0x3C0. */
typedef struct {
    float world[4][4];
    float m1[4][4];
    float m2[4][4];
    float m3[4][4];
    Vec4 fog;
    Vec4 fogCopy;
    float center[2];
    float scale[2];
    unsigned int end[4];
} Environment;

typedef struct {
    unsigned long dma;
    unsigned int vif0;
    unsigned int vif1;
    Environment env;
} EnvironmentPacket;

extern EnvironmentPacket **D_001360BC;
extern CameraContext *iosgluGetCameraContext(void);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void *iosAllocPacketPtrPath1(int);
extern void iosCopyMatrix(void *, void *);
extern void iosUnitMatrix(void *);
extern float getFogFactor0(void);
extern float getFogFactor1(void);
extern float getZFogNear(void);
extern float *getZFogScissorMargin(void);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void iosDlChainTail(int, void *);
extern void transMicroCode(int);

static inline void sendMicroCode(int layer, int program)
{
    iosDlPushLayer(layer);
    transMicroCode(program);
    iosDlPopLayer();
}

/* Loads every layer's microprogram set. */
static void func_0001DA30(void)
{
    sendMicroCode(2, 0);
    sendMicroCode(3, 0);
    sendMicroCode(5, 5);
    sendMicroCode(6, 5);
    sendMicroCode(0xa, 0);
    sendMicroCode(8, 0);
    sendMicroCode(0x12, 0);
    sendMicroCode(1, 0);
    sendMicroCode(9, 2);
    sendMicroCode(0x11, 0);
    sendMicroCode(0xc, 0);
    sendMicroCode(0xd, 0);
    sendMicroCode(0xf, 1);
    sendMicroCode(0xe, 1);
}

static inline EnvironmentPacket *buildEnvironment(void *m0, void *m1, void *m2, void *m3,
                                                  float specularity)
{
    float width = getDrawScreenWidth();
    float height = getDrawScreenHeight();
    EnvironmentPacket *packet = iosAllocPacketPtrPath1(sizeof(EnvironmentPacket));
    Environment *env = &packet->env;

    packet->dma = 0x60000014;
    packet->vif0 = 0x01000101;
    packet->vif1 = 0x6C1303C0;
    iosCopyMatrix(env->world, m0);
    iosCopyMatrix(env->m1, m1);
    iosCopyMatrix(env->m2, m2);
    iosCopyMatrix(env->m3, m3);
    env->fog.f[0] = getFogFactor0();
    env->fog.f[3] = getFogFactor1();
    env->fog.f[1] = specularity;
    env->fog.f[2] = specularity;
    env->fogCopy.q = env->fog.q;
    env->center[0] = 2048.0f - width * 0.5f;
    env->center[1] = 2048.0f - height * 0.5f;
    env->scale[0] = 1.0f / width;
    env->scale[1] = 1.0f / height;
    env->end[0] = 0x14000002;
    env->end[1] = 0;
    env->end[2] = 0;
    env->end[3] = 0;
    return packet;
}

static inline void setEnvironment(int layer, EnvironmentPacket *packet)
{
    iosDlChainTail(layer, packet);
    D_001360BC[layer] = packet;
}

static inline void makeProjection(float (*m)[4], CameraContext *view)
{
    float xs = view->dist / (view->width * 0.5f);
    float ys = view->dist / (view->height * 0.5f);
    float near = getZFogNear();
    float far;

    near -= *getZFogScissorMargin();
    far = view->farz;
    if (near < 10.0f) {
        near = 10.0f;
    }
    iosUnitMatrix(m);
    m[0][0] = xs;
    m[1][1] = ys;
    m[2][2] = (far + near) / (far - near);
    m[2][3] = 1.0f;
    m[3][2] = far * near * -2.0f / (far - near);
    m[3][3] = 0.0f;
}

/* Builds the per-layer environment: matrices, fog and screen constants. */
static void func_0001DB90(float specularity)
{
    float projection[4][4];
    CameraContext *camera = iosgluGetCameraContext();
    CameraContext *view = iosgluGetCameraContext();
    EnvironmentPacket *packet;

    packet = buildEnvironment(camera->m4A0, camera->m220, camera->m260, camera->m1A0, specularity);
    setEnvironment(2, packet);
    setEnvironment(3, packet);
    setEnvironment(5, packet);
    setEnvironment(6, packet);
    setEnvironment(0xa, packet);
    setEnvironment(8, packet);
    setEnvironment(0x12, packet);
    setEnvironment(9, packet);
    setEnvironment(0x11, packet);
    setEnvironment(0xf, packet);
    setEnvironment(0xe, packet);
    packet = buildEnvironment(camera->m520, camera->m220, camera->m260, camera->m1A0, specularity);
    setEnvironment(0xC, packet);
    setEnvironment(0xD, packet);
    makeProjection(projection, view);
    packet = buildEnvironment(camera->m4A0, projection, projection, camera->m1A0, specularity);
    setEnvironment(1, packet);
}
