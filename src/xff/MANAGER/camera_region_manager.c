/* MANAGER camera region manager (init_col_attr_table_segment .. func_000E8FD0): the regions made from collision
 * attributes, the table of regions attached to objects, and the choice of the region that applies. */
#include "port.h"
#include "object_class.h"
#include "manager/camera_region_manager.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

#define OBJECT_REGION_MAX 50

typedef struct {
    EE_LONG id;
    unsigned int ref;
    int pad;
} ColAttrEntry;

typedef struct {
    char pad0[0xC];
    int count;
    ColAttrEntry *entries;
} ColAttrSegment;

extern int *DldSysUndefSymbol;
extern int rootPtn;
extern CameraRegion *B_0015E350[OBJECT_REGION_MAX]; /* regions attached to objects */
extern int D_00139F44; /* regions made from collision attributes */
extern CameraRegion **D_00139F48;
extern int D_00139F4C;
extern int D_00139F50;

extern int strcmp(const char *, const char *);
extern void *memset(void *, int, unsigned int);
extern void *iosMallocAlign(void *, int, int);
extern ObjLayout *GetLayoutClass(void *);
extern void *initLayoutObjVU0Secure(char *, void *, int, void *);

static CameraRegion *func_000E8F50(int type, unsigned EE_LONG key);
static CameraRegion *func_000E8FD0(CameraRegion *region);

static inline void *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != (char *)DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        char *definition = *(char **)(module + 8);
        char *data = *(char **)(module + 0x10);
        return data + index * *(int *)(definition + 0xC);
    }
    return 0;
}

void init_col_attr_table_segment(ColAttrSegment *seg)
{
    ColAttrEntry *e;
    int i;
    int n;
    char buf[0x3C];

    if (D_00139F48 != 0) {
#ifdef TARGET_PC
        {
            __builtin_trap(); /* break 0 */
        } /* set up twice */
#else
        __asm__ __volatile__("break 0"); /* set up twice */
#endif
        return;
    }
    n = seg->count;
    e = seg->entries;
    D_00139F44 = n;
    D_00139F48 = iosMallocAlign(&rootPtn, n * 4, 16);
    for (i = 0; i < D_00139F44; i++) {
        void *obj;
        memset(buf, 0, 0x3C);
        obj = initLayoutObjVU0Secure("col_attr_camera_region", &rootPtn, 0, buf);
        D_00139F48[i] = create_and_init_camera_region(1, 0, e[i].id, obj, resourceData(&e[i].ref), &rootPtn);
    }
}

CameraRegion *is_this_camera_region_alive(CameraRegion *region, int id)
{
    int i;

    if (region != 0) {
        for (i = 0; i < OBJECT_REGION_MAX; i++) {
            if (region == B_0015E350[i]) {
                if (is_have_region_camera_region(B_0015E350[i]) == 1)
                    return B_0015E350[i];
                return 0;
            }
        }
        for (i = 0; i < D_00139F44; i++) {
            if (region == D_00139F48[i])
                return region;
        }
        if (id != -1) {
            for (i = 0; i < OBJECT_REGION_MAX; i++) {
                if (id == get_manage_object_id_camera_region(B_0015E350[i])) {
                    if (is_have_region_camera_region(B_0015E350[i]) == 1)
                        return B_0015E350[i];
                    return 0;
                }
            }
            for (i = 0; i < D_00139F44; i++) {
                if (id == get_manage_object_id_camera_region(D_00139F48[i]))
                    return D_00139F48[i];
            }
        }
    }
    return 0;
}

void init_camera_region_manager(void)
{
    memset(B_0015E350, 0, sizeof(B_0015E350));
}

void doit_camera_region_manager(void *arg, float t)
{
    int i;
    for (i = 0; i < OBJECT_REGION_MAX; i++) {
        if (B_0015E350[i] != 0) {
            doit_camera_region(B_0015E350[i], arg, t);
        }
    }
}

static inline int definitionCount(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? t[3] : 0;
}

static inline void *definitions(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (void *)t[4] : 0;
}

CameraRegionDefinition *get_camera_region_resource_id_by_name(unsigned int *resource, const char *name)
{
    if (resource != 0) {
        CameraRegionDefinition *definition = definitions(resource);
        int i;
        for (i = 0; i < definitionCount(resource); i++) {
            if (strcmp(definition[i].name, name) == 0)
                return &definition[i];
        }
    }
    return 0;
}

int add_object_animation_camera_region(void *obj, CameraRegionMetadata *metadata, int shape)
{
    int i;
    if (obj != 0 && metadata != 0) {
        for (i = 0; i < OBJECT_REGION_MAX; i++) {
            if (B_0015E350[i] == 0) {
                B_0015E350[i] = create_and_init_camera_region(0, shape, 0, obj, metadata, &rootPtn);
                return 1;
            }
        }
    }
    return 0;
}

int delete_object_animation_camera_region(void *obj)
{
    int i;
    if (obj != 0) {
        for (i = 0; i < OBJECT_REGION_MAX; i++) {
            if (B_0015E350[i] != 0 && B_0015E350[i]->object == obj) {
                check_free_camera_region((void **)&B_0015E350[i]);
                return 1;
            }
        }
    }
    return 0;
}

static inline float distanceSquare(float *a, float *b)
{
    float d;
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &VF(7), sizeof(d)); d = d_; }
    }
#else
    __asm__ __volatile__("lqc2 vf05, 0x0(%1)\n"
                         "lqc2 vf06, 0x0(%2)\n"
                         "vsub.xyzw vf07, vf05, vf06\n"
                         "vmul.xyz vf07, vf07, vf07\n"
                         "vaddy.x vf07, vf07, vf07y\n"
                         "vaddz.x vf07, vf07, vf07z\n"
                         "qmfc2 %0, vf07\n"
                         : "=r"(d) : "r"(a), "r"(b));
#endif
    return d;
}

/* An empty asm after the distanceSquare call keeps the Original order. */
void *get_apply_camera_region(void *obj, int type, unsigned EE_LONG key, CameraRegion *current, void *camera, int boss)
{
    float pos[4] __attribute__((aligned(16)));
    int i;
    int bestPriority = 0;
    CameraRegion *best;
    float bestDist = 3.4028235e38f;

    *(s128 *)pos = *(s128 *)GetLayoutClass(obj)->worldPos;
    best = func_000E8F50(type, key);
    if (best)
        bestPriority = best->metadata->priority;
    for (i = 0x31; i >= 0; i--) {
        CameraRegion *region = B_0015E350[0x31 - i];
        CameraRegionMetadata *entry;
        register char *layout REGPIN("$3");
        register int priority REGPIN("$4");
        float dist;
        if (!region)
            continue;
        layout = GetLayoutClass(region->object);
        entry = region->metadata;
        priority = entry->priority;
        if (priority < bestPriority)
            continue;
        {
            register char *l2 REGPIN("$3") = layout;
#ifdef TARGET_PC
            {
                { __typeof__((l2) + 0) d_; __builtin_memcpy(&d_, (char *)(l2) + 0x134, 4); l2 = d_; }
            }
#else
            __asm__("lw %0, 0x134(%0)" : "+r"(l2));
#endif
            dist = distanceSquare(pos, (float *)l2);
            ASM_BARRIER_VOLATILE("");
        }
        if (region == current) {
            dist -= 1.0f;
            if (dist < 0.0f)
                dist = 0.0f;
        }
        if (bestPriority < priority || dist < bestDist) {
            if (is_clear_camera_region_condition(pos, region, current, camera, boss) == 1) {
                bestPriority = entry->priority;
                best = region;
                bestDist = dist;
            }
        }
    }
    return best;
}

void disp_object_animation_camera_region_group(int mode, int count)
{
    int i;
    int j;
    int flag;
    float alpha;

    for (i = 0; i < 2; i++) {
        if (i != 0 && mode != 1)
            continue;
        flag = 1;
        alpha = 1.0f;
        if (i == 1) {
            alpha = 0.2f;
            flag = 0;
        }
        for (j = 0; j < OBJECT_REGION_MAX; j++) {
            if (B_0015E350[j])
                disp_camera_region(B_0015E350[j], alpha, (void *)flag, count);
        }
    }
}

int get_max_object_animation_camera_region(void)
{
    return OBJECT_REGION_MAX;
}

int get_cur_total_object_animation_camera_region(void)
{
    int i;
    int n = 0;
    for (i = 0; i < OBJECT_REGION_MAX; i++) {
        if (B_0015E350[i] != 0) {
            n++;
        }
    }
    return n;
}

int *get_col_attr_cam_region_select_flag(void)
{
    return &D_00139F4C;
}

int *get_col_attr_cam_region_select_index(void)
{
    return &D_00139F50;
}

/* The region for a collision attribute. */
static CameraRegion *func_000E8F50(int type, unsigned EE_LONG key)
{
    int i;

    if (type == 1) {
        key &= 0x3F000000000ULL;
        for (i = 0; i < D_00139F44; i++) {
            if (key == D_00139F48[i]->unk8) {
                return func_000E8FD0(D_00139F48[i]);
            }
        }
    }
    return 0;
}

static CameraRegion *func_000E8FD0(CameraRegion *region)
{
    if (region && region->metadata) {
        return region;
    }
    return 0;
}
