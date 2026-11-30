// F_08F827 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05405E();
void F_08F827(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t0, t5;
    s32 _rv;
    t0 = (u16)((u16)(arg_1 + g_4586) + (u16)((((s32)(arg_0) + (s32)(g_4585)) >> 16) & 1));
    s_6 = (u16)(arg_0 + g_4585);
    s_5 = t0;
    s_4 = arg_2;
    t5 = arg_4;
    s_3 = arg_3;
    s_2 = t5;
    _rv = F_05405E(s_6, s_5, s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    R1 = s_1;
    return;
}
