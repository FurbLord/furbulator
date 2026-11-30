// F_07F604 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07F5C3();
u16 F_07F604(void)
{
    u16 R1, R2, s_1, s_2, s_3;
    s32 _rv;
    s_3 = 0;
    s_2 = g_552A;
    if (g_552A != g_552B) goto L_07F61C;
    R1 = 0;
    return R1;
L_07F61C:
    _rv = F_07F5C3(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    if (s_3 != 0) goto L_07F625;
    R1 = 0;
    return R1;
L_07F625:
    s_1 = (u16)(s_3 + s_2);
L_07F628:
    if ((s16)s_1 <= (s16)0xFF) goto L_07F631;
    s_1 = (u16)(s_1 + 0xFF00);
    goto L_07F628;
L_07F631:
    if (s_1 != g_552B) goto L_07F63B;
    R1 = 1;
    return R1;
L_07F63B:
    R1 = 0;
    return R1;
}
