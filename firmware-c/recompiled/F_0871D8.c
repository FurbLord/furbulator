// F_0871D8 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0870D5();
void F_0870F1();
void F_0871D8(void)
{
    if (g_437E != 0x1000) goto L_087202;
    F_0870F1();
    F_0870D5();
    g_4EDE = (u16)(g_4EDE + 1);
    if (g_4FDF != 6) goto L_087201;
    if ((s16)g_4EDE <= (s16)0x46B) goto L_087201;
    g_4EDF = 4;
L_087201:
    goto L_08720B;
L_087202:
    if (g_437E != 0x2000) goto L_08720B;
    F_0870D5();
L_08720B:
    return;
}
