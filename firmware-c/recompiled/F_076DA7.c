// F_076DA7 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_07724F();
void F_07DC3D();
void F_07DC41();
u16 F_076DA7(u16 arg_0)
{
    u16 R1, s_1, s_2;
    if (far_read((((((s32)(g_5A8D) + (s32)((u16)((((s32)(g_5A8C) + (s32)(0x10)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(g_5A8C + 0x10)))) == 0xA55A) goto L_076DC6;
    if (far_read((((((s32)(g_5A8D) + (s32)((u16)((((s32)(g_5A8C) + (s32)(0xB)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(g_5A8C + 0xB)))) <= arg_0) goto L_076DC6;
    R1 = 0xFFFF;
    return R1;
L_076DC6:
    if (far_read((((((s32)(g_5A8D) + (s32)((u16)((((s32)(g_5A8C) + (s32)(0x11)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(g_5A8C + 0x11)))) == 0xA55A) goto L_076DED;
    if (far_read((((((s32)(g_5A8D) + (s32)((u16)((((s32)(g_5A8C) + (s32)(0xF)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(g_5A8C + 0xF)))) <= arg_0) goto L_076DED;
    if (far_read((((((s32)(g_5A8D) + (s32)((u16)((((s32)(g_5A8C) + (s32)(0xB)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(g_5A8C + 0xB)))) > arg_0) goto L_076DED;
    R1 = 0xFFFF;
    return R1;
L_076DED:
    F_07DC3D();
    s_2 = arg_0;
    R1 = F_07724F(s_2);
    s_1 = R1;
    F_07DC41();
    R1 = s_1;
    return R1;
}
