// F_06EEF2 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_091296();
void F_0912BC();
void F_06EEF2(void)
{
    u16 s_1;
    if (g_50F1 == 8) goto L_06EF07;
    if (g_50F1 == 0x11) goto L_06EF07;
    if (g_50F1 != 0x14) goto L_06EF08;
L_06EF07:
    return;
L_06EF08:
    if (g_50F1 == 0) goto L_06EF30;
    if (g_50F1 == g_50F2) goto L_06EF30;
    if (g_50F1 != g_50F3) goto L_06EF25;
    F_0912BC();
    goto L_06EF30;
L_06EF25:
    s_1 = g_50F1;
    F_091296(s_1);
L_06EF30:
    return;
}
