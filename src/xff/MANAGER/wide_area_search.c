/* Collision search along a long segment, spread over frames: the request is answered from the second poll on. */
#include "manager/wide_area_search.h"

/* The collision group searched. */
#define wideAreaSearchGroup D_00136F80
extern int wideAreaSearchGroup;
extern WideAreaSearch D_00136F90;
extern int ClipCollisionDirect(void *, Vec4 *, Vec4 *, int);

static inline int clipWideArea(WideAreaSearch *search)
{
    Vec4 from;
    Vec4 to;

    GetGeometryPointerPosition(&from, &search->from);
    GetGeometryPointerPosition(&to, &search->to);
    return ClipCollisionDirect(search->hit, &from, &to, wideAreaSearchGroup);
}

void DebugSetCollisionWideAreaSearchGroup(int group)
{
    wideAreaSearchGroup = group;
}

void InitCollisionWideAreaSearchInfo(WideAreaSearch *search)
{
    *search = D_00136F90;
}

int GetCollisionWideAreaSearch(WideAreaSearch *search)
{
    int *count = &search->count;

    if (search->state == WIDE_AREA_SEARCH_PENDING) {
        if ((*count)++ > 0) {
            int hit = clipWideArea(search);

            *count = 0;
            search->state = hit ? WIDE_AREA_SEARCH_HIT : WIDE_AREA_SEARCH_MISS;
        }
        return search->state;
    }
    return search->state;
}

int RequestCollisionWideAreaSearch(WideAreaSearch *search, GeometryPointer *from, GeometryPointer *to)
{
    search->count = 0;
    search->state = WIDE_AREA_SEARCH_PENDING;
    CopyGeometryPointer(&search->from, from);
    CopyGeometryPointer(&search->to, to);
    return 0;
}

void CancelRequestCollisionWideAreaSearch(void)
{
}

void DebugTestWideAreaSearch(WideAreaSearch *search)
{
    Vec4 from;
    Vec4 to;

    GetGeometryPointerPosition(&from, &search->from);
    GetGeometryPointerPosition(&to, &search->to);
    ClipCollisionDirect(search->hit, &from, &to, wideAreaSearchGroup);
}
