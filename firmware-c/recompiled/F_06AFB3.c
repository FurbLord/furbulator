// F_06AFB3 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06AFB3(u16 arg_0)
{
    u16 R2, t0, t2;
    if (arg_0 == 0) goto L_06AFC6;
    t0 = (u16)(io_7050 | 0x1000);
    io_7050 = (u16)(io_7050 | 0x1000);
    R2 = t0;
    goto L_06AFD2;
L_06AFC6:
    t2 = (u16)(io_7050 & 0xEFFF);
    io_7050 = (u16)(io_7050 & 0xEFFF);
    R2 = t2;
L_06AFD2:
    return;
}
