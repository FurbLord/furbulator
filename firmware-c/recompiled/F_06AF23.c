// F_06AF23 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06AF23(u16 arg_0)
{
    u16 R2, t2;
    if (arg_0 == 0) goto L_06AF35;
    io_7050 = (u16)(io_7050 | 1);
    R2 = 0x7050;
    goto L_06AF41;
L_06AF35:
    t2 = (u16)(io_7050 & 0xFFFE);
    io_7050 = (u16)(io_7050 & 0xFFFE);
    R2 = t2;
L_06AF41:
    return;
}
