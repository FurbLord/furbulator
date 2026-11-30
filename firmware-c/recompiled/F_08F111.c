// F_08F111 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07976E();
u32 F_08F111(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, t2, t3, t7, t8;
    s32 _rv;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    s_3 = R2;
    t2 = (u16)(s_4 - g_50C9);
    t3 = (u16)((u16)(s_3 + (u16)~g_50CA) + (u16)(((((s32)(s_4) + (s32)((u16)~(u16)(g_50C9))) + (s32)(1)) >> 16) & 1));
    s_1 = (u16)((u16)(s_3 + (u16)~g_50CA) + (u16)(((((s32)(s_4) + (s32)((u16)~(u16)(g_50C9))) + (s32)(1)) >> 16) & 1));
    s_2 = t2;
    R2 = 0x50C9;
    if (t3 < 0) goto L_08F136;
    if (s_1 != 0) goto L_08F12A;
    if (s_2 <= 0x1E) goto L_08F136;
L_08F12A:
    t7 = s_4;
    t8 = s_3;
    g_50C9 = s_4;
    g_50CA = t8;
    g_4F7A = 0;
    R2 = t7;
L_08F136:
    return ((u32)R2 << 16) | R1;
}
