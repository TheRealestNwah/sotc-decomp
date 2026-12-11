/* Parked: DebugDispMotion itself compiles to a MATCH (try_compilers MATCH?), but the file cannot be spliced yet. DebugDispMotion is the recursive static helper func_0003DB80 inlined twice with node index 0 (the Original source file ends with the standalone copies of its static inline helpers func_0003DA98, func_0003DB20 and func_0003DB80). The helper here is the plain recursive form, declared static inline. Because it is recursive, gcc also emits it standalone, and that copy is 13 diffs from the Original func_0003DB80 (matched separately in func_0003DB80.c as a do-while loop with register pins; adding those pins here breaks the inlined copies). Two other details are needed for the match: the matrix calls are declared void, and each pass takes cb and f[2] into locals before the inlined call. Unparking needs one C file for this source group, or a recursive form whose standalone copy also matches. */
#ifdef NONMATCHING
typedef struct {
    char pad0[0x18];
    float scale;
    char pad1C[0x14];
    int child;
    int sibling;
    int mesh;
    char pad3C[4];
} Node;

typedef struct {
    char pad0[8];
    Node *nodes;
} Model;

typedef int (*NodeCallback)(void *, float, int, float);

extern void iosPushCurrentMatrix(void);
extern void iosSetCurrentMatrix(void *);
extern void iosPopCurrentMatrix(void);

extern int func_0003DA98(void *, float, int, float);
extern int func_0003DB20(void *, float, int, float);
extern void iosUnitCurrentMatrix(void);
extern void glEnable(int);
extern void glDisable(int);
extern void glBegin(int);
extern void glEnd(void);
extern void glBlendFunc(int, int);

static inline void func_0003DB80(int idx, Model *model, char *mats, NodeCallback cb, float a, void *ctx, int *count, float b)
{
    int off = idx * 0x40;
    Node *node = (Node *)((char *)model->nodes + off);
    int sibling = node->sibling;
    int child;

    iosPushCurrentMatrix();
    child = node->child;
    if (node->mesh == -1 || cb(ctx, a, 0, node->scale * b) != 0)
        (*count)++;
    iosSetCurrentMatrix(mats + off);
    if (child != -1)
        func_0003DB80(child, model, mats, cb, a, ctx, count, b);
    else
        cb(ctx, a, 1, node->scale * b);
    iosPopCurrentMatrix();
    if (sibling != -1)
        func_0003DB80(sibling, model, mats, cb, a, ctx, count, b);
}

void DebugDispMotion(Model *o, char *mat, void *p2, float *f, float scale)
{
    int count = 0;

    iosUnitCurrentMatrix();
    glEnable(3);
    glEnable(7);
    glEnable(8);
    glBegin(1);
    glBlendFunc(5, 6);
    {
        NodeCallback cb = func_0003DA98;
        float fs = f[2];
        func_0003DB80(0, o, mat, cb, scale, p2, &count, fs);
    }
    glEnd();
    if (count != ((int *)o)[1]) {
        float fs = f[2];
        func_0003DB80(0, o, mat, func_0003DB20, scale, p2, &count, fs);
    }
    glDisable(8);
}
#endif
