// F_07E7B7 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_067C6E();
u32 F_07E7B7(void)
{
    u16 R1, R2, s_1, s_2, s_3;
    s32 _rv;
    g_54CD = 0;
    g_5346 = 1;
    s_3 = 0x10;
    s_2 = 0;
    s_1 = 1;
    _rv = F_067C6E(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
