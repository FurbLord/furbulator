// F_06779C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_067652();
u16 F_06767B();
u16 F_06779C(u16 arg_0, u16 arg_1)
{
    u16 R1, s_1, s_2;
    s_1 = arg_0;
    R1 = F_067652(s_1);
    if (R1 != 0) goto L_0677AB;
    R1 = 0;
    return R1;
L_0677AB:
    s_2 = arg_0;
    s_1 = arg_1;
    R1 = F_06767B(s_2, s_1);
    if (R1 != 0) goto L_0677BB;
    R1 = 0;
    return R1;
L_0677BB:
    R1 = 1;
    return R1;
}
