/* func_0004D440, weakpoint_effect.c.
 * Included inside its parent on the PS2 (a GCC nested function) and at file
 * scope on the port. */
    unsigned int *walk(int *out, unsigned int *p, Mat *h)
    {
        int size;
        int *sz = &size;

        wgt = 0;
        b = grp = 0;
        p = findUnpackDeath(p, sz);
        *out = *p & 0x7FFF;
        p += size;
        p = findUnpackDeath(p, sz);
        vtx = (void *)p;
        p += size;
        if (h->u.flags & 0x30) {
            p = findUnpackDeath(p, sz);
            p += size;
        }
        if (h->u.w.n) {
            p = findUnpackDeath(p, sz);
            grp = (void *)p;
            p += size;
        }
        if ((int)(h->u.flags >> 2) & 1) {
            p = findUnpackDeath(p, sz);
            b = (void *)p;
            p += size;
        }
        if (model->flags & 1) {
            p = findUnpackDeath(p, sz);
            wgt = (void *)p;
            p += size;
        }
        if (h->u.w.n >= 2 || ((int)(h->u.flags >> 5) & 1)) {
            p = findUnpackDeath(p, sz);
            p += size;
        }
        return p;
    }
