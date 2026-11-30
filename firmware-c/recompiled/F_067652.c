// F_067652 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05D2E5();
u32 F_06743F();
u32 F_08FC17();
u16 F_067652(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, t1;
    s32 _rv;
    _rv = F_06743F(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    t1 = s_2;
    s_5 = s_3;
    s_4 = t1;
    _rv = F_08FC17(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    if ((arg_0 == 0) || (((s32)(s16)(arg_0) < 0))) goto L_06766C;
    if ((s16)arg_0 <= (s16)s_1) goto L_067676;
L_06766C:
    s_4 = 0xF;
    _rv = F_05D2E5(s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    R1 = 0;
    return R1;
L_067676:
    R1 = 1;
    return R1;
}
