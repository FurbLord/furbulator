// F_06AFD3 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06AFD3(u16 arg_0)
{
    u16 R2, t0, t2;
    if (arg_0 == 0) goto L_06AFE6;
    t0 = (u16)(io_7050 | 0x2000);
    io_7050 = (u16)(io_7050 | 0x2000);
    R2 = t0;
    goto L_06AFF2;
L_06AFE6:
    t2 = (u16)(io_7050 & 0xDFFF);
    io_7050 = (u16)(io_7050 & 0xDFFF);
    R2 = t2;
L_06AFF2:
    return;
}
