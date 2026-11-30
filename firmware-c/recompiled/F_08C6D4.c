// F_08C6D4 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_08C6D4(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R3, R4, s_1, s_2, s_3, s_4, s_5, s_6, t18, t2, t26, t9;
    s_6 = 0;
    s_5 = 0;
    s_4 = 0;
    s_3 = 0;
    if (arg_2 == 0xFFFF) goto L_08C6EC;
    t2 = (u16)((u16)((u16)((u16)((u16)(((s32)(s16)(arg_2) >> 15)) + arg_1) + (u16)((((s32)(arg_2) + (s32)(arg_0)) >> 16) & 1)) + 0xFFFF) + (u16)((((s32)((u16)(arg_2 + arg_0)) + (s32)(0xFFFF)) >> 16) & 1));
    s_6 = (u16)((u16)(arg_2 + arg_0) + 0xFFFF);
    s_5 = t2;
L_08C6EC:
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) == 0) goto L_08C722;
    if ((u16)(far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) & 0x80) != 0) goto L_08C71F;
    t9 = (u16)(s_3 + 1);
    s_3 = (u16)(s_3 + 1);
    if (arg_3 >= t9) goto L_08C704;
    s_4 = (u16)(s_4 | 2);
    goto L_08C722;
L_08C704:
    t18 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t18;
    R3 = s_6;
    if (s_5 != 0) goto L_08C710;
    if (R3 == 0) goto L_08C6EC;
L_08C710:
    s_2 = arg_0;
    t26 = arg_1;
    s_1 = s_6;
    R3 = s_5;
    R4 = t26;
    if (t26 < s_5) goto L_08C6EC;
    if (R4 != R3) goto L_08C722;
    if (s_2 <= s_1) goto L_08C6EC;
    goto L_08C722;
L_08C71F:
    s_4 = (u16)(s_4 | 2);
L_08C722:
    R1 = s_4;
    return R1;
}
