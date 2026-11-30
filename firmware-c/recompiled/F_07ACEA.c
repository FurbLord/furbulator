// F_07ACEA recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07CE50();
u32 F_07ACEA(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, t3, t4;
    s32 _rv;
    t3 = far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0x2B)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 0x2B))));
    t4 = far_read((((s32)((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0x2B)) >> 16) & 1))) & (s32)(0x3F)) + ((u16)(arg_0 + 0x2C) == 0)) & 0x3F)) << 16) + (s32)((u16)(arg_0 + 0x2C))));
    s_2 = far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0x2B)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 0x2B))));
    s_1 = t4;
    s_4 = t3;
    s_3 = t4;
    _rv = F_07CE50(s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
