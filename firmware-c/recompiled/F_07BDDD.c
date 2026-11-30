// F_07BDDD recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FC17();
u16 F_07BDDD(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, t1;
    s32 _rv;
    t1 = (u16)(g_54E1 + (u16)((((s32)(arg_0) + (s32)(g_54E0)) >> 16) & 1));
    s_3 = (u16)(arg_0 + g_54E0);
    s_2 = t1;
    _rv = F_08FC17(s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    R1 = s_1;
    return R1;
}
