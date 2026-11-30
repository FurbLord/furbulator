// F_07CDBB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_07CDBB(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, s_1;
    s_1 = far_read(((((((s32)((u16)(((s32)(s16)(arg_2) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)((u16)(((s32)(s16)(arg_2) >> 1))) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)((u16)(((s32)(s16)(arg_2) >> 1)) + arg_0))));
    if ((u16)(arg_2 & 1) == 0) goto L_07CDD3;
    s_1 = ((s_1 >> 4) >> 4);
    goto L_07CDD7;
L_07CDD3:
    s_1 = (u16)(s_1 & 0xFF);
L_07CDD7:
    R1 = s_1;
    return R1;
}
