/* Parked: 31 words off, same size (84 words). Static (alabel) path-node relax: finds the node index for key t0 by summing sub-counts over the group entries (group table at B_001A03E8+0x5400, 152 bytes each), then relaxes node cost (stride 0x18) and links it into list a1. Needs -fno-strict-aliasing (list->head is reloaded after the cost store). The Original's loop guard is slt sum < count (sum is still 0) and only i < count at the bottom; the extra sum < g->count term reproduces the guard but adds a test at the bottom. Left: that test, sum/i/count register naming and the B_001A03E8 address in t6 (ours t7). */
typedef struct Node {
    char pad0[6];
    short s6;
    short s8;
    short sA;
    float cost;
    struct Node *next;
    struct Node *prev;
} Node;
typedef struct { Node *head; int count; } NodeList;
typedef struct { int pad[7]; int key; } Item;
typedef struct { Item *item; int *sub; char pad[0x1C]; } Ent;
typedef struct { Ent e[4]; int count; char pad[0x4]; } Grp;
extern Node B_001A03E8[];

#ifdef NONMATCHING
void func_000F6418(char *a0, NodeList *list, int a2, int a3, int t0, int t1, float f)
{
    int cnt;
    int sum = 0;
    int idx;
    Node *n;
    Node *head;
    Node *nodes = B_001A03E8;
    Grp *tbl = (Grp *)((char *)nodes + 0x5400);
    Grp *g = tbl + *(int *)(a0 + 0x3C50);

    if (a3 >= 0 && t0 >= 0) {
        int i;
        for (i = 0; sum < g->count && i < g->count; i++) {
            idx = sum + a3;
            if (t0 == g->e[i].item->key) {
                goto found;
            }
            if (g->e[i].sub != 0) {
                sum += *g->e[i].sub;
            }
        }
    }
    idx = -1;
found:
    if (idx == -1) {
        return;
    }
    n = &nodes[idx];
    if (n->sA == 0) {
        return;
    }
    if (n->s6 == -1) {
        n->s6 = a2;
        f = nodes[a2].cost + f;
        n->s8 = t1;
        n->cost = f;
        head = list->head;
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
    } else {
        f = nodes[a2].cost + f;
        if (nodes[a2].s6 != idx && f < n->cost) {
            n->s8 = t1;
            n->s6 = a2;
            n->cost = f;
        }
    }
}
#endif
