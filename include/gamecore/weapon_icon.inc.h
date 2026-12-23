/* sprite_lifebar.c's nested function.
 * Included inside its parent on the PS2 (a GCC nested function) and at file
 * scope on the port. */
    void func_000BF880(unsigned char *obj, int idx, int unused, int val, float t)
    {
        float x = B_0019CD48[idx].x;
        float y = B_0019CD48[idx].y;
        float dt = *(float *)(gcGlobalVar_v1 + 0x180) * 3.0f;
        float zero = RO_001803B4;
        int c;
        float scale, rot;

        if (B_0019CD48[idx].active == 1) {
            B_0019CD48[idx].scale += dt * 0.5f;
            scale = B_0019CD48[idx].scale;
            B_0019CD48[idx].size += dt * 128.0f;
            c = (int)B_0019CD48[idx].size;
            B_0019CD48[idx].rot += dt;
            rot = B_0019CD48[idx].rot;
            if (1.0f <= rot) {
                B_0019CD48[idx].active = 2;
                playerWeaponChangeIconMax(c);
                goto done;
            }
        } else if (B_0019CD48[idx].active == 3) {
            B_0019CD48[idx].scale -= dt * 0.5f;
            scale = B_0019CD48[idx].scale;
            B_0019CD48[idx].size -= dt * 128.0f;
            c = (int)B_0019CD48[idx].size;
            B_0019CD48[idx].rot -= dt;
            rot = B_0019CD48[idx].rot;
            if (rot <= zero) {
                B_0019CD48[idx].active = 0;
                goto done;
            }
        } else
            goto done;
        *(float *)(obj + 0x30) = x;
        *(float *)(obj + 0x34) = y;
        *(float *)(obj + 0x40) = scale;
        *(float *)(obj + 0x44) = scale;
        setRGBA(obj, c, c, c, 0x80);
        *(float *)(obj + 8) = rot;
        *(obj + 0x4C) = val;
    done:
        if (B_0019CD48[idx].active == 2) {
            c = 0x80;
            rot = 1.0f;
            scale = 1.0f;
            *(float *)(obj + 0x30) = x;
            *(float *)(obj + 0x34) = y;
            *(float *)(obj + 0x40) = scale;
            *(float *)(obj + 0x44) = scale;
            setRGBA(obj, c, c, c, 0x80);
            *(float *)(obj + 8) = rot;
            *(obj + 0x4C) = val;
        } else if (B_0019CD48[idx].active == 0) {
            scale = 0.5f;
            rot = RO_001803B4;
            c = 0;
            *(float *)(obj + 0x30) = x;
            *(float *)(obj + 0x34) = y;
            *(float *)(obj + 0x40) = scale;
            *(float *)(obj + 0x44) = scale;
            setRGBA(obj, c, c, c, 0x80);
            *(float *)(obj + 8) = rot;
            *(obj + 0x4C) = val;
        }
    }
