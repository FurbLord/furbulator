// F_066107 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_066107(u16 arg_0)
{
    u16 R1, s_1;
    if (arg_0 <= 0x3FFF) goto L_066114;
    s_1 = (u16)(arg_0 + 0xC000);
    goto L_066131;
L_066114:
    if (arg_0 <= 0x2FFF) goto L_06611D;
    s_1 = (u16)(arg_0 + 0xD000);
    goto L_066131;
L_06611D:
    if (arg_0 <= 0x1FFF) goto L_066126;
    s_1 = (u16)(arg_0 + 0xE000);
    goto L_066131;
L_066126:
    if (arg_0 <= 0xFFF) goto L_06612F;
    s_1 = (u16)(arg_0 + 0xF000);
    goto L_066131;
L_06612F:
    s_1 = arg_0;
L_066131:
    R1 = s_1;
    return R1;
}
