// F_088454 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_088454(void)
{
    u16 R1, R2, s_1, s_2;
    if (g_58D5 == 0) goto L_08846D;
    if (g_58B4 == 0) goto L_08846D;
    s_2 = 0x2E;
    s_1 = 0x5F;
    goto L_088473;
L_08846D:
    s_2 = 0x82E;
    s_1 = 0x5F;
L_088473:
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
