// F_08F7D7 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_0500AF();
u16 F_08F7D7(void)
{
    u16 R1, s_1, s_2, s_3;
    s_2 = 0xFFFF;
    g_4598 = 0xFFFF;
    if (g_4598 != 0xFFFF) goto L_08F7FF;
    s_1 = 0;
L_08F7EB:
    if ((s16)s_1 > (s16)4) goto L_08F7FF;
    s_3 = 0;
    R1 = F_0500AF(s_3);
    s_2 = R1;
    if (s_2 != 0) goto L_08F7FB;
    goto L_08F7FF;
L_08F7FB:
    s_1 = (u16)(s_1 + 1);
    goto L_08F7EB;
L_08F7FF:
    R1 = s_2;
    return R1;
}
