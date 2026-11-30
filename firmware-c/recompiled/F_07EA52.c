// F_07EA52 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07E621();
u32 F_07E7B7();
u16 F_084859();
u32 F_07EA52(void)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    s_2 = 0xA;
    R1 = F_084859(s_2);
    s_1 = R1;
    if ((s16)s_1 > (s16)7) goto L_07EA79;
    _rv = F_07E621(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_4FE0 = (u16)(g_4FE0 & 0xFF7F);
    g_4FE0 = (u16)(g_4FE0 | 0x40);
    goto L_07EA8E;
L_07EA79:
    _rv = F_07E7B7(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_4FE0 = (u16)(g_4FE0 | 0x20);
    g_4E88 = (u16)(g_4E88 & 0xFFFD);
L_07EA8E:
    return ((u32)R2 << 16) | R1;
}
