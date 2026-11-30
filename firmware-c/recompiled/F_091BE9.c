// F_091BE9 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_091BE9(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, R3, R4, s_1, s_2, t11, t12, t15, t2, t6;
    R3 = arg_2;
    R4 = arg_3;
L_091BEF:
    t2 = far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)));
    s_1 = far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)));
    R2 = t2;
    if (t2 == 0) goto L_091C05;
    t6 = far_read((((s32)((R4 & 0x3F)) << 16) + (s32)(R3)));
    s_2 = far_read((((s32)((R4 & 0x3F)) << 16) + (s32)(R3)));
    R1 = t6;
    R2 = s_1;
    if (s_1 != t6) goto L_091C08;
    t11 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    t12 = (u16)(arg_0 + 1);
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t11;
    R1 = t11;
    R2 = t12;
    t15 = R3;
    R3 = (u16)(t15 + 1);
    R4 = (u16)(R4 + (u16)((((s32)(t15) + (s32)(1)) >> 16) & 1));
    goto L_091BEF;
L_091C05:
    s_2 = far_read((((s32)((R4 & 0x3F)) << 16) + (s32)(R3)));
L_091C08:
    R1 = (u16)(s_1 - s_2);
    return R1;
}
