// F_091C51 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_091C51(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, R3, R4, s_1, s_2, s_3, t1, t10, t5, t6, t9;
    R3 = arg_1;
    R4 = arg_0;
L_091C57:
    t1 = far_read((((s32)((R3 & 0x3F)) << 16) + (s32)(R4)));
    s_1 = far_read((((s32)((R3 & 0x3F)) << 16) + (s32)(R4)));
    R2 = t1;
    if (t1 == 0) goto L_091C65;
    t5 = arg_2;
    t6 = s_1;
    s_3 = R4;
    s_2 = R3;
    R1 = t5;
    R2 = t6;
    if (t5 == t6) goto L_091C6E;
    R3 = (u16)(R3 + (u16)((((s32)(R4) + (s32)(1)) >> 16) & 1));
    R4 = (u16)(R4 + 1);
    goto L_091C57;
L_091C65:
    t9 = arg_2;
    t10 = s_1;
    s_3 = R4;
    s_2 = R3;
    R1 = t9;
    R2 = t10;
    if (t9 == t10) goto L_091C6E;
    s_3 = 0;
    s_2 = 0;
L_091C6E:
    R1 = s_3;
    R2 = s_2;
    return ((u32)R2 << 16) | R1;
}
