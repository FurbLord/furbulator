// F_08958E recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_089519();
u32 F_08FE15();
u16 F_08958E(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t3;
    s32 _rv;
    s_5 = 0;
    s_4 = 0;
    s_6 = g_4FDF;
    _rv = F_089519(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
L_0895A3:
    t3 = (u16)((u16)((u16)(((s32)(s16)((u16)(s_5 << 1)) >> 15)) + s_2) + (u16)((((s32)((u16)(s_5 << 1)) + (s32)(s_3)) >> 16) & 1));
    s_7 = (u16)((u16)(s_5 << 1) + s_3);
    s_6 = t3;
    _rv = F_08FE15(s_7, s_6); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    if (s_1 != 0xFFFF) goto L_0895BB;
    R1 = s_4;
    return R1;
L_0895BB:
    s_5 = (u16)(s_5 + 1);
    s_4 = s_5;
    goto L_0895A3;
}
