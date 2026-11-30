// F_063C8F recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_06D8D3();
u32 F_08FE15();
u16 F_063C8F(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, t12, t3, t5, t7, t9;
    s32 _rv;
    s_8 = arg_0;
    s_7 = arg_1;
    _rv = F_06D8D3(s_8, s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_6 = R1;
    s_5 = R2;
    t3 = s_5;
    s_8 = s_6;
    s_7 = t3;
    _rv = F_08FE15(s_8, s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    t5 = (u16)(s_5 + (u16)((((s32)(s_6) + (s32)(2)) >> 16) & 1));
    s_8 = (u16)(s_6 + 2);
    s_7 = t5;
    _rv = F_08FE15(s_8, s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    t7 = (u16)(s_5 + (u16)((((s32)(s_6) + (s32)(4)) >> 16) & 1));
    s_8 = (u16)(s_6 + 4);
    s_7 = t7;
    _rv = F_08FE15(s_8, s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    t9 = (u16)(s_5 + (u16)((((s32)(s_6) + (s32)(6)) >> 16) & 1));
    s_8 = (u16)(s_6 + 6);
    s_7 = t9;
    _rv = F_08FE15(s_8, s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    if (s_4 != 0) goto L_063CDA;
    if (s_3 != 0) goto L_063CDA;
    if (s_2 != 0) goto L_063CDA;
    if (s_1 != 0) goto L_063CDA;
    R1 = 0;
    return R1;
L_063CDA:
    t12 = s_5;
    s_8 = s_6;
    s_7 = t12;
    _rv = F_08FE15(s_8, s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (R1 != 0xFFFF) goto L_063CEA;
    R1 = 0;
    return R1;
L_063CEA:
    R1 = 1;
    return R1;
}
