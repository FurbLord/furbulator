// F_0708E0 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0709F1();
void F_070A3B();
void F_0708E0(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t2, t6, t7, t9;
    s32 _rv;
    t2 = arg_2;
    s_5 = arg_1;
    s_4 = t2;
    s_3 = 0;
L_0708EA:
    if (arg_0 > s_3) goto L_0708F0;
    goto L_070958;
L_0708F0:
    t6 = s_5;
    t7 = s_4;
    t9 = (u16)(s_4 + (u16)((((s32)(s_5) + (s32)(1)) >> 16) & 1));
    s_5 = (u16)(s_5 + 1);
    s_4 = t9;
    s_2 = far_read((((s32)((t7 & 0x3F)) << 16) + (s32)(t6)));
    s_1 = 0;
    R1 = t6;
    R2 = t7;
L_0708FD:
    if (s_1 <= 7) goto L_070902;
    goto L_070953;
L_070902:
    if ((u16)(s_2 & 0x80) == 0) goto L_070914;
    s_7 = 2;
    s_6 = 1;
    _rv = F_0709F1(s_7, s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    goto L_070920;
L_070914:
    s_7 = 2;
    s_6 = 0;
    _rv = F_0709F1(s_7, s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_070920:
    s_2 = (u16)(s_2 << 1);
    s_7 = 1;
    s_6 = 1;
    _rv = F_0709F1(s_7, s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_6 = g_5A55;
    F_070A3B(s_6);
    s_7 = 1;
    s_6 = 0;
    _rv = F_0709F1(s_7, s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_6 = g_5A54;
    F_070A3B(s_6);
    s_1 = (u16)(s_1 + 1);
    goto L_0708FD;
L_070953:
    s_3 = (u16)(s_3 + 1);
    goto L_0708EA;
L_070958:
    return;
}
