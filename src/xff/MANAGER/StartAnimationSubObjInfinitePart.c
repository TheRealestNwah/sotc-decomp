/* Parked: 8 diffs (was 12; case 47 stores c, d, b in that order, which matches it. The same order in the wind cases gives 10, all 24 orders of the four stores 8 or worse: there the Original keeps layout + 0x48 in $t2 where we reuse $v1) (was 14). Switch on type (2..48): 2 func_00090D28, 4 wind, 7 camera vibration, 12 SE, 39-42 camera region, 45 func_00090DC0, 47 volume shape, 48 wind box. The case bodies are in the Original order (4, 48, 47, 2, 45, 7, 12, 39-42). The wind cases share the function-level wp/tmp, hold &wp in a pointer set before GetLayoutClass, and keep layout block-local. Case 47 hands the kick a second pointer to wp (q), from the permuter. Remaining: the 0x48/0x40 field addresses are scheduled in a different order in the three wind cases, and case 47 sets its two constant arguments in the other order. */
#ifdef NONMATCHING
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

#define WIND_CASE(update_args, kick)                                                       \
    {                                                                                      \
        char *layout;                                                                      \
        update_args;                                                                       \
        p = &wp;                                                                           \
        layout = GetLayoutClass(obj);                                                      \
        p->a = layout + 0x1B8;                                                             \
        wp.b = layout + 0x48;                                                              \
        wp.d = layout + 0x44;                                                              \
        wp.c = layout + 0x40;                                                              \
        SetGeometryPointerNodePosState(tmp, obj, 0, IdentityQuaternion, ZeroPoint);        \
        result = kick(handle, p);                                                        \
    }

int StartAnimationSubObjInfinitePart(int a0, int obj, int a2, char *a3, int a4, int type, char *a6,
                                     int handle)
{
    int result = 0;
    WindParam wp;
    WindParam *p;
    char tmp[0x40];
    char *layout;

    switch (type) {
    case 4:
        WIND_CASE(updateWindGeo(obj, a3, 0, a6, handle, 1), SequenceKickWind)
        break;
    case 48:
        WIND_CASE(updateWindGeo(obj, a3, 0, a6, handle, 1), SequenceKickWindBox)
        break;
    case 47:
    {
        char *layout;
        WindParam *q;
        updateVolumeShapePQSGeo(obj, a3, 0, a6, handle, 1, 0);
        p = q = &wp;
        layout = GetLayoutClass(obj);
        q->a = layout + 0x1B8;
        wp.c = layout + 0x40;
        wp.d = layout + 0x44;
        wp.b = layout + 0x48;
        SetGeometryPointerNodePosState(tmp, obj, 0, IdentityQuaternion, ZeroPoint);
        result = SequenceKickWindVolumeShape(handle, q);
    }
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
        result = func_00090C20(kickEffect, handle, obj, a3, a0, obj, 0, IdentityQuaternion, ZeroPoint);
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
#endif
