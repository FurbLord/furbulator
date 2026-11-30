// F_067EB0 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_067EB0(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    u16 R1, R2, t3, t9;
    if (arg_4 != 0) goto L_067EBD;
    t3 = (u16)((u16)(arg_1 + (u16)~arg_3) + (u16)(((((s32)(arg_0) + (s32)((u16)~(u16)(arg_2))) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 - arg_2);
    arg_1 = t3;
    goto L_067EC3;
L_067EBD:
    t9 = (u16)((u16)(arg_1 + arg_3) + (u16)((((s32)(arg_0) + (s32)(arg_2)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + arg_2);
    arg_1 = t9;
L_067EC3:
    R1 = arg_0;
    R2 = arg_1;
    return ((u32)R2 << 16) | R1;
}
