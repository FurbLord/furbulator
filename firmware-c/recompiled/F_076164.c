// F_076164 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07614A();
u32 F_08FC17();
u16 F_076164(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, t1;
    s32 _rv;
    _rv = F_07614A(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    t1 = (u16)((u16)((u16)(((s32)(s16)(arg_0) >> 15)) + s_2) + (u16)((((s32)(arg_0) + (s32)(s_3)) >> 16) & 1));
    s_5 = (u16)(arg_0 + s_3);
    s_4 = t1;
    _rv = F_08FC17(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    R1 = s_1;
    return R1;
}
