// F_07E802 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_067C6E();
u32 F_07976E();
void F_07E802(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, t3, t5, t7;
    s32 _rv;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    g_4FE0 = (u16)(g_4FE0 | 8);
    t3 = s_1;
    g_50C3 = s_2;
    g_50C4 = t3;
    t5 = s_1;
    g_50D7 = s_2;
    g_50D8 = t5;
    t7 = s_1;
    g_50C5 = s_2;
    g_50C6 = t7;
    g_5346 = 1;
    s_5 = 0x10;
    s_4 = 0;
    s_3 = 0;
    _rv = F_067C6E(s_5, s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_5345 = 1;
    return;
}
