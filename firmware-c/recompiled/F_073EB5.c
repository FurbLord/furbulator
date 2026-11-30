// F_073EB5 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05CF05();
u32 F_05D2E5();
void F_069140();
void F_069FBC();
u32 F_07976E();
void F_073EB5(void)
{
    u16 R1, R2, s_1;
    s32 _rv;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_50B1 = R1;
    g_50B2 = R2;
    s_1 = 5;
    _rv = F_05D2E5(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (g_53FD == 9) goto L_073ED1;
    _rv = F_05CF05(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    F_069FBC();
L_073ED1:
    F_069140();
    return;
}
