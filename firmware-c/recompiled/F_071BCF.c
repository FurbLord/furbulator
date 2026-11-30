// F_071BCF recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_071BCF(void)
{
    u16 R1, s_1;
    s_1 = g_5A4F;
    if ((u16)(s_1 & 0x80) == 0) goto L_071BE1;
    s_1 = (u16)(s_1 | 0xFF00);
L_071BE1:
    g_54A5 = s_1;
    R1 = s_1;
    return R1;
}
