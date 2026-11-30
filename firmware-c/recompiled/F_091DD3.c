// F_091DD3 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_08DFDE();
void F_091DD3(void)
{
    u16 R1, s_1, s_2, s_3;
    s_2 = 0;
L_091DD9:
    if ((s16)s_2 > (s16)2) goto L_091DEE;
    s_3 = s_2;
    R1 = F_08DFDE(s_3);
    s_1 = R1;
    if (R1 == 0) goto L_091DEA;
    R1 = 0xFFFF;
    return;
L_091DEA:
    s_2 = (u16)(s_2 + 1);
    goto L_091DD9;
L_091DEE:
    R1 = 0;
    return;
}
