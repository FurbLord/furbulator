// F_08BEAE recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0678F6();
u32 F_07976E();
u16 F_08BE16();
void F_08BEAE(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, t1, t3, t5, t7, t9;
    s32 _rv;
    R1 = F_08BE16();
    s_3 = R1;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    if (s_3 == 0) goto L_08BED5;
    if (s_3 == 1) goto L_08BEEF;
    if (s_3 != 2) goto L_08BEC4;
    goto L_08BF09;
L_08BEC4:
    if (s_3 != 3) goto L_08BEC9;
    goto L_08BF22;
L_08BEC9:
    if (s_3 != 4) goto L_08BECE;
    goto L_08BF22;
L_08BECE:
    if (s_3 != 5) goto L_08BED3;
    goto L_08BF3B;
L_08BED3:
    goto L_08BF54;
L_08BED5:
    t1 = s_1;
    g_50B7 = s_2;
    g_50B8 = t1;
    g_4F7B = 0;
    s_5 = 0x17;
    s_4 = 1;
    F_0678F6(s_5, s_4);
    goto L_08BF54;
L_08BEEF:
    t3 = s_1;
    g_50B7 = s_2;
    g_50B8 = t3;
    g_4F7B = 0;
    s_5 = 0x17;
    s_4 = 2;
    F_0678F6(s_5, s_4);
    goto L_08BF54;
L_08BF09:
    t5 = s_1;
    g_50B7 = s_2;
    g_50B8 = t5;
    g_4F7B = 0;
    s_5 = 0x17;
    s_4 = 3;
    F_0678F6(s_5, s_4);
    goto L_08BF54;
L_08BF22:
    t7 = s_1;
    g_50B7 = s_2;
    g_50B8 = t7;
    g_4F7B = 0;
    s_5 = 0x17;
    s_4 = 4;
    F_0678F6(s_5, s_4);
    goto L_08BF54;
L_08BF3B:
    t9 = s_1;
    g_50B7 = s_2;
    g_50B8 = t9;
    g_4F7B = 0;
    s_5 = 0x17;
    s_4 = 5;
    F_0678F6(s_5, s_4);
    goto L_08BF54;
L_08BF54:
    R1 = s_3;
    return;
}
