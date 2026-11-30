// F_090A62 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_090A62(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5, u16 arg_6, u16 arg_7)
{
    u16 R1, R2;
    R1 = arg_3;
    R2 = arg_7;
    if (arg_3 != arg_7) goto L_090A9C;
    R1 = arg_2;
    R2 = arg_6;
    if (arg_2 != arg_6) goto L_090A9C;
    R1 = arg_1;
    R2 = arg_5;
    if (arg_1 != arg_5) goto L_090A9C;
    R1 = arg_0;
    R2 = arg_4;
    if (arg_0 != arg_4) goto L_090A9C;
    R1 = arg_3;
    R2 = (u16)(arg_3 & 0x7FF0);
    if ((u16)(arg_3 & 0x7FF0) != 0x7FF0) goto L_090A88;
    if ((u16)(R2 & 0xF) != 0) goto L_090AB9;
    R1 = arg_2;
    if (arg_2 != 0) goto L_090AB9;
    R1 = arg_1;
    if (arg_1 != 0) goto L_090AB9;
    R1 = arg_0;
    if (arg_0 != 0) goto L_090AB9;
L_090A88:
    R1 = arg_7;
    R2 = (u16)(arg_7 & 0x7FF0);
    if ((u16)(arg_7 & 0x7FF0) != 0x7FF0) goto L_090ABC;
    if ((u16)(R2 & 0xF) != 0) goto L_090AB9;
    R1 = arg_6;
    if (arg_6 != 0) goto L_090AB9;
    R1 = arg_5;
    if (arg_5 != 0) goto L_090AB9;
    R1 = arg_4;
    if (arg_4 != 0) goto L_090AB9;
    goto L_090ABC;
L_090A9C:
    R1 = (u16)(arg_3 & 0x7FFF);
    if ((u16)(arg_3 & 0x7FFF) != 0) goto L_090AB9;
    R1 = (u16)(arg_7 & 0x7FFF);
    if ((u16)(arg_7 & 0x7FFF) != 0) goto L_090AB9;
    R1 = arg_2;
    if (arg_2 != 0) goto L_090AB9;
    R1 = arg_6;
    if (arg_6 != 0) goto L_090AB9;
    R1 = arg_1;
    if (arg_1 != 0) goto L_090AB9;
    R1 = arg_5;
    if (arg_5 != 0) goto L_090AB9;
    R1 = arg_0;
    if (arg_0 != 0) goto L_090AB9;
    R1 = arg_4;
    if (arg_4 != 0) goto L_090AB9;
    goto L_090ABC;
L_090AB9:
    R1 = 1;
    return ((u32)R2 << 16) | R1;
L_090ABC:
    R1 = 0;
    return ((u32)R2 << 16) | R1;
}
