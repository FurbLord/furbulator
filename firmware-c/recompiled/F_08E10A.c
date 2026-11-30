// F_08E10A recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_08E10A(void)
{
    u16 R2, s_1, t0;
    t0 = (u16)(io_7869 & 0xF7FF);
    io_7869 = (u16)(io_7869 & 0xF7FF);
    s_1 = 0;
    R2 = t0;
L_08E11C:
    if ((s16)s_1 > (s16)5) goto L_08E124;
    s_1 = (u16)(s_1 + 1);
    goto L_08E11C;
L_08E124:
    return;
}
