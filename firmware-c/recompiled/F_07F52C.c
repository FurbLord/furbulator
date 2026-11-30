// F_07F52C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07F52C(void)
{
    u16 R1, R2;
    io_7942 = 0;
    R2 = 0;
L_07F535:
    if ((u16)(io_7943 & 7) != 0) goto L_07F53E;
    goto L_07F535;
L_07F53E:
    R1 = (u16)(io_7944 & 0xFF);
    return;
}
