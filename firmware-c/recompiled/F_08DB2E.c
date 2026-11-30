// F_08DB2E recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_08DB2E(void)
{
    u16 R1, R2, t1, t2, t5, t6, t9;
    t1 = (u16)((u16)(io_7860 ^ 0xFF00) & 0x3F00);
    t2 = g_0033;
    g_0033 = (u16)((u16)(io_7860 ^ 0xFF00) & 0x3F00);
    R1 = t1;
    R2 = t2;
    if (t2 == g_0033) goto L_08DB40;
    g_0034 = 0x40;
    R1 = 0x40;
    return;
L_08DB40:
    R1 = g_0034;
    if (g_0034 == 0) goto L_08DB44;
    return;
L_08DB44:
    g_0034 = R1;
    t5 = g_0035;
    t6 = g_0033;
    g_0035 = g_0033;
    t9 = (u16)((u16)((u16)((u16)(t5 ^ 0x3F00) & g_0035) & 0x3F00) | g_0036);
    g_0036 = (u16)((u16)((u16)((u16)(t5 ^ 0x3F00) & g_0035) & 0x3F00) | g_0036);
    R1 = t9;
    R2 = t6;
    return;
}
