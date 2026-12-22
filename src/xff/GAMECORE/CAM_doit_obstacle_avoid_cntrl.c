/* Tracks the layout objects the camera has to avoid. func_000E1FA8 lists the current obstacles; the tracked one's
 * distance is updated, a new one takes the free slot, and a slot whose obstacle has gone is cleared. The largest
 * distance and whether it grew are kept for the callers. There is only one slot, but the Original loops over it.
 * Needs -fno-strict-aliasing (config/ee_cflags.json). */
typedef struct {
    int id;
    float dist;
    float time;
} Slot;

typedef struct {
    Slot slot[1];
    int growing;
    float max;
} ObstacleWork;

#define F(b, o) (*(float *)((char *)(b) + (o)))
#define OBSTACLE_PARAM(layout) (*(char **)(*(char **)((layout) + 0x1A8) + 4))

extern int is_reset_or_lws_movie_or_cutout_game_camera(void *);
extern void func_000E1FA8(int *n, int *ids);
extern char *GetLayoutClass(int);
extern float func_000E1ED8(int, char *, char *, void *);

static inline void clearSlot(Slot *s)
{
    s->id = 0;
    s->dist = 0.0f;
    s->time = 0.0f;
}

/* A closer obstacle replaces the distance at once when it is unset or not closer, else only after a delay. */
static inline void updateSlot(Slot *s, float dist, char *param, float dt)
{
    if (0.0f < s->dist && !(s->dist <= dist)) {
        if (!(F(param, 0x28) <= dist)) {
            s->time += dt;
            if (F(param, 0x2C) < s->time)
                s->dist = dist;
        } else {
            s->time = 0.0f;
        }
    } else {
        s->dist = dist;
        s->time = 0.0f;
    }
}

static inline void trackSlot(Slot *s, void *cam, float dt)
{
    char *layout = GetLayoutClass(s->id);
    char *param = OBSTACLE_PARAM(layout);

    updateSlot(s, func_000E1ED8(s->id, layout, param, cam), param, dt);
}

static inline float occupySlot(Slot *s, int id, void *cam)
{
    char *layout = GetLayoutClass(id);
    char *param = OBSTACLE_PARAM(layout);

    s->id = id;
    return func_000E1ED8(id, layout, param, cam);
}

void CAM_doit_obstacle_avoid_cntrl(ObstacleWork *w, void *cam, void *game, void *coll, float dt)
{
    int n;
    int ids[1];
    int hit[1];
    int i;
    int j;
    int *growing;
    float max;
    float old;

    if (is_reset_or_lws_movie_or_cutout_game_camera(game) == 1) {
        clearSlot(&w->slot[0]);
        w->growing = 0;
        w->max = 0.0f;
        return;
    }
    n = 0;
    hit[0] = 0;
    func_000E1FA8(&n, ids);
    for (i = 0; i < n; i++) {
        int found = 0;

        for (j = 0; j < 1; j++) {
            if (w->slot[j].id == ids[i]) {
                trackSlot(&w->slot[0], cam, dt);
                hit[j] = 1;
                found = 1;
                /* Two empty asms lengthen i's life, so it gets $s5 as in the Original. */
                __asm__("");
                __asm__("");
                break;
            }
        }
        if (!found) {
            for (j = 0; j < 1; j++) {
                Slot *s = &w->slot[j];

                if (s->id == 0) {
                    s->dist = occupySlot(s, ids[i], cam);
                    s->time = 0.0f;
                    hit[j] = 1;
                    break;
                }
            }
        }
    }
    for (j = 0; j < 1; j++) {
        if (hit[j] == 0)
            clearSlot(&w->slot[j]);
    }
    w->max = 0.0f;
    growing = &w->growing;
    __asm__("" : "+r"(growing)); /* keeps the flag's address in its own register */
    max = w->max;
    old = max;
    if (max < w->slot[0].dist) {
        w->max = w->slot[0].dist;
        max = w->max;
    }
    if (old < max) {
        __asm__("" : : "r"(growing)); /* stops the 1 from being loaded before the branch */
        *growing = 1;
    } else {
        *growing = 0;
    }
}
