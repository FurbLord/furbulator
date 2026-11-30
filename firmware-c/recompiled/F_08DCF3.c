// F_08DCF3 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05D2E5();
u32 F_07976E();
void F_08DCF3(void)
{
    u16 R1, R2, s_1;
    s32 _rv;
    s_1 = 1;
    _rv = F_05D2E5(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_50D3 = R1;
    g_50D4 = R2;
    g_4FCA = 0;
    g_4FCB = 0;
    g_4FC8 = 0;
    g_4FCD = g_4FE7;
    g_4FC9 = 0;
    g_4FCC = 0;
    return;
}
