// F_08B406 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08B513();
u32 F_08FC17();
u32 F_091EFB();
u16 F_08B406(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_10, s_11, s_2, s_3, s_4, s_5, s_6, s_7, s_8, s_9, t11, t2, t7;
    s32 _rv;
    _rv = F_08B513(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_5 = R1;
    s_4 = R2;
    t2 = arg_2;
    s_2 = (u16)(((s32)(s16)(arg_2) >> 15));
    s_1 = t2;
    t7 = arg_0;
    s_8 = (u16)(((s32)(s16)(arg_0) >> 15));
    s_9 = t7;
    s_10 = 0;
    s_11 = 3;
    _rv = F_091EFB(s_11, s_10, s_9, s_8); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t11 = (u16)((u16)((u16)((u16)(R2 + s_4) + (u16)((((s32)(R1) + (s32)(s_5)) >> 16) & 1)) + s_2) + (u16)((((s32)((u16)(R1 + s_5)) + (s32)(s_1)) >> 16) & 1));
    s_7 = (u16)((u16)(R1 + s_5) + s_1);
    s_6 = t11;
    _rv = F_08FC17(s_7, s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    R1 = s_3;
    return R1;
}
