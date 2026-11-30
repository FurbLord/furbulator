// F_0902B5 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_0902B5(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, t3;
    s_2 = 0;
    s_1 = 0;
L_0902BC:
    if ((s16)s_1 > (s16)0xA) goto L_0902D7;
    t3 = (u16)((u16)((u16)(s_2 & 1) << 4) << 3);
    s_2 = (u16)(far_read(((((((s32)((u16)(((s32)(s16)(s_1) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)(s_1) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_1 + arg_0)))) + (u16)((u16)((u16)(((s32)(s16)(s_2) >> 1)) & 0x7F) | (u16)((u16)((u16)(s_2 & 1) << 4) << 3)));
    s_1 = (u16)(s_1 + 1);
    R2 = t3;
    goto L_0902BC;
L_0902D7:
    R1 = (u16)(s_2 & 0xFF);
    return R1;
}
