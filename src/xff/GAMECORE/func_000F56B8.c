/* Best-first path search over the area nodes at B_001A03E8 (group table at +0x5400): resets the nodes, then repeatedly expands the newest closed node and moves the cheapest open one over, until the goal is reached. Returns whether the goal has a parent. getGrp being inline keeps the group address one constant; the empty asm keeps the first `return 0` in its own block. */
typedef struct Node {
    short id;
    short idx;
    short area;
    short parent;
    short link;
    short open;
    float cost;
    struct Node *next;
    struct Node *prev;
} Node;
typedef struct { Node *head; int count; } NodeList;
typedef struct { int pad[7]; int key; } Item;
typedef struct { Item *item; unsigned int *sub; char pad[0x1C]; } Ent;
typedef struct { Ent e[4]; int count; int max; } Grp;
typedef struct {
    float pos[4];
    unsigned int count;
    char pad14[0xC];
    short linkIdx;
    short linkArea;
} Point;
typedef struct {
    short from;
    short to;
    int pad4;
    long flags;
    char pad10[8];
    float cost;
} Line;

extern Node B_001A03E8[];
extern Grp B_001A57E8[];
extern const float RO_001812E0;
extern int func_000FA7E0(char *, int, int);
extern void func_000F6418(char *, NodeList *, int, int, int, int, float);
extern Point *getPointDataByAreaIdx(char *, int, int);
extern short *getConnectLineArrayByAreaIdx(char *, int, int);
extern Line *getLineDataByAreaIdx(char *, int, int);
extern Point *getConnectPointData(char *, int, int, int *);

static inline float distXYZ(const float *a, const float *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void addHead(NodeList *list, Node *n)
{
    Node *head = list->head;

    if (head != 0) {
        head->next = n;
        list->head = n;
        n->next = 0;
        list->head->prev = head;
    } else {
        list->head = n;
        n->next = 0;
        list->head->prev = 0;
    }
    list->count++;
}

static inline void removeNode(NodeList *list, Node *n)
{
    if (n->next != 0) {
        if (n->prev != 0) {
            Node *p = &B_001A03E8[n->prev->id];
            Node *q = &B_001A03E8[n->next->id];
            p->next = q;
            q->prev = p;
        } else {
            Node *q = &B_001A03E8[n->next->id];
            q->prev = 0;
        }
    } else if (n->prev != 0) {
        Node *p = &B_001A03E8[n->prev->id];
        list->head = p;
        p->next = 0;
    } else {
        list->head = 0;
    }
    n->next = 0;
    n->prev = 0;
    list->count--;
}

static inline Grp *getGrp(char *w)
{
    return (Grp *)((char *)B_001A03E8 + 0x5400) + *(int *)(w + 0x3C50);
}

static int func_000F56B8(char *w, int startIdx, int startArea, int goalIdx, int goalArea)
{
    NodeList open;
    NodeList work;
    int other;
    Grp *g = getGrp(w);
    Node *nodes = B_001A03E8;
    int k;
    int j;
    unsigned int i;
    int start;
    int goal;
    Node *best;

    if (startIdx >= 0) {
    if (startArea < 0 || goalIdx < 0 || goalArea < 0)
        return 0;
    if (g->max > 0x380)
        return 0;
    k = 0;
    open.head = 0;
    open.count = 0;
    work.head = 0;
    work.count = 0;
    for (j = 0; j < g->count; j++) {
        Ent *e = &g->e[j];

        if (e->sub != 0) {
            for (i = 0; i < *e->sub; i++) {
                Node *n = (Node *)(k * (int)sizeof(Node) + (int)nodes);
                n->id = k;
                n->idx = i;
                n->area = e->item->key;
                n->parent = -1;
                n->cost = RO_001812E0;
                n->open = 1;
                k++;
            }
        }
    }
    start = func_000FA7E0(w, startIdx, startArea);
    goal = func_000FA7E0(w, goalIdx, goalArea);
    {
        Node *n = (Node *)(start * (int)sizeof(Node) + (int)nodes);

        n->parent = start;
        n->cost = 0.0f;
        addHead(&open, n);
    }
    if (nodes[goal].parent != -1)
        return 1;
    do {
        Node *cur = open.head;
        int area = cur->area;
        int idx = cur->idx;
        int id = cur->id;
        Point *p = getPointDataByAreaIdx(w, idx, area);
        short *link = getConnectLineArrayByAreaIdx(w, idx, area);
        Point *q;

        for (i = 0; i < p->count; i++) {
            Line *l = getLineDataByAreaIdx(w, link[i], area);

            if ((l->flags & 5) == 1) {
                int to = -1;

                if (idx == l->from && !((int)l->flags & 0x40))
                    to = l->to;
                else if (idx == l->to && !((int)l->flags & 0x20))
                    to = l->from;
                func_000F6418(w, &work, id, to, area, link[i], l->cost);
            }
        }
        q = getConnectPointData(w, p->linkIdx, p->linkArea, &other);
        if (q != 0)
            func_000F6418(w, &work, id, other, p->linkIdx, -1, distXYZ(p->pos, q->pos));
        if (work.count <= 0)
            return 0;
        {
            Node *n = work.head;
            float min = n->cost;

            best = n;
            for (i = 1; i < work.count; i++) {
                n = n->prev;
                if (n->cost < min) {
                    min = n->cost;
                    best = n;
                }
            }
        }
        removeNode(&work, best);
        addHead(&open, best);
        best->open = 0;
    } while (best->idx != goalIdx || best->area != goalArea);
    } else {
        __asm__("");
        return 0;
    }
    return nodes[goal].parent != -1;
}
