// F_07F3A4 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_07F3A4(u16 arg_0)
{
    u16 R1;
L_07F3A7:
    if ((s16)arg_0 <= (s16)0xFF) goto L_07F3B0;
    arg_0 = (u16)(arg_0 + 0xFF00);
    goto L_07F3A7;
L_07F3B0:
    R1 = arg_0;
    return R1;
}
