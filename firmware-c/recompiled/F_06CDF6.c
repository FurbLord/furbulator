// F_06CDF6 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06CDF6(void)
{
    u16 R2;
    if ((u16)(((io_707F >> 4) >> 3) & 1) != 1) goto L_06CE13;
L_06CE03:
    if ((u16)(io_707C & 0x8000) != 0) goto L_06CE0D;
    goto L_06CE03;
L_06CE0D:
    io_707C = 1;
    R2 = 1;
L_06CE13:
    return;
}
