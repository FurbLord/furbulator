// F_06AFF3 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06AFF3(u16 arg_0)
{
    u16 R2, t0, t2;
    if (arg_0 == 0) goto L_06B006;
    t0 = (u16)(io_7050 | 0x4000);
    io_7050 = (u16)(io_7050 | 0x4000);
    R2 = t0;
    goto L_06B012;
L_06B006:
    t2 = (u16)(io_7050 & 0xBFFF);
    io_7050 = (u16)(io_7050 & 0xBFFF);
    R2 = t2;
L_06B012:
    return;
}
