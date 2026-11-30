// F_082BBE recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_082BBE(void)
{
    u16 R1, R2, s_1, t0;
    t0 = (u16)(io_7869 | 0x400);
    io_7869 = (u16)(io_7869 | 0x400);
    s_1 = 0;
    R2 = t0;
L_082BD0:
    if ((s16)s_1 > (s16)0x5F) goto L_082BDA;
    s_1 = (u16)(s_1 + 1);
    goto L_082BD0;
L_082BDA:
    R1 = 0;
    return;
}
