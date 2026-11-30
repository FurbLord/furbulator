// F_0677BD recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_067652();
u16 F_06767B();
u16 F_0676B7();
u16 F_0677BD(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, s_1, s_2, s_3;
    s_1 = arg_0;
    R1 = F_067652(s_1);
    if (R1 != 0) goto L_0677CC;
    R1 = 0;
    return R1;
L_0677CC:
    s_2 = arg_0;
    s_1 = arg_1;
    R1 = F_06767B(s_2, s_1);
    if (R1 != 0) goto L_0677DC;
    R1 = 0;
    return R1;
L_0677DC:
    s_3 = arg_0;
    s_2 = arg_1;
    s_1 = arg_2;
    R1 = F_0676B7(s_3, s_2, s_1);
    if (R1 != 0) goto L_0677F0;
    R1 = 0;
    return R1;
L_0677F0:
    R1 = 1;
    return R1;
}
