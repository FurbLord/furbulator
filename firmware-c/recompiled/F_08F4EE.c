// F_08F4EE recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_08D8BC();
u32 F_0904E0();
u16 F_091E92();
u16 F_08F4EE(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, t18, t28, t47, t51, t66, t68;
    s32 _rv;
    s_1 = far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0x1A)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 0x1A))));
L_08F4F9:
    if (far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0x1A)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 0x1A)))) != 0) goto L_08F503;
    goto L_08F563;
L_08F503:
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0x1A)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 0x1A))), (u16)(far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0x1A)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 0x1A)))) + 0xFFFF));
    t18 = arg_1;
    s_3 = arg_0;
    s_2 = t18;
    R1 = F_08D8BC(s_3, s_2);
    if ((R1 != 0) && (!(((s32)(s16)(R1) < 0)))) goto L_08F52F;
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0x1A)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 0x1A))), s_1);
    t28 = arg_1;
    s_3 = arg_0;
    s_2 = t28;
    _rv = F_0904E0(s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    R1 = 0xFFEC;
    return R1;
L_08F52F:
    if (far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0xE)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 0xE)))) != 0xF) goto L_08F563;
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(3)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 3))), 5);
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(2)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 2))), (u16)(far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(2)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 2)))) | 1));
    t47 = arg_1;
    s_3 = arg_0;
    s_2 = t47;
    R1 = F_091E92(s_3, s_2);
    if (R1 == 0) goto L_08F559;
    goto L_08F4F9;
L_08F559:
    t51 = s_1;
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0x1A)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 0x1A))), s_1);
    R1 = 0xFFEC;
    R2 = t51;
    return R1;
L_08F563:
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0x1A)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 0x1A))), s_1);
    t66 = arg_1;
    s_3 = arg_0;
    s_2 = t66;
    R1 = F_08D8BC(s_3, s_2);
    if ((R1 != 0) && (!(((s32)(s16)(R1) < 0)))) goto L_08F582;
    t68 = arg_1;
    s_3 = arg_0;
    s_2 = t68;
    _rv = F_0904E0(s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    R1 = 0xFFEC;
    return R1;
L_08F582:
    R1 = 0;
    return R1;
}
