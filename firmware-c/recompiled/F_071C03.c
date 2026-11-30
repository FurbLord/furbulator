// F_071C03 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_071C03(void)
{
    u16 R1, s_1;
    s_1 = g_5A53;
    if ((u16)(s_1 & 0x80) == 0) goto L_071C15;
    s_1 = (u16)(s_1 | 0xFF00);
L_071C15:
    g_54A7 = s_1;
    R1 = s_1;
    return R1;
}
