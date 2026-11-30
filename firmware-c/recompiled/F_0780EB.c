// F_0780EB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_077FF9();
void F_0780EB(void)
{
    u16 s_1;
    F_077FF9();
    s_1 = 0;
L_0780F3:
    if ((s16)s_1 > (s16)0x1F) goto L_0780FC;
    s_1 = (u16)(s_1 + 1);
    goto L_0780F3;
L_0780FC:
    return;
}
