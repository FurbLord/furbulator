// F_08B728 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_066134();
u32 F_066161();
u32 F_083D4D();
void F_08B728(u16 arg_0)
{
    u16 R1, R2, s_1;
    s32 _rv;
    s_1 = arg_0;
    _rv = F_066161(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_54D8 = R1;
    g_54D9 = R2;
    s_1 = arg_0;
    R1 = F_066134(s_1);
    g_54DA = R1;
    g_54DC = 0;
    g_54D7 = 1;
    g_54DE = 0;
    _rv = F_083D4D(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    R1 = 1;
    return;
}
