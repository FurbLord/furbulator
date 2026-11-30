// F_067C6E recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0672C5();
void F_067578();
u16 F_0677BD();
u32 F_067BAE();
u32 F_067C6E(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t10, t13;
    s32 _rv;
    s_3 = 0;
    s_2 = 0;
    s_6 = arg_0;
    s_5 = arg_1;
    s_4 = arg_2;
    R1 = F_0677BD(s_6, s_5, s_4);
    if (R1 == 0) goto L_067CB7;
    s_6 = arg_0;
    s_5 = arg_1;
    s_4 = arg_2;
    _rv = F_067BAE(s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    s_1 = s_3;
    if (s_2 != 0) goto L_067CA2;
    if (s_1 == 0) goto L_067CB7;
L_067CA2:
    t10 = g_54CF;
    s_5 = g_54CE;
    s_4 = t10;
    F_0672C5(s_5, s_4);
    t13 = s_2;
    s_5 = s_3;
    s_4 = t13;
    F_067578(s_5, s_4);
L_067CB7:
    R1 = s_3;
    R2 = s_2;
    return ((u32)R2 << 16) | R1;
}
