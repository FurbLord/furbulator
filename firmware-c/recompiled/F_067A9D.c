// F_067A9D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0672C5();
void F_067578();
u16 F_06779C();
u32 F_067999();
u32 F_067A9D(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t12, t9;
    s32 _rv;
    s_3 = 0;
    s_2 = 0;
    s_5 = arg_0;
    s_4 = arg_1;
    R1 = F_06779C(s_5, s_4);
    if (R1 == 0) goto L_067AE2;
    s_6 = arg_0;
    s_5 = arg_1;
    s_4 = arg_2;
    _rv = F_067999(s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    s_1 = s_3;
    if (s_2 != 0) goto L_067ACD;
    if (s_1 == 0) goto L_067AE2;
L_067ACD:
    t9 = g_54CF;
    s_5 = g_54CE;
    s_4 = t9;
    F_0672C5(s_5, s_4);
    t12 = s_2;
    s_5 = s_3;
    s_4 = t12;
    F_067578(s_5, s_4);
L_067AE2:
    R1 = s_3;
    R2 = s_2;
    return ((u32)R2 << 16) | R1;
}
