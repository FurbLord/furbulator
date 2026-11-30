// F_06E1B6 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07976E();
void F_06E1B6(void)
{
    u16 R1, R2, s_1, s_2, t1, t5, t6, t7;
    s32 _rv;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    t1 = s_1;
    g_50DB = s_2;
    g_50DC = t1;
    g_4FE8 = 0xFF;
    g_4F83 = 4;
    g_4E88 = (u16)(g_4E88 & 0xFEFF);
    t5 = s_1;
    g_4F94 = s_2;
    g_4F95 = t5;
    t6 = s_2;
    t7 = s_1;
    g_4F96 = s_2;
    g_4F97 = t7;
    g_531F = 0;
    R2 = t6;
    return;
}
