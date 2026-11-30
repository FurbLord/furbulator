// F_086983 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FC17();
u16 F_086983(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, t1, t3, t5, t7, t9;
    s32 _rv;
    t1 = arg_1;
    s_2 = arg_0;
    s_1 = t1;
    _rv = F_08FC17(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (R1 != 0x46) goto L_0869D1;
    t3 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    s_2 = (u16)(arg_0 + 1);
    s_1 = t3;
    _rv = F_08FC17(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (R1 != 0x55) goto L_0869D1;
    t5 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(2)) >> 16) & 1));
    s_2 = (u16)(arg_0 + 2);
    s_1 = t5;
    _rv = F_08FC17(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (R1 != 0x52) goto L_0869D1;
    t7 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(3)) >> 16) & 1));
    s_2 = (u16)(arg_0 + 3);
    s_1 = t7;
    _rv = F_08FC17(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (R1 != 0x42) goto L_0869D1;
    t9 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(4)) >> 16) & 1));
    s_2 = (u16)(arg_0 + 4);
    s_1 = t9;
    _rv = F_08FC17(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (R1 != 0x59) goto L_0869D1;
    R1 = 1;
    return R1;
L_0869D1:
    R1 = 0;
    return R1;
}
