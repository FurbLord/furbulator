// F_08E4F2 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_091BE9();
u32 F_091C51();
void F_091E0D();
u16 F_08E4F2(u16 arg_0, u16 arg_1)
{
    u16 DS, R1, R2, R4, _c08E58B, s_1, s_10, s_2, s_3, s_4, s_5, s_6, s_7, s_8, s_9, t2, t49, t54, t55, t56, t6, t8;
    s32 _rv;
    s_6 = 0;
    t2 = arg_1;
    s_5 = arg_0;
    s_4 = t2;
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) != 0) goto L_08E505;
    R1 = 0xFFFF;
    return R1;
L_08E505:
    t6 = arg_1;
    s_10 = arg_0;
    s_9 = t6;
    s_8 = 0xCA80;
    s_7 = 9;
    R1 = F_091BE9(s_10, s_9, s_8, s_7);
    if (R1 == 0) goto L_08E52B;
    t8 = arg_1;
    s_10 = arg_0;
    s_9 = t8;
    s_8 = 0xCA82;
    s_7 = 9;
    R1 = F_091BE9(s_10, s_9, s_8, s_7);
    if (R1 != 0) goto L_08E52E;
L_08E52B:
    R1 = 0xFFFF;
    return R1;
L_08E52E:
    s_3 = 0;
L_08E530:
    if (far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(s_3) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + arg_0)))) != 0x20) goto L_08E53F;
    s_6 = (u16)(s_6 + 1);
    s_3 = (u16)(s_3 + 1);
    goto L_08E530;
L_08E53F:
    if (far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(s_3) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + arg_0)))) == 0) goto L_08E56E;
    if (far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(s_3) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + arg_0)))) <= 0x1F) goto L_08E567;
    s_9 = 0xCA76;
    s_8 = 9;
    s_7 = far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(s_3) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + arg_0))));
    _rv = F_091C51(s_9, s_8, s_7); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (R2 != 0) goto L_08E567;
    if (R1 == 0) goto L_08E56A;
L_08E567:
    R1 = 0xFFFF;
    return R1;
L_08E56A:
    s_3 = (u16)(s_3 + 1);
    goto L_08E53F;
L_08E56E:
    s_3 = (u16)(s_3 + 0xFFFF);
L_08E571:
    if (far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(s_3) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + arg_0)))) == 0x20) goto L_08E581;
    DS = (u16)((u16)(arg_1 + (u16)((((s32)(s_3) + (s32)(arg_0)) >> 16) & 1)) & 0x3F);
    if (far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(s_3) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + arg_0)))) != 0x2E) goto L_08E59B;
L_08E581:
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(s_3) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + arg_0))), 0);
    R2 = 0;
    if (s_3 != 0) goto L_08E597;
    _c08E58B = s_4 != (u16)((u16)(R2 + arg_1) + (u16)((((s32)(s_3) + (s32)(arg_0)) >> 16) & 1));
    R1 = (u16)(s_3 + arg_0);
    R2 = (u16)((u16)(R2 + arg_1) + (u16)((((s32)(s_3) + (s32)(arg_0)) >> 16) & 1));
    R4 = s_5;
    if (_c08E58B) goto L_08E597;
    if (R4 != R1) goto L_08E597;
    R1 = 0xFFFF;
    return R1;
L_08E597:
    s_3 = (u16)(s_3 + 0xFFFF);
    goto L_08E571;
L_08E59B:
    t49 = (u16)(arg_1 + (u16)((((s32)(s_6) + (s32)(arg_0)) >> 16) & 1));
    s_2 = (u16)(s_6 + arg_0);
    s_1 = t49;
    t54 = arg_1;
    s_10 = arg_0;
    s_9 = t54;
    t55 = s_2;
    t56 = s_1;
    s_8 = s_2;
    s_7 = t56;
    F_091E0D(s_10, s_9, s_8, s_7);
    R1 = 0;
    R2 = t55;
    return R1;
}
