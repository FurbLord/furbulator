// F_073D99 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05D2E5();
u32 F_07976E();
void F_073D99(void)
{
    u16 R1, R2, s_1;
    s32 _rv;
    s_1 = 4;
    _rv = F_05D2E5(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (g_4FB8 == 0) goto L_073DB5;
    g_4E8B = 0;
    g_4375 = 1;
    goto L_073DBA;
L_073DB5:
    g_4FB8 = 1;
L_073DBA:
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_50D3 = R1;
    g_50D4 = R2;
    return;
}
