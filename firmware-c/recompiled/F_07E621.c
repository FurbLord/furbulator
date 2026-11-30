// F_07E621 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0674AC();
u32 F_067511();
u32 F_067C6E();
u32 F_07E621(void)
{
    u16 R1, R2, s_1, s_2, s_3;
    s32 _rv;
    s_3 = 0xE;
    s_2 = 0;
    s_1 = 0;
    _rv = F_0674AC(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((s16)R1 > (s16)g_5080) goto L_07E672;
    s_3 = 0xE;
    s_2 = 0;
    s_1 = 0;
    _rv = F_067511(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((s16)R1 < (s16)g_5080) goto L_07E672;
    if (g_5346 != 1) goto L_07E65B;
    g_54CD = 1;
L_07E65B:
    g_5346 = 1;
    s_3 = 0xE;
    s_2 = 0;
    s_1 = 0;
    _rv = F_067C6E(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    goto L_07E6BE;
L_07E672:
    s_3 = 0xE;
    s_2 = 0;
    s_1 = 1;
    _rv = F_0674AC(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((s16)R1 > (s16)g_5080) goto L_07E6BE;
    s_3 = 0xE;
    s_2 = 0;
    s_1 = 1;
    _rv = F_067511(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((s16)R1 < (s16)g_5080) goto L_07E6BE;
    if (g_5346 != 1) goto L_07E6A9;
    g_54CD = 1;
L_07E6A9:
    g_5346 = 1;
    s_3 = 0xE;
    s_2 = 0;
    s_1 = 1;
    _rv = F_067C6E(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_07E6BE:
    return ((u32)R2 << 16) | R1;
}
