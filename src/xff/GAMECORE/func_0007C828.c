/* Collects the climbable edges of the collision surfaces in db into obj's edge list (0x14 bytes each, at most
 * obj+0x10): for every surface with attribute type 1 or flag 4, each neighbour without either gives an edge.
 * Returns the number of edges. */
typedef struct {
    int id;
    int group;
} Surface;

extern unsigned long *GetCollisionDBAttributeAdr(void *surface);
extern void GetCollisionDBNext3Direct(void *out, void *surface);
extern void MakeCollisionEdgePointer(void *out, void *surface, int index);

static int func_0007C828(char *obj, int *db)
{
    int count = 0;
    int max = *(short *)(obj + 0x10);
    int n = db[0];
    char *out = *(char **)(obj + 0x24);
    Surface *surface = (Surface *)db[3];
    int capacity = db[1];
    Surface next[3];

    if (capacity < n)
        n = capacity;
    n--;
    for (; n != -1; n--, surface++) {
        unsigned long attr;
        Surface *p;
        int i;
        int left;

        if (surface->id == 0)
            continue;
        attr = *GetCollisionDBAttributeAdr(surface);
        if ((attr & 3) != 1 && (attr & 4) == 0)
            continue;
        GetCollisionDBNext3Direct(next, surface);
        p = next;
        for (i = 0, left = 2; left != -1; left--, p++, i++) {
            unsigned long flag;

            if (p->id == 0)
                continue;
            attr = *GetCollisionDBAttributeAdr(p);
            flag = attr & 4;
            __asm__("" : "+r"(flag)); /* both masks are worked out before the first test */
            attr &= 3;
            if (attr == 1)
                continue;
            if (flag)
                continue;
            MakeCollisionEdgePointer(out, surface, i);
            out += 0x14;
            count++;
            if (max <= count)
                goto end;
        }
    }
end:
    return count;
}
