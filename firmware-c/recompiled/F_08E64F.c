// F_08E64F recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_08E64F(u16 arg_0)
{
    u16 R2, t0, t2;
    if (arg_0 == 0) goto L_08E662;
    t0 = (u16)(io_7869 | 0x2000);
    io_7869 = (u16)(io_7869 | 0x2000);
    R2 = t0;
    goto L_08E66E;
L_08E662:
    t2 = (u16)(io_7869 & 0xDFFF);
    io_7869 = (u16)(io_7869 & 0xDFFF);
    R2 = t2;
L_08E66E:
    return;
}
