#ifndef MANAGER_WIDE_AREA_SEARCH_H
#define MANAGER_WIDE_AREA_SEARCH_H

#include "manager/geometry_pointer.h"

typedef enum {
    WIDE_AREA_SEARCH_PENDING,
    WIDE_AREA_SEARCH_MISS,
    WIDE_AREA_SEARCH_HIT
} WideAreaSearchState;

typedef struct {
    int state; /* WideAreaSearchState */
    int count; /* Calls to GetCollisionWideAreaSearch since the request. */
    char pad8[0x18];
    GeometryPointer from; /* 0x20 */
    GeometryPointer to;   /* 0x60 */
    char hit[0x50];       /* 0xA0 */
} __attribute__((aligned(8))) WideAreaSearch;

void DebugSetCollisionWideAreaSearchGroup(int group);
void InitCollisionWideAreaSearchInfo(WideAreaSearch *search);
int GetCollisionWideAreaSearch(WideAreaSearch *search);
int RequestCollisionWideAreaSearch(WideAreaSearch *search, GeometryPointer *from, GeometryPointer *to);
void CancelRequestCollisionWideAreaSearch(void);
void DebugTestWideAreaSearch(WideAreaSearch *search);

#endif /* MANAGER_WIDE_AREA_SEARCH_H */
