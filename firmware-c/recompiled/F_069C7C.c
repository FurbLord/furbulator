// F_069C7C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FC17();
u32 F_091EFB();
u32 F_069C7C(void)
{
    u16 R1, R2, s_1, s_10, s_11, s_2, s_3, s_4, s_5, s_6, s_7, s_8, s_9, t11, t2, t6;
    s32 _rv;
    s_5 = 0;
    s_4 = 0;
    s_3 = 0;
L_069C86:
    if ((s16)s_3 > (s16)0xD) goto L_069CB3;
    s_2 = 0xAAA1;
    s_1 = 9;
    t2 = s_3;
    s_8 = (u16)(((s32)(s16)(s_3) >> 15));
    s_9 = t2;
    s_10 = 0;
    s_11 = 0x31;
    _rv = F_091EFB(s_11, s_10, s_9, s_8); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t6 = (u16)((u16)(R2 + s_1) + (u16)((((s32)(R1) + (s32)(s_2)) >> 16) & 1));
    s_7 = (u16)(R1 + s_2);
    s_6 = t6;
    _rv = F_08FC17(s_7, s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (R1 == 0) goto L_069CAF;
    t11 = (u16)(s_4 + (u16)((((s32)(s_5) + (s32)(1)) >> 16) & 1));
    s_5 = (u16)(s_5 + 1);
    s_4 = t11;
L_069CAF:
    s_3 = (u16)(s_3 + 1);
    goto L_069C86;
L_069CB3:
    R1 = s_5;
    R2 = s_4;
    return ((u32)R2 << 16) | R1;
}
