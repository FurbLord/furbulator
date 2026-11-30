// F_069BF7 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_069924();
u32 F_08FC29();
u32 F_091EFB();
u32 F_069BF7(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_10, s_11, s_2, s_3, s_4, s_5, s_6, s_7, s_8, s_9, t1, t5, t9;
    s32 _rv;
    t1 = arg_1;
    s_7 = arg_0;
    s_6 = t1;
    R1 = F_069924(s_7, s_6);
    s_5 = R1;
    if (s_5 != 0xFFFF) goto L_069C0E;
    R1 = 0xFFFF;
    R2 = 0xFFFF;
    return ((u32)R2 << 16) | R1;
L_069C0E:
    s_2 = 0xAA9F;
    s_1 = 9;
    t5 = s_5;
    s_8 = (u16)(((s32)(s16)(s_5) >> 15));
    s_9 = t5;
    s_10 = 0;
    s_11 = 0x31;
    _rv = F_091EFB(s_11, s_10, s_9, s_8); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t9 = (u16)((u16)(R2 + s_1) + (u16)((((s32)(R1) + (s32)(s_2)) >> 16) & 1));
    s_7 = (u16)(R1 + s_2);
    s_6 = t9;
    _rv = F_08FC29(s_7, s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    s_3 = R2;
    R1 = s_4;
    R2 = s_3;
    return ((u32)R2 << 16) | R1;
}
