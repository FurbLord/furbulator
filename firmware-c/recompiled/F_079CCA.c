// F_079CCA recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05D054();
void F_07F680();
u16 F_08E66F();
void F_079CCA(void)
{
    u16 R1, s_1, s_2;
    s_1 = g_4381;
    g_549D = 0;
    F_05D054();
L_079CDA:
    s_2 = s_1;
    R1 = F_08E66F(s_2);
    if (R1 > 0x7CF) goto L_079CEF;
    F_07F680();
    if (g_549D != 1) goto L_079CEE;
    goto L_079CEF;
L_079CEE:
    goto L_079CDA;
L_079CEF:
    return;
}
