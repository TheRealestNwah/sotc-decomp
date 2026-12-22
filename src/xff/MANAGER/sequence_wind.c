/* The MANAGER sequence wind Source group (SequenceKickWind .. SequenceKickWindVolumeShape). */

#include "manager/sequence_wind.h"
#include "manager/windmanager.h"

extern unsigned char *CreateSubLinkObjByGeometryPointer(char *, int);
extern void isysRequestDeleteObj(void *);
extern void SetSubLinkObjDeleteFuncInfo(unsigned char *, int, void *, int);
static void func_000EE890(void *, WindInfo *);
extern void *GetGeometryPointerObject(char *);

static void T_000EE8C8(void *obj);

unsigned char *SequenceKickWind(void *owner, char *geometry)
{
    unsigned char *link;
    WindInfo copy, info;
    link = CreateSubLinkObjByGeometryPointer(geometry + 0x10, 8);
    info.emitter = boot_wind_emitter(owner, geometry, T_000EE8C8, link);
    info.owner = owner;
    copy = info;
    if (copy.emitter < 0) {
        isysRequestDeleteObj(link);
        link = 0;
    } else {
        SetSubLinkObjDeleteFuncInfo(link, (int)func_000EE890, &copy, sizeof(copy));
    }
    return link;
}

unsigned char *SequenceKickWindBox(void *owner, char *geometry)
{
    unsigned char *link;
    WindInfo copy, info;
    link = CreateSubLinkObjByGeometryPointer(geometry + 0x10, 8);
    info.emitter = boot_wind_emitter_by_box(owner, geometry, T_000EE8C8, link);
    info.owner = owner;
    copy = info;
    if (copy.emitter < 0) {
        isysRequestDeleteObj(link);
        link = 0;
    } else {
        SetSubLinkObjDeleteFuncInfo(link, (int)func_000EE890, &copy, sizeof(copy));
    }
    return link;
}

unsigned char *SequenceKickWindVolumeShape(void *owner, char *geometry)
{
    unsigned char *link;
    WindInfo copy, info;
    char *pointer = geometry + 0x10;
    link = CreateSubLinkObjByGeometryPointer(pointer, 8);
    info.emitter = boot_wind_emitter_by_judge_volume(owner,
        GetGeometryPointerObject(pointer), T_000EE8C8, link);
    info.owner = owner;
    copy = info;
    if (copy.emitter < 0) {
        isysRequestDeleteObj(link);
        link = 0;
    } else {
        SetSubLinkObjDeleteFuncInfo(link, (int)func_000EE890, &copy, sizeof(copy));
    }
    return link;
}

static void func_000EE890(void *object, WindInfo *info)
{
    stop_wind_emitter_callback(info->emitter);
    end_wind_emitter(info->emitter);
    stop_wind_emitter_geometry_pointer_reference(info->emitter);
}

static void T_000EE8C8(void *obj)
{
    isysRequestDeleteObj(obj);
}
