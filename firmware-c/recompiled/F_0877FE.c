// F_0877FE recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0876D2();
void F_087780();
void F_0877FE(void)
{
    u16 s_1;
    F_0876D2();
    s_1 = 0;
L_087806:
    if ((s16)s_1 > (s16)0x5F) goto L_087810;
    s_1 = (u16)(s_1 + 1);
    goto L_087806;
L_087810:
    F_087780();
    s_1 = 0;
L_087814:
    if ((s16)s_1 > (s16)0x5F) goto L_08781E;
    s_1 = (u16)(s_1 + 1);
    goto L_087814;
L_08781E:
    return;
}
