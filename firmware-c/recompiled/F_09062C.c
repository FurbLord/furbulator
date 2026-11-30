// F_09062C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_09062C(void)
{
    u16 R1, R2;
    if (g_4384 != 0x5566) goto L_090639;
    R1 = 0;
    R2 = 0;
    return ((u32)R2 << 16) | R1;
L_090639:
    g_4384 = 0x5566;
    R1 = 0x4385;
    R2 = 0;
    return ((u32)R2 << 16) | R1;
}
