// F_08E66F recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_08E66F(u16 arg_0)
{
    u16 R1;
    if (arg_0 <= g_4381) goto L_08E680;
    R1 = (u16)(g_4381 + (u16)~arg_0);
    return R1;
L_08E680:
    R1 = (u16)(g_4381 - arg_0);
    return R1;
}
