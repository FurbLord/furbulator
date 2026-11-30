// F_07F426 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_07F426(void)
{
    u16 R1, s_1, s_2;
    s_2 = g_552A;
    s_1 = 0;
L_07F431:
    if (s_2 != g_552B) goto L_07F43B;
    R1 = s_1;
    return R1;
L_07F43B:
    s_1 = (u16)(s_1 + 1);
    s_2 = (u16)(s_2 + 1);
    if ((s16)s_2 <= (s16)0xFF) goto L_07F447;
    s_2 = 0;
L_07F447:
    goto L_07F431;
}
