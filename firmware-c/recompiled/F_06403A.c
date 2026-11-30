// F_06403A recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_063FDF();
void F_06403A(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, t10, t3;
    s32 _rv;
    s_3 = arg_0;
    _rv = F_063FDF(s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    if (arg_1 == 0) goto L_064055;
    t3 = s_2;
    far_write((((s32)((s_1 & 0x3F)) << 16) + (s32)(s_2)), (u16)(far_read((((s32)((s_1 & 0x3F)) << 16) + (s32)(s_2))) | 1));
    R2 = t3;
    goto L_06405F;
L_064055:
    t10 = (u16)(far_read((((s32)((s_1 & 0x3F)) << 16) + (s32)(s_2))) & 0xFFFE);
    far_write((((s32)((s_1 & 0x3F)) << 16) + (s32)(s_2)), (u16)(far_read((((s32)((s_1 & 0x3F)) << 16) + (s32)(s_2))) & 0xFFFE));
    R2 = t10;
L_06405F:
    return;
}
