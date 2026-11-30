// F_06CE3F recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06CE3F(u16 arg_0)
{
    u16 R2;
    if (arg_0 == 0) goto L_06CE4F;
    if (arg_0 == 1) goto L_06CE56;
    if (arg_0 == 2) goto L_06CE5D;
    if (arg_0 == 3) goto L_06CE64;
    goto L_06CE6B;
L_06CE4F:
    io_7819 = 1;
    R2 = 1;
    goto L_06CE6B;
L_06CE56:
    io_7819 = 5;
    R2 = 5;
    goto L_06CE6B;
L_06CE5D:
    io_7819 = 9;
    R2 = 9;
    goto L_06CE6B;
L_06CE64:
    io_7819 = 0xD;
    R2 = 0xD;
    goto L_06CE6B;
L_06CE6B:
    if ((u16)(io_7819 & 1) != 0) goto L_06CE74;
    goto L_06CE6B;
L_06CE74:
    return;
}
