// F_083E99 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_070573();
u32 F_083E99(void)
{
    u16 R1, R2, s_1, s_2, s_3;
    s32 _rv;
    s_3 = 0x5A60;
    s_2 = 0;
    _rv = F_070573(s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = g_5A60;
    R1 = s_1;
    return ((u32)R2 << 16) | R1;
}
