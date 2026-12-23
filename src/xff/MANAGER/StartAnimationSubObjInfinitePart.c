extern char *GetLayoutClass();
extern void SetGeometryPointerNodePosState();
extern int SequenceKickWind();
extern int SequenceKickWindBox();
extern int SequenceKickWindVolumeShape();
extern int add_object_animation_camera_region();
extern char IdentityQuaternion[];
extern char ZeroPoint[];
static void updateWindGeo();
static void updateVolumeShapePQSGeo();
static void updateCamVibGeo();
static void updateSEGeo();
static void update_camera_region_geometry();
static int func_00090C20();
static int func_00090DC0();
static int func_00090D28();
static int func_00090E58();
static void kickEffect();

typedef struct {
    char *a;
    char *b;
    char *c;
    char *d;
} WindParam;

/* Fills in what a wind kick needs from the object's layout class. */
static inline WindParam *windParam(int obj, WindParam *w, char *gp)
{
    WindParam *p = w;
    char *layout = GetLayoutClass(obj);

    p->a = layout + 0x1B8;
    p->c = layout + 0x40;
    p->d = layout + 0x44;
    p->b = layout + 0x48;
    SetGeometryPointerNodePosState(gp, obj, 0, IdentityQuaternion, ZeroPoint);
    return p;
}

int StartAnimationSubObjInfinitePart(int a0, int obj, int a2, char *a3, int a4, int type, char *a6,
                                     int handle)
{
    int result = 0;
    WindParam wp;
    char tmp[0x40];

    switch (type) {
    case 4:
        updateWindGeo(obj, a3, 0, a6, handle, 1);
        result = SequenceKickWind(handle, windParam(obj, &wp, tmp));
        break;
    case 48:
        updateWindGeo(obj, a3, 0, a6, handle, 1);
        result = SequenceKickWindBox(handle, windParam(obj, &wp, tmp));
        break;
    case 47:
        updateVolumeShapePQSGeo(obj, a3, 0, a6, handle, 1, 0);
        result = SequenceKickWindVolumeShape(handle, windParam(obj, &wp, tmp));
        break;
    case 2:
        result = func_00090D28(obj, a3, a3, a6 + 0x10, handle, a2);
        break;
    case 45:
        result = func_00090DC0(obj, a3, a3, a6 + 0x10, handle, a2);
        break;
    case 7:
        updateCamVibGeo(obj, a3, 0, a6 + 0x10, handle, 1);
        result = func_00090E58(handle, obj, 0);
        break;
    case 12:
        updateSEGeo(0, obj, a3, a3, 0, a6 + 0x10, handle, 1);
        result =
            func_00090C20(kickEffect, handle, obj, a3, a0, obj, 0, IdentityQuaternion, ZeroPoint);
        break;
    case 39:
    case 40:
    case 41:
    case 42:
        update_camera_region_geometry(obj, a3, 0, a6, type);
        add_object_animation_camera_region(obj, handle, type);
        break;
    }
    return result;
}
