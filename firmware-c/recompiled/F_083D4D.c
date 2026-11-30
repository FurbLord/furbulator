// F_083D4D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0703A5();
u32 F_083D4D(void)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    g_5A58 = 0;
    s_2 = 0x5A58;
    s_1 = 0;
    _rv = F_0703A5(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
