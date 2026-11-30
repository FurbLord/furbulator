// F_076309 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0760E4();
u32 F_08FC17();
u16 F_076309(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, t1;
    s32 _rv;
    _rv = F_0760E4(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    t1 = s_2;
    s_5 = s_3;
    s_4 = t1;
    _rv = F_08FC17(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    R1 = s_1;
    return R1;
}
