// F_091E92 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_08747E();
u16 F_091E92(u16 arg_0, u16 arg_1)
{
    u16 R1, s_1, s_2, s_3, s_4, t1, t3;
    t1 = arg_1;
    s_4 = arg_0;
    s_3 = t1;
    t3 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(3)) >> 16) & 1));
    s_2 = (u16)(arg_0 + 3);
    s_1 = t3;
    R1 = F_08747E(s_4, s_3, s_2, s_1);
    return R1;
}
