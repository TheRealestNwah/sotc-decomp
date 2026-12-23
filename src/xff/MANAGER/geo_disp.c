/* MANAGER geometry display objects (object class 0x24). */

typedef struct {
    int name;
    int disp;
    int pad;
    int clip;
    int light;
    int flag;
} GeoDef;

typedef struct {
    char x0[0xD0];
    int disp;  /* 0xD0 */
    int pad;   /* 0xD4 */
    int clip;  /* 0xD8 */
    int xDC;
    int light; /* 0xE0 */
    int xE4;
    int flag;  /* 0xE8 */
    int name;  /* 0xEC */
} GeoDisp;

extern void *_isysCreateObj(void *, int, int, int, int, int);
extern int GetLayoutDispObjGroup(void);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern void InitSortObj(GeoDisp *, int);
extern void isysSetObjImmediateDeleteFunc(void *, int);
extern void _isysDeleteGroup(void *, void *, int);

static void func_000724E8(void);
static void func_000724F0(void *);

char *GetGeoDispClass(unsigned char *p)
{
    if (p[8] != 0x24) {
        return 0;
    }
    return (char *)p + 0x20;
}

static inline GeoDisp *geoClass(char *object)
{
    return (GeoDisp *)((unsigned char)object[8] == 0x24 ? object + 0x20 : 0);
}

char *CreateGeoDispObj(void *heap, int extra, GeoDef *definition)
{
    char *object = _isysCreateObj(heap, 0x24, 0x110, extra + 0x1000, (int)func_000724E8, 0x10);
    if (object) {
        GeoDisp *geo = geoClass(object);
        isysAddGroupWithLinkParam(object, (void *)GetLayoutDispObjGroup(), 0, 0);
        geo->name = definition->name;
        geo->disp = definition->disp;
        geo->pad = definition->pad;
        geo->clip = definition->clip;
        geo->light = definition->light;
        geo->flag = definition->flag;
        InitSortObj(geo, (int)object);
        isysSetObjImmediateDeleteFunc(object, (int)func_000724F0);
    }
    return object;
}

static void func_000724E8(void)
{
}

static void func_000724F0(void *object)
{
    _isysDeleteGroup(object, (void *)GetLayoutDispObjGroup(), 0);
}
