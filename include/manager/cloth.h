#ifndef MANAGER_CLOTH_H
#define MANAGER_CLOTH_H

/* MANAGER cloths (src/xff/MANAGER/cloth.c). */

#include "cloth_class.h"

typedef int s128 __attribute__((mode(TI)));
typedef ClothVec Vec4;
typedef ClothFinder CollisionFinder;

typedef void (*ClothCallback)(Cloth *, void *, void *);

int GetClothWorkSize(ClothDef *def);
ClothWork *InitClothWork(void *heap, void *obj, int *init);
void CreateClothChildLayoutObj(void *obj, char *res, int secure);
void FlushClothWork(void *obj);
int GetClothDynamics(void *obj, float t0, float t1, int mode, void *arg);
int getClothDynamics(Cloth *cloth, void *work, int flag, ClothCallback callback, void *arg, float t0, float t1);
void ResetClothDynamics(void *obj);
int DispCloth(ClothWork *work);
int DebugDispCloth(ClothWork *work);
void DebugDumpClothResources(ClothDef *def);
void SetClothAccessSwitch(ClothWork *work, int enabled);
void SetClothAccessSwitch_SystemSetting(ClothWork *work, int enabled);
void SetClothWorkDispFlag(ClothWork *work, int index, int enabled);
void GetClothPosition(Vec4 *out, void *obj, int cloth, int vertex, float time);
void GetClothQuaternion(Vec4 *out, void *obj, int cloth, int vertex, float time);
signed char CheckClothChainExist(ClothWork *work);
int CheckClothChainDetect(void *point, void *obj, float *pos, float r);
void SetClothSingleFixedChainLeafFixGeometryPointer(Cloth *cloth, int a, int b, int c);
void SetClothSingleFixedChainLeafFixNodeOffset(Cloth *cloth, signed char offset);

#endif
