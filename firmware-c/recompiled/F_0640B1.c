// F_0640B1 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_063FDF();
void F_0640B1(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, s_2, s_3, t12;
    s32 _rv;
    s_3 = arg_0;
    _rv = F_063FDF(s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    far_write((((((s32)(s_1) + (s32)((u16)((((s32)(s_2) + (s32)(5)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_2 + 5))), arg_1);
    t12 = arg_3;
    far_write((((((s32)(s_1) + (s32)((u16)((((s32)(s_2) + (s32)(6)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_2 + 6))), arg_3);
    R2 = t12;
    return;
}
