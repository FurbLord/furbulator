// F_07E6BF recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0674AC();
u32 F_067511();
u32 F_067C6E();
u32 F_07976E();
u32 F_07E7D5();
u32 F_07EA52();
void F_08CFC4();
u32 F_07E6BF(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t2, t3;
    s32 _rv;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    s_3 = R2;
    s_7 = 0xF;
    s_6 = 0;
    s_5 = 0;
    _rv = F_0674AC(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((s16)R1 > (s16)g_5080) goto L_07E70A;
    s_7 = 0xF;
    s_6 = 0;
    s_5 = 0;
    _rv = F_067511(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((s16)R1 < (s16)g_5080) goto L_07E70A;
    g_5346 = 1;
    s_7 = 0xF;
    s_6 = 0;
    s_5 = 0;
    _rv = F_067C6E(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    goto L_07E7B5;
L_07E70A:
    s_7 = 0xF;
    s_6 = 0;
    s_5 = 1;
    _rv = F_0674AC(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((s16)R1 > (s16)g_5080) goto L_07E74D;
    s_7 = 0xF;
    s_6 = 0;
    s_5 = 1;
    _rv = F_067511(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((s16)R1 < (s16)g_5080) goto L_07E74D;
    g_5346 = 1;
    s_7 = 0xF;
    s_6 = 0;
    s_5 = 1;
    _rv = F_067C6E(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    goto L_07E7B5;
L_07E74D:
    s_7 = 0xF;
    s_6 = 0;
    s_5 = 2;
    _rv = F_0674AC(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((s16)R1 > (s16)g_5080) goto L_07E78F;
    s_7 = 0xF;
    s_6 = 0;
    s_5 = 2;
    _rv = F_067511(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((s16)R1 < (s16)g_5080) goto L_07E78F;
    g_5346 = 1;
    s_7 = 0xF;
    s_6 = 0;
    s_5 = 2;
    _rv = F_067C6E(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    goto L_07E7B5;
L_07E78F:
    if ((s16)g_5080 <= (s16)0x5F) goto L_07E7B5;
    t2 = (u16)(s_4 - g_50C7);
    t3 = (u16)((u16)(s_3 + (u16)~g_50C8) + (u16)(((((s32)(s_4) + (s32)((u16)~(u16)(g_50C7))) + (s32)(1)) >> 16) & 1));
    s_1 = (u16)((u16)(s_3 + (u16)~g_50C8) + (u16)(((((s32)(s_4) + (s32)((u16)~(u16)(g_50C7))) + (s32)(1)) >> 16) & 1));
    s_2 = t2;
    R2 = 0x50C7;
    if (t3 < 0) goto L_07E7B3;
    if (s_1 != 0) goto L_07E7A8;
    if (s_2 <= 0xB4) goto L_07E7B3;
L_07E7A8:
    _rv = F_07E7D5(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_5 = 1;
    F_08CFC4(s_5);
    goto L_07E7B5;
L_07E7B3:
    _rv = F_07EA52(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_07E7B5:
    return ((u32)R2 << 16) | R1;
}
