// F_077230 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_077230(void)
{
    u16 R1, R2, s_1;
    io_7851 = 0x70;
    R2 = 0x70;
L_07723B:
    if ((u16)(io_7854 & 0x40) == 0) goto L_07724B;
    s_1 = io_7854;
    goto L_07724C;
L_07724B:
    goto L_07723B;
L_07724C:
    R1 = s_1;
    return R1;
}
