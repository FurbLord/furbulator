// F_085FB9 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05D07E();
void F_06299D();
void F_06A5CB();
u32 F_07976E();
void F_085FB9(void)
{
    u16 R1, R2, s_1, s_2, s_3, t6;
    s32 _rv;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    s_1 = g_4FDF;
    F_06A5CB();
    g_4FDF = s_1;
    t6 = s_2;
    g_50B1 = s_3;
    g_50B2 = t6;
    g_4F7F = 0;
    F_05D07E();
    F_06299D();
    g_4F7E = 0;
    return;
}
