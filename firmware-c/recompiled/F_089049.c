// F_089049 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FC17();
u16 F_089049(void)
{
    u16 R1, R2, s_1, s_2, s_3, t1, t5;
    s32 _rv;
    t1 = g_54F0;
    s_3 = g_54EF;
    s_2 = t1;
    _rv = F_08FC17(s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    t5 = (u16)(g_54F0 + (u16)((((s32)(g_54EF) + (s32)(1)) >> 16) & 1));
    g_54EF = (u16)(g_54EF + 1);
    g_54F0 = t5;
    R1 = s_1;
    R2 = 0x54F0;
    return R1;
}
