// F_0661DB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_0661DB(u16 arg_0)
{
    u16 R1, s_1;
    if (arg_0 <= 0x9FF) goto L_0661E8;
    s_1 = (u16)(arg_0 + 0xF600);
    goto L_066205;
L_0661E8:
    if (arg_0 <= 0x7FF) goto L_0661F1;
    s_1 = (u16)(arg_0 + 0xF800);
    goto L_066205;
L_0661F1:
    if (arg_0 <= 0x5FF) goto L_0661FA;
    s_1 = (u16)(arg_0 + 0xFA00);
    goto L_066205;
L_0661FA:
    if (arg_0 <= 0x3FF) goto L_066203;
    s_1 = (u16)(arg_0 + 0xFC00);
    goto L_066205;
L_066203:
    s_1 = arg_0;
L_066205:
    R1 = s_1;
    return R1;
}
