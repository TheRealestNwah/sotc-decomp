#ifndef MANAGER_MOTION_IK_BASE_H
#define MANAGER_MOTION_IK_BASE_H

typedef struct {
    char pad[0x20];
    float q[4];
    char pad2[0x10];
} MotNode;
typedef struct {
    int pad[2];
    MotNode *nodes;
} MotBase;
typedef struct {
    int pad;
    float (*quats)[4];
    int pad2[2];
    MotBase *base;
    int index;
    unsigned int *ref;
} MotWork;
typedef struct {
    int pad[3];
    int size;
} ResInfo;
typedef union { float f[4]; int q __attribute__((mode(TI))); } Vec4;
typedef struct { Vec4 vectors[2]; Vec4 rotation; Vec4 last; } NodeGeometry;
typedef struct { int unknown0, unknown4; NodeGeometry *nodes; } GeometryTable;
typedef struct {
    int unknown0;
    Vec4 *quaternions;
    int unknown8, unknownC;
    GeometryTable *geometry;
    int node;
    unsigned int *resource;
} MotionIkWork;
typedef struct { MotionIkWork *work; } MotionIkBase;

inline void update_node_by_quater_motion_ik_base(MotWork **pw, float *q);
void update_node_by_rotXYZ_motion_ik_base(MotWork **pw, void *rot);
void get_animation_designer_node_quater_motion_ik_base(Vec4 *out, MotionIkBase *base);
void get_animation_designer_node_rotXYZ_motion_ik_base(Vec4 *out, MotionIkBase *base);
void convert_from_quater_to_rotXYZ_motion_ik_base(void *a, void *b, char **c);
void convert_from_quater_to_rotXYZ_direct_motion_ik_base(void *rot, void *q, int mode);
void convert_from_rotXYZ_to_quater_motion_ik_base(void *a, void *b, char **c);
void convert_from_rotXYZ_to_quater_direct_motion_ik_base(float *q, float *r, int order);

#endif /* MANAGER_MOTION_IK_BASE_H */
