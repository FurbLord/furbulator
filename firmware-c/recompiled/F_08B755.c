// F_08B755 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_083D4D();
u32 F_08B755(void)
{
    u16 R1, R2;
    s32 _rv;
    _rv = F_083D4D(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_54D7 = 0;
    g_54DA = 0;
    g_54DC = 0;
    g_54DE = 0;
    return ((u32)R2 << 16) | R1;
}
