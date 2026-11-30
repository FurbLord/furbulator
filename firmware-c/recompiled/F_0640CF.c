// F_0640CF recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_063FDF();
void F_0640CF(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2, s_3, t19;
    s32 _rv;
    s_3 = arg_0;
    _rv = F_063FDF(s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    far_write((((((s32)(s_1) + (s32)((u16)((((s32)(s_2) + (s32)(7)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_2 + 7))), arg_1);
    far_write((((((s32)(s_1) + (s32)((u16)((((s32)(s_2) + (s32)(8)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_2 + 8))), arg_2);
    t19 = (u16)(far_read((((s32)((s_1 & 0x3F)) << 16) + (s32)(s_2))) & 0xFF7F);
    far_write((((s32)((s_1 & 0x3F)) << 16) + (s32)(s_2)), (u16)(far_read((((s32)((s_1 & 0x3F)) << 16) + (s32)(s_2))) & 0xFF7F));
    R2 = t19;
    return;
}
