#ifndef KERNEL_QUATERNION_H
#define KERNEL_QUATERNION_H

#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Quaternion;

void GetDifferencialQuaternionWithNoRegularize(float *out, float *a, float *b, float *up);
void GetEulerYXZFromQuaternion(float *out, float *q);
void GetEulerZXYFromQuaternion(float *out, float *q);
void GetEulerXYZFromQuaternion(float *out, float *q);
int GetRotLimitationQuaternion(float *out_, float *q, float *lim);
void GetLimitationQuaternionWithBaseAxis(float *out, float *q, float *axis, float limit);

s128 *GetCurrentQuaternion(void);
void *GetLastQuaternion(void);
void MultiCurrentQuaternion(s128 *q);
void MultiCurrentQuaternionL(s128 *q);
void InvertCurrentQuaternion(void);
void SetCurrentQuaternion(s128 *arg0);
void RotCurrentQuaternionX(short angle);
void RotCurrentQuaternionY(short angle);
void RotCurrentQuaternionZ(short angle);
void PushQuaternion(void);
void PushQuaternionWithNoCopy(void);
void PopQuaternion(void);
void InitQuaternionDrive(void);

void SetQuaternionByAxisRotate(void *q, short angle, float x, float y, float z);
void SetQuaternionByAxisRotateWithNoRegularize(float *q, int a, float x, float y, float z);
void SetQuaternionByAxisRotateV(void *q, short angle, float *axis);
void SetQuaternionByAxisRotateVExact(void *q, float *axis, float angle);
void SetQuaternionByAxisRotateVWithNoRegularize(float *q, short a, float *axis);
void DivQuaternion(float *out, float *a, float *b);

void GetInverseMatrixFromQuaternionPos(float *inverse, float *quat, float *pos);
void MultiMatrixByQuaternion(float *quat);
void GetMirrorQuaternion(Quaternion *out, Quaternion *in, unsigned int mode);
void RotQuaternionXExact(float *out, float *source, float angle);
void RotQuaternionYExact(float *out, float *source, float angle);
void RotQuaternionZExact(float *out, float *source, float angle);
void GetQuaternionFromMatrix(float *q, float *m);
void CopyMultiQuaternion(s128 *dst, s128 *src, int n);

void GetQuaternionByAxisDirZY(float *out, float *dir, float *v);
void GetQuaternionByAxisDirZYExact(float *out, float *dir, float *v);
void GetQuaternionByAxisDirZX(float *out, float *dir, float *v);
void SetQuaternionByCosineAxisRotateVWithNoRegularize(float *q, float *axis, float c);
void SetQuaternionByAxisRotateVWithNoRegularizeRadian(float *q, float *axis, float a);
void GetYRotQuaternionFromDir(float *q, float *dir);
void GetStabYRotQuaternion(float *out, float *q);
void StabilizeToYRotQuaternion(float *q);

void GetQuaternionByEulerYXZ(float *q, float x, float y, float z);
void GetQuaternionByEulerYXZExact(float *q, float x, float y, float z);
void GetEulerYXZFromQuaternionZHalfPI(float *euler, void *quat);
void GetQuaternionByEulerZXY(float *q, float x, float y, float z);
void GetQuaternionByEulerZXYExact(float *q, float x, float y, float z);
void GetQuaternionByEulerXYZ(float *q, float x, float y, float z);
void GetQuaternionByEulerXYZExact(float *q, float x, float y, float z);
int GetLimitationQuaternion(float *out, float *q, float limit);
void GetZDirFromQuaternion(float *dir, float *quat);
void GetQuaternionByDegEulerYXZ(float *q, float x, float y, float z);
float GetQuaternionAxisRotInfo(float *axis, float *q);
void SetQuaternionByCosineAxisRotateV(float *q, float *axis, float c);

#endif /* KERNEL_QUATERNION_H */
