// F_06FD8D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08659E();
u32 F_06FD8D(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3;
    s32 _rv;
    s_2 = 0;
    s_1 = 0;
    s_3 = arg_1;
    _rv = F_08659E(s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
