// F_0744E8 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07976E();
void F_0744E8(void)
{
    u16 R1, R2, s_1, s_2, t1;
    s32 _rv;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    t1 = s_1;
    g_50DB = s_2;
    g_50DC = t1;
    g_4F9F = 0;
    g_4E88 = (u16)(g_4E88 & 0xFEFF);
    g_4F9A = 0;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_4FA5 = R1;
    g_4FA6 = R2;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_4FA7 = R1;
    g_4FA8 = R2;
    return;
}
