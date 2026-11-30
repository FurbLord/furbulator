// F_05BD1D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05BD1D(u16 arg_0)
{
    u16 R1, R2;
    R1 = arg_0;
    R2 = (u16)(io_7B8D & 0xF7FF);
    if (arg_0 == 0) goto L_05BD28;
    R2 = (u16)(R2 | 0x800);
L_05BD28:
    io_7B8D = R2;
    return;
}
