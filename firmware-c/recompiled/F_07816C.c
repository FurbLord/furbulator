// F_07816C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0780EB();
void F_0780FE();
void F_07811D();
u16 F_078138();
void F_07816C(void)
{
    u16 R1, s_1, s_2, s_3;
    s_2 = 0x64;
L_078173:
    s_2 = (u16)(s_2 + 0xFFFF);
    if (s_2 == 0xFFFF) goto L_07819B;
    F_0780EB();
    s_3 = 6;
    F_07811D(s_3);
    F_0780FE();
    F_0780EB();
    s_3 = 5;
    F_07811D(s_3);
    R1 = F_078138();
    s_1 = R1;
    F_0780FE();
    if ((u16)(s_1 & 2) == 0) goto L_07819A;
    goto L_07819B;
L_07819A:
    goto L_078173;
L_07819B:
    return;
}
