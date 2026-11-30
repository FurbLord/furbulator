// F_078152 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0780EB();
void F_0780FE();
void F_07811D();
u16 F_078138();
void F_078152(void)
{
    u16 R1, s_1, s_2;
    F_0780EB();
    s_2 = 5;
    F_07811D(s_2);
L_078160:
    R1 = F_078138();
    s_1 = R1;
    if ((u16)(s_1 & 1) != 0) goto L_078160;
    F_0780FE();
    R1 = 0;
    return;
}
