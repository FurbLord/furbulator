// F_07B907 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_074C65();
void F_07B8CD();
void F_07BA0A();
void F_07BAB8();
u16 F_07BDDD();
void F_083F99();
void F_08E64F();
void F_07B907(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, t1, t4;
    s32 _rv;
    s_4 = 1;
    F_07B8CD(s_4);
    t1 = arg_1;
    g_54E0 = arg_0;
    g_54E1 = t1;
    g_54ED = 0;
    s_4 = 0;
    R1 = F_07BDDD(s_4);
    s_3 = R1;
    if (s_3 != 0x1000) goto L_07B95F;
    s_4 = 1;
    R1 = F_07BDDD(s_4);
    s_3 = R1;
    if (s_3 == 0xA018) goto L_07B93B;
    if (s_3 != 0xA019) goto L_07B95F;
L_07B93B:
    t4 = (u16)(g_54E1 + (u16)((((s32)(g_54E0) + (s32)(2)) >> 16) & 1));
    g_54E0 = (u16)(g_54E0 + 2);
    g_54E1 = t4;
    R2 = 0x54E1;
    if (s_3 != 0xA019) goto L_07B95A;
    g_54ED = 2;
    s_4 = 0xFF;
    F_083F99(s_4);
    goto L_07B95F;
L_07B95A:
    g_54ED = 1;
L_07B95F:
    if (g_54ED != 1) goto L_07B969;
    s_2 = 0;
    goto L_07B96B;
L_07B969:
    s_2 = 1;
L_07B96B:
    if (g_54ED != 2) goto L_07B974;
    s_1 = 0;
    goto L_07B976;
L_07B974:
    s_1 = 1;
L_07B976:
    s_4 = (u16)(s_2 & s_1);
    F_08E64F(s_4);
    if (g_54ED != 0) goto L_07B9A8;
    g_0021 = (u16)(g_0021 + 1);
    if ((s16)g_0021 <= (s16)0xE) goto L_07B9A3;
    g_54ED = 2;
    s_4 = 0xFF;
    F_083F99(s_4);
    goto L_07B9A8;
L_07B9A3:
    g_0021 = 0;
L_07B9A8:
    F_07BAB8();
    F_07BA0A();
    g_54EE = arg_2;
    if (arg_2 == 0) goto L_07B9BC;
    s_4 = arg_2;
    _rv = F_074C65(s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_07B9BC:
    return;
}
