// F_08EFBD recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_08EFBD(u16 arg_0)
{
    u16 R1, R2, R3, R4, s_1, s_2, t14, t16, t2;
    t2 = g_36E5;
    s_2 = g_36E4;
    s_1 = t2;
L_08EFC8:
    if (far_read((((((s32)(s_1) + (s32)((u16)((((s32)(s_2) + (s32)(4)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_2 + 4)))) != arg_0) goto L_08EFD8;
    far_write((((((s32)(s_1) + (s32)((u16)((((s32)(s_2) + (s32)(5)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_2 + 5))), 0);
    R2 = 0;
L_08EFD8:
    t14 = far_read((((s32)((s_1 & 0x3F)) << 16) + (s32)(s_2)));
    t16 = far_read((((s32)((((s_1 & 0x3F) + ((u16)(s_2 + 1) == 0)) & 0x3F)) << 16) + (s32)((u16)(s_2 + 1))));
    s_2 = far_read((((s32)((s_1 & 0x3F)) << 16) + (s32)(s_2)));
    s_1 = t16;
    R1 = g_36E5;
    R2 = s_1;
    R3 = g_36E4;
    R4 = t14;
    if (s_1 != g_36E5) goto L_08EFC8;
    if (R4 != R3) goto L_08EFC8;
    R1 = 1;
    return R1;
}
