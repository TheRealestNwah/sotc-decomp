#ifndef MANAGER_GEOMETRY_POINTER_H
#define MANAGER_GEOMETRY_POINTER_H

#include "port.h"

typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
    int i[4];
} Vec4;
typedef struct {
    void *p0;
    void *p4;
    float f8;
    float fC;
    Vec4 v10;
    Vec4 v20;
    int type;
    char pad034[0xC];
} GeometryPointer;
typedef struct {
    Vec4 quat;
    Vec4 pos;
} QuatPos;
typedef struct {
    EE_LONG pad0[6];
    int type;
    int pad34;
    EE_LONG pad38;
} GeometryPointerWords;

void GetGeometryPointerPosition(Vec4 *out, GeometryPointer *g);
void GetGeometryPointerQuaternion(Vec4 *out, GeometryPointer *g);
void GetGeometryPointerQuatPos(QuatPos *out, GeometryPointer *g);
int GetGeometryPointerVirtualSurfacePlane(Vec4 *plane, GeometryPointer *g);
void CopyGeometryPointer(void *arg0, void *arg1);
float GetGeometryPointerSurfaceSlopeDegree(GeometryPointer *g);
float *GetGeometryPointerSurfacePlane(GeometryPointer *g);
void InitGeometryPointer(void *arg0);
void SetGeometryPointerGlobalState(GeometryPointer *pa0, char *pa1, char *pa2);
void GetGeometryPointerScale(s128 *out, int *g);
void SetGeometryPointerGlobalStatePointer(Vec4 *p, int a, int b, Vec4 *u, Vec4 *v);
void SetGeometryPointerGlobalStatePosPointer(Vec4 *p, int a, int b, Vec4 *u, Vec4 *v);
void *GetGeometryPointerObject(GeometryPointer *g);
int GetGeometryPointerObjectParentNodeId(GeometryPointer *p);
void ConvertGeometryPointerZNormalMode(GeometryPointerWords *dst, GeometryPointerWords *src);

#endif /* MANAGER_GEOMETRY_POINTER_H */
