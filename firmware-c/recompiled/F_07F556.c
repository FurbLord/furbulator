// F_07F556 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07F556(void)
{
    u16 R1, R2, s_1, s_2;
    s_2 = g_552A;
    s_1 = g_552B;
    if (s_2 != s_1) goto L_07F56A;
    return;
L_07F56A:
    if (s_2 == s_1) goto L_07F590;
    R1 = 0x552D;
    R2 = 0;
    if (far_read((s32)0x552D + (s32)(s16)(s_2)) == 0) goto L_07F583;
    g_552A = s_2;
    return;
L_07F583:
    s_2 = (u16)(s_2 + 1);
L_07F586:
    if ((s16)s_2 <= (s16)0xFF) goto L_07F58F;
    s_2 = (u16)(s_2 + 0xFF00);
    goto L_07F586;
L_07F58F:
    goto L_07F56A;
L_07F590:
    s_2 = g_552A;
    s_1 = g_552B;
L_07F59A:
    if (s_2 == s_1) goto L_07F5AB;
    s_2 = (u16)(s_2 + 1);
L_07F5A1:
    if ((s16)s_2 <= (s16)0xFF) goto L_07F5AA;
    s_2 = (u16)(s_2 + 0xFF00);
    goto L_07F5A1;
L_07F5AA:
    goto L_07F59A;
L_07F5AB:
    g_552B = g_552A;
    return;
}
