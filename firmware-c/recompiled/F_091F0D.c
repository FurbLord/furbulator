// F_091F0D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_08F27D();
u16 F_091F0D(u16 arg_0, u16 arg_1)
{
    u16 R1, s_1, s_2, s_3, s_4, t1, t2;
    t1 = (u16)((u16)(arg_1 + 0xFFFF) + (u16)((((s32)(arg_0) + (s32)(0xC91A)) >> 16) & 1));
    t2 = (u16)(arg_0 + 0xC91A);
    s_1 = 0;
    s_2 = 0x33;
    s_3 = t1;
    s_4 = t2;
    R1 = F_08F27D(s_4, s_3, s_2, s_1);
    return R1;
}
