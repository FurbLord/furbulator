// F_088477 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_088454();
u32 F_08FC29();
u32 F_091EFB();
u32 F_088477(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, t1, t4, t9;
    s32 _rv;
    _rv = F_088454(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    s_3 = R2;
    t1 = (u16)(s_3 + (u16)((((s32)(s_4) + (s32)(4)) >> 16) & 1));
    s_6 = (u16)(s_4 + 4);
    s_5 = t1;
    _rv = F_08FC29(s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    t4 = arg_0;
    s_5 = (u16)(((s32)(s16)(arg_0) >> 15));
    s_6 = t4;
    s_7 = 0;
    s_8 = 6;
    _rv = F_091EFB(s_8, s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t9 = (u16)((u16)(R2 + s_1) + (u16)((((s32)(R1) + (s32)(s_2)) >> 16) & 1));
    s_2 = (u16)(R1 + s_2);
    s_1 = t9;
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
