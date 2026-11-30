// F_06793B recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_06779C();
u32 F_06783F();
void F_06793B(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, t7, t8;
    s32 _rv;
    s_3 = 0;
    s_2 = 0;
    s_5 = arg_0;
    s_4 = arg_1;
    R1 = F_06779C(s_5, s_4);
    if (R1 == 0) goto L_067973;
    s_5 = arg_0;
    s_4 = arg_1;
    _rv = F_06783F(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    s_1 = s_3;
    if (s_2 != 0) goto L_067967;
    if (s_1 == 0) goto L_067973;
L_067967:
    g_54D0 = 1;
    t7 = s_3;
    t8 = s_2;
    g_54D1 = s_3;
    g_54D2 = t8;
    R2 = t7;
L_067973:
    return;
}
