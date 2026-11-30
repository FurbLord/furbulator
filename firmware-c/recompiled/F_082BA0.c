// F_082BA0 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_082BA0(void)
{
    u16 R1, R2, s_1, t0;
    t0 = (u16)(io_7869 & 0xFBFF);
    io_7869 = (u16)(io_7869 & 0xFBFF);
    s_1 = 0;
    R2 = t0;
L_082BB2:
    if ((s16)s_1 > (s16)0xF) goto L_082BBB;
    s_1 = (u16)(s_1 + 1);
    goto L_082BB2;
L_082BBB:
    R1 = 0;
    return;
}
