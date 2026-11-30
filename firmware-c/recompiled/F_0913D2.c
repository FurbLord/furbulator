// F_0913D2 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_091B7C();
u32 F_0913D2(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4;
    s32 _rv;
    s_4 = arg_0;
    _rv = F_091B7C(s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    s_1 = R1;
    if (R2 != 0) goto L_0913EA;
    if (s_1 != 0) goto L_0913EA;
    R1 = 0xFFFA;
    R2 = 0xFFFF;
    return ((u32)R2 << 16) | R1;
L_0913EA:
    R1 = far_read((((((s32)(s_2) + (s32)((u16)((((s32)(s_3) + (s32)(0x18)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + 0x18))));
    R2 = far_read((((s32)((((((s32)(s_2) + (s32)((u16)((((s32)(s_3) + (s32)(0x18)) >> 16) & 1))) & (s32)(0x3F)) + ((u16)(s_3 + 0x19) == 0)) & 0x3F)) << 16) + (s32)((u16)(s_3 + 0x19))));
    return ((u32)R2 << 16) | R1;
}
