// F_0668B4 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0667CC();
void F_066904();
u32 F_08FC17();
void F_0668B4(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t11, t14, t2, t5, t7;
    s32 _rv;
    if (arg_2 != 0) goto L_0668C0;
    arg_0 = 0;
    arg_1 = 0x14;
    goto L_0668C4;
L_0668C0:
    arg_0 = 0;
    arg_1 = 0x14;
L_0668C4:
    t2 = arg_1;
    s_3 = arg_0;
    s_2 = t2;
    t5 = (u16)(s_2 + (u16)((((s32)(s_3) + (s32)(0x12)) >> 16) & 1));
    s_5 = (u16)(s_3 + 0x12);
    s_4 = t5;
    _rv = F_08FC17(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    if (s_1 == 5) goto L_0668E7;
    t7 = arg_1;
    s_6 = arg_0;
    s_5 = t7;
    s_4 = arg_2;
    F_066904(s_6, s_5, s_4);
    return;
L_0668E7:
    t11 = arg_1;
    s_6 = arg_0;
    s_5 = t11;
    s_4 = arg_3;
    _rv = F_0667CC(s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    arg_0 = R1;
    arg_1 = R2;
    t14 = arg_1;
    s_6 = arg_0;
    s_5 = t14;
    s_4 = arg_2;
    F_066904(s_6, s_5, s_4);
    return;
}
