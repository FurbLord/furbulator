// F_06D5CE recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06D5CE(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    u16 R2, t11;
    io_7042 = (u16)((u16)(arg_0 & 1) | (u16)(io_7042 & 0xFFFE));
    io_7042 = (u16)((u16)(io_7042 & 0xFFFD) | (u16)((u16)(arg_1 & 1) << 1));
    io_7042 = (u16)((u16)(io_7042 & 0xFFF7) | (u16)((u16)(arg_2 & 1) << 3));
    io_7042 = (u16)((u16)(io_7042 & 0xFFEF) | (u16)((u16)(arg_3 & 1) << 4));
    R2 = 0x7042;
    if ((s16)arg_4 <= (s16)0xFF) goto L_06D620;
    t11 = (u16)(io_7042 & 0xFF);
    io_7042 = (u16)(io_7042 & 0xFF);
    R2 = t11;
    goto L_06D630;
L_06D620:
    io_7042 = (u16)((u16)(io_7042 & 0xFF) | (u16)((u16)(arg_4 << 4) << 4));
    R2 = 0x7042;
L_06D630:
    return;
}
