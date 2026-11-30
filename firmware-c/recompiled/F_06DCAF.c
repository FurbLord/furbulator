// F_06DCAF recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_06D8D3();
u32 F_06DCAF(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4;
    s32 _rv;
    s_4 = arg_0;
    s_3 = arg_1;
    _rv = F_06D8D3(s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
