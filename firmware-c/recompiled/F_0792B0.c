// F_0792B0 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06C888();
void F_0792B0(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R2, s_1, s_2, s_3, s_4, s_5, s_6, t0, t1, t12, t13, t2, t3, t4, t5, t6, t7;
    if (arg_0 != 1) goto L_0792F2;
    if (arg_1 != 0) goto L_0792C6;
    t0 = arg_2;
    t1 = arg_3;
    g_58DB = arg_2;
    g_58DC = t1;
    g_58E3 = 1;
    R2 = t0;
    goto L_0792F2;
L_0792C6:
    if (arg_1 != 1) goto L_0792D6;
    t2 = arg_2;
    t3 = arg_3;
    g_58DF = arg_2;
    g_58E0 = t3;
    g_58E4 = 1;
    R2 = t2;
    goto L_0792F2;
L_0792D6:
    if (arg_1 != 2) goto L_0792E6;
    t4 = arg_2;
    t5 = arg_3;
    g_58DD = arg_2;
    g_58DE = t5;
    g_58E5 = 1;
    R2 = t4;
    goto L_0792F2;
L_0792E6:
    t6 = arg_2;
    t7 = arg_3;
    g_58E1 = arg_2;
    g_58E2 = t7;
    g_58E6 = 1;
    R2 = t6;
L_0792F2:
    if (arg_0 != 0) goto L_079329;
    io_703A = (u16)((u16)(io_703A & 0xFFF3) | (u16)((u16)(arg_1 & 3) << 2));
    t12 = arg_3;
    s_6 = arg_2;
    s_5 = t12;
    s_4 = 0x7300;
    s_3 = 0;
    s_2 = 0x100;
    s_1 = 0;
    F_06C888(s_6, s_5, s_4, s_3, s_2, s_1);
    t13 = (u16)(io_703A & 0xFFF3);
    io_703A = (u16)(io_703A & 0xFFF3);
    R2 = t13;
L_079329:
    return;
}
