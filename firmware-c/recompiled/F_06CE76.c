// F_06CE76 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06CE76(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R2;
    if (arg_0 == 0) goto L_06CE89;
    if (arg_0 == 1) goto L_06CE93;
    if (arg_0 == 2) goto L_06CE9D;
    if (arg_0 == 3) goto L_06CEA7;
    if (arg_0 == 4) goto L_06CEB1;
    goto L_06CEBB;
L_06CE89:
    io_7835 = (u16)((u16)((u16)(arg_2 + 0xFFFF) << 2) | arg_1);
    R2 = 0x7835;
    goto L_06CEBB;
L_06CE93:
    io_7836 = (u16)((u16)((u16)(arg_2 + 0xFFFF) << 2) | arg_1);
    R2 = 0x7836;
    goto L_06CEBB;
L_06CE9D:
    io_7837 = (u16)((u16)((u16)(arg_2 + 0xFFFF) << 2) | arg_1);
    R2 = 0x7837;
    goto L_06CEBB;
L_06CEA7:
    io_7838 = (u16)((u16)((u16)(arg_2 + 0xFFFF) << 2) | arg_1);
    R2 = 0x7838;
    goto L_06CEBB;
L_06CEB1:
    io_7839 = (u16)((u16)((u16)(arg_2 + 0xFFFF) << 2) | arg_1);
    R2 = 0x7839;
    goto L_06CEBB;
L_06CEBB:
    return;
}
