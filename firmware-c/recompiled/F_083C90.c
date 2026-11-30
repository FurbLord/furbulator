// F_083C90 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0701DA();
u32 F_083C90(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    g_5A58 = arg_0;
    g_5A59 = arg_1;
    g_5A5A = arg_2;
    s_2 = 0x5A58;
    s_1 = 0;
    _rv = F_0701DA(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
