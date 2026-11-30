// F_0574F6 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0574F6(u16 arg_0)
{
    u16 R1, R2, t2;
    if (arg_0 != 1) goto L_057508;
    io_707F = (u16)(io_707F | 2);
    R2 = 0x707F;
    goto L_05751A;
L_057508:
    if (arg_0 != 0) goto L_057518;
    t2 = (u16)(io_707F & 0xFFFD);
    io_707F = (u16)(io_707F & 0xFFFD);
    R2 = t2;
    goto L_05751A;
L_057518:
    R1 = 0xFFFF;
    return;
L_05751A:
    R1 = 0;
    return;
}
