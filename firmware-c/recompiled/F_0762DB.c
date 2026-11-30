// F_0762DB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_066107();
u32 F_07629E();
u32 F_08FC29();
u32 F_0762DB(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t3;
    s32 _rv;
    s_5 = 0;
    s_4 = 0;
    s_6 = arg_1;
    R1 = F_066107(s_6);
    s_3 = R1;
    s_6 = arg_1;
    _rv = F_07629E(s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    t3 = (u16)((u16)((u16)(((s32)(s16)((u16)(s_3 << 1)) >> 15)) + s_1) + (u16)((((s32)((u16)(s_3 << 1)) + (s32)(s_2)) >> 16) & 1));
    s_7 = (u16)((u16)(s_3 << 1) + s_2);
    s_6 = t3;
    _rv = F_08FC29(s_7, s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_5 = R1;
    s_4 = R2;
    R1 = s_5;
    R2 = s_4;
    return ((u32)R2 << 16) | R1;
}
