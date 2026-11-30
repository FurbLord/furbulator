// F_091761 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_070BBE();
u32 F_091761(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t2, t4;
    s32 _rv;
    s_6 = arg_0;
    t2 = arg_2;
    s_5 = arg_1;
    s_4 = t2;
    t4 = arg_4;
    s_3 = arg_3;
    s_2 = t4;
    s_1 = 5;
    _rv = F_070BBE(s_6, s_5, s_4, s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
