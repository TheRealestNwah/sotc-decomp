/* func_0004C4D8, weakpoint_effect.c.
 * Included inside its parent on the PS2 (a GCC nested function) and at file
 * scope on the port. */
    unsigned int *walk(int *out, unsigned int *p, Mat *h)
    {
        int size;
        int *sz = &size;

        col = 0;
        wgt = 0;
        p = findUnpack(p, sz);
        *out = *p & 0x7FFF;
        p += size;
        p = findUnpack(p, sz);
        vtx = (void *)p;
        p += size;
        if (h->u.flags & 0x30) {
            p = findUnpack(p, sz);
            p += size;
        }
        if (h->u.w.n) {
            p = findUnpack(p, sz);
            p += size;
        }
        if ((int)(h->u.flags >> 2) & 1) {
            p = findUnpack(p, sz);
            col = (void *)p;
            p += size;
        }
        if (model->flags & 1) {
            p = findUnpack(p, sz);
            wgt = (void *)p;
            p += size;
        }
        if (h->u.w.n >= 2 || ((int)(h->u.flags >> 5) & 1)) {
            p = findUnpack(p, sz);
            p += size;
        }
        return p;
    }
