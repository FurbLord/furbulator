// F_082882 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_091EFB();
void F_082882(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_10, s_11, s_12, s_2, s_3, s_4, s_5, s_6, s_7, s_8, s_9, t1, t14, t19, t8;
    s32 _rv;
    t1 = arg_0;
    s_9 = arg_1;
    s_10 = t1;
    s_11 = 0;
    s_12 = 0xC8;
    _rv = F_091EFB(s_12, s_11, s_10, s_9); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_8 = R1;
    s_7 = R2;
    s_6 = 0;
    s_5 = 0;
L_082896:
    s_4 = s_6;
    t8 = s_5;
    s_3 = s_5;
    s_2 = s_8;
    t14 = s_7;
    s_1 = s_7;
    if (t8 > t14) goto L_0828B0;
    if (s_3 != s_1) goto L_0828A8;
    if (s_4 >= s_2) goto L_0828B0;
L_0828A8:
    t19 = (u16)(s_5 + (u16)((((s32)(s_6) + (s32)(1)) >> 16) & 1));
    s_6 = (u16)(s_6 + 1);
    s_5 = t19;
    goto L_082896;
L_0828B0:
    return;
}
