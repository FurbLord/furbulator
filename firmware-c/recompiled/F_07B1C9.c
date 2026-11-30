// F_07B1C9 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_071A6D();
u32 F_07976E();
void F_07B1C9(void)
{
    u16 R1, R2;
    s32 _rv;
    g_4E88 = 0xFFFF;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_50B7 = R1;
    g_50B8 = R2;
    g_50F1 = 0;
    F_071A6D();
    g_54A9 = 0;
    return;
}
