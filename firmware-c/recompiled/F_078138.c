// F_078138 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_078138(void)
{
    u16 R1, R2;
    io_7942 = 0;
    R2 = 0;
L_078141:
    if ((u16)(io_7943 & 7) != 0) goto L_07814A;
    goto L_078141;
L_07814A:
    R1 = (u16)(io_7944 & 0xFF);
    return R1;
}
