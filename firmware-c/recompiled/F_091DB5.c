// F_091DB5 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_091DB5(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, R3, R4, _c091DC3, s_1, s_2, t1, t2, t3;
    t1 = arg_0;
    t2 = arg_1;
    t3 = arg_0;
    s_2 = arg_0;
    s_1 = t2;
    R1 = t1;
    R2 = far_read((((s32)((t2 & 0x3F)) << 16) + (s32)(t1)));
    R3 = t2;
    R4 = t3;
    if (far_read((((s32)((t2 & 0x3F)) << 16) + (s32)(t1))) == 0) goto L_091DCB;
L_091DC3:
    arg_1 = (u16)(R3 + (u16)((((s32)(R4) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(R4 + 1);
    _c091DC3 = far_read((((((s32)(R3) + (s32)((u16)((((s32)(R4) + (s32)(1)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(R4 + 1)))) != 0;
    R2 = far_read((((((s32)(R3) + (s32)((u16)((((s32)(R4) + (s32)(1)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(R4 + 1))));
    R3 = (u16)(R3 + (u16)((((s32)(R4) + (s32)(1)) >> 16) & 1));
    R4 = (u16)(R4 + 1);
    if (_c091DC3) goto L_091DC3;
L_091DCB:
    R1 = (u16)(arg_0 - s_2);
    R2 = (u16)((u16)(arg_1 + (u16)~s_1) + (u16)(((((s32)(arg_0) + (s32)((u16)~(u16)(s_2))) + (s32)(1)) >> 16) & 1));
    return ((u32)R2 << 16) | R1;
}
