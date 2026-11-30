// F_073292 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05F7E5();
u32 F_073292(void)
{
    u16 R1, R2;
    s32 _rv;
    io_7A57 = 0x3A50;
    io_7A31 = 0;
    io_7A39 = 0x8429;
    io_7A30 = 0x3FCA;
    g_0C61 = 0;
    g_0C5C = 0;
    g_0C57 = 0;
    g_0C58 = 0;
    g_0C5B = 0;
    g_0C6B = 0;
    g_0C6C = 0;
    g_0C60 = 0;
    g_0C63 = 0;
    g_0C6E = 0;
    g_0C6D = 1;
    _rv = F_05F7E5(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
