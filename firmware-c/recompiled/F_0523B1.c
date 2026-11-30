// F_0523B1 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_076E8D();
u16 F_0523B1(u16 arg_0, u16 arg_1)
{
    u16 R1, s_1, s_2, s_3, s_4, s_5, t1;
    t1 = arg_1;
    s_5 = arg_0;
    s_4 = t1;
    s_3 = 0x2080;
    s_2 = 0;
    R1 = F_076E8D(s_5, s_4, s_3, s_2);
    s_1 = R1;
    if ((u16)(s_1 & 1) == 0) goto L_0523CE;
    R1 = 1;
    return R1;
L_0523CE:
    R1 = 0;
    return R1;
}
