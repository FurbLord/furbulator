// F_08B76F recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_083D4D();
u32 F_08B76F(u16 arg_0)
{
    u16 R1, R2;
    s32 _rv;
    g_54DB = g_54DA;
    g_54DD = g_54DC;
    g_54DF = g_54DE;
    g_54DA = arg_0;
    g_54DC = 0;
    g_54D7 = 1;
    g_54DE = 0;
    _rv = F_083D4D(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
