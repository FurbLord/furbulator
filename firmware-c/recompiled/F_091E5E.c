// F_091E5E recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07D2EE();
u32 F_091E5E(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t1, t3;
    s32 _rv;
    t1 = arg_1;
    s_6 = arg_0;
    s_5 = t1;
    t3 = arg_3;
    s_4 = arg_2;
    s_3 = t3;
    s_2 = 1;
    s_1 = 0;
    _rv = F_07D2EE(s_6, s_5, s_4, s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
