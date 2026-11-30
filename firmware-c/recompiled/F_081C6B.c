// F_081C6B recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_081A67();
void F_081C6B(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, t10, t13;
    s32 _rv;
    s_4 = arg_0;
    _rv = F_081A67(s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    s_1 = s_3;
    if (s_2 != 0) goto L_081C81;
    if (s_1 == 0) goto L_081C8F;
L_081C81:
    far_write((((s32)((s_2 & 0x3F)) << 16) + (s32)(s_3)), 0xFFFF);
    t10 = (u16)((u16)(s_2 + (u16)((((s32)(s_3) + (s32)(4)) >> 16) & 1)) & 0x3F);
    t13 = (u16)(s_3 + 4);
    far_write((((((s32)(s_2) + (s32)((u16)((((s32)(s_3) + (s32)(4)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + 4))), 0);
    far_write((((((s32)(t10) + (s32)(((u16)(t13 + 1) == 0))) & (s32)(0x3F)) << 16) + (s32)((u16)(t13 + 1))), 0);
    R1 = 0;
    R2 = 0;
L_081C8F:
    return;
}
