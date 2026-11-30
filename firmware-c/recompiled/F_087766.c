// F_087766 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_087766(void)
{
    u16 R1, R2;
    io_7942 = 0;
    R2 = 0;
L_08776F:
    if ((u16)(io_7943 & 7) != 0) goto L_087778;
    goto L_08776F;
L_087778:
    R1 = (u16)(io_7944 & 0xFF);
    return R1;
}
