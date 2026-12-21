/* Parked: 58 diffs, same size. Starts script animation sequence `seq` in `mode` on an animation
   object: sets the start/end frames from the sequence table, resets the frame table, restarts every
   enabled sub-object animation (switching lights on for light kinds), then runs the immediate update
   and, for mode 3, the resource's play callback. Mode 1 stops the animation instead. Remaining: the
   Original sets cls[0x368] with a bnel/addiu where gcc emits movn (which also swaps seq/flag/anim
   registers s0-s2), the mode 1 branch has a nop where the Original fills it with a0 = obj, and the
   mode 7 path reloads the spilled header. The second animClass needs the opaque copy of obj, or gcc
   keeps obj + 0x20 in a saved register. */
#ifdef NONMATCHING
typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; char padC[4]; char *data; } DldTable;
typedef struct { int type; int arg; signed char enabled; char pad9[3]; } AnimKind;
typedef struct { int id; void *obj; } AnimEnt;
typedef struct { char pad0[0x64]; void (*onPlay)(char *); } AnimFuncs;
typedef struct {
    int n;
    int pad4;
    int nseq;
    float *seqs;
    int pad10;
    AnimFuncs *funcs;
    AnimKind *kinds;
} AnimHdr;

extern int DldSysUndefSymbol;
extern char *GetLayoutClass(char *);
extern void func_00087E40(char *);
extern void func_00088258(char *);
extern void func_00088678(char *, int);
extern void func_00088858(char *, float);
extern void func_00090EC0(char *, int, char *, float, float);
extern void ResetAnimeFrameTableInfo(void *, char *, int);
extern int GetObjectAnimationFloatFrame(void *, int, int, float, float);
extern void *StartAnimationSubObjInfinitePart(int, int, int, char *, int, int, void *, int);
extern void SetGlobalLightAvailable(void *, int);
extern void SetGameLightAvailable(void *, int);

static inline char *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
}

static inline char *animClass2(char *obj)
{
    char *o = obj;
    __asm__("" : "+r"(o));
    return (unsigned char)o[8] == 0xD ? o + 0x20 : 0;
}

static inline char *animClass(char *obj)
{
    return (unsigned char)obj[8] == 0xD ? obj + 0x20 : 0;
}

int PlayScriptAnimationSequence(char *obj, int arg1, int seq, int mode)
{
    char buf[0x60];
    char *cls;
    AnimHdr *hdr;
    short *anim;
    float *fp;
    int flag = 0;

    __asm__("" : "+r"(flag));
    func_00087E40(obj);
    cls = animClass(obj);
    hdr = *(AnimHdr **)(cls + 0x328);
    anim = *(short **)(cls + 0x334);
    if (*(int *)(GetLayoutClass(obj) + 0x124) == 0 && anim[2] < 3)
        flag = 1;
    cls[0x368] = flag;
    cls[0x369] = 0;
    if (mode != 1) {
    func_00088678(obj, 1);
    fp = (float *)(cls + 0x2E0);
    cls[0x366] = seq;
    cls[0x364] = mode;
    if (mode == 7) {
        if (seq < 0)
            fp[2] = anim[2] - 1;
        else {
            int next = seq + 1;
            float f = -1.0f;
            if (next < hdr->nseq)
                f = hdr->seqs[next];
            fp[2] = f;
        }
        fp[3] = fp[2];
    } else {
        if (seq < 0) {
            fp[3] = fp[2] = 0.0f;
        } else {
            if (seq >= hdr->nseq)
                return -2;
            fp[3] = fp[2] = hdr->seqs[*(signed char *)(cls + 0x366)];
        }
    }
    ResetAnimeFrameTableInfo(fp + 0xC, dldElement((int *)(*(char **)(cls + 0x32C) + 0xC)), 0);
    {
        char *c = animClass2(obj);
        int i = 0;
        int anim2 = *(int *)(c + 0x334);
        AnimHdr *h = *(AnimHdr **)(c + 0x328);
        AnimEnt *e = *(AnimEnt **)(c + 0x338);
        AnimKind *k = h->kinds;
        int n = h->n;
        while (n-- != 0) {
            if (k->enabled != 0) {
                int id = e->id;
                int arg = k->arg;
                GetObjectAnimationFloatFrame(buf, anim2, i, 0.0f, 0.0f);
                e->obj = StartAnimationSubObjInfinitePart(*(int *)(c + 0x360), id, arg1, obj, 0, k->type, buf, arg);
            }
            switch (k->type) {
            case 0x18:
                if (e->obj != 0)
                    SetGlobalLightAvailable(e->obj, 1);
                break;
            case 0x1B:
            case 0x1C:
            case 0x21:
            case 0x22:
            case 0x23:
                if (e->obj != 0)
                    SetGameLightAvailable(e->obj, 1);
                break;
            }
            i++;
            k++;
            e++;
        }
    }
    if (cls[0x365] != 0) {
        func_00088858(cls, 1.0f);
        func_00090EC0(obj, arg1, cls, 0.0f, 1.0f);
    }
    if (mode == 3 && hdr->funcs->onPlay != 0)
        hdr->funcs->onPlay(obj);
    return 0;
    }
    func_00088258(obj);
    return -1;
}
#endif
