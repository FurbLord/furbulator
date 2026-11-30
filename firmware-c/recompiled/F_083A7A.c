// F_083A7A recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_0661DB();
u32 F_066208();
u32 F_08FC29();
u32 F_083A7A(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t3;
    s32 _rv;
    s_4 = 0;
    s_3 = 0;
    s_5 = arg_0;
    _rv = F_066208(s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    s_5 = arg_0;
    R1 = F_0661DB(s_5);
    arg_0 = R1;
    t3 = (u16)((u16)((u16)(((s32)(s16)((u16)(arg_0 << 1)) >> 15)) + s_1) + (u16)((((s32)((u16)(arg_0 << 1)) + (s32)(s_2)) >> 16) & 1));
    s_6 = (u16)((u16)(arg_0 << 1) + s_2);
    s_5 = t3;
    _rv = F_08FC29(s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    s_3 = R2;
    R1 = s_4;
    R2 = s_3;
    return ((u32)R2 << 16) | R1;
}
