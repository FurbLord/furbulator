// F_08F0A0 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07976E();
void F_08F0A0(void)
{
    u16 R1, R2;
    s32 _rv;
    g_4FE0 = (u16)(g_4FE0 & 0xFFF7);
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_50C9 = R1;
    g_50CA = R2;
    g_50E5 = g_4381;
    return;
}
