extern unsigned char *CreateSubLinkObjByGeometryPointer(char *, int);
extern char *GetGeometryPointerObject(char *);
extern char *GetLayoutClass(char *);
extern int boot_camera_lws_animation(int, char *, void *, unsigned char *,
                                     char *, float);
extern void isysRequestDeleteObj(void *);
extern void SetSubLinkObjDeleteFuncInfo(unsigned char *, int, void *, int);
extern void stop_camera_lws_animation_callback(int);
extern void end_camera_lws_animation(int);
extern void stop_camera_lws_animation_geometry_pointer_reference(int);

typedef struct {
    int handle;
    int id;
} CameraVibration;

static void func_000EE368(void *obj, int *work);
static void T_000EE3A0(void *obj);

unsigned char *SequenceKickCameraVibration(int id, char *geometry)
{
    unsigned char *link;
    char *parent = 0;
    char *object;
    char *cls;
    CameraVibration copy;
    CameraVibration info;

    link = CreateSubLinkObjByGeometryPointer(geometry, 8);
    for (object = GetGeometryPointerObject(geometry); object != 0;
         object = GetGeometryPointerObject(cls + 0xC0)) {
        cls = GetLayoutClass(object);
        if (cls == 0)
            break;
        parent = object;
        if (*(int *)(cls + 0x124) == 0)
            break;
    }
    info.handle = boot_camera_lws_animation(id, geometry, T_000EE3A0, link,
                                            parent, 0.0f);
    info.id = id;
    copy = info;
    if (copy.handle < 0) {
        isysRequestDeleteObj(link);
        link = 0;
    } else {
        SetSubLinkObjDeleteFuncInfo(link, (int)func_000EE368, &copy, 8);
    }
    return link;
}

static void func_000EE368(void *obj, int *work)
{
    stop_camera_lws_animation_callback(*work);
    end_camera_lws_animation(*work);
    stop_camera_lws_animation_geometry_pointer_reference(*work);
}

static void T_000EE3A0(void *obj)
{
    isysRequestDeleteObj(obj);
}

/* The object at the end of the chain that a geometry pointer is attached to. */
void *getBootParent(void *g)
{
    void *parent = 0;
    void *obj = GetGeometryPointerObject(g);
    char *lc;

    while (obj != 0) {
        lc = GetLayoutClass(obj);
        if (lc == 0)
            break;
        parent = obj;
        if (*(int *)(lc + 0x124) == 0)
            break;
        obj = GetGeometryPointerObject(lc + 0xC0);
    }
    return parent;
}
