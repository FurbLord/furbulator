// F_083964 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_083956();
u32 F_08FC29();
u32 F_083964(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t1;
    s32 _rv;
    _rv = F_083956(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    s_3 = R2;
    t1 = (u16)((u16)((u16)(((s32)(s16)((u16)(arg_0 << 1)) >> 15)) + s_3) + (u16)((((s32)((u16)(arg_0 << 1)) + (s32)(s_4)) >> 16) & 1));
    s_6 = (u16)((u16)(arg_0 << 1) + s_4);
    s_5 = t1;
    _rv = F_08FC29(s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
