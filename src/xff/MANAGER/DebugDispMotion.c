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

/* Recursive motion-tree walk: per node, push the matrix, count the node (meshless, or the callback accepted it), set the node matrix, recurse into the child or call the callback in leaf mode, pop, then recurse into the sibling. It is static inline: DebugDispMotion inlines it twice with node index 0, and gcc emits the standalone copy (its tail call on the sibling turned into a loop) at the end of the Original source file, where the Original has func_0003DB80. Counting the meshless and the callback case in separate ifs gives the standalone copy the Original register order. */
static inline void func_0003DB80(int idx, Model *model, char *mats, NodeCallback cb, float a, void *ctx, int *count, float b)
{
    int off = idx * 0x40;
    Node *node = (Node *)((char *)model->nodes + off);
    int sibling = node->sibling;
    int child;

    iosPushCurrentMatrix();
    child = node->child;
    if (node->mesh == -1)
        (*count)++;
    else if (cb(ctx, a, 0, node->scale * b) != 0)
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

/* Debug motion overlay: sets up GL state, then walks the motion tree with func_0003DA98 and, when the drawn count differs from o[4], again with func_0003DB20. The matrix calls are declared void, and each pass takes the callback and f[2] into locals before the inlined walk. */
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
