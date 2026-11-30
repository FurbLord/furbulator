// F_06767B recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05D2E5();
u32 F_0673D2();
u32 F_08FC17();
u32 F_091EFB();
u16 F_06767B(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t13, t2, t9;
    s32 _rv;
    _rv = F_0673D2(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    t2 = arg_0;
    s_4 = (u16)(((s32)(s16)(arg_0) >> 15));
    s_5 = t2;
    s_6 = 0;
    s_7 = 3;
    _rv = F_091EFB(s_7, s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t9 = (u16)((u16)((u16)((u16)(R2 + s_2) + (u16)((((s32)(R1) + (s32)(s_3)) >> 16) & 1)) + 0xFFFF) + (u16)((((s32)((u16)(R1 + s_3)) + (s32)(0xFFFD)) >> 16) & 1));
    s_3 = (u16)((u16)(R1 + s_3) + 0xFFFD);
    s_2 = t9;
    t13 = s_2;
    s_5 = s_3;
    s_4 = t13;
    _rv = F_08FC17(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    if ((s16)arg_1 >= (s16)s_1) goto L_0676A8;
    if (!(((s32)(s16)(arg_1) < 0))) goto L_0676B2;
L_0676A8:
    s_4 = 0x10;
    _rv = F_05D2E5(s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    R1 = 0;
    return R1;
L_0676B2:
    R1 = 1;
    return R1;
}
