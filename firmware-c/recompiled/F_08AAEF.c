// F_08AAEF recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08AA7A();
u32 F_091EFB();
u32 F_08AAEF(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, t2, t7;
    s32 _rv;
    s_4 = 0;
    s_3 = 0;
    _rv = F_08AA7A(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    t2 = arg_0;
    s_5 = (u16)(((s32)(s16)(arg_0) >> 15));
    s_6 = t2;
    s_7 = 0;
    s_8 = 6;
    _rv = F_091EFB(s_8, s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t7 = (u16)((u16)((u16)(R2 + s_1) + (u16)((((s32)(R1) + (s32)(s_2)) >> 16) & 1)) + (u16)((((s32)((u16)(R1 + s_2)) + (s32)(3)) >> 16) & 1));
    s_4 = (u16)((u16)(R1 + s_2) + 3);
    s_3 = t7;
    R1 = s_4;
    R2 = s_3;
    return ((u32)R2 << 16) | R1;
}
