#ifndef GAMECORE_USER_PATH_EX_H
#define GAMECORE_USER_PATH_EX_H

typedef float Vec4[4] __attribute__((aligned(16)));

typedef union {
    u_long128 q;
    Vec4 f;
} VecQ;

typedef union {
    float f[4];
    s128 q;
} V4;

typedef struct {
    char pad0[0x14];
    unsigned int count;
} RootPoint;

typedef struct {
    char pad0[0x14];
    unsigned int count;
} GoalPoint;

typedef struct {
    float pos[4];
    int flags;
} SubPoint;

typedef struct UserPathWork {
    char pad000[0x3C60];
    int path[6];
    int field3C78;
    int field3C7C;
    int field3C80;
    int field3C84;
    int link[3];
    int field3C94;
    int x3C98;
    int x3C9C;
    int field3CA0;
    int field3CA4;
    int field3CA8;
    int field3CAC;
    int field3CB0;
} UserPathWork;

typedef struct {
    char pad0[0x3CA4];
    int f3CA4;
    int f3CA8;
    int f3CAC;
} PathEx;

void updateUserPathWorkEx(int owner, UserPathWork *w, int target);
void createUserPathWorkEx(int owner, UserPathWork *work, float arg3, float arg4, int arg2);
void deleteUserPathWorkEx(char *path);
void setUserPathExMode(void *arg0, int arg1);
void setUserPathGroupID(UserPathWork *p, int a1, int a2);
int getUserPathExMode(void *arg0);
int getPathExFinish(PathEx *p, int kind);
int getPPointPasasgeNum(UserPathWork *p);
void setGPSelectMode(void *arg0, int arg1);
void setForceInitPathEx(void *arg0, int arg1);
void setGpReferencePathEx(void *arg0, int arg1);
int changedGPIndex(void *a, UserPathWork *w, void *c);
int changedAPIndex(void *actor, UserPathWork *work);
int changedDPGroupID(int a, UserPathWork *p, int g, int h);
void setGpCalcDist(void *arg0, float fparg0);
int getConnectPPointIdx(char *context, int point, int area);

#endif /* GAMECORE_USER_PATH_EX_H */
