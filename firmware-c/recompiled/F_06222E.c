// F_06222E recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06222E(void)
{
    u16 s_1, s_2;
    if ((u16)(g_437D & 0xF00) == 0) goto L_06223C;
    return;
L_06223C:
    s_2 = 0;
L_06223E:
    if ((s16)s_2 > (s16)4) goto L_06224B;
    s_1 = io_7964;
    s_2 = (u16)(s_2 + 1);
    goto L_06223E;
L_06224B:
    g_437B = 0;
    g_4E8D = 0;
    g_437A = 1;
    return;
}
