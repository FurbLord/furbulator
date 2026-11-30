// F_087AF8 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_0629B7();
u32 F_0674AC();
u32 F_067511();
u32 F_067C6E();
u32 F_07976E();
void F_087AF8(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t1, t3;
    s32 _rv;
    R1 = F_0629B7();
    s_3 = R1;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    s_6 = 0x17;
    s_5 = 0;
    s_4 = 0;
    _rv = F_067511(s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((s16)s_3 >= (s16)R1) goto L_087B34;
    t1 = s_1;
    g_50B7 = s_2;
    g_50B8 = t1;
    g_4F7B = 0;
    s_6 = 0x17;
    s_5 = 0;
    s_4 = 0;
    _rv = F_067C6E(s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    goto L_087B76;
L_087B34:
    s_6 = 0x17;
    s_5 = 0;
    s_4 = 1;
    _rv = F_0674AC(s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((s16)s_3 < (s16)R1) goto L_087B76;
    s_6 = 0x17;
    s_5 = 0;
    s_4 = 1;
    _rv = F_067511(s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((s16)s_3 >= (s16)R1) goto L_087B76;
    t3 = s_1;
    g_50B7 = s_2;
    g_50B8 = t3;
    g_4F7B = 0;
    s_6 = 0x17;
    s_5 = 0;
    s_4 = 1;
    _rv = F_067C6E(s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_087B76:
    return;
}
