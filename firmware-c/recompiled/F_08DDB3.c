// F_08DDB3 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05CF05();
u32 F_05D2E5();
u32 F_07976E();
void F_08DDB3(void)
{
    u16 R1, R2, s_1;
    s32 _rv;
    g_4FE7 = g_4FCD;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_50B1 = R1;
    g_50B2 = R2;
    s_1 = 2;
    _rv = F_05D2E5(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (g_4FCC != 1) goto L_08DDDD;
    s_1 = 5;
    _rv = F_05D2E5(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    _rv = F_05CF05(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_08DDDD:
    return;
}
