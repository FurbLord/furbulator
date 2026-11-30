// F_07F510 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_07F510(u16 arg_0)
{
    u16 R1, R2, s_1, t0;
    t0 = arg_0;
    io_7942 = arg_0;
    R2 = t0;
L_07F51A:
    if ((u16)(io_7943 & 7) != 0) goto L_07F523;
    goto L_07F51A;
L_07F523:
    s_1 = io_7944;
    R1 = s_1;
    return R1;
}
