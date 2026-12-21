typedef int s128 __attribute__((mode(TI)));

typedef struct {
    s128 color;
    float a;
    float b;
    float c;
    float pad;
    char pad20[0x20];
} DLight;

typedef struct Light {
    char pad0[0xC0];
    s128 lpos;
    s128 quat;
    s128 scale;
    s128 trans;
    s128 color;
    int flags;
    char pad114[4];
    float range;
    float rate;
    char pad120[8];
    float dist;
    float k12C;
    float k130;
    float key;
    char pad138[4];
    float k13C;
    float k140;
    int enable;
    char pad148[8];
} Light;

typedef struct {
    char pad0[0xB0];
    s128 imtx[4];
    Light gamb;
    char pad240[0x510 - 0x240];
    int count;
    char pad514[0x2C];
    Light *sel[0x21];
    Light *list[1];
} GLight;

typedef struct {
    s128 opos;
    char pad10[8];
    int mode;
} GObj;

extern int getAmbientColorC(s128 *, s128 *);
extern float iosCalcFColorToBrightness(s128 *);
extern void GetInverseMatrixFromQuaternionPos(void *, s128 *, s128 *);
extern float GetRateInOutEllipticalSphereVolumeWithInverseMatrix(void *, GObj *, s128 *, s128 *);
extern float GetRateInOutCubeVolumeWithInverseMatrix(void *, GObj *, s128 *, s128 *);
extern void *memset(void *, int, unsigned int);
extern void func_0007D0D0(GLight *, int, s128 *);

#define DL(g, i) ((DLight *)((char *)(g) + 0x100 + (i) * 0x40))

int ExecGlobalLightMan(GObj *obj, GLight *gl)
{
    s128 v[4];
#define pos v[0]
#define amb v[1]
#define sc v[2]
#define tr v[3]
    int n = 0;
    int i;

    if (obj->mode == 0) {
        DLight *d;

        pos = obj->opos;
        d = (DLight *)gl;
        for (i = 2; i >= 0; i--) {
            ((DLight *)((char *)d + 0x3A0))->color = ((DLight *)((char *)d + 0x100))->color;
            ((DLight *)((char *)d + 0x3A0))->a = ((DLight *)((char *)d + 0x100))->a;
            ((DLight *)((char *)d + 0x3A0))->b = ((DLight *)((char *)d + 0x100))->b;
            ((DLight *)((char *)d + 0x3A0))->c = ((DLight *)((char *)d + 0x100))->c;
            d = (DLight *)((char *)d + 0x40);
        }
        if (getAmbientColorC(&amb, &pos) != 0) {
            float s = ((float *)&amb)[3];

            s *= 1.0f / 128.0f;

            d = (DLight *)gl;
            for (i = 2; i >= 0; i--) {
                __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                     "qmtc2.ni %1, vf6\n"
                                     "vmulx.xyz vf5, vf5, vf6x\n"
                                     "sqc2 vf5, 0x0(%0)\n"
                                     :
                                     : "r"((char *)d + 0x100), "r"(s)
                                     : "memory");
                ((DLight *)((char *)d + 0x100))->a *= s;
                ((DLight *)((char *)d + 0x100))->c *= s;
                d = (DLight *)((char *)d + 0x40);
            }
        }
        {
            Light *a;
            float br;

            gl->gamb.color = amb;
            gl->gamb.k12C = 1.0f;
            a = &gl->gamb;
            br = iosCalcFColorToBrightness(&gl->gamb.color);
            a->k140 = br;
            if (a->k12C < 0.0f)
                a->k130 = -a->k12C * br;
            else
                a->k130 = a->k12C * br;
        }
        i = 0;
        if (gl->count > 0) {
            Light **lp = &gl->list[0];

            do {
                Light *l = *lp;
                float d2;
                int hit;

                if (l->enable == 0)
                    goto next;
                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyzw vf7, vf5, vf6\n"
                                     "vmul.xyz vf7, vf7, vf7\n"
                                     "vaddy.x vf7, vf7, vf7y\n"
                                     "vaddz.x vf7, vf7, vf7z\n"
                                     "qmfc2.ni $2, vf7\n"
                                     "mtc1 $2, %0\n"
                                     : "=f"(d2)
                                     : "r"(&l->lpos), "r"(&pos));
                l->dist = d2;
                if (!(d2 < l->range))
                    goto next;
                sc = l->scale;
                hit = 0;
                tr = l->trans;
                GetInverseMatrixFromQuaternionPos(gl->imtx, &l->quat, &l->lpos);
                if (l->flags & 1) {
                    l->rate = GetRateInOutEllipticalSphereVolumeWithInverseMatrix(gl->imtx, obj, &sc, &tr);
                    if (l->rate >= 0.0f)
                        hit = 1;
                } else if (l->flags & 2) {
                    l->rate = GetRateInOutCubeVolumeWithInverseMatrix(gl->imtx, obj, &sc, &tr);
                    if (l->rate >= 0.0f)
                        hit = 1;
                }
                l->rate *= l->k13C;
                if (hit && n < 0x20) {
                    gl->sel[n++] = l;
                }
            next:
                i++;
                lp++;
            } while (i < gl->count);
        }
    }
    if (n == 0) {
        *(Light *)((char *)gl + 0x240) = gl->gamb;
    } else {
        int k;

        register int one asm("$3"); /* the n == 1 test's constant, kept apart from k so it stays in $v1 */

        memset((char *)gl + 0x240, 0, 0x150);
        one = 1;
        k = 1;
        if (n != one) {
            for (; k < n; k++) {
                Light *l = gl->sel[k];
                int j = k - 1;

                while (j >= 0 && l->key < gl->sel[j]->key) {
                    gl->sel[j + 1] = gl->sel[j];
                    j--;
                }
                gl->sel[j + 1] = l;
            }
        }
        func_0007D0D0(gl, n, &pos);
    }
    if (obj->mode == 0) {
        DLight *d = (DLight *)gl;

        for (i = 2; i >= 0; i--) {
            ((DLight *)((char *)d + 0x100))->color = ((DLight *)((char *)d + 0x3A0))->color;
            ((DLight *)((char *)d + 0x100))->a = ((DLight *)((char *)d + 0x3A0))->a;
            ((DLight *)((char *)d + 0x100))->b = ((DLight *)((char *)d + 0x3A0))->b;
            ((DLight *)((char *)d + 0x100))->c = ((DLight *)((char *)d + 0x3A0))->c;
            d = (DLight *)((char *)d + 0x40);
        }
    }
    return n;
}
