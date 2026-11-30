// F_067DC1 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0672C5();
void F_067578();
u16 F_0677F2();
u32 F_067CFD();
u32 F_067DC1(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t12, t15;
    s32 _rv;
    s_3 = 0;
    s_2 = 0;
    s_7 = arg_0;
    s_6 = arg_1;
    s_5 = arg_2;
    s_4 = arg_3;
    R1 = F_0677F2(s_7, s_6, s_5, s_4);
    if (R1 == 0) goto L_067E12;
    s_7 = arg_0;
    s_6 = arg_1;
    s_5 = arg_2;
    s_4 = arg_3;
    _rv = F_067CFD(s_7, s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    s_1 = s_3;
    if (s_2 != 0) goto L_067DFD;
    if (s_1 == 0) goto L_067E12;
L_067DFD:
    t12 = g_54CF;
    s_5 = g_54CE;
    s_4 = t12;
    F_0672C5(s_5, s_4);
    t15 = s_2;
    s_5 = s_3;
    s_4 = t15;
    F_067578(s_5, s_4);
L_067E12:
    R1 = s_3;
    R2 = s_2;
    return ((u32)R2 << 16) | R1;
}
