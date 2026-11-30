// F_07E7D5 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_067C6E();
u32 F_07E7D5(void)
{
    u16 R1, R2, s_1, s_2, s_3;
    s32 _rv;
    g_50F2 = 0;
    g_50F1 = g_50F2;
    s_3 = 0x1C;
    s_2 = 0;
    s_1 = 0;
    _rv = F_067C6E(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
