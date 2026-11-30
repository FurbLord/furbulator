// F_08FC17 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FE15();
u32 F_08FC17(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, t1;
    s32 _rv;
    t1 = arg_1;
    s_3 = arg_0;
    s_2 = t1;
    _rv = F_08FE15(s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    R1 = s_1;
    return ((u32)R2 << 16) | R1;
}
