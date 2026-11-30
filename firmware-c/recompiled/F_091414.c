// F_091414 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07112A();
u32 F_091414(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, t2, t4;
    s32 _rv;
    s_8 = arg_0;
    t2 = arg_2;
    s_7 = arg_1;
    s_6 = t2;
    t4 = arg_4;
    s_5 = arg_3;
    s_4 = t4;
    s_3 = 6;
    _rv = F_07112A(s_8, s_7, s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    return ((u32)R2 << 16) | R1;
}
