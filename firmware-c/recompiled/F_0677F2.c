// F_0677F2 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_067652();
u16 F_06767B();
u16 F_0676B7();
u16 F_067711();
u16 F_0677F2(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, s_1, s_2, s_3, s_4;
    s_1 = arg_0;
    R1 = F_067652(s_1);
    if (R1 != 0) goto L_067801;
    R1 = 0;
    return R1;
L_067801:
    s_2 = arg_0;
    s_1 = arg_1;
    R1 = F_06767B(s_2, s_1);
    if (R1 != 0) goto L_067811;
    R1 = 0;
    return R1;
L_067811:
    s_3 = arg_0;
    s_2 = arg_1;
    s_1 = arg_2;
    R1 = F_0676B7(s_3, s_2, s_1);
    if (R1 != 0) goto L_067825;
    R1 = 0;
    return R1;
L_067825:
    s_4 = arg_0;
    s_3 = arg_1;
    s_2 = arg_2;
    s_1 = arg_3;
    R1 = F_067711(s_4, s_3, s_2, s_1);
    if (R1 != 0) goto L_06783D;
    R1 = 0;
    return R1;
L_06783D:
    R1 = 1;
    return R1;
}
