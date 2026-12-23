#ifndef GAMECORE_NICO_PLAYER_COLFIT_H
#define GAMECORE_NICO_PLAYER_COLFIT_H

typedef int s128 __attribute__((mode(TI)));

typedef union { s128 q; float f[4]; } Vec4;

/* nico_player_edgecolfit_Shoulder's vectors: a 16-byte aligned struct. */
typedef struct { float x, y, z, w; } Vec4f __attribute__((aligned(16)));

/* func_00092958's vectors: 8-byte alignment changes how its struct copies are scheduled, so the
 * type stays separate (every local is aligned(16) explicitly). */
typedef struct { float x, y, z, w; } Vec4d __attribute__((aligned(8)));

typedef struct { Vec4f v; char pad[0x30]; Vec4f pos; char pad2[0x50]; } ColResult;

typedef struct { char pad[0x40]; Vec4f pos; } ColResult2;

typedef struct { char pad[0x40]; s128 pos; } ColHit;

typedef struct { float *p0; float *p1; } EdgePts;

typedef struct { char pad[0xC]; float t; int flag; char pad2[0x2C]; } GeoPtr;

typedef struct { Vec4 geometry[4]; Vec4 position; } CollisionPoint;

typedef struct { s128 v; } E16;

typedef struct {
    void *actor;
    int pad[3];
    char *skel;
    int node;
} PendObj;

void player_setGripHangPointGeometry(void *actor, char *work);
void nico_player_colfit_SetLower(char *c);
void nico_player_edgecolfit_Shoulder(int *obj);
void nico_player_colfit_GetLower(int arg0);
void nico_player_colfit_GetUpper(int arg0);
void nico_player_edgecolfit_HandEffector(PendObj *obj);
void nico_player_colfit_HandEffector(PendObj *obj);
void nico_player_colfit_Shoulder(void *o);
void nico_player_pendulum_HandEffector(int *p);
void nico_player_pendulum_Shoulder(void *object);
void nico_player_pendulum_FootEffector(PendObj *obj);
void nico_player_pendulum_Leg(void *object);
void player_setEdgeHangPointGeometry(void *actor, char *work);

#endif /* GAMECORE_NICO_PLAYER_COLFIT_H */
