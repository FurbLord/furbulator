// F_06961F recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FC17();
u32 F_08FC29();
u32 F_091EFB();
u16 F_06961F(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_10, s_11, s_12, s_13, s_14, s_15, s_16, s_17, s_18, s_2, s_3, s_4, s_5, s_6, s_7, s_8, s_9, t10, t14, t2, t20, t26, t6;
    s32 _rv;
    s_12 = 0xD;
L_069625:
    if (!(((s32)(s16)(s_12) < 0))) goto L_06962A;
    goto L_069686;
L_06962A:
    s_8 = 0xAAA1;
    s_7 = 9;
    t2 = s_12;
    s_15 = (u16)(((s32)(s16)(s_12) >> 15));
    s_16 = t2;
    s_17 = 0;
    s_18 = 0x31;
    _rv = F_091EFB(s_18, s_17, s_16, s_15); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t6 = (u16)((u16)(R2 + s_7) + (u16)((((s32)(R1) + (s32)(s_8)) >> 16) & 1));
    s_14 = (u16)(R1 + s_8);
    s_13 = t6;
    _rv = F_08FC17(s_14, s_13); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_11 = R1;
    if (s_11 != 0) goto L_069681;
    s_6 = 0xAA76;
    s_5 = 9;
    t10 = s_12;
    s_15 = (u16)(((s32)(s16)(s_12) >> 15));
    s_16 = t10;
    s_17 = 0;
    s_18 = 0x31;
    _rv = F_091EFB(s_18, s_17, s_16, s_15); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t14 = (u16)((u16)(R2 + s_5) + (u16)((((s32)(R1) + (s32)(s_6)) >> 16) & 1));
    s_14 = (u16)(R1 + s_6);
    s_13 = t14;
    _rv = F_08FC29(s_14, s_13); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_10 = R1;
    s_9 = R2;
    s_4 = arg_0;
    t20 = arg_1;
    s_3 = arg_1;
    s_2 = s_10;
    t26 = s_9;
    s_1 = s_9;
    if (t20 > t26) goto L_069681;
    if (s_3 != s_1) goto L_06967E;
    if (s_4 > s_2) goto L_069681;
L_06967E:
    R1 = s_12;
    return R1;
L_069681:
    s_12 = (u16)(s_12 + 0xFFFF);
    goto L_069625;
L_069686:
    R1 = 0xFFFF;
    return R1;
}
