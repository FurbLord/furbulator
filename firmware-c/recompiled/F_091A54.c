// F_091A54 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_091B7C();
void F_091A54(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, t14;
    s32 _rv;
    s_4 = arg_0;
    _rv = F_091B7C(s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    s_1 = R1;
    if (R2 != 0) goto L_091A6B;
    if (s_1 != 0) goto L_091A6B;
    R1 = 0xFFFA;
    return;
L_091A6B:
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), far_read((((((s32)(s_2) + (s32)((u16)((((s32)(s_3) + (s32)(0x16)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + 0x16)))));
    t14 = far_read((((((s32)(s_2) + (s32)((u16)((((s32)(s_3) + (s32)(0x15)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + 0x15))));
    far_write((((s32)((arg_4 & 0x3F)) << 16) + (s32)(arg_3)), far_read((((((s32)(s_2) + (s32)((u16)((((s32)(s_3) + (s32)(0x15)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + 0x15)))));
    R1 = 0;
    R2 = t14;
    return;
}
