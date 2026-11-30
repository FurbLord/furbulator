// F_067CBB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_0677BD();
u32 F_067BAE();
void F_067CBB(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t10, t9;
    s32 _rv;
    s_3 = 0;
    s_2 = 0;
    s_6 = arg_0;
    s_5 = arg_1;
    s_4 = arg_2;
    R1 = F_0677BD(s_6, s_5, s_4);
    if (R1 == 0) goto L_067CFB;
    s_6 = arg_0;
    s_5 = arg_1;
    s_4 = arg_2;
    _rv = F_067BAE(s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    s_1 = s_3;
    if (s_2 != 0) goto L_067CEF;
    if (s_1 == 0) goto L_067CFB;
L_067CEF:
    g_54D0 = 1;
    t9 = s_3;
    t10 = s_2;
    g_54D1 = s_3;
    g_54D2 = t10;
    R2 = t9;
L_067CFB:
    return;
}
