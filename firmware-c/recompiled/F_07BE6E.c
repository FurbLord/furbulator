// F_07BE6E recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05D35E();
u32 F_0698DC();
u16 F_069B29();
u32 F_07868E();
void F_07BE6E(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, t1, t4, t7;
    s32 _rv;
    if (g_5396 != 0) goto L_07BE79;
    goto L_07BED0;
L_07BE79:
    g_5396 = 0;
    s_1 = 3;
    F_05D35E(s_1);
    s_2 = 0x53AC;
    s_1 = 0;
    R1 = F_069B29(s_2, s_1);
    if (R1 == 0) goto L_07BEB6;
    s_8 = 0x53AC;
    s_7 = 0;
    s_6 = 0;
    s_5 = 0x14;
    t1 = g_539A;
    s_4 = g_5399;
    s_3 = t1;
    t4 = g_5398;
    s_2 = g_5397;
    s_1 = t4;
    _rv = F_0698DC(s_8, s_7, s_6, s_5, s_4, s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    goto L_07BED0;
L_07BEB6:
    s_6 = 0x53B9;
    s_5 = 0;
    s_4 = 0;
    s_3 = 0x14;
    t7 = g_539A;
    s_2 = g_5399;
    s_1 = t7;
    _rv = F_07868E(s_6, s_5, s_4, s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_07BED0:
    return;
}
