// F_071BE9 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_071BE9(void)
{
    u16 R1, s_1;
    s_1 = g_5A51;
    if ((u16)(s_1 & 0x80) == 0) goto L_071BFB;
    s_1 = (u16)(s_1 | 0xFF00);
L_071BFB:
    g_54A6 = s_1;
    R1 = s_1;
    return R1;
}
