// F_091644 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_091C51();
u32 F_091644(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5;
    s32 _rv;
    R1 = arg_0;
    R2 = arg_1;
    if (arg_2 == 0) goto L_09166C;
    s_2 = 0;
    s_1 = 0;
    arg_1 = R2;
    arg_0 = R1;
L_091652:
    s_5 = arg_0;
    s_4 = arg_1;
    s_3 = arg_2;
    _rv = F_091C51(s_5, s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (R2 != 0) goto L_091664;
    if (R1 == 0) goto L_09167A;
L_091664:
    s_2 = R1;
    s_1 = R2;
    arg_1 = (u16)(R2 + (u16)((((s32)(R1) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(R1 + 1);
    R1 = (u16)(R1 + 1);
    goto L_091652;
L_09166C:
    s_5 = R1;
    s_4 = R2;
    s_3 = arg_2;
    _rv = F_091C51(s_5, s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
L_09167A:
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
