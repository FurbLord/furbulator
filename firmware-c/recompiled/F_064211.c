// F_064211 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_0641E9();
u32 F_07EB8A();
u32 F_08FE15();
u16 F_064211(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t10, t6;
    s32 _rv, t2;
    s_5 = 0;
    s_4 = 0;
    s_6 = arg_0;
    _rv = F_07EB8A(s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    s_6 = arg_0;
    R1 = F_0641E9(s_6);
    arg_0 = R1;
    t2 = ((s32)(s16)(arg_0) * (s32)(s16)(7));
    t6 = (u16)((u16)((u16)(((s32)(s16)((u16)(t2)) >> 15)) + s_4) + (u16)((((s32)((u16)(t2)) + (s32)(s_5)) >> 16) & 1));
    s_5 = (u16)((u16)(t2) + s_5);
    s_4 = t6;
    t10 = (u16)((u16)(s_4 + s_2) + (u16)((((s32)(s_5) + (s32)(s_3)) >> 16) & 1));
    s_7 = (u16)(s_5 + s_3);
    s_6 = t10;
    _rv = F_08FE15(s_7, s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    R1 = s_1;
    return R1;
}
