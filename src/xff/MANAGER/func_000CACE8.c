/* Builds the nearest-candidate list for an interaction query. count++ sits in each branch behind if (pos != -1), the final stores go through a Cand pointer, and the call arguments go through pointer locals. */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    int idx;
    float dist;
    float extra;
    int pad;
    s128 quad;
} Cand;

extern char *B_00149AB0[0x50];
extern Cand B_00149CC0[];
extern float func_000CBC28(void *, void *, void *, char *);
extern float func_000CBD28(void *, void *, void *, char *);
extern float func_000CBDE0(void *, void *, void *, char *);

static inline int keyOf(int idx)
{
    return **(int **)(B_00149AB0[idx] + 4);
}

static int func_000CACE8(void *ctx)
{
    int count = 0;
    int i;

    for (i = 0; i < 0x50; i++) {
        char *o = B_00149AB0[i];
        struct { s128 quad; float extra; } L;
        float dist;

        if (o == 0)
            continue;
        if (*(int *)(o + 0xA0) != 1)
            continue;
        {
            int type = *(int *)o;
            float *pe = &L.extra;
            s128 *pq = &L.quad;

            if (type == 0)
                dist = func_000CBC28(pe, pq, ctx, o);
            else if (type == 1)
                dist = func_000CBD28(pe, pq, ctx, o);
            else
                dist = func_000CBDE0(pe, pq, ctx, o);
        }
        if (0.0f < dist) {
            int key = **(int **)(o + 4);
            int pos;
            int j;

            if (key == -100000) {
                B_00149CC0[0].idx = i;
                B_00149CC0[0].dist = dist;
                B_00149CC0[0].extra = L.extra;
                count = 1;
                B_00149CC0[0].quad = L.quad;
                break;
            }
            pos = -1;
            for (j = 0; j < count; j++) {
                if (keyOf(B_00149CC0[j].idx) < key) {
                    pos = j;
                    break;
                }
            }
            if (pos != -1) {
                for (j = count - 1; j >= pos; j--)
                    (&B_00149CC0[1])[j] = B_00149CC0[j];
                count++;
            } else {
                pos = count;
                count++;
            }
            {
                Cand *c = &B_00149CC0[pos];
                c->dist = dist;
                c->quad = L.quad;
                c->extra = L.extra;
                c->idx = i;
            }
        }
    }
    return count;
}
