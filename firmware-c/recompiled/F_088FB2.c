// F_088FB2 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_089049();
u32 F_088FB2(void)
{
    u16 R1, R2;
    R1 = F_089049();
    g_54F6 = R1;
    g_54F4 = (u16)((u16)((u16)(g_54F6 & 0x3FF) << 1) + (u16)((u16)((u16)(g_54F6 & 0x3FF) << 1) << 2));
    g_54F5 = 0;
    g_54F2 = 0;
    g_54F3 = 0;
    g_54F7 = (u16)(g_54F6 & 0xC000);
    R2 = 0;
    return ((u32)R2 << 16) | R1;
}
