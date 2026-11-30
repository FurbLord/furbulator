// F_079C63 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_079C36();
u16 F_079C63(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5)
{
    u16 R1, R2, s_1, s_10, s_11, s_12, s_2, s_3, s_4, s_5, s_6, s_7, s_8, s_9, t1, t12, t18, t24, t6;
    s32 _rv;
    t1 = arg_5;
    s_12 = arg_4;
    s_11 = t1;
    _rv = F_079C36(s_12, s_11); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_10 = R1;
    s_9 = R2;
    s_8 = arg_0;
    t6 = arg_1;
    s_7 = arg_1;
    s_6 = s_10;
    t12 = s_9;
    s_5 = s_9;
    if (t6 > t12) goto L_079C9A;
    if (s_7 != s_5) goto L_079C85;
    if (s_8 > s_6) goto L_079C9A;
L_079C85:
    s_4 = arg_2;
    t18 = arg_3;
    s_3 = arg_3;
    s_2 = s_10;
    t24 = s_9;
    s_1 = s_9;
    if (t18 < t24) goto L_079C9A;
    if (s_3 != s_1) goto L_079C97;
    if (s_4 < s_2) goto L_079C9A;
L_079C97:
    R1 = 1;
    return R1;
L_079C9A:
    R1 = 0;
    return R1;
}
