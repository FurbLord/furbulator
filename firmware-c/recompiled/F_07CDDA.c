// F_07CDDA recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_07CDDA(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2, s_3, t16, t17, t3, t8;
    t3 = (u16)((u16)((u16)(((s32)(s16)(arg_2) >> 15)) + arg_1) + (u16)((((s32)((u16)(((s32)(s16)(arg_2) >> 1))) + (s32)(arg_0)) >> 16) & 1));
    s_3 = (u16)((u16)(((s32)(s16)(arg_2) >> 1)) + arg_0);
    s_2 = t3;
    if ((u16)(arg_2 & 1) == 0) goto L_07CE00;
    t8 = ((far_read((((s32)((s_2 & 0x3F)) << 16) + (s32)(s_3))) >> 4) >> 4);
    s_1 = ((far_read((((s32)((s_2 & 0x3F)) << 16) + (s32)(s_3))) >> 4) >> 4);
    t16 = (u16)(s_3 + 1);
    t17 = (u16)(s_2 + (u16)((((s32)(s_3) + (s32)(1)) >> 16) & 1));
    s_3 = (u16)(s_3 + 1);
    s_2 = t17;
    s_1 = (u16)((u16)((u16)(far_read((((s32)((t17 & 0x3F)) << 16) + (s32)(t16))) << 4) << 4) | t8);
    R2 = t8;
    goto L_07CE05;
L_07CE00:
    s_1 = far_read((((s32)((s_2 & 0x3F)) << 16) + (s32)(s_3)));
L_07CE05:
    R1 = s_1;
    return R1;
}
