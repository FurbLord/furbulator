// F_06B013 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06B013(u16 arg_0)
{
    u16 R2, t0, t2;
    if (arg_0 == 0) goto L_06B026;
    t0 = (u16)(io_7050 | 0x8000);
    io_7050 = (u16)(io_7050 | 0x8000);
    R2 = t0;
    goto L_06B032;
L_06B026:
    t2 = (u16)(io_7050 & 0x7FFF);
    io_7050 = (u16)(io_7050 & 0x7FFF);
    R2 = t2;
L_06B032:
    return;
}
