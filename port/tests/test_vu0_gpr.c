/* The EE register operations Game code's asm uses, on hand-worked values. */
#include "vu0_gpr.h"

#include "check.h"

int main(void)
{
    EeReg a = {{1, 2, 3, 4}}, b = {{5, 6, 7, 8}}, r;
    float m[3][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    int n = -2;
    short out = 0;

    r = ee_pextlw(a, b);
    CHECK(r.w[0] == 5 && r.w[1] == 1 && r.w[2] == 6 && r.w[3] == 2);
    r = ee_pextuw(a, b);
    CHECK(r.w[0] == 7 && r.w[1] == 3 && r.w[2] == 8 && r.w[3] == 4);
    r = ee_pcpyld(a, b);
    CHECK(r.w[0] == 5 && r.w[1] == 6 && r.w[2] == 1 && r.w[3] == 2);
    r = ee_pcpyud(a, b);
    CHECK(r.w[0] == 3 && r.w[1] == 4 && r.w[2] == 7 && r.w[3] == 8);

    /* A colour's bytes to four words and back. */
    r = EE_REG(0x80FF4020u);
    r = ee_pextlb((EeReg){{0}}, r);
    r = ee_pextlh((EeReg){{0}}, r);
    CHECK(r.w[0] == 0x20 && r.w[1] == 0x40 && r.w[2] == 0xFF && r.w[3] == 0x80);
    r = ee_ppach((EeReg){{0}}, r);
    r = ee_ppacb((EeReg){{0}}, r);
    CHECK(r.w[0] == 0x80FF4020u);

    r = ee_pceqw((EeReg){{0}}, (EeReg){{0}});
    CHECK(ee_psrlw(r, 24).w[3] == 0xFF);

    /* Loads, stores and VU0 moves keep the bits. */
    ee_load(&r, m[1], 16);
    vu0_qmtc2(3, r);
    r = vu0_qmfc2(3);
    ee_store(m[2], r, 8);
    CHECK(m[2][0] == 5 && m[2][1] == 6 && m[2][2] == 11);
    CHECK(EE_ADDR(EE_REG(&m[0][0]), 16) == (void *)&m[1][0]);
    r = EE_REG(n);
    EE_OUT(out, r);
    CHECK(out == -2);
    vu0_q = 2.5f;
    CHECK(vu0_cfc2q().f[0] == 2.5f);
    return check_finish("test_vu0_gpr");
}
