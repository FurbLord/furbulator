// F_066134 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_066134(u16 arg_0)
{
    u16 R1, s_1;
    if (arg_0 <= 0xDF5) goto L_066141;
    s_1 = (u16)(arg_0 + 0xF20A);
    goto L_06615E;
L_066141:
    if (arg_0 <= 0xBF5) goto L_06614A;
    s_1 = (u16)(arg_0 + 0xF40A);
    goto L_06615E;
L_06614A:
    if (arg_0 <= 0x745) goto L_066153;
    s_1 = (u16)(arg_0 + 0xF8BA);
    goto L_06615E;
L_066153:
    if (arg_0 <= 0x545) goto L_06615C;
    s_1 = (u16)(arg_0 + 0xFABA);
    goto L_06615E;
L_06615C:
    s_1 = arg_0;
L_06615E:
    R1 = s_1;
    return R1;
}
