// F_0678F6 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0672C5();
void F_067578();
u16 F_06779C();
u32 F_06783F();
void F_0678F6(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, t11, t8;
    s32 _rv;
    s_3 = 0;
    s_2 = 0;
    s_5 = arg_0;
    s_4 = arg_1;
    R1 = F_06779C(s_5, s_4);
    if (R1 == 0) goto L_067937;
    s_5 = arg_0;
    s_4 = arg_1;
    _rv = F_06783F(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    s_1 = s_3;
    if (s_2 != 0) goto L_067922;
    if (s_1 == 0) goto L_067937;
L_067922:
    t8 = g_54CF;
    s_5 = g_54CE;
    s_4 = t8;
    F_0672C5(s_5, s_4);
    t11 = s_2;
    s_5 = s_3;
    s_4 = t11;
    F_067578(s_5, s_4);
L_067937:
    R1 = s_3;
    R2 = s_2;
    return;
}
