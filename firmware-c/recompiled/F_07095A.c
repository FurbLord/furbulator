// F_07095A recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0709F1();
void F_070A3B();
void F_07095A(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t2, t22, t23, t24;
    s32 _rv;
    s_5 = 0;
    t2 = arg_2;
    s_4 = arg_1;
    s_3 = t2;
    s_2 = 0;
L_070966:
    if (arg_0 > s_2) goto L_07096C;
    goto L_0709C6;
L_07096C:
    s_1 = 0;
L_07096E:
    if (s_1 <= 7) goto L_070973;
    goto L_0709B6;
L_070973:
    s_7 = 1;
    s_6 = 1;
    _rv = F_0709F1(s_7, s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_6 = g_5A55;
    F_070A3B(s_6);
    if ((u16)(io_7870 & 0x100) == 0) goto L_070995;
    s_5 = (u16)(s_5 | 1);
L_070995:
    if (s_1 > 6) goto L_07099B;
    s_5 = (u16)(s_5 << 1);
L_07099B:
    s_7 = 1;
    s_6 = 0;
    _rv = F_0709F1(s_7, s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_6 = g_5A54;
    F_070A3B(s_6);
    s_1 = (u16)(s_1 + 1);
    goto L_07096E;
L_0709B6:
    t22 = s_5;
    t23 = s_4;
    t24 = s_3;
    far_write((((s32)((s_3 & 0x3F)) << 16) + (s32)(s_4)), s_5);
    s_4 = (u16)(t23 + 1);
    s_3 = (u16)(t24 + (u16)((((s32)(t23) + (s32)(1)) >> 16) & 1));
    s_5 = 0;
    s_2 = (u16)(s_2 + 1);
    R2 = t22;
    goto L_070966;
L_0709C6:
    R1 = 0;
    return;
}
