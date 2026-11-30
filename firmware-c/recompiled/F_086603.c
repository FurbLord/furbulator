// F_086603 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_086520();
u32 F_08FE15();
u16 F_086603(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, t2;
    s32 _rv;
    s_4 = arg_0;
    _rv = F_086520(s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    t2 = s_2;
    s_5 = s_3;
    s_4 = t2;
    _rv = F_08FE15(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    R1 = s_1;
    return R1;
}
