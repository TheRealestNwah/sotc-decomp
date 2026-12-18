extern void *get_fast_get_malloc_partition(void);
extern void *malloc_from_src_partition(void *, int, char *, int);

typedef struct Def {
    char pad0[0x2C];
    int id;
    float radius;
    int prio;
    char pad38[0x10];
    int x48;
} Def;

typedef struct Node {
    Def *def;
    char pad4[0xC];
    char body[0x10];
    char pos[0x190];
    struct Node *next;
} Node;

extern void func_000C5A50(char *, int, int, int, int, int);

static inline float distSq(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline Node *newNode(void *ptn, Def *def, int a3, int t0, int t1, int t2)
{
    Node *node = malloc_from_src_partition(ptn, 0x1C0, "\xA5\xD1\xA1\xBC\xA5\xC6\xA5\xA3\xA5\xAF\xA5\xEB Emitter List", 1);

    if (node != 0) {
        node->def = def;
        func_000C5A50(node->body, a3, t0, t1, t2, def->x48);
        node->next = 0;
    }
    return node;
}

static Node *func_000C5718(Node **head, void *pos, Def *def, int a3, int t0, int t1, int t2)
{
    Node *first = *head;
    Node *ret = 0;
    Node *cur;
    Node *prev;
    int id;
    Def *fd;

    if (first == 0)
        goto end;
    id = def->id;
    fd = first->def;
    if (id == 0)
        goto end;
    if (id != fd->id)
        goto end;
    if (!(distSq(pos, first->pos) <= def->radius * def->radius))
        goto end;
    cur = first;
    prev = 0;
    goto test;
next:
    prev = cur;
    cur = cur->next;
    if (cur != 0)
        goto test;
    ret = newNode(get_fast_get_malloc_partition(), def, a3, t0, t1, t2);
    prev->next = ret;
    goto end;
test:
    if (!(def->prio < cur->def->prio))
        goto next;
    ret = newNode(get_fast_get_malloc_partition(), def, a3, t0, t1, t2);
    if (ret == 0)
        goto end;
    if (prev != 0)
        prev->next = ret;
    else
        *head = ret;
    ret->next = cur;
end:
    return ret;
}

/* The standalone copy of the constructor, called from create_and_boot_particle_geodisp. */
static Node *func_000C58E0(void *ptn, Def *def, int a2, int a3, int t0, int t1)
{
    return newNode(ptn, def, a2, a3, t0, t1);
}
