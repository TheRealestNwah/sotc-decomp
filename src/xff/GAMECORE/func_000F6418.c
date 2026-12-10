/* Static (alabel) path-node relax: finds the node index for key t0 by summing sub-counts over the group entries (group table at B_001A03E8+0x5400, 152 bytes each), then relaxes node cost (stride 0x18) and links it into list a1. Needs -fno-strict-aliasing (list->head is reloaded after the cost store). The Original's loop guard tests sum < count while sum is still 0, then only i < count at the bottom: sum is pinned to $t3 so gcc cannot fold the guard, and the search is a do-while under that guard. Node address is offset-first; the first relax computes the new cost into its own local, and the second keeps the sum in a separate local with an empty memory asm before the cost store, matching the Original's store order. */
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

static void func_000F6418(char *a0, NodeList *list, int a2, int a3, int t0, int t1, float f)
{
    int cnt;
    register int sum __asm__("$11") = 0;
    int idx;
    Node *n;
    Node *head;
    Node *nodes = B_001A03E8;
    Grp *tbl = (Grp *)((char *)nodes + 0x5400);
    Grp *g = tbl + *(int *)(a0 + 0x3C50);

    if (a3 >= 0 && t0 >= 0) {
        int i;
        i = 0;
        if (sum < g->count) do {
            idx = sum + a3;
            if (t0 == g->e[i].item->key) {
                goto found;
            }
            if (g->e[i].sub != 0) {
                sum += *g->e[i].sub;
            }
            i++;
        } while (i < g->count);
    }
    idx = -1;
found:
    if (idx == -1) {
        return;
    }
    n = (Node *)(idx * (int)sizeof(Node) + (int)nodes);
    if (n->sA == 0) {
        return;
    }
    if (n->s6 == -1) {
        float c2;
        n->s6 = a2;
        c2 = nodes[a2].cost + f;
        n->s8 = t1;
        n->cost = c2;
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
        float g = nodes[a2].cost + f;
        if (nodes[a2].s6 != idx && g < n->cost) {
            n->s8 = t1;
            n->s6 = a2;
            __asm__("" ::: "memory");
            n->cost = g;
        }
    }
}
