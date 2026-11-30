// F_067E16 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_0677F2();
u32 F_067CFD();
void F_067E16(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t11, t12;
    s32 _rv;
    s_3 = 0;
    s_2 = 0;
    s_7 = arg_0;
    s_6 = arg_1;
    s_5 = arg_2;
    s_4 = arg_3;
    R1 = F_0677F2(s_7, s_6, s_5, s_4);
    if (R1 == 0) goto L_067E5E;
    s_7 = arg_0;
    s_6 = arg_1;
    s_5 = arg_2;
    s_4 = arg_3;
    _rv = F_067CFD(s_7, s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    s_1 = s_3;
    if (s_2 != 0) goto L_067E52;
    if (s_1 == 0) goto L_067E5E;
L_067E52:
    g_54D0 = 1;
    t11 = s_3;
    t12 = s_2;
    g_54D1 = s_3;
    g_54D2 = t12;
    R2 = t11;
L_067E5E:
    return;
}
