// F_074A3F recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_074A3F(void)
{
    if ((u16)(g_531F & 8) == 0) goto L_074A58;
    g_531F = (u16)(g_531F & 0xFFF7);
    g_4F9A = 0xB;
L_074A58:
    if ((u16)(g_531F & 0x10) == 0) goto L_074A6E;
    g_531F = (u16)(g_531F & 0xFFEF);
    g_4F9A = 0xE;
L_074A6E:
    if ((u16)(g_531F & 0x20) == 0) goto L_074A84;
    g_531F = (u16)(g_531F & 0xFFDF);
    g_4F9A = 0x10;
L_074A84:
    if ((u16)(g_531F & 0x80) == 0) goto L_074A9B;
    g_531F = (u16)(g_531F & 0xFF7F);
    g_4F9A = 7;
L_074A9B:
    if ((u16)(g_531F & 0x1000) == 0) goto L_074AB2;
    g_531F = (u16)(g_531F & 0xEFFF);
    g_4F9A = 7;
L_074AB2:
    return;
}
